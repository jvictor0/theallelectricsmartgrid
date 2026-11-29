#pragma once

// Generated from DSP.AHD.Playback.processEventsFloat. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "AHDHistoryTravel.hpp"
struct AHDHistoryEvents
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            double m_attackIncrement;
            double m_holdLoops;
            double m_decayIncrement;
            double m_releaseFactor;
        } m_settings;

        struct
        {
            double m_deltaPhase;
            double m_releaseDelta;
        } m_deltas;

        double m_holdFactor;
        bool m_forwardCrossing;
        bool m_backwardCrossing;
        bool m_trigger;
        bool m_reverseTrigger;
        bool m_releaseRequested;
        double m_subsampleTrigger;
        double m_edgePhase;
        double m_phase;
        bool m_transportRunning;
        bool m_started;
        struct
        {
            bool m_present;
            double m_value;
        } m_turnaroundPhase{};

    };

    struct Output
    {
        double m_level;
        bool m_idle;
        bool m_releasing;
    };

    template<typename State>
    [[gnu::noinline]] static Output Process(State& state, [[maybe_unused]] const Input& input)
    {
        const bool v0 = (input.m_started == true);
        double v2174;
        bool v2175;
        bool v2176;
        if (v0)
        {
            const size_t v1 = 0;
            state.m_history.m_count = v1;
            const size_t v2 = 0;
            const double v3 = 0.0;
            const double v4 = 0.0;
            const double v5 = 0.0;
            const double v6 = 1.0;
            const double v7 = 0.0;
            const bool v8 = false;
            const bool v9 = false;
            const bool v10 = bool{};
            const bool v11 = bool{};
            const double v12 = double{};
            const double v13 = double{};
            state.m_voice.m_core.m_stage = v2;
            state.m_voice.m_core.m_position = v3;
            state.m_voice.m_core.m_startOutput = v4;
            state.m_voice.m_core.m_rawOutput = v5;
            state.m_voice.m_core.m_holdFactor = v6;
            state.m_voice.m_core.m_idlePhase = v7;
            state.m_voice.m_core.m_armed = v8;
            state.m_voice.m_recovery.m_present = v9;
            state.m_voice.m_recovery.m_value.m_toIdle = v10;
            state.m_voice.m_recovery.m_value.m_armed = v11;
            state.m_voice.m_recovery.m_value.m_anchor = v12;
            state.m_voice.m_recovery.m_value.m_startOutput = v13;
            const size_t v14 = state.m_voice.m_core.m_stage;
            const double v15 = state.m_voice.m_core.m_position;
            const double v16 = state.m_voice.m_core.m_startOutput;
            const double v17 = state.m_voice.m_core.m_rawOutput;
            const double v18 = state.m_voice.m_core.m_holdFactor;
            const double v19 = state.m_voice.m_core.m_idlePhase;
            const bool v20 = state.m_voice.m_core.m_armed;
            const bool v21 = state.m_voice.m_recovery.m_present;
            const bool v22 = state.m_voice.m_recovery.m_value.m_toIdle;
            const bool v23 = state.m_voice.m_recovery.m_value.m_armed;
            const double v24 = state.m_voice.m_recovery.m_value.m_anchor;
            const double v25 = state.m_voice.m_recovery.m_value.m_startOutput;
            const bool v26 = (input.m_backwardCrossing == true);
            double v37;
            if (v26)
            {
                const bool v27 = (input.m_deltas.m_deltaPhase <= input.m_subsampleTrigger);
                double v30;
                if (v27)
                {
                    const bool v28 = (input.m_subsampleTrigger <= 0.0);
                    double v29;
                    if (v28)
                    {
                        v29 = input.m_subsampleTrigger;
                    }
                    else
                    {
                        v29 = input.m_deltas.m_deltaPhase;
                    }

                    v30 = v29;
                }
                else
                {
                    v30 = input.m_deltas.m_deltaPhase;
                }

                v37 = v30;
            }
            else
            {
                const bool v31 = (input.m_forwardCrossing == true);
                double v36;
                if (v31)
                {
                    const bool v32 = (0.0 <= input.m_subsampleTrigger);
                    double v35;
                    if (v32)
                    {
                        const bool v33 = (input.m_subsampleTrigger <= input.m_deltas.m_deltaPhase);
                        double v34;
                        if (v33)
                        {
                            v34 = input.m_subsampleTrigger;
                        }
                        else
                        {
                            v34 = 0.0;
                        }

                        v35 = v34;
                    }
                    else
                    {
                        v35 = 0.0;
                    }

                    v36 = v35;
                }
                else
                {
                    v36 = 0.0;
                }

                v37 = v36;
            }

            const double v38 = (input.m_phase - v37);
            const double v39 = (input.m_deltas.m_deltaPhase - v37);
            const bool v40 = (input.m_forwardCrossing == true);
            if (v40)
            {
                AHDHistoryTravel::Input v41;
                v41.m_input.m_deltaPhase = v39;
                v41.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                v41.m_input.m_holdFactor = input.m_holdFactor;
                v41.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                v41.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                v41.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                v41.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                v41.m_input.m_trigger = false;
                v41.m_input.m_releaseRequested = input.m_releaseRequested;
                v41.m_phase = v38;
                AHDHistoryTravel::Process(state.m_voice, v41);
                const size_t v42 = state.m_voice.m_core.m_stage;
                const double v43 = state.m_voice.m_core.m_position;
                const double v44 = state.m_voice.m_core.m_startOutput;
                const double v46 = state.m_voice.m_core.m_holdFactor;
                const double v47 = state.m_voice.m_core.m_idlePhase;
                const bool v48 = state.m_voice.m_core.m_armed;
                const bool v49 = state.m_voice.m_recovery.m_present;
                const bool v50 = state.m_voice.m_recovery.m_value.m_toIdle;
                const bool v51 = state.m_voice.m_recovery.m_value.m_armed;
                const double v52 = state.m_voice.m_recovery.m_value.m_anchor;
                const double v53 = state.m_voice.m_recovery.m_value.m_startOutput;
                const bool v54 = !input.m_transportRunning;
                const bool v55 = (v54 == true);
                bool v251;
                size_t v252;
                double v253;
                double v254;
                double v255;
                if (v55)
                {
                    const size_t v56 = 0;
                    state.m_history.m_count = v56;
                    v251 = false;
                    v252 = size_t{};
                    v253 = double{};
                    v254 = double{};
                    v255 = double{};
                }
                else
                {
                    bool v57;
                    if (input.m_forwardCrossing)
                    {
                        v57 = true;
                    }
                    else
                    {
                        v57 = input.m_backwardCrossing;
                    }

                    const bool v58 = (v57 == true);
                    bool v246;
                    size_t v247;
                    double v248;
                    double v249;
                    double v250;
                    if (v58)
                    {
                        const size_t v60 = state.m_history.m_first;
                        const size_t v61 = state.m_history.m_count;
                        const bool v62 = (0 < v61);
                        if (v62)
                        {
                            const size_t v63 = (static_cast<size_t>(v61) - static_cast<size_t>(1));
                            const size_t v64 = (static_cast<size_t>(v60) + static_cast<size_t>(v63));
                            const size_t v65 = (static_cast<size_t>(v64) % static_cast<size_t>(32541));
                            const double v66 = std::get<0>(state.m_history.m_data[v65]);
                            double v73;
                            if (input.m_turnaroundPhase.m_present)
                            {
                                const bool v71 = (input.m_turnaroundPhase.m_value < input.m_edgePhase);
                                double v72;
                                if (v71)
                                {
                                    v72 = input.m_turnaroundPhase.m_value;
                                }
                                else
                                {
                                    v72 = input.m_edgePhase;
                                }

                                v73 = v72;
                            }
                            else
                            {
                                v73 = input.m_edgePhase;
                            }

                            const bool v74 = (v66 <= v73);
                            if (v74)
                            {
                            }
                            else
                            {
                                struct loop_v75_Type
                                {
                                    size_t m_lower;
                                    size_t m_upper;
                                };

                                [[maybe_unused]] loop_v75_Type loop_v75;
                                loop_v75.m_lower = 0;
                                loop_v75.m_upper = v61;
                                for (std::size_t v76 = 0; v76 < 16; ++v76)
                                {
                                    const bool v77 = (loop_v75.m_lower < loop_v75.m_upper);
                                    bool v95;
                                    size_t v96;
                                    size_t v97;
                                    if (v77)
                                    {
                                        const size_t v78 = (static_cast<size_t>(loop_v75.m_upper) - static_cast<size_t>(loop_v75.m_lower));
                                        const size_t v79 = (static_cast<size_t>(v78) / static_cast<size_t>(2));
                                        const size_t v80 = (static_cast<size_t>(loop_v75.m_lower) + static_cast<size_t>(v79));
                                        const size_t v81 = (static_cast<size_t>(v60) + static_cast<size_t>(v80));
                                        const size_t v82 = (static_cast<size_t>(v81) % static_cast<size_t>(32541));
                                        const double v83 = std::get<0>(state.m_history.m_data[v82]);
                                        double v90;
                                        if (input.m_turnaroundPhase.m_present)
                                        {
                                            const bool v88 = (input.m_turnaroundPhase.m_value < input.m_edgePhase);
                                            double v89;
                                            if (v88)
                                            {
                                                v89 = input.m_turnaroundPhase.m_value;
                                            }
                                            else
                                            {
                                                v89 = input.m_edgePhase;
                                            }

                                            v90 = v89;
                                        }
                                        else
                                        {
                                            v90 = input.m_edgePhase;
                                        }

                                        const bool v91 = (v83 <= v90);
                                        size_t v93;
                                        size_t v94;
                                        if (v91)
                                        {
                                            const size_t v92 = (static_cast<size_t>(v80) + static_cast<size_t>(1));
                                            v93 = v92;
                                            v94 = loop_v75.m_upper;
                                        }
                                        else
                                        {
                                            v93 = loop_v75.m_lower;
                                            v94 = v80;
                                        }

                                        v95 = false;
                                        v96 = v93;
                                        v97 = v94;
                                    }
                                    else
                                    {
                                        v95 = true;
                                        v96 = loop_v75.m_lower;
                                        v97 = loop_v75.m_upper;
                                    }

                                    loop_v75.m_lower = v96;
                                    loop_v75.m_upper = v97;
                                    if (v95)
                                    {
                                        break;
                                    }
                                }

                                const size_t v98 = loop_v75.m_lower;
                                state.m_history.m_count = v98;
                            }

                        }
                        else
                        {
                        }

                        const size_t v100 = state.m_history.m_first;
                        const size_t v101 = state.m_history.m_count;
                        const bool v102 = (input.m_forwardCrossing == true);
                        bool v207;
                        size_t v208;
                        double v209;
                        double v210;
                        double v211;
                        if (v102)
                        {
                            const bool v103 = (0 < v101);
                            bool v114;
                            if (v103)
                            {
                                const size_t v104 = (static_cast<size_t>(v101) - static_cast<size_t>(1));
                                const size_t v105 = (static_cast<size_t>(v100) + static_cast<size_t>(v104));
                                const size_t v106 = (static_cast<size_t>(v105) % static_cast<size_t>(32541));
                                const double v107 = std::get<0>(state.m_history.m_data[v106]);
                                const bool v112 = (input.m_edgePhase <= v107);
                                bool v113;
                                if (v112)
                                {
                                    v113 = true;
                                }
                                else
                                {
                                    v113 = false;
                                }

                                v114 = v113;
                            }
                            else
                            {
                                v114 = false;
                            }

                            const size_t v116 = state.m_history.m_first;
                            const size_t v117 = state.m_history.m_count;
                            const bool v118 = (v117 == 32541);
                            bool v119;
                            if (v118)
                            {
                                v119 = true;
                            }
                            else
                            {
                                v119 = false;
                            }

                            const bool v120 = (v114 == true);
                            size_t v130;
                            if (v120)
                            {
                                const bool v121 = (0 < v117);
                                size_t v125;
                                if (v121)
                                {
                                    const size_t v122 = (static_cast<size_t>(v117) - static_cast<size_t>(1));
                                    const size_t v123 = (static_cast<size_t>(v116) + static_cast<size_t>(v122));
                                    const size_t v124 = (static_cast<size_t>(v123) % static_cast<size_t>(32541));
                                    v125 = v124;
                                }
                                else
                                {
                                    v125 = v116;
                                }

                                v130 = v125;
                            }
                            else
                            {
                                const bool v126 = (v117 < 32541);
                                size_t v129;
                                if (v126)
                                {
                                    const size_t v127 = (static_cast<size_t>(v116) + static_cast<size_t>(v117));
                                    const size_t v128 = (static_cast<size_t>(v127) % static_cast<size_t>(32541));
                                    v129 = v128;
                                }
                                else
                                {
                                    v129 = v116;
                                }

                                v130 = v129;
                            }

                            size_t v152;
                            double v153;
                            double v154;
                            if (v49)
                            {
                                const bool v131 = (v50 == true);
                                size_t v134;
                                if (v131)
                                {
                                    const bool v132 = (v51 == true);
                                    size_t v133;
                                    if (v132)
                                    {
                                        v133 = 5;
                                    }
                                    else
                                    {
                                        v133 = 8;
                                    }

                                    v134 = v133;
                                }
                                else
                                {
                                    v134 = 6;
                                }

                                v152 = v134;
                                v153 = v52;
                                v154 = v53;
                            }
                            else
                            {
                                const bool v135 = (v42 == 0);
                                bool v136;
                                if (v135)
                                {
                                    v136 = true;
                                }
                                else
                                {
                                    v136 = false;
                                }

                                const bool v137 = (v136 == true);
                                size_t v150;
                                double v151;
                                if (v137)
                                {
                                    const bool v138 = (v48 == true);
                                    size_t v140;
                                    double v141;
                                    if (v138)
                                    {
                                        const double v139 = (input.m_edgePhase - v47);
                                        v140 = 0;
                                        v141 = v139;
                                    }
                                    else
                                    {
                                        v140 = 7;
                                        v141 = 0.0;
                                    }

                                    v150 = v140;
                                    v151 = v141;
                                }
                                else
                                {
                                    const bool v142 = (v42 == 2);
                                    bool v143;
                                    if (v142)
                                    {
                                        v143 = true;
                                    }
                                    else
                                    {
                                        v143 = false;
                                    }

                                    const bool v144 = (v143 == true);
                                    size_t v148;
                                    double v149;
                                    if (v144)
                                    {
                                        const double v145 = (input.m_settings.m_holdLoops * v46);
                                        const double v146 = (v43 * v145);
                                        const double v147 = (input.m_edgePhase - v146);
                                        v148 = 2;
                                        v149 = v147;
                                    }
                                    else
                                    {
                                        v148 = v42;
                                        v149 = 0.0;
                                    }

                                    v150 = v148;
                                    v151 = v149;
                                }

                                v152 = v150;
                                v153 = v151;
                                v154 = v44;
                            }

                            const double v155 = input.m_edgePhase;
                            std::get<0>(state.m_history.m_data[v130]) = v155;
                            std::get<1>(state.m_history.m_data[v130]) = v152;
                            std::get<2>(state.m_history.m_data[v130]) = v153;
                            std::get<3>(state.m_history.m_data[v130]) = v46;
                            std::get<4>(state.m_history.m_data[v130]) = v154;
                            const bool v156 = !v114;
                            const bool v157 = (v156 == true);
                            if (v157)
                            {
                                const bool v158 = (v119 == true);
                                if (v158)
                                {
                                    const size_t v159 = (static_cast<size_t>(v116) + static_cast<size_t>(1));
                                    const size_t v160 = (static_cast<size_t>(v159) % static_cast<size_t>(32541));
                                    state.m_history.m_first = v160;
                                }
                                else
                                {
                                    const bool v161 = (v117 < 32541);
                                    if (v161)
                                    {
                                        const size_t v162 = (static_cast<size_t>(v117) + static_cast<size_t>(1));
                                        state.m_history.m_count = v162;
                                    }
                                    else
                                    {
                                    }

                                }

                            }
                            else
                            {
                            }

                            v207 = false;
                            v208 = size_t{};
                            v209 = double{};
                            v210 = double{};
                            v211 = double{};
                        }
                        else
                        {
                            const bool v163 = (input.m_reverseTrigger == true);
                            bool v202;
                            size_t v203;
                            double v204;
                            double v205;
                            double v206;
                            if (v163)
                            {
                                const bool v164 = (0 < v101);
                                bool v197;
                                size_t v198;
                                double v199;
                                double v200;
                                double v201;
                                if (v164)
                                {
                                    const size_t v165 = (static_cast<size_t>(v101) - static_cast<size_t>(1));
                                    const size_t v166 = (static_cast<size_t>(v100) + static_cast<size_t>(v165));
                                    const size_t v167 = (static_cast<size_t>(v166) % static_cast<size_t>(32541));
                                    const size_t v169 = std::get<1>(state.m_history.m_data[v167]);
                                    const size_t v173 = (static_cast<size_t>(v101) - static_cast<size_t>(1));
                                    const size_t v174 = (static_cast<size_t>(v100) + static_cast<size_t>(v173));
                                    const size_t v175 = (static_cast<size_t>(v174) % static_cast<size_t>(32541));
                                    const double v178 = std::get<2>(state.m_history.m_data[v175]);
                                    const size_t v181 = (static_cast<size_t>(v101) - static_cast<size_t>(1));
                                    const size_t v182 = (static_cast<size_t>(v100) + static_cast<size_t>(v181));
                                    const size_t v183 = (static_cast<size_t>(v182) % static_cast<size_t>(32541));
                                    const double v187 = std::get<3>(state.m_history.m_data[v183]);
                                    const size_t v189 = (static_cast<size_t>(v101) - static_cast<size_t>(1));
                                    const size_t v190 = (static_cast<size_t>(v100) + static_cast<size_t>(v189));
                                    const size_t v191 = (static_cast<size_t>(v190) % static_cast<size_t>(32541));
                                    const double v196 = std::get<4>(state.m_history.m_data[v191]);
                                    v197 = true;
                                    v198 = v169;
                                    v199 = v178;
                                    v200 = v187;
                                    v201 = v196;
                                }
                                else
                                {
                                    v197 = false;
                                    v198 = size_t{};
                                    v199 = double{};
                                    v200 = double{};
                                    v201 = double{};
                                }

                                v202 = v197;
                                v203 = v198;
                                v204 = v199;
                                v205 = v200;
                                v206 = v201;
                            }
                            else
                            {
                                v202 = false;
                                v203 = size_t{};
                                v204 = double{};
                                v205 = double{};
                                v206 = double{};
                            }

                            v207 = v202;
                            v208 = v203;
                            v209 = v204;
                            v210 = v205;
                            v211 = v206;
                        }

                        v246 = v207;
                        v247 = v208;
                        v248 = v209;
                        v249 = v210;
                        v250 = v211;
                    }
                    else
                    {
                        if (input.m_turnaroundPhase.m_present)
                        {
                            const size_t v213 = state.m_history.m_first;
                            const size_t v214 = state.m_history.m_count;
                            const bool v215 = (0 < v214);
                            if (v215)
                            {
                                const size_t v216 = (static_cast<size_t>(v214) - static_cast<size_t>(1));
                                const size_t v217 = (static_cast<size_t>(v213) + static_cast<size_t>(v216));
                                const size_t v218 = (static_cast<size_t>(v217) % static_cast<size_t>(32541));
                                const double v219 = std::get<0>(state.m_history.m_data[v218]);
                                const bool v224 = (v219 <= input.m_turnaroundPhase.m_value);
                                if (v224)
                                {
                                }
                                else
                                {
                                    struct loop_v225_Type
                                    {
                                        size_t m_lower;
                                        size_t m_upper;
                                    };

                                    [[maybe_unused]] loop_v225_Type loop_v225;
                                    loop_v225.m_lower = 0;
                                    loop_v225.m_upper = v214;
                                    for (std::size_t v226 = 0; v226 < 16; ++v226)
                                    {
                                        const bool v227 = (loop_v225.m_lower < loop_v225.m_upper);
                                        bool v242;
                                        size_t v243;
                                        size_t v244;
                                        if (v227)
                                        {
                                            const size_t v228 = (static_cast<size_t>(loop_v225.m_upper) - static_cast<size_t>(loop_v225.m_lower));
                                            const size_t v229 = (static_cast<size_t>(v228) / static_cast<size_t>(2));
                                            const size_t v230 = (static_cast<size_t>(loop_v225.m_lower) + static_cast<size_t>(v229));
                                            const size_t v231 = (static_cast<size_t>(v213) + static_cast<size_t>(v230));
                                            const size_t v232 = (static_cast<size_t>(v231) % static_cast<size_t>(32541));
                                            const double v233 = std::get<0>(state.m_history.m_data[v232]);
                                            const bool v238 = (v233 <= input.m_turnaroundPhase.m_value);
                                            size_t v240;
                                            size_t v241;
                                            if (v238)
                                            {
                                                const size_t v239 = (static_cast<size_t>(v230) + static_cast<size_t>(1));
                                                v240 = v239;
                                                v241 = loop_v225.m_upper;
                                            }
                                            else
                                            {
                                                v240 = loop_v225.m_lower;
                                                v241 = v230;
                                            }

                                            v242 = false;
                                            v243 = v240;
                                            v244 = v241;
                                        }
                                        else
                                        {
                                            v242 = true;
                                            v243 = loop_v225.m_lower;
                                            v244 = loop_v225.m_upper;
                                        }

                                        loop_v225.m_lower = v243;
                                        loop_v225.m_upper = v244;
                                        if (v242)
                                        {
                                            break;
                                        }
                                    }

                                    const size_t v245 = loop_v225.m_lower;
                                    state.m_history.m_count = v245;
                                }

                            }
                            else
                            {
                            }

                        }
                        else
                        {
                        }

                        v246 = false;
                        v247 = size_t{};
                        v248 = double{};
                        v249 = double{};
                        v250 = double{};
                    }

                    v251 = v246;
                    v252 = v247;
                    v253 = v248;
                    v254 = v249;
                    v255 = v250;
                }

                bool v256;
                if (input.m_transportRunning)
                {
                    v256 = input.m_trigger;
                }
                else
                {
                    v256 = false;
                }

                const bool v257 = (v256 == true);
                if (v257)
                {
                    const bool v258 = !input.m_forwardCrossing;
                    const bool v259 = (v258 == true);
                    if (v259)
                    {
                        AHDHistoryTravel::Input v260;
                        v260.m_input.m_deltaPhase = v39;
                        v260.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                        v260.m_input.m_holdFactor = input.m_holdFactor;
                        v260.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                        v260.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                        v260.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                        v260.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                        v260.m_input.m_trigger = false;
                        v260.m_input.m_releaseRequested = input.m_releaseRequested;
                        v260.m_phase = v38;
                        AHDHistoryTravel::Process(state.m_voice, v260);
                        const double v264 = state.m_voice.m_core.m_rawOutput;
                        const float v273 = static_cast<float>(v264);
                        const double v274 = static_cast<double>(v273);
                        const size_t v275 = 1;
                        const double v276 = input.m_holdFactor;
                        const bool v277 = false;
                        const bool v278 = false;
                        const bool v279 = bool{};
                        const bool v280 = bool{};
                        const double v281 = double{};
                        const double v282 = double{};
                        state.m_voice.m_core.m_stage = v275;
                        state.m_voice.m_core.m_position = v274;
                        state.m_voice.m_core.m_startOutput = v274;
                        state.m_voice.m_core.m_holdFactor = v276;
                        state.m_voice.m_core.m_armed = v277;
                        state.m_voice.m_recovery.m_present = v278;
                        state.m_voice.m_recovery.m_value.m_toIdle = v279;
                        state.m_voice.m_recovery.m_value.m_armed = v280;
                        state.m_voice.m_recovery.m_value.m_anchor = v281;
                        state.m_voice.m_recovery.m_value.m_startOutput = v282;
                        AHDHistoryTravel::Input v283;
                        v283.m_input.m_deltaPhase = v37;
                        v283.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                        v283.m_input.m_holdFactor = input.m_holdFactor;
                        v283.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                        v283.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                        v283.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                        v283.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                        v283.m_input.m_trigger = false;
                        v283.m_input.m_releaseRequested = input.m_releaseRequested;
                        v283.m_phase = input.m_phase;
                        AHDHistoryTravel::Process(state.m_voice, v283);
                    }
                    else
                    {
                        const double v287 = state.m_voice.m_core.m_rawOutput;
                        const float v296 = static_cast<float>(v287);
                        const double v297 = static_cast<double>(v296);
                        const size_t v298 = 1;
                        const double v299 = input.m_holdFactor;
                        const bool v300 = false;
                        const bool v301 = false;
                        const bool v302 = bool{};
                        const bool v303 = bool{};
                        const double v304 = double{};
                        const double v305 = double{};
                        state.m_voice.m_core.m_stage = v298;
                        state.m_voice.m_core.m_position = v297;
                        state.m_voice.m_core.m_startOutput = v297;
                        state.m_voice.m_core.m_holdFactor = v299;
                        state.m_voice.m_core.m_armed = v300;
                        state.m_voice.m_recovery.m_present = v301;
                        state.m_voice.m_recovery.m_value.m_toIdle = v302;
                        state.m_voice.m_recovery.m_value.m_armed = v303;
                        state.m_voice.m_recovery.m_value.m_anchor = v304;
                        state.m_voice.m_recovery.m_value.m_startOutput = v305;
                        AHDHistoryTravel::Input v306;
                        v306.m_input.m_deltaPhase = v37;
                        v306.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                        v306.m_input.m_holdFactor = input.m_holdFactor;
                        v306.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                        v306.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                        v306.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                        v306.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                        v306.m_input.m_trigger = false;
                        v306.m_input.m_releaseRequested = input.m_releaseRequested;
                        v306.m_phase = input.m_phase;
                        AHDHistoryTravel::Process(state.m_voice, v306);
                    }

                }
                else
                {
                    bool v311;
                    if (input.m_releaseRequested)
                    {
                        v311 = true;
                    }
                    else
                    {
                        const bool v307 = !v251;
                        bool v310;
                        if (v307)
                        {
                            const bool v308 = (v14 == 4);
                            bool v309;
                            if (v308)
                            {
                                v309 = true;
                            }
                            else
                            {
                                v309 = false;
                            }

                            v310 = v309;
                        }
                        else
                        {
                            v310 = false;
                        }

                        v311 = v310;
                    }

                    const bool v312 = (v311 == true);
                    if (v312)
                    {
                        const bool v313 = (input.m_forwardCrossing == true);
                        if (v313)
                        {
                            state.m_voice.m_core.m_stage = v14;
                            state.m_voice.m_core.m_position = v15;
                            state.m_voice.m_core.m_startOutput = v16;
                            state.m_voice.m_core.m_rawOutput = v17;
                            state.m_voice.m_core.m_holdFactor = v18;
                            state.m_voice.m_core.m_idlePhase = v19;
                            state.m_voice.m_core.m_armed = v20;
                            state.m_voice.m_recovery.m_present = v21;
                            state.m_voice.m_recovery.m_value.m_toIdle = v22;
                            state.m_voice.m_recovery.m_value.m_armed = v23;
                            state.m_voice.m_recovery.m_value.m_anchor = v24;
                            state.m_voice.m_recovery.m_value.m_startOutput = v25;
                            const size_t v314 = state.m_voice.m_core.m_stage;
                            const bool v320 = state.m_voice.m_core.m_armed;
                            const bool v326 = (input.m_releaseRequested == true);
                            size_t v331;
                            bool v332;
                            if (v326)
                            {
                                const bool v327 = (v314 == 0);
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
                                size_t v330;
                                if (v329)
                                {
                                    v330 = 0;
                                }
                                else
                                {
                                    v330 = 4;
                                }

                                v331 = v330;
                                v332 = false;
                            }
                            else
                            {
                                v331 = v314;
                                v332 = v320;
                            }

                            const bool v333 = false;
                            const bool v334 = bool{};
                            const bool v335 = bool{};
                            const double v336 = double{};
                            const double v337 = double{};
                            state.m_voice.m_core.m_stage = v331;
                            state.m_voice.m_core.m_armed = v332;
                            state.m_voice.m_recovery.m_present = v333;
                            state.m_voice.m_recovery.m_value.m_toIdle = v334;
                            state.m_voice.m_recovery.m_value.m_armed = v335;
                            state.m_voice.m_recovery.m_value.m_anchor = v336;
                            state.m_voice.m_recovery.m_value.m_startOutput = v337;
                            const bool v338 = (v331 == 4);
                            bool v339;
                            if (v338)
                            {
                                v339 = true;
                            }
                            else
                            {
                                v339 = false;
                            }

                            const bool v340 = (v339 == true);
                            if (v340)
                            {
                                const double v344 = state.m_voice.m_core.m_rawOutput;
                                const double v348 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                                const double v349 = (input.m_settings.m_decayIncrement * v348);
                                const double v350 = (v344 - v349);
                                const bool v351 = (v350 <= 0.0);
                                if (v351)
                                {
                                    const size_t v352 = 0;
                                    const double v353 = 0.0;
                                    state.m_voice.m_core.m_stage = v352;
                                    state.m_voice.m_core.m_rawOutput = v353;
                                }
                                else
                                {
                                    state.m_voice.m_core.m_rawOutput = v350;
                                }

                            }
                            else
                            {
                            }

                        }
                        else
                        {
                            const size_t v354 = state.m_voice.m_core.m_stage;
                            const bool v360 = state.m_voice.m_core.m_armed;
                            const bool v366 = (input.m_releaseRequested == true);
                            size_t v371;
                            bool v372;
                            if (v366)
                            {
                                const bool v367 = (v354 == 0);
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
                                size_t v370;
                                if (v369)
                                {
                                    v370 = 0;
                                }
                                else
                                {
                                    v370 = 4;
                                }

                                v371 = v370;
                                v372 = false;
                            }
                            else
                            {
                                v371 = v354;
                                v372 = v360;
                            }

                            const bool v373 = false;
                            const bool v374 = bool{};
                            const bool v375 = bool{};
                            const double v376 = double{};
                            const double v377 = double{};
                            state.m_voice.m_core.m_stage = v371;
                            state.m_voice.m_core.m_armed = v372;
                            state.m_voice.m_recovery.m_present = v373;
                            state.m_voice.m_recovery.m_value.m_toIdle = v374;
                            state.m_voice.m_recovery.m_value.m_armed = v375;
                            state.m_voice.m_recovery.m_value.m_anchor = v376;
                            state.m_voice.m_recovery.m_value.m_startOutput = v377;
                            const bool v378 = (v371 == 4);
                            bool v379;
                            if (v378)
                            {
                                v379 = true;
                            }
                            else
                            {
                                v379 = false;
                            }

                            const bool v380 = (v379 == true);
                            if (v380)
                            {
                                const double v384 = state.m_voice.m_core.m_rawOutput;
                                const double v388 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                                const double v389 = (input.m_settings.m_decayIncrement * v388);
                                const double v390 = (v384 - v389);
                                const bool v391 = (v390 <= 0.0);
                                if (v391)
                                {
                                    const size_t v392 = 0;
                                    const double v393 = 0.0;
                                    state.m_voice.m_core.m_stage = v392;
                                    state.m_voice.m_core.m_rawOutput = v393;
                                }
                                else
                                {
                                    state.m_voice.m_core.m_rawOutput = v390;
                                }

                            }
                            else
                            {
                            }

                        }

                    }
                    else
                    {
                        if (v251)
                        {
                            AHDHistoryTravel::Input v394;
                            v394.m_input.m_deltaPhase = v39;
                            v394.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                            v394.m_input.m_holdFactor = input.m_holdFactor;
                            v394.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                            v394.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                            v394.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                            v394.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                            v394.m_input.m_trigger = false;
                            v394.m_input.m_releaseRequested = input.m_releaseRequested;
                            v394.m_phase = v38;
                            AHDHistoryTravel::Process(state.m_voice, v394);
                            const bool v395 = (v252 == 1);
                            bool v396;
                            if (v395)
                            {
                                v396 = true;
                            }
                            else
                            {
                                v396 = false;
                            }

                            const bool v397 = (v396 == true);
                            size_t v490;
                            double v491;
                            double v492;
                            double v493;
                            double v494;
                            bool v495;
                            bool v496;
                            bool v497;
                            bool v498;
                            double v499;
                            double v500;
                            if (v397)
                            {
                                const bool v398 = (state.m_voice.m_core.m_rawOutput < v255);
                                double v399;
                                if (v398)
                                {
                                    v399 = state.m_voice.m_core.m_rawOutput;
                                }
                                else
                                {
                                    v399 = v255;
                                }

                                v490 = 1;
                                v491 = state.m_voice.m_core.m_rawOutput;
                                v492 = v399;
                                v493 = state.m_voice.m_core.m_rawOutput;
                                v494 = state.m_voice.m_core.m_idlePhase;
                                v495 = false;
                                v496 = false;
                                v497 = bool{};
                                v498 = bool{};
                                v499 = double{};
                                v500 = double{};
                            }
                            else
                            {
                                const bool v400 = (v252 == 3);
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
                                size_t v479;
                                double v480;
                                double v481;
                                double v482;
                                double v483;
                                bool v484;
                                bool v485;
                                bool v486;
                                bool v487;
                                double v488;
                                double v489;
                                if (v402)
                                {
                                    const double v403 = (1.0 - state.m_voice.m_core.m_rawOutput);
                                    v479 = 3;
                                    v480 = v403;
                                    v481 = v255;
                                    v482 = state.m_voice.m_core.m_rawOutput;
                                    v483 = state.m_voice.m_core.m_idlePhase;
                                    v484 = false;
                                    v485 = false;
                                    v486 = bool{};
                                    v487 = bool{};
                                    v488 = double{};
                                    v489 = double{};
                                }
                                else
                                {
                                    const bool v404 = (v252 == 4);
                                    bool v405;
                                    if (v404)
                                    {
                                        v405 = true;
                                    }
                                    else
                                    {
                                        v405 = false;
                                    }

                                    const bool v406 = (v405 == true);
                                    size_t v468;
                                    double v469;
                                    double v470;
                                    double v471;
                                    double v472;
                                    bool v473;
                                    bool v474;
                                    bool v475;
                                    bool v476;
                                    double v477;
                                    double v478;
                                    if (v406)
                                    {
                                        v468 = 4;
                                        v469 = state.m_voice.m_core.m_position;
                                        v470 = v255;
                                        v471 = state.m_voice.m_core.m_rawOutput;
                                        v472 = state.m_voice.m_core.m_idlePhase;
                                        v473 = false;
                                        v474 = false;
                                        v475 = bool{};
                                        v476 = bool{};
                                        v477 = double{};
                                        v478 = double{};
                                    }
                                    else
                                    {
                                        const bool v407 = (v252 == 2);
                                        bool v408;
                                        if (v407)
                                        {
                                            v408 = true;
                                        }
                                        else
                                        {
                                            v408 = false;
                                        }

                                        bool v411;
                                        if (v408)
                                        {
                                            v411 = true;
                                        }
                                        else
                                        {
                                            const bool v409 = (v252 == 6);
                                            bool v410;
                                            if (v409)
                                            {
                                                v410 = true;
                                            }
                                            else
                                            {
                                                v410 = false;
                                            }

                                            v411 = v410;
                                        }

                                        const bool v412 = (v411 == true);
                                        size_t v457;
                                        double v458;
                                        double v459;
                                        double v460;
                                        double v461;
                                        bool v462;
                                        bool v463;
                                        bool v464;
                                        bool v465;
                                        double v466;
                                        double v467;
                                        if (v412)
                                        {
                                            const bool v413 = (1.0 <= state.m_voice.m_core.m_rawOutput);
                                            size_t v426;
                                            double v427;
                                            double v428;
                                            bool v429;
                                            bool v430;
                                            bool v431;
                                            double v432;
                                            double v433;
                                            if (v413)
                                            {
                                                const double v414 = (input.m_settings.m_holdLoops * v254);
                                                const bool v415 = (0.0 < v414);
                                                double v424;
                                                if (v415)
                                                {
                                                    const double v416 = (input.m_edgePhase - v253);
                                                    const double v417 = (v416 / v414);
                                                    const bool v418 = (v417 < 0.0);
                                                    double v421;
                                                    if (v418)
                                                    {
                                                        v421 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const double v419 = (input.m_edgePhase - v253);
                                                        const double v420 = (v419 / v414);
                                                        v421 = v420;
                                                    }

                                                    const bool v422 = (1.0 < v421);
                                                    double v423;
                                                    if (v422)
                                                    {
                                                        v423 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        v423 = v421;
                                                    }

                                                    v424 = v423;
                                                }
                                                else
                                                {
                                                    v424 = 0.0;
                                                }

                                                v426 = 2;
                                                v427 = v424;
                                                v428 = 1.0;
                                                v429 = false;
                                                v430 = bool{};
                                                v431 = bool{};
                                                v432 = double{};
                                                v433 = double{};
                                            }
                                            else
                                            {
                                                const double v425 = (1.0 - state.m_voice.m_core.m_rawOutput);
                                                v426 = 3;
                                                v427 = v425;
                                                v428 = state.m_voice.m_core.m_rawOutput;
                                                v429 = true;
                                                v430 = false;
                                                v431 = false;
                                                v432 = v253;
                                                v433 = v255;
                                            }

                                            v457 = v426;
                                            v458 = v427;
                                            v459 = v255;
                                            v460 = v428;
                                            v461 = state.m_voice.m_core.m_idlePhase;
                                            v462 = false;
                                            v463 = v429;
                                            v464 = v430;
                                            v465 = v431;
                                            v466 = v432;
                                            v467 = v433;
                                        }
                                        else
                                        {
                                            const bool v434 = (v252 == 0);
                                            bool v435;
                                            if (v434)
                                            {
                                                v435 = true;
                                            }
                                            else
                                            {
                                                v435 = false;
                                            }

                                            bool v438;
                                            if (v435)
                                            {
                                                v438 = true;
                                            }
                                            else
                                            {
                                                const bool v436 = (v252 == 5);
                                                bool v437;
                                                if (v436)
                                                {
                                                    v437 = true;
                                                }
                                                else
                                                {
                                                    v437 = false;
                                                }

                                                v438 = v437;
                                            }

                                            const bool v439 = (state.m_voice.m_core.m_rawOutput <= 0.0);
                                            size_t v446;
                                            double v447;
                                            double v448;
                                            double v449;
                                            double v450;
                                            bool v451;
                                            bool v452;
                                            bool v453;
                                            bool v454;
                                            double v455;
                                            double v456;
                                            if (v439)
                                            {
                                                const bool v440 = (v438 == true);
                                                double v445;
                                                if (v440)
                                                {
                                                    const double v441 = (input.m_edgePhase - v253);
                                                    const bool v442 = (v441 < 0.0);
                                                    double v444;
                                                    if (v442)
                                                    {
                                                        v444 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const double v443 = (input.m_edgePhase - v253);
                                                        v444 = v443;
                                                    }

                                                    v445 = v444;
                                                }
                                                else
                                                {
                                                    v445 = 0.0;
                                                }

                                                v446 = 0;
                                                v447 = 0.0;
                                                v448 = v255;
                                                v449 = 0.0;
                                                v450 = v445;
                                                v451 = v438;
                                                v452 = false;
                                                v453 = bool{};
                                                v454 = bool{};
                                                v455 = double{};
                                                v456 = double{};
                                            }
                                            else
                                            {
                                                v446 = 1;
                                                v447 = state.m_voice.m_core.m_rawOutput;
                                                v448 = 0.0;
                                                v449 = state.m_voice.m_core.m_rawOutput;
                                                v450 = state.m_voice.m_core.m_idlePhase;
                                                v451 = false;
                                                v452 = true;
                                                v453 = true;
                                                v454 = v438;
                                                v455 = v253;
                                                v456 = v255;
                                            }

                                            v457 = v446;
                                            v458 = v447;
                                            v459 = v448;
                                            v460 = v449;
                                            v461 = v450;
                                            v462 = v451;
                                            v463 = v452;
                                            v464 = v453;
                                            v465 = v454;
                                            v466 = v455;
                                            v467 = v456;
                                        }

                                        v468 = v457;
                                        v469 = v458;
                                        v470 = v459;
                                        v471 = v460;
                                        v472 = v461;
                                        v473 = v462;
                                        v474 = v463;
                                        v475 = v464;
                                        v476 = v465;
                                        v477 = v466;
                                        v478 = v467;
                                    }

                                    v479 = v468;
                                    v480 = v469;
                                    v481 = v470;
                                    v482 = v471;
                                    v483 = v472;
                                    v484 = v473;
                                    v485 = v474;
                                    v486 = v475;
                                    v487 = v476;
                                    v488 = v477;
                                    v489 = v478;
                                }

                                v490 = v479;
                                v491 = v480;
                                v492 = v481;
                                v493 = v482;
                                v494 = v483;
                                v495 = v484;
                                v496 = v485;
                                v497 = v486;
                                v498 = v487;
                                v499 = v488;
                                v500 = v489;
                            }

                            state.m_voice.m_core.m_stage = v490;
                            state.m_voice.m_core.m_position = v491;
                            state.m_voice.m_core.m_startOutput = v492;
                            state.m_voice.m_core.m_rawOutput = v493;
                            state.m_voice.m_core.m_holdFactor = v254;
                            state.m_voice.m_core.m_idlePhase = v494;
                            state.m_voice.m_core.m_armed = v495;
                            state.m_voice.m_recovery.m_present = v496;
                            state.m_voice.m_recovery.m_value.m_toIdle = v497;
                            state.m_voice.m_recovery.m_value.m_armed = v498;
                            state.m_voice.m_recovery.m_value.m_anchor = v499;
                            state.m_voice.m_recovery.m_value.m_startOutput = v500;
                            const size_t v501 = state.m_voice.m_core.m_stage;
                            const bool v513 = (v501 == 4);
                            bool v514;
                            if (v513)
                            {
                                v514 = true;
                            }
                            else
                            {
                                v514 = false;
                            }

                            const bool v515 = (v514 == true);
                            if (v515)
                            {
                                const size_t v516 = state.m_voice.m_core.m_stage;
                                const bool v522 = state.m_voice.m_core.m_armed;
                                const bool v528 = (input.m_releaseRequested == true);
                                size_t v533;
                                bool v534;
                                if (v528)
                                {
                                    const bool v529 = (v516 == 0);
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
                                        v532 = 0;
                                    }
                                    else
                                    {
                                        v532 = 4;
                                    }

                                    v533 = v532;
                                    v534 = false;
                                }
                                else
                                {
                                    v533 = v516;
                                    v534 = v522;
                                }

                                const bool v535 = false;
                                const bool v536 = bool{};
                                const bool v537 = bool{};
                                const double v538 = double{};
                                const double v539 = double{};
                                state.m_voice.m_core.m_stage = v533;
                                state.m_voice.m_core.m_armed = v534;
                                state.m_voice.m_recovery.m_present = v535;
                                state.m_voice.m_recovery.m_value.m_toIdle = v536;
                                state.m_voice.m_recovery.m_value.m_armed = v537;
                                state.m_voice.m_recovery.m_value.m_anchor = v538;
                                state.m_voice.m_recovery.m_value.m_startOutput = v539;
                                const bool v540 = (v533 == 4);
                                bool v541;
                                if (v540)
                                {
                                    v541 = true;
                                }
                                else
                                {
                                    v541 = false;
                                }

                                const bool v542 = (v541 == true);
                                if (v542)
                                {
                                    const double v546 = state.m_voice.m_core.m_rawOutput;
                                    const double v550 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                                    const double v551 = (input.m_settings.m_decayIncrement * v550);
                                    const double v552 = (v546 - v551);
                                    const bool v553 = (v552 <= 0.0);
                                    if (v553)
                                    {
                                        const size_t v554 = 0;
                                        const double v555 = 0.0;
                                        state.m_voice.m_core.m_stage = v554;
                                        state.m_voice.m_core.m_rawOutput = v555;
                                    }
                                    else
                                    {
                                        state.m_voice.m_core.m_rawOutput = v552;
                                    }

                                }
                                else
                                {
                                }

                            }
                            else
                            {
                                AHDHistoryTravel::Input v556;
                                v556.m_input.m_deltaPhase = v37;
                                v556.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                                v556.m_input.m_holdFactor = input.m_holdFactor;
                                v556.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                                v556.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                                v556.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                                v556.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                                v556.m_input.m_trigger = false;
                                v556.m_input.m_releaseRequested = input.m_releaseRequested;
                                v556.m_phase = input.m_phase;
                                AHDHistoryTravel::Process(state.m_voice, v556);
                            }

                        }
                        else
                        {
                            const bool v557 = (input.m_forwardCrossing == true);
                            if (v557)
                            {
                                state.m_voice.m_core.m_stage = v14;
                                state.m_voice.m_core.m_position = v15;
                                state.m_voice.m_core.m_startOutput = v16;
                                state.m_voice.m_core.m_rawOutput = v17;
                                state.m_voice.m_core.m_holdFactor = v18;
                                state.m_voice.m_core.m_idlePhase = v19;
                                state.m_voice.m_core.m_armed = v20;
                                state.m_voice.m_recovery.m_present = v21;
                                state.m_voice.m_recovery.m_value.m_toIdle = v22;
                                state.m_voice.m_recovery.m_value.m_armed = v23;
                                state.m_voice.m_recovery.m_value.m_anchor = v24;
                                state.m_voice.m_recovery.m_value.m_startOutput = v25;
                                AHDHistoryTravel::Input v558;
                                v558.m_input.m_deltaPhase = input.m_deltas.m_deltaPhase;
                                v558.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                                v558.m_input.m_holdFactor = input.m_holdFactor;
                                v558.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                                v558.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                                v558.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                                v558.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                                v558.m_input.m_trigger = false;
                                v558.m_input.m_releaseRequested = input.m_releaseRequested;
                                v558.m_phase = input.m_phase;
                                AHDHistoryTravel::Process(state.m_voice, v558);
                            }
                            else
                            {
                                AHDHistoryTravel::Input v559;
                                v559.m_input.m_deltaPhase = input.m_deltas.m_deltaPhase;
                                v559.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                                v559.m_input.m_holdFactor = input.m_holdFactor;
                                v559.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                                v559.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                                v559.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                                v559.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                                v559.m_input.m_trigger = false;
                                v559.m_input.m_releaseRequested = input.m_releaseRequested;
                                v559.m_phase = input.m_phase;
                                AHDHistoryTravel::Process(state.m_voice, v559);
                            }

                        }

                    }

                }

            }
            else
            {
                const size_t v560 = state.m_voice.m_core.m_stage;
                const double v561 = state.m_voice.m_core.m_position;
                const double v562 = state.m_voice.m_core.m_startOutput;
                const double v564 = state.m_voice.m_core.m_holdFactor;
                const double v565 = state.m_voice.m_core.m_idlePhase;
                const bool v566 = state.m_voice.m_core.m_armed;
                const bool v567 = state.m_voice.m_recovery.m_present;
                const bool v568 = state.m_voice.m_recovery.m_value.m_toIdle;
                const bool v569 = state.m_voice.m_recovery.m_value.m_armed;
                const double v570 = state.m_voice.m_recovery.m_value.m_anchor;
                const double v571 = state.m_voice.m_recovery.m_value.m_startOutput;
                const bool v572 = !input.m_transportRunning;
                const bool v573 = (v572 == true);
                bool v769;
                size_t v770;
                double v771;
                double v772;
                double v773;
                if (v573)
                {
                    const size_t v574 = 0;
                    state.m_history.m_count = v574;
                    v769 = false;
                    v770 = size_t{};
                    v771 = double{};
                    v772 = double{};
                    v773 = double{};
                }
                else
                {
                    bool v575;
                    if (input.m_forwardCrossing)
                    {
                        v575 = true;
                    }
                    else
                    {
                        v575 = input.m_backwardCrossing;
                    }

                    const bool v576 = (v575 == true);
                    bool v764;
                    size_t v765;
                    double v766;
                    double v767;
                    double v768;
                    if (v576)
                    {
                        const size_t v578 = state.m_history.m_first;
                        const size_t v579 = state.m_history.m_count;
                        const bool v580 = (0 < v579);
                        if (v580)
                        {
                            const size_t v581 = (static_cast<size_t>(v579) - static_cast<size_t>(1));
                            const size_t v582 = (static_cast<size_t>(v578) + static_cast<size_t>(v581));
                            const size_t v583 = (static_cast<size_t>(v582) % static_cast<size_t>(32541));
                            const double v584 = std::get<0>(state.m_history.m_data[v583]);
                            double v591;
                            if (input.m_turnaroundPhase.m_present)
                            {
                                const bool v589 = (input.m_turnaroundPhase.m_value < input.m_edgePhase);
                                double v590;
                                if (v589)
                                {
                                    v590 = input.m_turnaroundPhase.m_value;
                                }
                                else
                                {
                                    v590 = input.m_edgePhase;
                                }

                                v591 = v590;
                            }
                            else
                            {
                                v591 = input.m_edgePhase;
                            }

                            const bool v592 = (v584 <= v591);
                            if (v592)
                            {
                            }
                            else
                            {
                                struct loop_v593_Type
                                {
                                    size_t m_lower;
                                    size_t m_upper;
                                };

                                [[maybe_unused]] loop_v593_Type loop_v593;
                                loop_v593.m_lower = 0;
                                loop_v593.m_upper = v579;
                                for (std::size_t v594 = 0; v594 < 16; ++v594)
                                {
                                    const bool v595 = (loop_v593.m_lower < loop_v593.m_upper);
                                    bool v613;
                                    size_t v614;
                                    size_t v615;
                                    if (v595)
                                    {
                                        const size_t v596 = (static_cast<size_t>(loop_v593.m_upper) - static_cast<size_t>(loop_v593.m_lower));
                                        const size_t v597 = (static_cast<size_t>(v596) / static_cast<size_t>(2));
                                        const size_t v598 = (static_cast<size_t>(loop_v593.m_lower) + static_cast<size_t>(v597));
                                        const size_t v599 = (static_cast<size_t>(v578) + static_cast<size_t>(v598));
                                        const size_t v600 = (static_cast<size_t>(v599) % static_cast<size_t>(32541));
                                        const double v601 = std::get<0>(state.m_history.m_data[v600]);
                                        double v608;
                                        if (input.m_turnaroundPhase.m_present)
                                        {
                                            const bool v606 = (input.m_turnaroundPhase.m_value < input.m_edgePhase);
                                            double v607;
                                            if (v606)
                                            {
                                                v607 = input.m_turnaroundPhase.m_value;
                                            }
                                            else
                                            {
                                                v607 = input.m_edgePhase;
                                            }

                                            v608 = v607;
                                        }
                                        else
                                        {
                                            v608 = input.m_edgePhase;
                                        }

                                        const bool v609 = (v601 <= v608);
                                        size_t v611;
                                        size_t v612;
                                        if (v609)
                                        {
                                            const size_t v610 = (static_cast<size_t>(v598) + static_cast<size_t>(1));
                                            v611 = v610;
                                            v612 = loop_v593.m_upper;
                                        }
                                        else
                                        {
                                            v611 = loop_v593.m_lower;
                                            v612 = v598;
                                        }

                                        v613 = false;
                                        v614 = v611;
                                        v615 = v612;
                                    }
                                    else
                                    {
                                        v613 = true;
                                        v614 = loop_v593.m_lower;
                                        v615 = loop_v593.m_upper;
                                    }

                                    loop_v593.m_lower = v614;
                                    loop_v593.m_upper = v615;
                                    if (v613)
                                    {
                                        break;
                                    }
                                }

                                const size_t v616 = loop_v593.m_lower;
                                state.m_history.m_count = v616;
                            }

                        }
                        else
                        {
                        }

                        const size_t v618 = state.m_history.m_first;
                        const size_t v619 = state.m_history.m_count;
                        const bool v620 = (input.m_forwardCrossing == true);
                        bool v725;
                        size_t v726;
                        double v727;
                        double v728;
                        double v729;
                        if (v620)
                        {
                            const bool v621 = (0 < v619);
                            bool v632;
                            if (v621)
                            {
                                const size_t v622 = (static_cast<size_t>(v619) - static_cast<size_t>(1));
                                const size_t v623 = (static_cast<size_t>(v618) + static_cast<size_t>(v622));
                                const size_t v624 = (static_cast<size_t>(v623) % static_cast<size_t>(32541));
                                const double v625 = std::get<0>(state.m_history.m_data[v624]);
                                const bool v630 = (input.m_edgePhase <= v625);
                                bool v631;
                                if (v630)
                                {
                                    v631 = true;
                                }
                                else
                                {
                                    v631 = false;
                                }

                                v632 = v631;
                            }
                            else
                            {
                                v632 = false;
                            }

                            const size_t v634 = state.m_history.m_first;
                            const size_t v635 = state.m_history.m_count;
                            const bool v636 = (v635 == 32541);
                            bool v637;
                            if (v636)
                            {
                                v637 = true;
                            }
                            else
                            {
                                v637 = false;
                            }

                            const bool v638 = (v632 == true);
                            size_t v648;
                            if (v638)
                            {
                                const bool v639 = (0 < v635);
                                size_t v643;
                                if (v639)
                                {
                                    const size_t v640 = (static_cast<size_t>(v635) - static_cast<size_t>(1));
                                    const size_t v641 = (static_cast<size_t>(v634) + static_cast<size_t>(v640));
                                    const size_t v642 = (static_cast<size_t>(v641) % static_cast<size_t>(32541));
                                    v643 = v642;
                                }
                                else
                                {
                                    v643 = v634;
                                }

                                v648 = v643;
                            }
                            else
                            {
                                const bool v644 = (v635 < 32541);
                                size_t v647;
                                if (v644)
                                {
                                    const size_t v645 = (static_cast<size_t>(v634) + static_cast<size_t>(v635));
                                    const size_t v646 = (static_cast<size_t>(v645) % static_cast<size_t>(32541));
                                    v647 = v646;
                                }
                                else
                                {
                                    v647 = v634;
                                }

                                v648 = v647;
                            }

                            size_t v670;
                            double v671;
                            double v672;
                            if (v567)
                            {
                                const bool v649 = (v568 == true);
                                size_t v652;
                                if (v649)
                                {
                                    const bool v650 = (v569 == true);
                                    size_t v651;
                                    if (v650)
                                    {
                                        v651 = 5;
                                    }
                                    else
                                    {
                                        v651 = 8;
                                    }

                                    v652 = v651;
                                }
                                else
                                {
                                    v652 = 6;
                                }

                                v670 = v652;
                                v671 = v570;
                                v672 = v571;
                            }
                            else
                            {
                                const bool v653 = (v560 == 0);
                                bool v654;
                                if (v653)
                                {
                                    v654 = true;
                                }
                                else
                                {
                                    v654 = false;
                                }

                                const bool v655 = (v654 == true);
                                size_t v668;
                                double v669;
                                if (v655)
                                {
                                    const bool v656 = (v566 == true);
                                    size_t v658;
                                    double v659;
                                    if (v656)
                                    {
                                        const double v657 = (input.m_edgePhase - v565);
                                        v658 = 0;
                                        v659 = v657;
                                    }
                                    else
                                    {
                                        v658 = 7;
                                        v659 = 0.0;
                                    }

                                    v668 = v658;
                                    v669 = v659;
                                }
                                else
                                {
                                    const bool v660 = (v560 == 2);
                                    bool v661;
                                    if (v660)
                                    {
                                        v661 = true;
                                    }
                                    else
                                    {
                                        v661 = false;
                                    }

                                    const bool v662 = (v661 == true);
                                    size_t v666;
                                    double v667;
                                    if (v662)
                                    {
                                        const double v663 = (input.m_settings.m_holdLoops * v564);
                                        const double v664 = (v561 * v663);
                                        const double v665 = (input.m_edgePhase - v664);
                                        v666 = 2;
                                        v667 = v665;
                                    }
                                    else
                                    {
                                        v666 = v560;
                                        v667 = 0.0;
                                    }

                                    v668 = v666;
                                    v669 = v667;
                                }

                                v670 = v668;
                                v671 = v669;
                                v672 = v562;
                            }

                            const double v673 = input.m_edgePhase;
                            std::get<0>(state.m_history.m_data[v648]) = v673;
                            std::get<1>(state.m_history.m_data[v648]) = v670;
                            std::get<2>(state.m_history.m_data[v648]) = v671;
                            std::get<3>(state.m_history.m_data[v648]) = v564;
                            std::get<4>(state.m_history.m_data[v648]) = v672;
                            const bool v674 = !v632;
                            const bool v675 = (v674 == true);
                            if (v675)
                            {
                                const bool v676 = (v637 == true);
                                if (v676)
                                {
                                    const size_t v677 = (static_cast<size_t>(v634) + static_cast<size_t>(1));
                                    const size_t v678 = (static_cast<size_t>(v677) % static_cast<size_t>(32541));
                                    state.m_history.m_first = v678;
                                }
                                else
                                {
                                    const bool v679 = (v635 < 32541);
                                    if (v679)
                                    {
                                        const size_t v680 = (static_cast<size_t>(v635) + static_cast<size_t>(1));
                                        state.m_history.m_count = v680;
                                    }
                                    else
                                    {
                                    }

                                }

                            }
                            else
                            {
                            }

                            v725 = false;
                            v726 = size_t{};
                            v727 = double{};
                            v728 = double{};
                            v729 = double{};
                        }
                        else
                        {
                            const bool v681 = (input.m_reverseTrigger == true);
                            bool v720;
                            size_t v721;
                            double v722;
                            double v723;
                            double v724;
                            if (v681)
                            {
                                const bool v682 = (0 < v619);
                                bool v715;
                                size_t v716;
                                double v717;
                                double v718;
                                double v719;
                                if (v682)
                                {
                                    const size_t v683 = (static_cast<size_t>(v619) - static_cast<size_t>(1));
                                    const size_t v684 = (static_cast<size_t>(v618) + static_cast<size_t>(v683));
                                    const size_t v685 = (static_cast<size_t>(v684) % static_cast<size_t>(32541));
                                    const size_t v687 = std::get<1>(state.m_history.m_data[v685]);
                                    const size_t v691 = (static_cast<size_t>(v619) - static_cast<size_t>(1));
                                    const size_t v692 = (static_cast<size_t>(v618) + static_cast<size_t>(v691));
                                    const size_t v693 = (static_cast<size_t>(v692) % static_cast<size_t>(32541));
                                    const double v696 = std::get<2>(state.m_history.m_data[v693]);
                                    const size_t v699 = (static_cast<size_t>(v619) - static_cast<size_t>(1));
                                    const size_t v700 = (static_cast<size_t>(v618) + static_cast<size_t>(v699));
                                    const size_t v701 = (static_cast<size_t>(v700) % static_cast<size_t>(32541));
                                    const double v705 = std::get<3>(state.m_history.m_data[v701]);
                                    const size_t v707 = (static_cast<size_t>(v619) - static_cast<size_t>(1));
                                    const size_t v708 = (static_cast<size_t>(v618) + static_cast<size_t>(v707));
                                    const size_t v709 = (static_cast<size_t>(v708) % static_cast<size_t>(32541));
                                    const double v714 = std::get<4>(state.m_history.m_data[v709]);
                                    v715 = true;
                                    v716 = v687;
                                    v717 = v696;
                                    v718 = v705;
                                    v719 = v714;
                                }
                                else
                                {
                                    v715 = false;
                                    v716 = size_t{};
                                    v717 = double{};
                                    v718 = double{};
                                    v719 = double{};
                                }

                                v720 = v715;
                                v721 = v716;
                                v722 = v717;
                                v723 = v718;
                                v724 = v719;
                            }
                            else
                            {
                                v720 = false;
                                v721 = size_t{};
                                v722 = double{};
                                v723 = double{};
                                v724 = double{};
                            }

                            v725 = v720;
                            v726 = v721;
                            v727 = v722;
                            v728 = v723;
                            v729 = v724;
                        }

                        v764 = v725;
                        v765 = v726;
                        v766 = v727;
                        v767 = v728;
                        v768 = v729;
                    }
                    else
                    {
                        if (input.m_turnaroundPhase.m_present)
                        {
                            const size_t v731 = state.m_history.m_first;
                            const size_t v732 = state.m_history.m_count;
                            const bool v733 = (0 < v732);
                            if (v733)
                            {
                                const size_t v734 = (static_cast<size_t>(v732) - static_cast<size_t>(1));
                                const size_t v735 = (static_cast<size_t>(v731) + static_cast<size_t>(v734));
                                const size_t v736 = (static_cast<size_t>(v735) % static_cast<size_t>(32541));
                                const double v737 = std::get<0>(state.m_history.m_data[v736]);
                                const bool v742 = (v737 <= input.m_turnaroundPhase.m_value);
                                if (v742)
                                {
                                }
                                else
                                {
                                    struct loop_v743_Type
                                    {
                                        size_t m_lower;
                                        size_t m_upper;
                                    };

                                    [[maybe_unused]] loop_v743_Type loop_v743;
                                    loop_v743.m_lower = 0;
                                    loop_v743.m_upper = v732;
                                    for (std::size_t v744 = 0; v744 < 16; ++v744)
                                    {
                                        const bool v745 = (loop_v743.m_lower < loop_v743.m_upper);
                                        bool v760;
                                        size_t v761;
                                        size_t v762;
                                        if (v745)
                                        {
                                            const size_t v746 = (static_cast<size_t>(loop_v743.m_upper) - static_cast<size_t>(loop_v743.m_lower));
                                            const size_t v747 = (static_cast<size_t>(v746) / static_cast<size_t>(2));
                                            const size_t v748 = (static_cast<size_t>(loop_v743.m_lower) + static_cast<size_t>(v747));
                                            const size_t v749 = (static_cast<size_t>(v731) + static_cast<size_t>(v748));
                                            const size_t v750 = (static_cast<size_t>(v749) % static_cast<size_t>(32541));
                                            const double v751 = std::get<0>(state.m_history.m_data[v750]);
                                            const bool v756 = (v751 <= input.m_turnaroundPhase.m_value);
                                            size_t v758;
                                            size_t v759;
                                            if (v756)
                                            {
                                                const size_t v757 = (static_cast<size_t>(v748) + static_cast<size_t>(1));
                                                v758 = v757;
                                                v759 = loop_v743.m_upper;
                                            }
                                            else
                                            {
                                                v758 = loop_v743.m_lower;
                                                v759 = v748;
                                            }

                                            v760 = false;
                                            v761 = v758;
                                            v762 = v759;
                                        }
                                        else
                                        {
                                            v760 = true;
                                            v761 = loop_v743.m_lower;
                                            v762 = loop_v743.m_upper;
                                        }

                                        loop_v743.m_lower = v761;
                                        loop_v743.m_upper = v762;
                                        if (v760)
                                        {
                                            break;
                                        }
                                    }

                                    const size_t v763 = loop_v743.m_lower;
                                    state.m_history.m_count = v763;
                                }

                            }
                            else
                            {
                            }

                        }
                        else
                        {
                        }

                        v764 = false;
                        v765 = size_t{};
                        v766 = double{};
                        v767 = double{};
                        v768 = double{};
                    }

                    v769 = v764;
                    v770 = v765;
                    v771 = v766;
                    v772 = v767;
                    v773 = v768;
                }

                bool v774;
                if (input.m_transportRunning)
                {
                    v774 = input.m_trigger;
                }
                else
                {
                    v774 = false;
                }

                const bool v775 = (v774 == true);
                if (v775)
                {
                    const bool v776 = !input.m_forwardCrossing;
                    const bool v777 = (v776 == true);
                    if (v777)
                    {
                        AHDHistoryTravel::Input v778;
                        v778.m_input.m_deltaPhase = v39;
                        v778.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                        v778.m_input.m_holdFactor = input.m_holdFactor;
                        v778.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                        v778.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                        v778.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                        v778.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                        v778.m_input.m_trigger = false;
                        v778.m_input.m_releaseRequested = input.m_releaseRequested;
                        v778.m_phase = v38;
                        AHDHistoryTravel::Process(state.m_voice, v778);
                        const double v782 = state.m_voice.m_core.m_rawOutput;
                        const float v791 = static_cast<float>(v782);
                        const double v792 = static_cast<double>(v791);
                        const size_t v793 = 1;
                        const double v794 = input.m_holdFactor;
                        const bool v795 = false;
                        const bool v796 = false;
                        const bool v797 = bool{};
                        const bool v798 = bool{};
                        const double v799 = double{};
                        const double v800 = double{};
                        state.m_voice.m_core.m_stage = v793;
                        state.m_voice.m_core.m_position = v792;
                        state.m_voice.m_core.m_startOutput = v792;
                        state.m_voice.m_core.m_holdFactor = v794;
                        state.m_voice.m_core.m_armed = v795;
                        state.m_voice.m_recovery.m_present = v796;
                        state.m_voice.m_recovery.m_value.m_toIdle = v797;
                        state.m_voice.m_recovery.m_value.m_armed = v798;
                        state.m_voice.m_recovery.m_value.m_anchor = v799;
                        state.m_voice.m_recovery.m_value.m_startOutput = v800;
                        AHDHistoryTravel::Input v801;
                        v801.m_input.m_deltaPhase = v37;
                        v801.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                        v801.m_input.m_holdFactor = input.m_holdFactor;
                        v801.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                        v801.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                        v801.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                        v801.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                        v801.m_input.m_trigger = false;
                        v801.m_input.m_releaseRequested = input.m_releaseRequested;
                        v801.m_phase = input.m_phase;
                        AHDHistoryTravel::Process(state.m_voice, v801);
                    }
                    else
                    {
                        const double v805 = state.m_voice.m_core.m_rawOutput;
                        const float v814 = static_cast<float>(v805);
                        const double v815 = static_cast<double>(v814);
                        const size_t v816 = 1;
                        const double v817 = input.m_holdFactor;
                        const bool v818 = false;
                        const bool v819 = false;
                        const bool v820 = bool{};
                        const bool v821 = bool{};
                        const double v822 = double{};
                        const double v823 = double{};
                        state.m_voice.m_core.m_stage = v816;
                        state.m_voice.m_core.m_position = v815;
                        state.m_voice.m_core.m_startOutput = v815;
                        state.m_voice.m_core.m_holdFactor = v817;
                        state.m_voice.m_core.m_armed = v818;
                        state.m_voice.m_recovery.m_present = v819;
                        state.m_voice.m_recovery.m_value.m_toIdle = v820;
                        state.m_voice.m_recovery.m_value.m_armed = v821;
                        state.m_voice.m_recovery.m_value.m_anchor = v822;
                        state.m_voice.m_recovery.m_value.m_startOutput = v823;
                        AHDHistoryTravel::Input v824;
                        v824.m_input.m_deltaPhase = v37;
                        v824.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                        v824.m_input.m_holdFactor = input.m_holdFactor;
                        v824.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                        v824.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                        v824.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                        v824.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                        v824.m_input.m_trigger = false;
                        v824.m_input.m_releaseRequested = input.m_releaseRequested;
                        v824.m_phase = input.m_phase;
                        AHDHistoryTravel::Process(state.m_voice, v824);
                    }

                }
                else
                {
                    bool v829;
                    if (input.m_releaseRequested)
                    {
                        v829 = true;
                    }
                    else
                    {
                        const bool v825 = !v769;
                        bool v828;
                        if (v825)
                        {
                            const bool v826 = (v14 == 4);
                            bool v827;
                            if (v826)
                            {
                                v827 = true;
                            }
                            else
                            {
                                v827 = false;
                            }

                            v828 = v827;
                        }
                        else
                        {
                            v828 = false;
                        }

                        v829 = v828;
                    }

                    const bool v830 = (v829 == true);
                    if (v830)
                    {
                        const bool v831 = (input.m_forwardCrossing == true);
                        if (v831)
                        {
                            state.m_voice.m_core.m_stage = v14;
                            state.m_voice.m_core.m_position = v15;
                            state.m_voice.m_core.m_startOutput = v16;
                            state.m_voice.m_core.m_rawOutput = v17;
                            state.m_voice.m_core.m_holdFactor = v18;
                            state.m_voice.m_core.m_idlePhase = v19;
                            state.m_voice.m_core.m_armed = v20;
                            state.m_voice.m_recovery.m_present = v21;
                            state.m_voice.m_recovery.m_value.m_toIdle = v22;
                            state.m_voice.m_recovery.m_value.m_armed = v23;
                            state.m_voice.m_recovery.m_value.m_anchor = v24;
                            state.m_voice.m_recovery.m_value.m_startOutput = v25;
                            const size_t v832 = state.m_voice.m_core.m_stage;
                            const bool v838 = state.m_voice.m_core.m_armed;
                            const bool v844 = (input.m_releaseRequested == true);
                            size_t v849;
                            bool v850;
                            if (v844)
                            {
                                const bool v845 = (v832 == 0);
                                bool v846;
                                if (v845)
                                {
                                    v846 = true;
                                }
                                else
                                {
                                    v846 = false;
                                }

                                const bool v847 = (v846 == true);
                                size_t v848;
                                if (v847)
                                {
                                    v848 = 0;
                                }
                                else
                                {
                                    v848 = 4;
                                }

                                v849 = v848;
                                v850 = false;
                            }
                            else
                            {
                                v849 = v832;
                                v850 = v838;
                            }

                            const bool v851 = false;
                            const bool v852 = bool{};
                            const bool v853 = bool{};
                            const double v854 = double{};
                            const double v855 = double{};
                            state.m_voice.m_core.m_stage = v849;
                            state.m_voice.m_core.m_armed = v850;
                            state.m_voice.m_recovery.m_present = v851;
                            state.m_voice.m_recovery.m_value.m_toIdle = v852;
                            state.m_voice.m_recovery.m_value.m_armed = v853;
                            state.m_voice.m_recovery.m_value.m_anchor = v854;
                            state.m_voice.m_recovery.m_value.m_startOutput = v855;
                            const bool v856 = (v849 == 4);
                            bool v857;
                            if (v856)
                            {
                                v857 = true;
                            }
                            else
                            {
                                v857 = false;
                            }

                            const bool v858 = (v857 == true);
                            if (v858)
                            {
                                const double v862 = state.m_voice.m_core.m_rawOutput;
                                const double v866 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                                const double v867 = (input.m_settings.m_decayIncrement * v866);
                                const double v868 = (v862 - v867);
                                const bool v869 = (v868 <= 0.0);
                                if (v869)
                                {
                                    const size_t v870 = 0;
                                    const double v871 = 0.0;
                                    state.m_voice.m_core.m_stage = v870;
                                    state.m_voice.m_core.m_rawOutput = v871;
                                }
                                else
                                {
                                    state.m_voice.m_core.m_rawOutput = v868;
                                }

                            }
                            else
                            {
                            }

                        }
                        else
                        {
                            const size_t v872 = state.m_voice.m_core.m_stage;
                            const bool v878 = state.m_voice.m_core.m_armed;
                            const bool v884 = (input.m_releaseRequested == true);
                            size_t v889;
                            bool v890;
                            if (v884)
                            {
                                const bool v885 = (v872 == 0);
                                bool v886;
                                if (v885)
                                {
                                    v886 = true;
                                }
                                else
                                {
                                    v886 = false;
                                }

                                const bool v887 = (v886 == true);
                                size_t v888;
                                if (v887)
                                {
                                    v888 = 0;
                                }
                                else
                                {
                                    v888 = 4;
                                }

                                v889 = v888;
                                v890 = false;
                            }
                            else
                            {
                                v889 = v872;
                                v890 = v878;
                            }

                            const bool v891 = false;
                            const bool v892 = bool{};
                            const bool v893 = bool{};
                            const double v894 = double{};
                            const double v895 = double{};
                            state.m_voice.m_core.m_stage = v889;
                            state.m_voice.m_core.m_armed = v890;
                            state.m_voice.m_recovery.m_present = v891;
                            state.m_voice.m_recovery.m_value.m_toIdle = v892;
                            state.m_voice.m_recovery.m_value.m_armed = v893;
                            state.m_voice.m_recovery.m_value.m_anchor = v894;
                            state.m_voice.m_recovery.m_value.m_startOutput = v895;
                            const bool v896 = (v889 == 4);
                            bool v897;
                            if (v896)
                            {
                                v897 = true;
                            }
                            else
                            {
                                v897 = false;
                            }

                            const bool v898 = (v897 == true);
                            if (v898)
                            {
                                const double v902 = state.m_voice.m_core.m_rawOutput;
                                const double v906 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                                const double v907 = (input.m_settings.m_decayIncrement * v906);
                                const double v908 = (v902 - v907);
                                const bool v909 = (v908 <= 0.0);
                                if (v909)
                                {
                                    const size_t v910 = 0;
                                    const double v911 = 0.0;
                                    state.m_voice.m_core.m_stage = v910;
                                    state.m_voice.m_core.m_rawOutput = v911;
                                }
                                else
                                {
                                    state.m_voice.m_core.m_rawOutput = v908;
                                }

                            }
                            else
                            {
                            }

                        }

                    }
                    else
                    {
                        if (v769)
                        {
                            AHDHistoryTravel::Input v912;
                            v912.m_input.m_deltaPhase = v39;
                            v912.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                            v912.m_input.m_holdFactor = input.m_holdFactor;
                            v912.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                            v912.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                            v912.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                            v912.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                            v912.m_input.m_trigger = false;
                            v912.m_input.m_releaseRequested = input.m_releaseRequested;
                            v912.m_phase = v38;
                            AHDHistoryTravel::Process(state.m_voice, v912);
                            const bool v913 = (v770 == 1);
                            bool v914;
                            if (v913)
                            {
                                v914 = true;
                            }
                            else
                            {
                                v914 = false;
                            }

                            const bool v915 = (v914 == true);
                            size_t v1008;
                            double v1009;
                            double v1010;
                            double v1011;
                            double v1012;
                            bool v1013;
                            bool v1014;
                            bool v1015;
                            bool v1016;
                            double v1017;
                            double v1018;
                            if (v915)
                            {
                                const bool v916 = (state.m_voice.m_core.m_rawOutput < v773);
                                double v917;
                                if (v916)
                                {
                                    v917 = state.m_voice.m_core.m_rawOutput;
                                }
                                else
                                {
                                    v917 = v773;
                                }

                                v1008 = 1;
                                v1009 = state.m_voice.m_core.m_rawOutput;
                                v1010 = v917;
                                v1011 = state.m_voice.m_core.m_rawOutput;
                                v1012 = state.m_voice.m_core.m_idlePhase;
                                v1013 = false;
                                v1014 = false;
                                v1015 = bool{};
                                v1016 = bool{};
                                v1017 = double{};
                                v1018 = double{};
                            }
                            else
                            {
                                const bool v918 = (v770 == 3);
                                bool v919;
                                if (v918)
                                {
                                    v919 = true;
                                }
                                else
                                {
                                    v919 = false;
                                }

                                const bool v920 = (v919 == true);
                                size_t v997;
                                double v998;
                                double v999;
                                double v1000;
                                double v1001;
                                bool v1002;
                                bool v1003;
                                bool v1004;
                                bool v1005;
                                double v1006;
                                double v1007;
                                if (v920)
                                {
                                    const double v921 = (1.0 - state.m_voice.m_core.m_rawOutput);
                                    v997 = 3;
                                    v998 = v921;
                                    v999 = v773;
                                    v1000 = state.m_voice.m_core.m_rawOutput;
                                    v1001 = state.m_voice.m_core.m_idlePhase;
                                    v1002 = false;
                                    v1003 = false;
                                    v1004 = bool{};
                                    v1005 = bool{};
                                    v1006 = double{};
                                    v1007 = double{};
                                }
                                else
                                {
                                    const bool v922 = (v770 == 4);
                                    bool v923;
                                    if (v922)
                                    {
                                        v923 = true;
                                    }
                                    else
                                    {
                                        v923 = false;
                                    }

                                    const bool v924 = (v923 == true);
                                    size_t v986;
                                    double v987;
                                    double v988;
                                    double v989;
                                    double v990;
                                    bool v991;
                                    bool v992;
                                    bool v993;
                                    bool v994;
                                    double v995;
                                    double v996;
                                    if (v924)
                                    {
                                        v986 = 4;
                                        v987 = state.m_voice.m_core.m_position;
                                        v988 = v773;
                                        v989 = state.m_voice.m_core.m_rawOutput;
                                        v990 = state.m_voice.m_core.m_idlePhase;
                                        v991 = false;
                                        v992 = false;
                                        v993 = bool{};
                                        v994 = bool{};
                                        v995 = double{};
                                        v996 = double{};
                                    }
                                    else
                                    {
                                        const bool v925 = (v770 == 2);
                                        bool v926;
                                        if (v925)
                                        {
                                            v926 = true;
                                        }
                                        else
                                        {
                                            v926 = false;
                                        }

                                        bool v929;
                                        if (v926)
                                        {
                                            v929 = true;
                                        }
                                        else
                                        {
                                            const bool v927 = (v770 == 6);
                                            bool v928;
                                            if (v927)
                                            {
                                                v928 = true;
                                            }
                                            else
                                            {
                                                v928 = false;
                                            }

                                            v929 = v928;
                                        }

                                        const bool v930 = (v929 == true);
                                        size_t v975;
                                        double v976;
                                        double v977;
                                        double v978;
                                        double v979;
                                        bool v980;
                                        bool v981;
                                        bool v982;
                                        bool v983;
                                        double v984;
                                        double v985;
                                        if (v930)
                                        {
                                            const bool v931 = (1.0 <= state.m_voice.m_core.m_rawOutput);
                                            size_t v944;
                                            double v945;
                                            double v946;
                                            bool v947;
                                            bool v948;
                                            bool v949;
                                            double v950;
                                            double v951;
                                            if (v931)
                                            {
                                                const double v932 = (input.m_settings.m_holdLoops * v772);
                                                const bool v933 = (0.0 < v932);
                                                double v942;
                                                if (v933)
                                                {
                                                    const double v934 = (input.m_edgePhase - v771);
                                                    const double v935 = (v934 / v932);
                                                    const bool v936 = (v935 < 0.0);
                                                    double v939;
                                                    if (v936)
                                                    {
                                                        v939 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const double v937 = (input.m_edgePhase - v771);
                                                        const double v938 = (v937 / v932);
                                                        v939 = v938;
                                                    }

                                                    const bool v940 = (1.0 < v939);
                                                    double v941;
                                                    if (v940)
                                                    {
                                                        v941 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        v941 = v939;
                                                    }

                                                    v942 = v941;
                                                }
                                                else
                                                {
                                                    v942 = 0.0;
                                                }

                                                v944 = 2;
                                                v945 = v942;
                                                v946 = 1.0;
                                                v947 = false;
                                                v948 = bool{};
                                                v949 = bool{};
                                                v950 = double{};
                                                v951 = double{};
                                            }
                                            else
                                            {
                                                const double v943 = (1.0 - state.m_voice.m_core.m_rawOutput);
                                                v944 = 3;
                                                v945 = v943;
                                                v946 = state.m_voice.m_core.m_rawOutput;
                                                v947 = true;
                                                v948 = false;
                                                v949 = false;
                                                v950 = v771;
                                                v951 = v773;
                                            }

                                            v975 = v944;
                                            v976 = v945;
                                            v977 = v773;
                                            v978 = v946;
                                            v979 = state.m_voice.m_core.m_idlePhase;
                                            v980 = false;
                                            v981 = v947;
                                            v982 = v948;
                                            v983 = v949;
                                            v984 = v950;
                                            v985 = v951;
                                        }
                                        else
                                        {
                                            const bool v952 = (v770 == 0);
                                            bool v953;
                                            if (v952)
                                            {
                                                v953 = true;
                                            }
                                            else
                                            {
                                                v953 = false;
                                            }

                                            bool v956;
                                            if (v953)
                                            {
                                                v956 = true;
                                            }
                                            else
                                            {
                                                const bool v954 = (v770 == 5);
                                                bool v955;
                                                if (v954)
                                                {
                                                    v955 = true;
                                                }
                                                else
                                                {
                                                    v955 = false;
                                                }

                                                v956 = v955;
                                            }

                                            const bool v957 = (state.m_voice.m_core.m_rawOutput <= 0.0);
                                            size_t v964;
                                            double v965;
                                            double v966;
                                            double v967;
                                            double v968;
                                            bool v969;
                                            bool v970;
                                            bool v971;
                                            bool v972;
                                            double v973;
                                            double v974;
                                            if (v957)
                                            {
                                                const bool v958 = (v956 == true);
                                                double v963;
                                                if (v958)
                                                {
                                                    const double v959 = (input.m_edgePhase - v771);
                                                    const bool v960 = (v959 < 0.0);
                                                    double v962;
                                                    if (v960)
                                                    {
                                                        v962 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const double v961 = (input.m_edgePhase - v771);
                                                        v962 = v961;
                                                    }

                                                    v963 = v962;
                                                }
                                                else
                                                {
                                                    v963 = 0.0;
                                                }

                                                v964 = 0;
                                                v965 = 0.0;
                                                v966 = v773;
                                                v967 = 0.0;
                                                v968 = v963;
                                                v969 = v956;
                                                v970 = false;
                                                v971 = bool{};
                                                v972 = bool{};
                                                v973 = double{};
                                                v974 = double{};
                                            }
                                            else
                                            {
                                                v964 = 1;
                                                v965 = state.m_voice.m_core.m_rawOutput;
                                                v966 = 0.0;
                                                v967 = state.m_voice.m_core.m_rawOutput;
                                                v968 = state.m_voice.m_core.m_idlePhase;
                                                v969 = false;
                                                v970 = true;
                                                v971 = true;
                                                v972 = v956;
                                                v973 = v771;
                                                v974 = v773;
                                            }

                                            v975 = v964;
                                            v976 = v965;
                                            v977 = v966;
                                            v978 = v967;
                                            v979 = v968;
                                            v980 = v969;
                                            v981 = v970;
                                            v982 = v971;
                                            v983 = v972;
                                            v984 = v973;
                                            v985 = v974;
                                        }

                                        v986 = v975;
                                        v987 = v976;
                                        v988 = v977;
                                        v989 = v978;
                                        v990 = v979;
                                        v991 = v980;
                                        v992 = v981;
                                        v993 = v982;
                                        v994 = v983;
                                        v995 = v984;
                                        v996 = v985;
                                    }

                                    v997 = v986;
                                    v998 = v987;
                                    v999 = v988;
                                    v1000 = v989;
                                    v1001 = v990;
                                    v1002 = v991;
                                    v1003 = v992;
                                    v1004 = v993;
                                    v1005 = v994;
                                    v1006 = v995;
                                    v1007 = v996;
                                }

                                v1008 = v997;
                                v1009 = v998;
                                v1010 = v999;
                                v1011 = v1000;
                                v1012 = v1001;
                                v1013 = v1002;
                                v1014 = v1003;
                                v1015 = v1004;
                                v1016 = v1005;
                                v1017 = v1006;
                                v1018 = v1007;
                            }

                            state.m_voice.m_core.m_stage = v1008;
                            state.m_voice.m_core.m_position = v1009;
                            state.m_voice.m_core.m_startOutput = v1010;
                            state.m_voice.m_core.m_rawOutput = v1011;
                            state.m_voice.m_core.m_holdFactor = v772;
                            state.m_voice.m_core.m_idlePhase = v1012;
                            state.m_voice.m_core.m_armed = v1013;
                            state.m_voice.m_recovery.m_present = v1014;
                            state.m_voice.m_recovery.m_value.m_toIdle = v1015;
                            state.m_voice.m_recovery.m_value.m_armed = v1016;
                            state.m_voice.m_recovery.m_value.m_anchor = v1017;
                            state.m_voice.m_recovery.m_value.m_startOutput = v1018;
                            const size_t v1019 = state.m_voice.m_core.m_stage;
                            const bool v1031 = (v1019 == 4);
                            bool v1032;
                            if (v1031)
                            {
                                v1032 = true;
                            }
                            else
                            {
                                v1032 = false;
                            }

                            const bool v1033 = (v1032 == true);
                            if (v1033)
                            {
                                const size_t v1034 = state.m_voice.m_core.m_stage;
                                const bool v1040 = state.m_voice.m_core.m_armed;
                                const bool v1046 = (input.m_releaseRequested == true);
                                size_t v1051;
                                bool v1052;
                                if (v1046)
                                {
                                    const bool v1047 = (v1034 == 0);
                                    bool v1048;
                                    if (v1047)
                                    {
                                        v1048 = true;
                                    }
                                    else
                                    {
                                        v1048 = false;
                                    }

                                    const bool v1049 = (v1048 == true);
                                    size_t v1050;
                                    if (v1049)
                                    {
                                        v1050 = 0;
                                    }
                                    else
                                    {
                                        v1050 = 4;
                                    }

                                    v1051 = v1050;
                                    v1052 = false;
                                }
                                else
                                {
                                    v1051 = v1034;
                                    v1052 = v1040;
                                }

                                const bool v1053 = false;
                                const bool v1054 = bool{};
                                const bool v1055 = bool{};
                                const double v1056 = double{};
                                const double v1057 = double{};
                                state.m_voice.m_core.m_stage = v1051;
                                state.m_voice.m_core.m_armed = v1052;
                                state.m_voice.m_recovery.m_present = v1053;
                                state.m_voice.m_recovery.m_value.m_toIdle = v1054;
                                state.m_voice.m_recovery.m_value.m_armed = v1055;
                                state.m_voice.m_recovery.m_value.m_anchor = v1056;
                                state.m_voice.m_recovery.m_value.m_startOutput = v1057;
                                const bool v1058 = (v1051 == 4);
                                bool v1059;
                                if (v1058)
                                {
                                    v1059 = true;
                                }
                                else
                                {
                                    v1059 = false;
                                }

                                const bool v1060 = (v1059 == true);
                                if (v1060)
                                {
                                    const double v1064 = state.m_voice.m_core.m_rawOutput;
                                    const double v1068 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                                    const double v1069 = (input.m_settings.m_decayIncrement * v1068);
                                    const double v1070 = (v1064 - v1069);
                                    const bool v1071 = (v1070 <= 0.0);
                                    if (v1071)
                                    {
                                        const size_t v1072 = 0;
                                        const double v1073 = 0.0;
                                        state.m_voice.m_core.m_stage = v1072;
                                        state.m_voice.m_core.m_rawOutput = v1073;
                                    }
                                    else
                                    {
                                        state.m_voice.m_core.m_rawOutput = v1070;
                                    }

                                }
                                else
                                {
                                }

                            }
                            else
                            {
                                AHDHistoryTravel::Input v1074;
                                v1074.m_input.m_deltaPhase = v37;
                                v1074.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                                v1074.m_input.m_holdFactor = input.m_holdFactor;
                                v1074.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                                v1074.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                                v1074.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                                v1074.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                                v1074.m_input.m_trigger = false;
                                v1074.m_input.m_releaseRequested = input.m_releaseRequested;
                                v1074.m_phase = input.m_phase;
                                AHDHistoryTravel::Process(state.m_voice, v1074);
                            }

                        }
                        else
                        {
                            const bool v1075 = (input.m_forwardCrossing == true);
                            if (v1075)
                            {
                                state.m_voice.m_core.m_stage = v14;
                                state.m_voice.m_core.m_position = v15;
                                state.m_voice.m_core.m_startOutput = v16;
                                state.m_voice.m_core.m_rawOutput = v17;
                                state.m_voice.m_core.m_holdFactor = v18;
                                state.m_voice.m_core.m_idlePhase = v19;
                                state.m_voice.m_core.m_armed = v20;
                                state.m_voice.m_recovery.m_present = v21;
                                state.m_voice.m_recovery.m_value.m_toIdle = v22;
                                state.m_voice.m_recovery.m_value.m_armed = v23;
                                state.m_voice.m_recovery.m_value.m_anchor = v24;
                                state.m_voice.m_recovery.m_value.m_startOutput = v25;
                                AHDHistoryTravel::Input v1076;
                                v1076.m_input.m_deltaPhase = input.m_deltas.m_deltaPhase;
                                v1076.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                                v1076.m_input.m_holdFactor = input.m_holdFactor;
                                v1076.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                                v1076.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                                v1076.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                                v1076.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                                v1076.m_input.m_trigger = false;
                                v1076.m_input.m_releaseRequested = input.m_releaseRequested;
                                v1076.m_phase = input.m_phase;
                                AHDHistoryTravel::Process(state.m_voice, v1076);
                            }
                            else
                            {
                                AHDHistoryTravel::Input v1077;
                                v1077.m_input.m_deltaPhase = input.m_deltas.m_deltaPhase;
                                v1077.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                                v1077.m_input.m_holdFactor = input.m_holdFactor;
                                v1077.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                                v1077.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                                v1077.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                                v1077.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                                v1077.m_input.m_trigger = false;
                                v1077.m_input.m_releaseRequested = input.m_releaseRequested;
                                v1077.m_phase = input.m_phase;
                                AHDHistoryTravel::Process(state.m_voice, v1077);
                            }

                        }

                    }

                }

            }

            const size_t v1078 = state.m_voice.m_core.m_stage;
            const double v1081 = state.m_voice.m_core.m_rawOutput;
            const bool v1090 = (v1078 == 0);
            bool v1091;
            if (v1090)
            {
                v1091 = true;
            }
            else
            {
                v1091 = false;
            }

            const bool v1092 = (v1078 == 4);
            bool v1093;
            if (v1092)
            {
                v1093 = true;
            }
            else
            {
                v1093 = false;
            }

            v2174 = v1081;
            v2175 = v1091;
            v2176 = v1093;
        }
        else
        {
            const size_t v1094 = state.m_voice.m_core.m_stage;
            const double v1095 = state.m_voice.m_core.m_position;
            const double v1096 = state.m_voice.m_core.m_startOutput;
            const double v1097 = state.m_voice.m_core.m_rawOutput;
            const double v1098 = state.m_voice.m_core.m_holdFactor;
            const double v1099 = state.m_voice.m_core.m_idlePhase;
            const bool v1100 = state.m_voice.m_core.m_armed;
            const bool v1101 = state.m_voice.m_recovery.m_present;
            const bool v1102 = state.m_voice.m_recovery.m_value.m_toIdle;
            const bool v1103 = state.m_voice.m_recovery.m_value.m_armed;
            const double v1104 = state.m_voice.m_recovery.m_value.m_anchor;
            const double v1105 = state.m_voice.m_recovery.m_value.m_startOutput;
            const bool v1106 = (input.m_backwardCrossing == true);
            double v1117;
            if (v1106)
            {
                const bool v1107 = (input.m_deltas.m_deltaPhase <= input.m_subsampleTrigger);
                double v1110;
                if (v1107)
                {
                    const bool v1108 = (input.m_subsampleTrigger <= 0.0);
                    double v1109;
                    if (v1108)
                    {
                        v1109 = input.m_subsampleTrigger;
                    }
                    else
                    {
                        v1109 = input.m_deltas.m_deltaPhase;
                    }

                    v1110 = v1109;
                }
                else
                {
                    v1110 = input.m_deltas.m_deltaPhase;
                }

                v1117 = v1110;
            }
            else
            {
                const bool v1111 = (input.m_forwardCrossing == true);
                double v1116;
                if (v1111)
                {
                    const bool v1112 = (0.0 <= input.m_subsampleTrigger);
                    double v1115;
                    if (v1112)
                    {
                        const bool v1113 = (input.m_subsampleTrigger <= input.m_deltas.m_deltaPhase);
                        double v1114;
                        if (v1113)
                        {
                            v1114 = input.m_subsampleTrigger;
                        }
                        else
                        {
                            v1114 = 0.0;
                        }

                        v1115 = v1114;
                    }
                    else
                    {
                        v1115 = 0.0;
                    }

                    v1116 = v1115;
                }
                else
                {
                    v1116 = 0.0;
                }

                v1117 = v1116;
            }

            const double v1118 = (input.m_phase - v1117);
            const double v1119 = (input.m_deltas.m_deltaPhase - v1117);
            const bool v1120 = (input.m_forwardCrossing == true);
            if (v1120)
            {
                AHDHistoryTravel::Input v1121;
                v1121.m_input.m_deltaPhase = v1119;
                v1121.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                v1121.m_input.m_holdFactor = input.m_holdFactor;
                v1121.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                v1121.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                v1121.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                v1121.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                v1121.m_input.m_trigger = false;
                v1121.m_input.m_releaseRequested = input.m_releaseRequested;
                v1121.m_phase = v1118;
                AHDHistoryTravel::Process(state.m_voice, v1121);
                const size_t v1122 = state.m_voice.m_core.m_stage;
                const double v1123 = state.m_voice.m_core.m_position;
                const double v1124 = state.m_voice.m_core.m_startOutput;
                const double v1126 = state.m_voice.m_core.m_holdFactor;
                const double v1127 = state.m_voice.m_core.m_idlePhase;
                const bool v1128 = state.m_voice.m_core.m_armed;
                const bool v1129 = state.m_voice.m_recovery.m_present;
                const bool v1130 = state.m_voice.m_recovery.m_value.m_toIdle;
                const bool v1131 = state.m_voice.m_recovery.m_value.m_armed;
                const double v1132 = state.m_voice.m_recovery.m_value.m_anchor;
                const double v1133 = state.m_voice.m_recovery.m_value.m_startOutput;
                const bool v1134 = !input.m_transportRunning;
                const bool v1135 = (v1134 == true);
                bool v1331;
                size_t v1332;
                double v1333;
                double v1334;
                double v1335;
                if (v1135)
                {
                    const size_t v1136 = 0;
                    state.m_history.m_count = v1136;
                    v1331 = false;
                    v1332 = size_t{};
                    v1333 = double{};
                    v1334 = double{};
                    v1335 = double{};
                }
                else
                {
                    bool v1137;
                    if (input.m_forwardCrossing)
                    {
                        v1137 = true;
                    }
                    else
                    {
                        v1137 = input.m_backwardCrossing;
                    }

                    const bool v1138 = (v1137 == true);
                    bool v1326;
                    size_t v1327;
                    double v1328;
                    double v1329;
                    double v1330;
                    if (v1138)
                    {
                        const size_t v1140 = state.m_history.m_first;
                        const size_t v1141 = state.m_history.m_count;
                        const bool v1142 = (0 < v1141);
                        if (v1142)
                        {
                            const size_t v1143 = (static_cast<size_t>(v1141) - static_cast<size_t>(1));
                            const size_t v1144 = (static_cast<size_t>(v1140) + static_cast<size_t>(v1143));
                            const size_t v1145 = (static_cast<size_t>(v1144) % static_cast<size_t>(32541));
                            const double v1146 = std::get<0>(state.m_history.m_data[v1145]);
                            double v1153;
                            if (input.m_turnaroundPhase.m_present)
                            {
                                const bool v1151 = (input.m_turnaroundPhase.m_value < input.m_edgePhase);
                                double v1152;
                                if (v1151)
                                {
                                    v1152 = input.m_turnaroundPhase.m_value;
                                }
                                else
                                {
                                    v1152 = input.m_edgePhase;
                                }

                                v1153 = v1152;
                            }
                            else
                            {
                                v1153 = input.m_edgePhase;
                            }

                            const bool v1154 = (v1146 <= v1153);
                            if (v1154)
                            {
                            }
                            else
                            {
                                struct loop_v1155_Type
                                {
                                    size_t m_lower;
                                    size_t m_upper;
                                };

                                [[maybe_unused]] loop_v1155_Type loop_v1155;
                                loop_v1155.m_lower = 0;
                                loop_v1155.m_upper = v1141;
                                for (std::size_t v1156 = 0; v1156 < 16; ++v1156)
                                {
                                    const bool v1157 = (loop_v1155.m_lower < loop_v1155.m_upper);
                                    bool v1175;
                                    size_t v1176;
                                    size_t v1177;
                                    if (v1157)
                                    {
                                        const size_t v1158 = (static_cast<size_t>(loop_v1155.m_upper) - static_cast<size_t>(loop_v1155.m_lower));
                                        const size_t v1159 = (static_cast<size_t>(v1158) / static_cast<size_t>(2));
                                        const size_t v1160 = (static_cast<size_t>(loop_v1155.m_lower) + static_cast<size_t>(v1159));
                                        const size_t v1161 = (static_cast<size_t>(v1140) + static_cast<size_t>(v1160));
                                        const size_t v1162 = (static_cast<size_t>(v1161) % static_cast<size_t>(32541));
                                        const double v1163 = std::get<0>(state.m_history.m_data[v1162]);
                                        double v1170;
                                        if (input.m_turnaroundPhase.m_present)
                                        {
                                            const bool v1168 = (input.m_turnaroundPhase.m_value < input.m_edgePhase);
                                            double v1169;
                                            if (v1168)
                                            {
                                                v1169 = input.m_turnaroundPhase.m_value;
                                            }
                                            else
                                            {
                                                v1169 = input.m_edgePhase;
                                            }

                                            v1170 = v1169;
                                        }
                                        else
                                        {
                                            v1170 = input.m_edgePhase;
                                        }

                                        const bool v1171 = (v1163 <= v1170);
                                        size_t v1173;
                                        size_t v1174;
                                        if (v1171)
                                        {
                                            const size_t v1172 = (static_cast<size_t>(v1160) + static_cast<size_t>(1));
                                            v1173 = v1172;
                                            v1174 = loop_v1155.m_upper;
                                        }
                                        else
                                        {
                                            v1173 = loop_v1155.m_lower;
                                            v1174 = v1160;
                                        }

                                        v1175 = false;
                                        v1176 = v1173;
                                        v1177 = v1174;
                                    }
                                    else
                                    {
                                        v1175 = true;
                                        v1176 = loop_v1155.m_lower;
                                        v1177 = loop_v1155.m_upper;
                                    }

                                    loop_v1155.m_lower = v1176;
                                    loop_v1155.m_upper = v1177;
                                    if (v1175)
                                    {
                                        break;
                                    }
                                }

                                const size_t v1178 = loop_v1155.m_lower;
                                state.m_history.m_count = v1178;
                            }

                        }
                        else
                        {
                        }

                        const size_t v1180 = state.m_history.m_first;
                        const size_t v1181 = state.m_history.m_count;
                        const bool v1182 = (input.m_forwardCrossing == true);
                        bool v1287;
                        size_t v1288;
                        double v1289;
                        double v1290;
                        double v1291;
                        if (v1182)
                        {
                            const bool v1183 = (0 < v1181);
                            bool v1194;
                            if (v1183)
                            {
                                const size_t v1184 = (static_cast<size_t>(v1181) - static_cast<size_t>(1));
                                const size_t v1185 = (static_cast<size_t>(v1180) + static_cast<size_t>(v1184));
                                const size_t v1186 = (static_cast<size_t>(v1185) % static_cast<size_t>(32541));
                                const double v1187 = std::get<0>(state.m_history.m_data[v1186]);
                                const bool v1192 = (input.m_edgePhase <= v1187);
                                bool v1193;
                                if (v1192)
                                {
                                    v1193 = true;
                                }
                                else
                                {
                                    v1193 = false;
                                }

                                v1194 = v1193;
                            }
                            else
                            {
                                v1194 = false;
                            }

                            const size_t v1196 = state.m_history.m_first;
                            const size_t v1197 = state.m_history.m_count;
                            const bool v1198 = (v1197 == 32541);
                            bool v1199;
                            if (v1198)
                            {
                                v1199 = true;
                            }
                            else
                            {
                                v1199 = false;
                            }

                            const bool v1200 = (v1194 == true);
                            size_t v1210;
                            if (v1200)
                            {
                                const bool v1201 = (0 < v1197);
                                size_t v1205;
                                if (v1201)
                                {
                                    const size_t v1202 = (static_cast<size_t>(v1197) - static_cast<size_t>(1));
                                    const size_t v1203 = (static_cast<size_t>(v1196) + static_cast<size_t>(v1202));
                                    const size_t v1204 = (static_cast<size_t>(v1203) % static_cast<size_t>(32541));
                                    v1205 = v1204;
                                }
                                else
                                {
                                    v1205 = v1196;
                                }

                                v1210 = v1205;
                            }
                            else
                            {
                                const bool v1206 = (v1197 < 32541);
                                size_t v1209;
                                if (v1206)
                                {
                                    const size_t v1207 = (static_cast<size_t>(v1196) + static_cast<size_t>(v1197));
                                    const size_t v1208 = (static_cast<size_t>(v1207) % static_cast<size_t>(32541));
                                    v1209 = v1208;
                                }
                                else
                                {
                                    v1209 = v1196;
                                }

                                v1210 = v1209;
                            }

                            size_t v1232;
                            double v1233;
                            double v1234;
                            if (v1129)
                            {
                                const bool v1211 = (v1130 == true);
                                size_t v1214;
                                if (v1211)
                                {
                                    const bool v1212 = (v1131 == true);
                                    size_t v1213;
                                    if (v1212)
                                    {
                                        v1213 = 5;
                                    }
                                    else
                                    {
                                        v1213 = 8;
                                    }

                                    v1214 = v1213;
                                }
                                else
                                {
                                    v1214 = 6;
                                }

                                v1232 = v1214;
                                v1233 = v1132;
                                v1234 = v1133;
                            }
                            else
                            {
                                const bool v1215 = (v1122 == 0);
                                bool v1216;
                                if (v1215)
                                {
                                    v1216 = true;
                                }
                                else
                                {
                                    v1216 = false;
                                }

                                const bool v1217 = (v1216 == true);
                                size_t v1230;
                                double v1231;
                                if (v1217)
                                {
                                    const bool v1218 = (v1128 == true);
                                    size_t v1220;
                                    double v1221;
                                    if (v1218)
                                    {
                                        const double v1219 = (input.m_edgePhase - v1127);
                                        v1220 = 0;
                                        v1221 = v1219;
                                    }
                                    else
                                    {
                                        v1220 = 7;
                                        v1221 = 0.0;
                                    }

                                    v1230 = v1220;
                                    v1231 = v1221;
                                }
                                else
                                {
                                    const bool v1222 = (v1122 == 2);
                                    bool v1223;
                                    if (v1222)
                                    {
                                        v1223 = true;
                                    }
                                    else
                                    {
                                        v1223 = false;
                                    }

                                    const bool v1224 = (v1223 == true);
                                    size_t v1228;
                                    double v1229;
                                    if (v1224)
                                    {
                                        const double v1225 = (input.m_settings.m_holdLoops * v1126);
                                        const double v1226 = (v1123 * v1225);
                                        const double v1227 = (input.m_edgePhase - v1226);
                                        v1228 = 2;
                                        v1229 = v1227;
                                    }
                                    else
                                    {
                                        v1228 = v1122;
                                        v1229 = 0.0;
                                    }

                                    v1230 = v1228;
                                    v1231 = v1229;
                                }

                                v1232 = v1230;
                                v1233 = v1231;
                                v1234 = v1124;
                            }

                            const double v1235 = input.m_edgePhase;
                            std::get<0>(state.m_history.m_data[v1210]) = v1235;
                            std::get<1>(state.m_history.m_data[v1210]) = v1232;
                            std::get<2>(state.m_history.m_data[v1210]) = v1233;
                            std::get<3>(state.m_history.m_data[v1210]) = v1126;
                            std::get<4>(state.m_history.m_data[v1210]) = v1234;
                            const bool v1236 = !v1194;
                            const bool v1237 = (v1236 == true);
                            if (v1237)
                            {
                                const bool v1238 = (v1199 == true);
                                if (v1238)
                                {
                                    const size_t v1239 = (static_cast<size_t>(v1196) + static_cast<size_t>(1));
                                    const size_t v1240 = (static_cast<size_t>(v1239) % static_cast<size_t>(32541));
                                    state.m_history.m_first = v1240;
                                }
                                else
                                {
                                    const bool v1241 = (v1197 < 32541);
                                    if (v1241)
                                    {
                                        const size_t v1242 = (static_cast<size_t>(v1197) + static_cast<size_t>(1));
                                        state.m_history.m_count = v1242;
                                    }
                                    else
                                    {
                                    }

                                }

                            }
                            else
                            {
                            }

                            v1287 = false;
                            v1288 = size_t{};
                            v1289 = double{};
                            v1290 = double{};
                            v1291 = double{};
                        }
                        else
                        {
                            const bool v1243 = (input.m_reverseTrigger == true);
                            bool v1282;
                            size_t v1283;
                            double v1284;
                            double v1285;
                            double v1286;
                            if (v1243)
                            {
                                const bool v1244 = (0 < v1181);
                                bool v1277;
                                size_t v1278;
                                double v1279;
                                double v1280;
                                double v1281;
                                if (v1244)
                                {
                                    const size_t v1245 = (static_cast<size_t>(v1181) - static_cast<size_t>(1));
                                    const size_t v1246 = (static_cast<size_t>(v1180) + static_cast<size_t>(v1245));
                                    const size_t v1247 = (static_cast<size_t>(v1246) % static_cast<size_t>(32541));
                                    const size_t v1249 = std::get<1>(state.m_history.m_data[v1247]);
                                    const size_t v1253 = (static_cast<size_t>(v1181) - static_cast<size_t>(1));
                                    const size_t v1254 = (static_cast<size_t>(v1180) + static_cast<size_t>(v1253));
                                    const size_t v1255 = (static_cast<size_t>(v1254) % static_cast<size_t>(32541));
                                    const double v1258 = std::get<2>(state.m_history.m_data[v1255]);
                                    const size_t v1261 = (static_cast<size_t>(v1181) - static_cast<size_t>(1));
                                    const size_t v1262 = (static_cast<size_t>(v1180) + static_cast<size_t>(v1261));
                                    const size_t v1263 = (static_cast<size_t>(v1262) % static_cast<size_t>(32541));
                                    const double v1267 = std::get<3>(state.m_history.m_data[v1263]);
                                    const size_t v1269 = (static_cast<size_t>(v1181) - static_cast<size_t>(1));
                                    const size_t v1270 = (static_cast<size_t>(v1180) + static_cast<size_t>(v1269));
                                    const size_t v1271 = (static_cast<size_t>(v1270) % static_cast<size_t>(32541));
                                    const double v1276 = std::get<4>(state.m_history.m_data[v1271]);
                                    v1277 = true;
                                    v1278 = v1249;
                                    v1279 = v1258;
                                    v1280 = v1267;
                                    v1281 = v1276;
                                }
                                else
                                {
                                    v1277 = false;
                                    v1278 = size_t{};
                                    v1279 = double{};
                                    v1280 = double{};
                                    v1281 = double{};
                                }

                                v1282 = v1277;
                                v1283 = v1278;
                                v1284 = v1279;
                                v1285 = v1280;
                                v1286 = v1281;
                            }
                            else
                            {
                                v1282 = false;
                                v1283 = size_t{};
                                v1284 = double{};
                                v1285 = double{};
                                v1286 = double{};
                            }

                            v1287 = v1282;
                            v1288 = v1283;
                            v1289 = v1284;
                            v1290 = v1285;
                            v1291 = v1286;
                        }

                        v1326 = v1287;
                        v1327 = v1288;
                        v1328 = v1289;
                        v1329 = v1290;
                        v1330 = v1291;
                    }
                    else
                    {
                        if (input.m_turnaroundPhase.m_present)
                        {
                            const size_t v1293 = state.m_history.m_first;
                            const size_t v1294 = state.m_history.m_count;
                            const bool v1295 = (0 < v1294);
                            if (v1295)
                            {
                                const size_t v1296 = (static_cast<size_t>(v1294) - static_cast<size_t>(1));
                                const size_t v1297 = (static_cast<size_t>(v1293) + static_cast<size_t>(v1296));
                                const size_t v1298 = (static_cast<size_t>(v1297) % static_cast<size_t>(32541));
                                const double v1299 = std::get<0>(state.m_history.m_data[v1298]);
                                const bool v1304 = (v1299 <= input.m_turnaroundPhase.m_value);
                                if (v1304)
                                {
                                }
                                else
                                {
                                    struct loop_v1305_Type
                                    {
                                        size_t m_lower;
                                        size_t m_upper;
                                    };

                                    [[maybe_unused]] loop_v1305_Type loop_v1305;
                                    loop_v1305.m_lower = 0;
                                    loop_v1305.m_upper = v1294;
                                    for (std::size_t v1306 = 0; v1306 < 16; ++v1306)
                                    {
                                        const bool v1307 = (loop_v1305.m_lower < loop_v1305.m_upper);
                                        bool v1322;
                                        size_t v1323;
                                        size_t v1324;
                                        if (v1307)
                                        {
                                            const size_t v1308 = (static_cast<size_t>(loop_v1305.m_upper) - static_cast<size_t>(loop_v1305.m_lower));
                                            const size_t v1309 = (static_cast<size_t>(v1308) / static_cast<size_t>(2));
                                            const size_t v1310 = (static_cast<size_t>(loop_v1305.m_lower) + static_cast<size_t>(v1309));
                                            const size_t v1311 = (static_cast<size_t>(v1293) + static_cast<size_t>(v1310));
                                            const size_t v1312 = (static_cast<size_t>(v1311) % static_cast<size_t>(32541));
                                            const double v1313 = std::get<0>(state.m_history.m_data[v1312]);
                                            const bool v1318 = (v1313 <= input.m_turnaroundPhase.m_value);
                                            size_t v1320;
                                            size_t v1321;
                                            if (v1318)
                                            {
                                                const size_t v1319 = (static_cast<size_t>(v1310) + static_cast<size_t>(1));
                                                v1320 = v1319;
                                                v1321 = loop_v1305.m_upper;
                                            }
                                            else
                                            {
                                                v1320 = loop_v1305.m_lower;
                                                v1321 = v1310;
                                            }

                                            v1322 = false;
                                            v1323 = v1320;
                                            v1324 = v1321;
                                        }
                                        else
                                        {
                                            v1322 = true;
                                            v1323 = loop_v1305.m_lower;
                                            v1324 = loop_v1305.m_upper;
                                        }

                                        loop_v1305.m_lower = v1323;
                                        loop_v1305.m_upper = v1324;
                                        if (v1322)
                                        {
                                            break;
                                        }
                                    }

                                    const size_t v1325 = loop_v1305.m_lower;
                                    state.m_history.m_count = v1325;
                                }

                            }
                            else
                            {
                            }

                        }
                        else
                        {
                        }

                        v1326 = false;
                        v1327 = size_t{};
                        v1328 = double{};
                        v1329 = double{};
                        v1330 = double{};
                    }

                    v1331 = v1326;
                    v1332 = v1327;
                    v1333 = v1328;
                    v1334 = v1329;
                    v1335 = v1330;
                }

                bool v1336;
                if (input.m_transportRunning)
                {
                    v1336 = input.m_trigger;
                }
                else
                {
                    v1336 = false;
                }

                const bool v1337 = (v1336 == true);
                if (v1337)
                {
                    const bool v1338 = !input.m_forwardCrossing;
                    const bool v1339 = (v1338 == true);
                    if (v1339)
                    {
                        AHDHistoryTravel::Input v1340;
                        v1340.m_input.m_deltaPhase = v1119;
                        v1340.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                        v1340.m_input.m_holdFactor = input.m_holdFactor;
                        v1340.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                        v1340.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                        v1340.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                        v1340.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                        v1340.m_input.m_trigger = false;
                        v1340.m_input.m_releaseRequested = input.m_releaseRequested;
                        v1340.m_phase = v1118;
                        AHDHistoryTravel::Process(state.m_voice, v1340);
                        const double v1344 = state.m_voice.m_core.m_rawOutput;
                        const float v1353 = static_cast<float>(v1344);
                        const double v1354 = static_cast<double>(v1353);
                        const size_t v1355 = 1;
                        const double v1356 = input.m_holdFactor;
                        const bool v1357 = false;
                        const bool v1358 = false;
                        const bool v1359 = bool{};
                        const bool v1360 = bool{};
                        const double v1361 = double{};
                        const double v1362 = double{};
                        state.m_voice.m_core.m_stage = v1355;
                        state.m_voice.m_core.m_position = v1354;
                        state.m_voice.m_core.m_startOutput = v1354;
                        state.m_voice.m_core.m_holdFactor = v1356;
                        state.m_voice.m_core.m_armed = v1357;
                        state.m_voice.m_recovery.m_present = v1358;
                        state.m_voice.m_recovery.m_value.m_toIdle = v1359;
                        state.m_voice.m_recovery.m_value.m_armed = v1360;
                        state.m_voice.m_recovery.m_value.m_anchor = v1361;
                        state.m_voice.m_recovery.m_value.m_startOutput = v1362;
                        AHDHistoryTravel::Input v1363;
                        v1363.m_input.m_deltaPhase = v1117;
                        v1363.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                        v1363.m_input.m_holdFactor = input.m_holdFactor;
                        v1363.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                        v1363.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                        v1363.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                        v1363.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                        v1363.m_input.m_trigger = false;
                        v1363.m_input.m_releaseRequested = input.m_releaseRequested;
                        v1363.m_phase = input.m_phase;
                        AHDHistoryTravel::Process(state.m_voice, v1363);
                    }
                    else
                    {
                        const double v1367 = state.m_voice.m_core.m_rawOutput;
                        const float v1376 = static_cast<float>(v1367);
                        const double v1377 = static_cast<double>(v1376);
                        const size_t v1378 = 1;
                        const double v1379 = input.m_holdFactor;
                        const bool v1380 = false;
                        const bool v1381 = false;
                        const bool v1382 = bool{};
                        const bool v1383 = bool{};
                        const double v1384 = double{};
                        const double v1385 = double{};
                        state.m_voice.m_core.m_stage = v1378;
                        state.m_voice.m_core.m_position = v1377;
                        state.m_voice.m_core.m_startOutput = v1377;
                        state.m_voice.m_core.m_holdFactor = v1379;
                        state.m_voice.m_core.m_armed = v1380;
                        state.m_voice.m_recovery.m_present = v1381;
                        state.m_voice.m_recovery.m_value.m_toIdle = v1382;
                        state.m_voice.m_recovery.m_value.m_armed = v1383;
                        state.m_voice.m_recovery.m_value.m_anchor = v1384;
                        state.m_voice.m_recovery.m_value.m_startOutput = v1385;
                        AHDHistoryTravel::Input v1386;
                        v1386.m_input.m_deltaPhase = v1117;
                        v1386.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                        v1386.m_input.m_holdFactor = input.m_holdFactor;
                        v1386.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                        v1386.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                        v1386.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                        v1386.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                        v1386.m_input.m_trigger = false;
                        v1386.m_input.m_releaseRequested = input.m_releaseRequested;
                        v1386.m_phase = input.m_phase;
                        AHDHistoryTravel::Process(state.m_voice, v1386);
                    }

                }
                else
                {
                    bool v1391;
                    if (input.m_releaseRequested)
                    {
                        v1391 = true;
                    }
                    else
                    {
                        const bool v1387 = !v1331;
                        bool v1390;
                        if (v1387)
                        {
                            const bool v1388 = (v1094 == 4);
                            bool v1389;
                            if (v1388)
                            {
                                v1389 = true;
                            }
                            else
                            {
                                v1389 = false;
                            }

                            v1390 = v1389;
                        }
                        else
                        {
                            v1390 = false;
                        }

                        v1391 = v1390;
                    }

                    const bool v1392 = (v1391 == true);
                    if (v1392)
                    {
                        const bool v1393 = (input.m_forwardCrossing == true);
                        if (v1393)
                        {
                            state.m_voice.m_core.m_stage = v1094;
                            state.m_voice.m_core.m_position = v1095;
                            state.m_voice.m_core.m_startOutput = v1096;
                            state.m_voice.m_core.m_rawOutput = v1097;
                            state.m_voice.m_core.m_holdFactor = v1098;
                            state.m_voice.m_core.m_idlePhase = v1099;
                            state.m_voice.m_core.m_armed = v1100;
                            state.m_voice.m_recovery.m_present = v1101;
                            state.m_voice.m_recovery.m_value.m_toIdle = v1102;
                            state.m_voice.m_recovery.m_value.m_armed = v1103;
                            state.m_voice.m_recovery.m_value.m_anchor = v1104;
                            state.m_voice.m_recovery.m_value.m_startOutput = v1105;
                            const size_t v1394 = state.m_voice.m_core.m_stage;
                            const bool v1400 = state.m_voice.m_core.m_armed;
                            const bool v1406 = (input.m_releaseRequested == true);
                            size_t v1411;
                            bool v1412;
                            if (v1406)
                            {
                                const bool v1407 = (v1394 == 0);
                                bool v1408;
                                if (v1407)
                                {
                                    v1408 = true;
                                }
                                else
                                {
                                    v1408 = false;
                                }

                                const bool v1409 = (v1408 == true);
                                size_t v1410;
                                if (v1409)
                                {
                                    v1410 = 0;
                                }
                                else
                                {
                                    v1410 = 4;
                                }

                                v1411 = v1410;
                                v1412 = false;
                            }
                            else
                            {
                                v1411 = v1394;
                                v1412 = v1400;
                            }

                            const bool v1413 = false;
                            const bool v1414 = bool{};
                            const bool v1415 = bool{};
                            const double v1416 = double{};
                            const double v1417 = double{};
                            state.m_voice.m_core.m_stage = v1411;
                            state.m_voice.m_core.m_armed = v1412;
                            state.m_voice.m_recovery.m_present = v1413;
                            state.m_voice.m_recovery.m_value.m_toIdle = v1414;
                            state.m_voice.m_recovery.m_value.m_armed = v1415;
                            state.m_voice.m_recovery.m_value.m_anchor = v1416;
                            state.m_voice.m_recovery.m_value.m_startOutput = v1417;
                            const bool v1418 = (v1411 == 4);
                            bool v1419;
                            if (v1418)
                            {
                                v1419 = true;
                            }
                            else
                            {
                                v1419 = false;
                            }

                            const bool v1420 = (v1419 == true);
                            if (v1420)
                            {
                                const double v1424 = state.m_voice.m_core.m_rawOutput;
                                const double v1428 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                                const double v1429 = (input.m_settings.m_decayIncrement * v1428);
                                const double v1430 = (v1424 - v1429);
                                const bool v1431 = (v1430 <= 0.0);
                                if (v1431)
                                {
                                    const size_t v1432 = 0;
                                    const double v1433 = 0.0;
                                    state.m_voice.m_core.m_stage = v1432;
                                    state.m_voice.m_core.m_rawOutput = v1433;
                                }
                                else
                                {
                                    state.m_voice.m_core.m_rawOutput = v1430;
                                }

                            }
                            else
                            {
                            }

                        }
                        else
                        {
                            const size_t v1434 = state.m_voice.m_core.m_stage;
                            const bool v1440 = state.m_voice.m_core.m_armed;
                            const bool v1446 = (input.m_releaseRequested == true);
                            size_t v1451;
                            bool v1452;
                            if (v1446)
                            {
                                const bool v1447 = (v1434 == 0);
                                bool v1448;
                                if (v1447)
                                {
                                    v1448 = true;
                                }
                                else
                                {
                                    v1448 = false;
                                }

                                const bool v1449 = (v1448 == true);
                                size_t v1450;
                                if (v1449)
                                {
                                    v1450 = 0;
                                }
                                else
                                {
                                    v1450 = 4;
                                }

                                v1451 = v1450;
                                v1452 = false;
                            }
                            else
                            {
                                v1451 = v1434;
                                v1452 = v1440;
                            }

                            const bool v1453 = false;
                            const bool v1454 = bool{};
                            const bool v1455 = bool{};
                            const double v1456 = double{};
                            const double v1457 = double{};
                            state.m_voice.m_core.m_stage = v1451;
                            state.m_voice.m_core.m_armed = v1452;
                            state.m_voice.m_recovery.m_present = v1453;
                            state.m_voice.m_recovery.m_value.m_toIdle = v1454;
                            state.m_voice.m_recovery.m_value.m_armed = v1455;
                            state.m_voice.m_recovery.m_value.m_anchor = v1456;
                            state.m_voice.m_recovery.m_value.m_startOutput = v1457;
                            const bool v1458 = (v1451 == 4);
                            bool v1459;
                            if (v1458)
                            {
                                v1459 = true;
                            }
                            else
                            {
                                v1459 = false;
                            }

                            const bool v1460 = (v1459 == true);
                            if (v1460)
                            {
                                const double v1464 = state.m_voice.m_core.m_rawOutput;
                                const double v1468 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                                const double v1469 = (input.m_settings.m_decayIncrement * v1468);
                                const double v1470 = (v1464 - v1469);
                                const bool v1471 = (v1470 <= 0.0);
                                if (v1471)
                                {
                                    const size_t v1472 = 0;
                                    const double v1473 = 0.0;
                                    state.m_voice.m_core.m_stage = v1472;
                                    state.m_voice.m_core.m_rawOutput = v1473;
                                }
                                else
                                {
                                    state.m_voice.m_core.m_rawOutput = v1470;
                                }

                            }
                            else
                            {
                            }

                        }

                    }
                    else
                    {
                        if (v1331)
                        {
                            AHDHistoryTravel::Input v1474;
                            v1474.m_input.m_deltaPhase = v1119;
                            v1474.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                            v1474.m_input.m_holdFactor = input.m_holdFactor;
                            v1474.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                            v1474.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                            v1474.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                            v1474.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                            v1474.m_input.m_trigger = false;
                            v1474.m_input.m_releaseRequested = input.m_releaseRequested;
                            v1474.m_phase = v1118;
                            AHDHistoryTravel::Process(state.m_voice, v1474);
                            const bool v1475 = (v1332 == 1);
                            bool v1476;
                            if (v1475)
                            {
                                v1476 = true;
                            }
                            else
                            {
                                v1476 = false;
                            }

                            const bool v1477 = (v1476 == true);
                            size_t v1570;
                            double v1571;
                            double v1572;
                            double v1573;
                            double v1574;
                            bool v1575;
                            bool v1576;
                            bool v1577;
                            bool v1578;
                            double v1579;
                            double v1580;
                            if (v1477)
                            {
                                const bool v1478 = (state.m_voice.m_core.m_rawOutput < v1335);
                                double v1479;
                                if (v1478)
                                {
                                    v1479 = state.m_voice.m_core.m_rawOutput;
                                }
                                else
                                {
                                    v1479 = v1335;
                                }

                                v1570 = 1;
                                v1571 = state.m_voice.m_core.m_rawOutput;
                                v1572 = v1479;
                                v1573 = state.m_voice.m_core.m_rawOutput;
                                v1574 = state.m_voice.m_core.m_idlePhase;
                                v1575 = false;
                                v1576 = false;
                                v1577 = bool{};
                                v1578 = bool{};
                                v1579 = double{};
                                v1580 = double{};
                            }
                            else
                            {
                                const bool v1480 = (v1332 == 3);
                                bool v1481;
                                if (v1480)
                                {
                                    v1481 = true;
                                }
                                else
                                {
                                    v1481 = false;
                                }

                                const bool v1482 = (v1481 == true);
                                size_t v1559;
                                double v1560;
                                double v1561;
                                double v1562;
                                double v1563;
                                bool v1564;
                                bool v1565;
                                bool v1566;
                                bool v1567;
                                double v1568;
                                double v1569;
                                if (v1482)
                                {
                                    const double v1483 = (1.0 - state.m_voice.m_core.m_rawOutput);
                                    v1559 = 3;
                                    v1560 = v1483;
                                    v1561 = v1335;
                                    v1562 = state.m_voice.m_core.m_rawOutput;
                                    v1563 = state.m_voice.m_core.m_idlePhase;
                                    v1564 = false;
                                    v1565 = false;
                                    v1566 = bool{};
                                    v1567 = bool{};
                                    v1568 = double{};
                                    v1569 = double{};
                                }
                                else
                                {
                                    const bool v1484 = (v1332 == 4);
                                    bool v1485;
                                    if (v1484)
                                    {
                                        v1485 = true;
                                    }
                                    else
                                    {
                                        v1485 = false;
                                    }

                                    const bool v1486 = (v1485 == true);
                                    size_t v1548;
                                    double v1549;
                                    double v1550;
                                    double v1551;
                                    double v1552;
                                    bool v1553;
                                    bool v1554;
                                    bool v1555;
                                    bool v1556;
                                    double v1557;
                                    double v1558;
                                    if (v1486)
                                    {
                                        v1548 = 4;
                                        v1549 = state.m_voice.m_core.m_position;
                                        v1550 = v1335;
                                        v1551 = state.m_voice.m_core.m_rawOutput;
                                        v1552 = state.m_voice.m_core.m_idlePhase;
                                        v1553 = false;
                                        v1554 = false;
                                        v1555 = bool{};
                                        v1556 = bool{};
                                        v1557 = double{};
                                        v1558 = double{};
                                    }
                                    else
                                    {
                                        const bool v1487 = (v1332 == 2);
                                        bool v1488;
                                        if (v1487)
                                        {
                                            v1488 = true;
                                        }
                                        else
                                        {
                                            v1488 = false;
                                        }

                                        bool v1491;
                                        if (v1488)
                                        {
                                            v1491 = true;
                                        }
                                        else
                                        {
                                            const bool v1489 = (v1332 == 6);
                                            bool v1490;
                                            if (v1489)
                                            {
                                                v1490 = true;
                                            }
                                            else
                                            {
                                                v1490 = false;
                                            }

                                            v1491 = v1490;
                                        }

                                        const bool v1492 = (v1491 == true);
                                        size_t v1537;
                                        double v1538;
                                        double v1539;
                                        double v1540;
                                        double v1541;
                                        bool v1542;
                                        bool v1543;
                                        bool v1544;
                                        bool v1545;
                                        double v1546;
                                        double v1547;
                                        if (v1492)
                                        {
                                            const bool v1493 = (1.0 <= state.m_voice.m_core.m_rawOutput);
                                            size_t v1506;
                                            double v1507;
                                            double v1508;
                                            bool v1509;
                                            bool v1510;
                                            bool v1511;
                                            double v1512;
                                            double v1513;
                                            if (v1493)
                                            {
                                                const double v1494 = (input.m_settings.m_holdLoops * v1334);
                                                const bool v1495 = (0.0 < v1494);
                                                double v1504;
                                                if (v1495)
                                                {
                                                    const double v1496 = (input.m_edgePhase - v1333);
                                                    const double v1497 = (v1496 / v1494);
                                                    const bool v1498 = (v1497 < 0.0);
                                                    double v1501;
                                                    if (v1498)
                                                    {
                                                        v1501 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const double v1499 = (input.m_edgePhase - v1333);
                                                        const double v1500 = (v1499 / v1494);
                                                        v1501 = v1500;
                                                    }

                                                    const bool v1502 = (1.0 < v1501);
                                                    double v1503;
                                                    if (v1502)
                                                    {
                                                        v1503 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        v1503 = v1501;
                                                    }

                                                    v1504 = v1503;
                                                }
                                                else
                                                {
                                                    v1504 = 0.0;
                                                }

                                                v1506 = 2;
                                                v1507 = v1504;
                                                v1508 = 1.0;
                                                v1509 = false;
                                                v1510 = bool{};
                                                v1511 = bool{};
                                                v1512 = double{};
                                                v1513 = double{};
                                            }
                                            else
                                            {
                                                const double v1505 = (1.0 - state.m_voice.m_core.m_rawOutput);
                                                v1506 = 3;
                                                v1507 = v1505;
                                                v1508 = state.m_voice.m_core.m_rawOutput;
                                                v1509 = true;
                                                v1510 = false;
                                                v1511 = false;
                                                v1512 = v1333;
                                                v1513 = v1335;
                                            }

                                            v1537 = v1506;
                                            v1538 = v1507;
                                            v1539 = v1335;
                                            v1540 = v1508;
                                            v1541 = state.m_voice.m_core.m_idlePhase;
                                            v1542 = false;
                                            v1543 = v1509;
                                            v1544 = v1510;
                                            v1545 = v1511;
                                            v1546 = v1512;
                                            v1547 = v1513;
                                        }
                                        else
                                        {
                                            const bool v1514 = (v1332 == 0);
                                            bool v1515;
                                            if (v1514)
                                            {
                                                v1515 = true;
                                            }
                                            else
                                            {
                                                v1515 = false;
                                            }

                                            bool v1518;
                                            if (v1515)
                                            {
                                                v1518 = true;
                                            }
                                            else
                                            {
                                                const bool v1516 = (v1332 == 5);
                                                bool v1517;
                                                if (v1516)
                                                {
                                                    v1517 = true;
                                                }
                                                else
                                                {
                                                    v1517 = false;
                                                }

                                                v1518 = v1517;
                                            }

                                            const bool v1519 = (state.m_voice.m_core.m_rawOutput <= 0.0);
                                            size_t v1526;
                                            double v1527;
                                            double v1528;
                                            double v1529;
                                            double v1530;
                                            bool v1531;
                                            bool v1532;
                                            bool v1533;
                                            bool v1534;
                                            double v1535;
                                            double v1536;
                                            if (v1519)
                                            {
                                                const bool v1520 = (v1518 == true);
                                                double v1525;
                                                if (v1520)
                                                {
                                                    const double v1521 = (input.m_edgePhase - v1333);
                                                    const bool v1522 = (v1521 < 0.0);
                                                    double v1524;
                                                    if (v1522)
                                                    {
                                                        v1524 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const double v1523 = (input.m_edgePhase - v1333);
                                                        v1524 = v1523;
                                                    }

                                                    v1525 = v1524;
                                                }
                                                else
                                                {
                                                    v1525 = 0.0;
                                                }

                                                v1526 = 0;
                                                v1527 = 0.0;
                                                v1528 = v1335;
                                                v1529 = 0.0;
                                                v1530 = v1525;
                                                v1531 = v1518;
                                                v1532 = false;
                                                v1533 = bool{};
                                                v1534 = bool{};
                                                v1535 = double{};
                                                v1536 = double{};
                                            }
                                            else
                                            {
                                                v1526 = 1;
                                                v1527 = state.m_voice.m_core.m_rawOutput;
                                                v1528 = 0.0;
                                                v1529 = state.m_voice.m_core.m_rawOutput;
                                                v1530 = state.m_voice.m_core.m_idlePhase;
                                                v1531 = false;
                                                v1532 = true;
                                                v1533 = true;
                                                v1534 = v1518;
                                                v1535 = v1333;
                                                v1536 = v1335;
                                            }

                                            v1537 = v1526;
                                            v1538 = v1527;
                                            v1539 = v1528;
                                            v1540 = v1529;
                                            v1541 = v1530;
                                            v1542 = v1531;
                                            v1543 = v1532;
                                            v1544 = v1533;
                                            v1545 = v1534;
                                            v1546 = v1535;
                                            v1547 = v1536;
                                        }

                                        v1548 = v1537;
                                        v1549 = v1538;
                                        v1550 = v1539;
                                        v1551 = v1540;
                                        v1552 = v1541;
                                        v1553 = v1542;
                                        v1554 = v1543;
                                        v1555 = v1544;
                                        v1556 = v1545;
                                        v1557 = v1546;
                                        v1558 = v1547;
                                    }

                                    v1559 = v1548;
                                    v1560 = v1549;
                                    v1561 = v1550;
                                    v1562 = v1551;
                                    v1563 = v1552;
                                    v1564 = v1553;
                                    v1565 = v1554;
                                    v1566 = v1555;
                                    v1567 = v1556;
                                    v1568 = v1557;
                                    v1569 = v1558;
                                }

                                v1570 = v1559;
                                v1571 = v1560;
                                v1572 = v1561;
                                v1573 = v1562;
                                v1574 = v1563;
                                v1575 = v1564;
                                v1576 = v1565;
                                v1577 = v1566;
                                v1578 = v1567;
                                v1579 = v1568;
                                v1580 = v1569;
                            }

                            state.m_voice.m_core.m_stage = v1570;
                            state.m_voice.m_core.m_position = v1571;
                            state.m_voice.m_core.m_startOutput = v1572;
                            state.m_voice.m_core.m_rawOutput = v1573;
                            state.m_voice.m_core.m_holdFactor = v1334;
                            state.m_voice.m_core.m_idlePhase = v1574;
                            state.m_voice.m_core.m_armed = v1575;
                            state.m_voice.m_recovery.m_present = v1576;
                            state.m_voice.m_recovery.m_value.m_toIdle = v1577;
                            state.m_voice.m_recovery.m_value.m_armed = v1578;
                            state.m_voice.m_recovery.m_value.m_anchor = v1579;
                            state.m_voice.m_recovery.m_value.m_startOutput = v1580;
                            const size_t v1581 = state.m_voice.m_core.m_stage;
                            const bool v1593 = (v1581 == 4);
                            bool v1594;
                            if (v1593)
                            {
                                v1594 = true;
                            }
                            else
                            {
                                v1594 = false;
                            }

                            const bool v1595 = (v1594 == true);
                            if (v1595)
                            {
                                const size_t v1596 = state.m_voice.m_core.m_stage;
                                const bool v1602 = state.m_voice.m_core.m_armed;
                                const bool v1608 = (input.m_releaseRequested == true);
                                size_t v1613;
                                bool v1614;
                                if (v1608)
                                {
                                    const bool v1609 = (v1596 == 0);
                                    bool v1610;
                                    if (v1609)
                                    {
                                        v1610 = true;
                                    }
                                    else
                                    {
                                        v1610 = false;
                                    }

                                    const bool v1611 = (v1610 == true);
                                    size_t v1612;
                                    if (v1611)
                                    {
                                        v1612 = 0;
                                    }
                                    else
                                    {
                                        v1612 = 4;
                                    }

                                    v1613 = v1612;
                                    v1614 = false;
                                }
                                else
                                {
                                    v1613 = v1596;
                                    v1614 = v1602;
                                }

                                const bool v1615 = false;
                                const bool v1616 = bool{};
                                const bool v1617 = bool{};
                                const double v1618 = double{};
                                const double v1619 = double{};
                                state.m_voice.m_core.m_stage = v1613;
                                state.m_voice.m_core.m_armed = v1614;
                                state.m_voice.m_recovery.m_present = v1615;
                                state.m_voice.m_recovery.m_value.m_toIdle = v1616;
                                state.m_voice.m_recovery.m_value.m_armed = v1617;
                                state.m_voice.m_recovery.m_value.m_anchor = v1618;
                                state.m_voice.m_recovery.m_value.m_startOutput = v1619;
                                const bool v1620 = (v1613 == 4);
                                bool v1621;
                                if (v1620)
                                {
                                    v1621 = true;
                                }
                                else
                                {
                                    v1621 = false;
                                }

                                const bool v1622 = (v1621 == true);
                                if (v1622)
                                {
                                    const double v1626 = state.m_voice.m_core.m_rawOutput;
                                    const double v1630 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                                    const double v1631 = (input.m_settings.m_decayIncrement * v1630);
                                    const double v1632 = (v1626 - v1631);
                                    const bool v1633 = (v1632 <= 0.0);
                                    if (v1633)
                                    {
                                        const size_t v1634 = 0;
                                        const double v1635 = 0.0;
                                        state.m_voice.m_core.m_stage = v1634;
                                        state.m_voice.m_core.m_rawOutput = v1635;
                                    }
                                    else
                                    {
                                        state.m_voice.m_core.m_rawOutput = v1632;
                                    }

                                }
                                else
                                {
                                }

                            }
                            else
                            {
                                AHDHistoryTravel::Input v1636;
                                v1636.m_input.m_deltaPhase = v1117;
                                v1636.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                                v1636.m_input.m_holdFactor = input.m_holdFactor;
                                v1636.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                                v1636.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                                v1636.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                                v1636.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                                v1636.m_input.m_trigger = false;
                                v1636.m_input.m_releaseRequested = input.m_releaseRequested;
                                v1636.m_phase = input.m_phase;
                                AHDHistoryTravel::Process(state.m_voice, v1636);
                            }

                        }
                        else
                        {
                            const bool v1637 = (input.m_forwardCrossing == true);
                            if (v1637)
                            {
                                state.m_voice.m_core.m_stage = v1094;
                                state.m_voice.m_core.m_position = v1095;
                                state.m_voice.m_core.m_startOutput = v1096;
                                state.m_voice.m_core.m_rawOutput = v1097;
                                state.m_voice.m_core.m_holdFactor = v1098;
                                state.m_voice.m_core.m_idlePhase = v1099;
                                state.m_voice.m_core.m_armed = v1100;
                                state.m_voice.m_recovery.m_present = v1101;
                                state.m_voice.m_recovery.m_value.m_toIdle = v1102;
                                state.m_voice.m_recovery.m_value.m_armed = v1103;
                                state.m_voice.m_recovery.m_value.m_anchor = v1104;
                                state.m_voice.m_recovery.m_value.m_startOutput = v1105;
                                AHDHistoryTravel::Input v1638;
                                v1638.m_input.m_deltaPhase = input.m_deltas.m_deltaPhase;
                                v1638.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                                v1638.m_input.m_holdFactor = input.m_holdFactor;
                                v1638.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                                v1638.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                                v1638.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                                v1638.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                                v1638.m_input.m_trigger = false;
                                v1638.m_input.m_releaseRequested = input.m_releaseRequested;
                                v1638.m_phase = input.m_phase;
                                AHDHistoryTravel::Process(state.m_voice, v1638);
                            }
                            else
                            {
                                AHDHistoryTravel::Input v1639;
                                v1639.m_input.m_deltaPhase = input.m_deltas.m_deltaPhase;
                                v1639.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                                v1639.m_input.m_holdFactor = input.m_holdFactor;
                                v1639.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                                v1639.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                                v1639.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                                v1639.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                                v1639.m_input.m_trigger = false;
                                v1639.m_input.m_releaseRequested = input.m_releaseRequested;
                                v1639.m_phase = input.m_phase;
                                AHDHistoryTravel::Process(state.m_voice, v1639);
                            }

                        }

                    }

                }

            }
            else
            {
                const size_t v1640 = state.m_voice.m_core.m_stage;
                const double v1641 = state.m_voice.m_core.m_position;
                const double v1642 = state.m_voice.m_core.m_startOutput;
                const double v1644 = state.m_voice.m_core.m_holdFactor;
                const double v1645 = state.m_voice.m_core.m_idlePhase;
                const bool v1646 = state.m_voice.m_core.m_armed;
                const bool v1647 = state.m_voice.m_recovery.m_present;
                const bool v1648 = state.m_voice.m_recovery.m_value.m_toIdle;
                const bool v1649 = state.m_voice.m_recovery.m_value.m_armed;
                const double v1650 = state.m_voice.m_recovery.m_value.m_anchor;
                const double v1651 = state.m_voice.m_recovery.m_value.m_startOutput;
                const bool v1652 = !input.m_transportRunning;
                const bool v1653 = (v1652 == true);
                bool v1849;
                size_t v1850;
                double v1851;
                double v1852;
                double v1853;
                if (v1653)
                {
                    const size_t v1654 = 0;
                    state.m_history.m_count = v1654;
                    v1849 = false;
                    v1850 = size_t{};
                    v1851 = double{};
                    v1852 = double{};
                    v1853 = double{};
                }
                else
                {
                    bool v1655;
                    if (input.m_forwardCrossing)
                    {
                        v1655 = true;
                    }
                    else
                    {
                        v1655 = input.m_backwardCrossing;
                    }

                    const bool v1656 = (v1655 == true);
                    bool v1844;
                    size_t v1845;
                    double v1846;
                    double v1847;
                    double v1848;
                    if (v1656)
                    {
                        const size_t v1658 = state.m_history.m_first;
                        const size_t v1659 = state.m_history.m_count;
                        const bool v1660 = (0 < v1659);
                        if (v1660)
                        {
                            const size_t v1661 = (static_cast<size_t>(v1659) - static_cast<size_t>(1));
                            const size_t v1662 = (static_cast<size_t>(v1658) + static_cast<size_t>(v1661));
                            const size_t v1663 = (static_cast<size_t>(v1662) % static_cast<size_t>(32541));
                            const double v1664 = std::get<0>(state.m_history.m_data[v1663]);
                            double v1671;
                            if (input.m_turnaroundPhase.m_present)
                            {
                                const bool v1669 = (input.m_turnaroundPhase.m_value < input.m_edgePhase);
                                double v1670;
                                if (v1669)
                                {
                                    v1670 = input.m_turnaroundPhase.m_value;
                                }
                                else
                                {
                                    v1670 = input.m_edgePhase;
                                }

                                v1671 = v1670;
                            }
                            else
                            {
                                v1671 = input.m_edgePhase;
                            }

                            const bool v1672 = (v1664 <= v1671);
                            if (v1672)
                            {
                            }
                            else
                            {
                                struct loop_v1673_Type
                                {
                                    size_t m_lower;
                                    size_t m_upper;
                                };

                                [[maybe_unused]] loop_v1673_Type loop_v1673;
                                loop_v1673.m_lower = 0;
                                loop_v1673.m_upper = v1659;
                                for (std::size_t v1674 = 0; v1674 < 16; ++v1674)
                                {
                                    const bool v1675 = (loop_v1673.m_lower < loop_v1673.m_upper);
                                    bool v1693;
                                    size_t v1694;
                                    size_t v1695;
                                    if (v1675)
                                    {
                                        const size_t v1676 = (static_cast<size_t>(loop_v1673.m_upper) - static_cast<size_t>(loop_v1673.m_lower));
                                        const size_t v1677 = (static_cast<size_t>(v1676) / static_cast<size_t>(2));
                                        const size_t v1678 = (static_cast<size_t>(loop_v1673.m_lower) + static_cast<size_t>(v1677));
                                        const size_t v1679 = (static_cast<size_t>(v1658) + static_cast<size_t>(v1678));
                                        const size_t v1680 = (static_cast<size_t>(v1679) % static_cast<size_t>(32541));
                                        const double v1681 = std::get<0>(state.m_history.m_data[v1680]);
                                        double v1688;
                                        if (input.m_turnaroundPhase.m_present)
                                        {
                                            const bool v1686 = (input.m_turnaroundPhase.m_value < input.m_edgePhase);
                                            double v1687;
                                            if (v1686)
                                            {
                                                v1687 = input.m_turnaroundPhase.m_value;
                                            }
                                            else
                                            {
                                                v1687 = input.m_edgePhase;
                                            }

                                            v1688 = v1687;
                                        }
                                        else
                                        {
                                            v1688 = input.m_edgePhase;
                                        }

                                        const bool v1689 = (v1681 <= v1688);
                                        size_t v1691;
                                        size_t v1692;
                                        if (v1689)
                                        {
                                            const size_t v1690 = (static_cast<size_t>(v1678) + static_cast<size_t>(1));
                                            v1691 = v1690;
                                            v1692 = loop_v1673.m_upper;
                                        }
                                        else
                                        {
                                            v1691 = loop_v1673.m_lower;
                                            v1692 = v1678;
                                        }

                                        v1693 = false;
                                        v1694 = v1691;
                                        v1695 = v1692;
                                    }
                                    else
                                    {
                                        v1693 = true;
                                        v1694 = loop_v1673.m_lower;
                                        v1695 = loop_v1673.m_upper;
                                    }

                                    loop_v1673.m_lower = v1694;
                                    loop_v1673.m_upper = v1695;
                                    if (v1693)
                                    {
                                        break;
                                    }
                                }

                                const size_t v1696 = loop_v1673.m_lower;
                                state.m_history.m_count = v1696;
                            }

                        }
                        else
                        {
                        }

                        const size_t v1698 = state.m_history.m_first;
                        const size_t v1699 = state.m_history.m_count;
                        const bool v1700 = (input.m_forwardCrossing == true);
                        bool v1805;
                        size_t v1806;
                        double v1807;
                        double v1808;
                        double v1809;
                        if (v1700)
                        {
                            const bool v1701 = (0 < v1699);
                            bool v1712;
                            if (v1701)
                            {
                                const size_t v1702 = (static_cast<size_t>(v1699) - static_cast<size_t>(1));
                                const size_t v1703 = (static_cast<size_t>(v1698) + static_cast<size_t>(v1702));
                                const size_t v1704 = (static_cast<size_t>(v1703) % static_cast<size_t>(32541));
                                const double v1705 = std::get<0>(state.m_history.m_data[v1704]);
                                const bool v1710 = (input.m_edgePhase <= v1705);
                                bool v1711;
                                if (v1710)
                                {
                                    v1711 = true;
                                }
                                else
                                {
                                    v1711 = false;
                                }

                                v1712 = v1711;
                            }
                            else
                            {
                                v1712 = false;
                            }

                            const size_t v1714 = state.m_history.m_first;
                            const size_t v1715 = state.m_history.m_count;
                            const bool v1716 = (v1715 == 32541);
                            bool v1717;
                            if (v1716)
                            {
                                v1717 = true;
                            }
                            else
                            {
                                v1717 = false;
                            }

                            const bool v1718 = (v1712 == true);
                            size_t v1728;
                            if (v1718)
                            {
                                const bool v1719 = (0 < v1715);
                                size_t v1723;
                                if (v1719)
                                {
                                    const size_t v1720 = (static_cast<size_t>(v1715) - static_cast<size_t>(1));
                                    const size_t v1721 = (static_cast<size_t>(v1714) + static_cast<size_t>(v1720));
                                    const size_t v1722 = (static_cast<size_t>(v1721) % static_cast<size_t>(32541));
                                    v1723 = v1722;
                                }
                                else
                                {
                                    v1723 = v1714;
                                }

                                v1728 = v1723;
                            }
                            else
                            {
                                const bool v1724 = (v1715 < 32541);
                                size_t v1727;
                                if (v1724)
                                {
                                    const size_t v1725 = (static_cast<size_t>(v1714) + static_cast<size_t>(v1715));
                                    const size_t v1726 = (static_cast<size_t>(v1725) % static_cast<size_t>(32541));
                                    v1727 = v1726;
                                }
                                else
                                {
                                    v1727 = v1714;
                                }

                                v1728 = v1727;
                            }

                            size_t v1750;
                            double v1751;
                            double v1752;
                            if (v1647)
                            {
                                const bool v1729 = (v1648 == true);
                                size_t v1732;
                                if (v1729)
                                {
                                    const bool v1730 = (v1649 == true);
                                    size_t v1731;
                                    if (v1730)
                                    {
                                        v1731 = 5;
                                    }
                                    else
                                    {
                                        v1731 = 8;
                                    }

                                    v1732 = v1731;
                                }
                                else
                                {
                                    v1732 = 6;
                                }

                                v1750 = v1732;
                                v1751 = v1650;
                                v1752 = v1651;
                            }
                            else
                            {
                                const bool v1733 = (v1640 == 0);
                                bool v1734;
                                if (v1733)
                                {
                                    v1734 = true;
                                }
                                else
                                {
                                    v1734 = false;
                                }

                                const bool v1735 = (v1734 == true);
                                size_t v1748;
                                double v1749;
                                if (v1735)
                                {
                                    const bool v1736 = (v1646 == true);
                                    size_t v1738;
                                    double v1739;
                                    if (v1736)
                                    {
                                        const double v1737 = (input.m_edgePhase - v1645);
                                        v1738 = 0;
                                        v1739 = v1737;
                                    }
                                    else
                                    {
                                        v1738 = 7;
                                        v1739 = 0.0;
                                    }

                                    v1748 = v1738;
                                    v1749 = v1739;
                                }
                                else
                                {
                                    const bool v1740 = (v1640 == 2);
                                    bool v1741;
                                    if (v1740)
                                    {
                                        v1741 = true;
                                    }
                                    else
                                    {
                                        v1741 = false;
                                    }

                                    const bool v1742 = (v1741 == true);
                                    size_t v1746;
                                    double v1747;
                                    if (v1742)
                                    {
                                        const double v1743 = (input.m_settings.m_holdLoops * v1644);
                                        const double v1744 = (v1641 * v1743);
                                        const double v1745 = (input.m_edgePhase - v1744);
                                        v1746 = 2;
                                        v1747 = v1745;
                                    }
                                    else
                                    {
                                        v1746 = v1640;
                                        v1747 = 0.0;
                                    }

                                    v1748 = v1746;
                                    v1749 = v1747;
                                }

                                v1750 = v1748;
                                v1751 = v1749;
                                v1752 = v1642;
                            }

                            const double v1753 = input.m_edgePhase;
                            std::get<0>(state.m_history.m_data[v1728]) = v1753;
                            std::get<1>(state.m_history.m_data[v1728]) = v1750;
                            std::get<2>(state.m_history.m_data[v1728]) = v1751;
                            std::get<3>(state.m_history.m_data[v1728]) = v1644;
                            std::get<4>(state.m_history.m_data[v1728]) = v1752;
                            const bool v1754 = !v1712;
                            const bool v1755 = (v1754 == true);
                            if (v1755)
                            {
                                const bool v1756 = (v1717 == true);
                                if (v1756)
                                {
                                    const size_t v1757 = (static_cast<size_t>(v1714) + static_cast<size_t>(1));
                                    const size_t v1758 = (static_cast<size_t>(v1757) % static_cast<size_t>(32541));
                                    state.m_history.m_first = v1758;
                                }
                                else
                                {
                                    const bool v1759 = (v1715 < 32541);
                                    if (v1759)
                                    {
                                        const size_t v1760 = (static_cast<size_t>(v1715) + static_cast<size_t>(1));
                                        state.m_history.m_count = v1760;
                                    }
                                    else
                                    {
                                    }

                                }

                            }
                            else
                            {
                            }

                            v1805 = false;
                            v1806 = size_t{};
                            v1807 = double{};
                            v1808 = double{};
                            v1809 = double{};
                        }
                        else
                        {
                            const bool v1761 = (input.m_reverseTrigger == true);
                            bool v1800;
                            size_t v1801;
                            double v1802;
                            double v1803;
                            double v1804;
                            if (v1761)
                            {
                                const bool v1762 = (0 < v1699);
                                bool v1795;
                                size_t v1796;
                                double v1797;
                                double v1798;
                                double v1799;
                                if (v1762)
                                {
                                    const size_t v1763 = (static_cast<size_t>(v1699) - static_cast<size_t>(1));
                                    const size_t v1764 = (static_cast<size_t>(v1698) + static_cast<size_t>(v1763));
                                    const size_t v1765 = (static_cast<size_t>(v1764) % static_cast<size_t>(32541));
                                    const size_t v1767 = std::get<1>(state.m_history.m_data[v1765]);
                                    const size_t v1771 = (static_cast<size_t>(v1699) - static_cast<size_t>(1));
                                    const size_t v1772 = (static_cast<size_t>(v1698) + static_cast<size_t>(v1771));
                                    const size_t v1773 = (static_cast<size_t>(v1772) % static_cast<size_t>(32541));
                                    const double v1776 = std::get<2>(state.m_history.m_data[v1773]);
                                    const size_t v1779 = (static_cast<size_t>(v1699) - static_cast<size_t>(1));
                                    const size_t v1780 = (static_cast<size_t>(v1698) + static_cast<size_t>(v1779));
                                    const size_t v1781 = (static_cast<size_t>(v1780) % static_cast<size_t>(32541));
                                    const double v1785 = std::get<3>(state.m_history.m_data[v1781]);
                                    const size_t v1787 = (static_cast<size_t>(v1699) - static_cast<size_t>(1));
                                    const size_t v1788 = (static_cast<size_t>(v1698) + static_cast<size_t>(v1787));
                                    const size_t v1789 = (static_cast<size_t>(v1788) % static_cast<size_t>(32541));
                                    const double v1794 = std::get<4>(state.m_history.m_data[v1789]);
                                    v1795 = true;
                                    v1796 = v1767;
                                    v1797 = v1776;
                                    v1798 = v1785;
                                    v1799 = v1794;
                                }
                                else
                                {
                                    v1795 = false;
                                    v1796 = size_t{};
                                    v1797 = double{};
                                    v1798 = double{};
                                    v1799 = double{};
                                }

                                v1800 = v1795;
                                v1801 = v1796;
                                v1802 = v1797;
                                v1803 = v1798;
                                v1804 = v1799;
                            }
                            else
                            {
                                v1800 = false;
                                v1801 = size_t{};
                                v1802 = double{};
                                v1803 = double{};
                                v1804 = double{};
                            }

                            v1805 = v1800;
                            v1806 = v1801;
                            v1807 = v1802;
                            v1808 = v1803;
                            v1809 = v1804;
                        }

                        v1844 = v1805;
                        v1845 = v1806;
                        v1846 = v1807;
                        v1847 = v1808;
                        v1848 = v1809;
                    }
                    else
                    {
                        if (input.m_turnaroundPhase.m_present)
                        {
                            const size_t v1811 = state.m_history.m_first;
                            const size_t v1812 = state.m_history.m_count;
                            const bool v1813 = (0 < v1812);
                            if (v1813)
                            {
                                const size_t v1814 = (static_cast<size_t>(v1812) - static_cast<size_t>(1));
                                const size_t v1815 = (static_cast<size_t>(v1811) + static_cast<size_t>(v1814));
                                const size_t v1816 = (static_cast<size_t>(v1815) % static_cast<size_t>(32541));
                                const double v1817 = std::get<0>(state.m_history.m_data[v1816]);
                                const bool v1822 = (v1817 <= input.m_turnaroundPhase.m_value);
                                if (v1822)
                                {
                                }
                                else
                                {
                                    struct loop_v1823_Type
                                    {
                                        size_t m_lower;
                                        size_t m_upper;
                                    };

                                    [[maybe_unused]] loop_v1823_Type loop_v1823;
                                    loop_v1823.m_lower = 0;
                                    loop_v1823.m_upper = v1812;
                                    for (std::size_t v1824 = 0; v1824 < 16; ++v1824)
                                    {
                                        const bool v1825 = (loop_v1823.m_lower < loop_v1823.m_upper);
                                        bool v1840;
                                        size_t v1841;
                                        size_t v1842;
                                        if (v1825)
                                        {
                                            const size_t v1826 = (static_cast<size_t>(loop_v1823.m_upper) - static_cast<size_t>(loop_v1823.m_lower));
                                            const size_t v1827 = (static_cast<size_t>(v1826) / static_cast<size_t>(2));
                                            const size_t v1828 = (static_cast<size_t>(loop_v1823.m_lower) + static_cast<size_t>(v1827));
                                            const size_t v1829 = (static_cast<size_t>(v1811) + static_cast<size_t>(v1828));
                                            const size_t v1830 = (static_cast<size_t>(v1829) % static_cast<size_t>(32541));
                                            const double v1831 = std::get<0>(state.m_history.m_data[v1830]);
                                            const bool v1836 = (v1831 <= input.m_turnaroundPhase.m_value);
                                            size_t v1838;
                                            size_t v1839;
                                            if (v1836)
                                            {
                                                const size_t v1837 = (static_cast<size_t>(v1828) + static_cast<size_t>(1));
                                                v1838 = v1837;
                                                v1839 = loop_v1823.m_upper;
                                            }
                                            else
                                            {
                                                v1838 = loop_v1823.m_lower;
                                                v1839 = v1828;
                                            }

                                            v1840 = false;
                                            v1841 = v1838;
                                            v1842 = v1839;
                                        }
                                        else
                                        {
                                            v1840 = true;
                                            v1841 = loop_v1823.m_lower;
                                            v1842 = loop_v1823.m_upper;
                                        }

                                        loop_v1823.m_lower = v1841;
                                        loop_v1823.m_upper = v1842;
                                        if (v1840)
                                        {
                                            break;
                                        }
                                    }

                                    const size_t v1843 = loop_v1823.m_lower;
                                    state.m_history.m_count = v1843;
                                }

                            }
                            else
                            {
                            }

                        }
                        else
                        {
                        }

                        v1844 = false;
                        v1845 = size_t{};
                        v1846 = double{};
                        v1847 = double{};
                        v1848 = double{};
                    }

                    v1849 = v1844;
                    v1850 = v1845;
                    v1851 = v1846;
                    v1852 = v1847;
                    v1853 = v1848;
                }

                bool v1854;
                if (input.m_transportRunning)
                {
                    v1854 = input.m_trigger;
                }
                else
                {
                    v1854 = false;
                }

                const bool v1855 = (v1854 == true);
                if (v1855)
                {
                    const bool v1856 = !input.m_forwardCrossing;
                    const bool v1857 = (v1856 == true);
                    if (v1857)
                    {
                        AHDHistoryTravel::Input v1858;
                        v1858.m_input.m_deltaPhase = v1119;
                        v1858.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                        v1858.m_input.m_holdFactor = input.m_holdFactor;
                        v1858.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                        v1858.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                        v1858.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                        v1858.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                        v1858.m_input.m_trigger = false;
                        v1858.m_input.m_releaseRequested = input.m_releaseRequested;
                        v1858.m_phase = v1118;
                        AHDHistoryTravel::Process(state.m_voice, v1858);
                        const double v1862 = state.m_voice.m_core.m_rawOutput;
                        const float v1871 = static_cast<float>(v1862);
                        const double v1872 = static_cast<double>(v1871);
                        const size_t v1873 = 1;
                        const double v1874 = input.m_holdFactor;
                        const bool v1875 = false;
                        const bool v1876 = false;
                        const bool v1877 = bool{};
                        const bool v1878 = bool{};
                        const double v1879 = double{};
                        const double v1880 = double{};
                        state.m_voice.m_core.m_stage = v1873;
                        state.m_voice.m_core.m_position = v1872;
                        state.m_voice.m_core.m_startOutput = v1872;
                        state.m_voice.m_core.m_holdFactor = v1874;
                        state.m_voice.m_core.m_armed = v1875;
                        state.m_voice.m_recovery.m_present = v1876;
                        state.m_voice.m_recovery.m_value.m_toIdle = v1877;
                        state.m_voice.m_recovery.m_value.m_armed = v1878;
                        state.m_voice.m_recovery.m_value.m_anchor = v1879;
                        state.m_voice.m_recovery.m_value.m_startOutput = v1880;
                        AHDHistoryTravel::Input v1881;
                        v1881.m_input.m_deltaPhase = v1117;
                        v1881.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                        v1881.m_input.m_holdFactor = input.m_holdFactor;
                        v1881.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                        v1881.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                        v1881.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                        v1881.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                        v1881.m_input.m_trigger = false;
                        v1881.m_input.m_releaseRequested = input.m_releaseRequested;
                        v1881.m_phase = input.m_phase;
                        AHDHistoryTravel::Process(state.m_voice, v1881);
                    }
                    else
                    {
                        const double v1885 = state.m_voice.m_core.m_rawOutput;
                        const float v1894 = static_cast<float>(v1885);
                        const double v1895 = static_cast<double>(v1894);
                        const size_t v1896 = 1;
                        const double v1897 = input.m_holdFactor;
                        const bool v1898 = false;
                        const bool v1899 = false;
                        const bool v1900 = bool{};
                        const bool v1901 = bool{};
                        const double v1902 = double{};
                        const double v1903 = double{};
                        state.m_voice.m_core.m_stage = v1896;
                        state.m_voice.m_core.m_position = v1895;
                        state.m_voice.m_core.m_startOutput = v1895;
                        state.m_voice.m_core.m_holdFactor = v1897;
                        state.m_voice.m_core.m_armed = v1898;
                        state.m_voice.m_recovery.m_present = v1899;
                        state.m_voice.m_recovery.m_value.m_toIdle = v1900;
                        state.m_voice.m_recovery.m_value.m_armed = v1901;
                        state.m_voice.m_recovery.m_value.m_anchor = v1902;
                        state.m_voice.m_recovery.m_value.m_startOutput = v1903;
                        AHDHistoryTravel::Input v1904;
                        v1904.m_input.m_deltaPhase = v1117;
                        v1904.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                        v1904.m_input.m_holdFactor = input.m_holdFactor;
                        v1904.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                        v1904.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                        v1904.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                        v1904.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                        v1904.m_input.m_trigger = false;
                        v1904.m_input.m_releaseRequested = input.m_releaseRequested;
                        v1904.m_phase = input.m_phase;
                        AHDHistoryTravel::Process(state.m_voice, v1904);
                    }

                }
                else
                {
                    bool v1909;
                    if (input.m_releaseRequested)
                    {
                        v1909 = true;
                    }
                    else
                    {
                        const bool v1905 = !v1849;
                        bool v1908;
                        if (v1905)
                        {
                            const bool v1906 = (v1094 == 4);
                            bool v1907;
                            if (v1906)
                            {
                                v1907 = true;
                            }
                            else
                            {
                                v1907 = false;
                            }

                            v1908 = v1907;
                        }
                        else
                        {
                            v1908 = false;
                        }

                        v1909 = v1908;
                    }

                    const bool v1910 = (v1909 == true);
                    if (v1910)
                    {
                        const bool v1911 = (input.m_forwardCrossing == true);
                        if (v1911)
                        {
                            state.m_voice.m_core.m_stage = v1094;
                            state.m_voice.m_core.m_position = v1095;
                            state.m_voice.m_core.m_startOutput = v1096;
                            state.m_voice.m_core.m_rawOutput = v1097;
                            state.m_voice.m_core.m_holdFactor = v1098;
                            state.m_voice.m_core.m_idlePhase = v1099;
                            state.m_voice.m_core.m_armed = v1100;
                            state.m_voice.m_recovery.m_present = v1101;
                            state.m_voice.m_recovery.m_value.m_toIdle = v1102;
                            state.m_voice.m_recovery.m_value.m_armed = v1103;
                            state.m_voice.m_recovery.m_value.m_anchor = v1104;
                            state.m_voice.m_recovery.m_value.m_startOutput = v1105;
                            const size_t v1912 = state.m_voice.m_core.m_stage;
                            const bool v1918 = state.m_voice.m_core.m_armed;
                            const bool v1924 = (input.m_releaseRequested == true);
                            size_t v1929;
                            bool v1930;
                            if (v1924)
                            {
                                const bool v1925 = (v1912 == 0);
                                bool v1926;
                                if (v1925)
                                {
                                    v1926 = true;
                                }
                                else
                                {
                                    v1926 = false;
                                }

                                const bool v1927 = (v1926 == true);
                                size_t v1928;
                                if (v1927)
                                {
                                    v1928 = 0;
                                }
                                else
                                {
                                    v1928 = 4;
                                }

                                v1929 = v1928;
                                v1930 = false;
                            }
                            else
                            {
                                v1929 = v1912;
                                v1930 = v1918;
                            }

                            const bool v1931 = false;
                            const bool v1932 = bool{};
                            const bool v1933 = bool{};
                            const double v1934 = double{};
                            const double v1935 = double{};
                            state.m_voice.m_core.m_stage = v1929;
                            state.m_voice.m_core.m_armed = v1930;
                            state.m_voice.m_recovery.m_present = v1931;
                            state.m_voice.m_recovery.m_value.m_toIdle = v1932;
                            state.m_voice.m_recovery.m_value.m_armed = v1933;
                            state.m_voice.m_recovery.m_value.m_anchor = v1934;
                            state.m_voice.m_recovery.m_value.m_startOutput = v1935;
                            const bool v1936 = (v1929 == 4);
                            bool v1937;
                            if (v1936)
                            {
                                v1937 = true;
                            }
                            else
                            {
                                v1937 = false;
                            }

                            const bool v1938 = (v1937 == true);
                            if (v1938)
                            {
                                const double v1942 = state.m_voice.m_core.m_rawOutput;
                                const double v1946 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                                const double v1947 = (input.m_settings.m_decayIncrement * v1946);
                                const double v1948 = (v1942 - v1947);
                                const bool v1949 = (v1948 <= 0.0);
                                if (v1949)
                                {
                                    const size_t v1950 = 0;
                                    const double v1951 = 0.0;
                                    state.m_voice.m_core.m_stage = v1950;
                                    state.m_voice.m_core.m_rawOutput = v1951;
                                }
                                else
                                {
                                    state.m_voice.m_core.m_rawOutput = v1948;
                                }

                            }
                            else
                            {
                            }

                        }
                        else
                        {
                            const size_t v1952 = state.m_voice.m_core.m_stage;
                            const bool v1958 = state.m_voice.m_core.m_armed;
                            const bool v1964 = (input.m_releaseRequested == true);
                            size_t v1969;
                            bool v1970;
                            if (v1964)
                            {
                                const bool v1965 = (v1952 == 0);
                                bool v1966;
                                if (v1965)
                                {
                                    v1966 = true;
                                }
                                else
                                {
                                    v1966 = false;
                                }

                                const bool v1967 = (v1966 == true);
                                size_t v1968;
                                if (v1967)
                                {
                                    v1968 = 0;
                                }
                                else
                                {
                                    v1968 = 4;
                                }

                                v1969 = v1968;
                                v1970 = false;
                            }
                            else
                            {
                                v1969 = v1952;
                                v1970 = v1958;
                            }

                            const bool v1971 = false;
                            const bool v1972 = bool{};
                            const bool v1973 = bool{};
                            const double v1974 = double{};
                            const double v1975 = double{};
                            state.m_voice.m_core.m_stage = v1969;
                            state.m_voice.m_core.m_armed = v1970;
                            state.m_voice.m_recovery.m_present = v1971;
                            state.m_voice.m_recovery.m_value.m_toIdle = v1972;
                            state.m_voice.m_recovery.m_value.m_armed = v1973;
                            state.m_voice.m_recovery.m_value.m_anchor = v1974;
                            state.m_voice.m_recovery.m_value.m_startOutput = v1975;
                            const bool v1976 = (v1969 == 4);
                            bool v1977;
                            if (v1976)
                            {
                                v1977 = true;
                            }
                            else
                            {
                                v1977 = false;
                            }

                            const bool v1978 = (v1977 == true);
                            if (v1978)
                            {
                                const double v1982 = state.m_voice.m_core.m_rawOutput;
                                const double v1986 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                                const double v1987 = (input.m_settings.m_decayIncrement * v1986);
                                const double v1988 = (v1982 - v1987);
                                const bool v1989 = (v1988 <= 0.0);
                                if (v1989)
                                {
                                    const size_t v1990 = 0;
                                    const double v1991 = 0.0;
                                    state.m_voice.m_core.m_stage = v1990;
                                    state.m_voice.m_core.m_rawOutput = v1991;
                                }
                                else
                                {
                                    state.m_voice.m_core.m_rawOutput = v1988;
                                }

                            }
                            else
                            {
                            }

                        }

                    }
                    else
                    {
                        if (v1849)
                        {
                            AHDHistoryTravel::Input v1992;
                            v1992.m_input.m_deltaPhase = v1119;
                            v1992.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                            v1992.m_input.m_holdFactor = input.m_holdFactor;
                            v1992.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                            v1992.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                            v1992.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                            v1992.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                            v1992.m_input.m_trigger = false;
                            v1992.m_input.m_releaseRequested = input.m_releaseRequested;
                            v1992.m_phase = v1118;
                            AHDHistoryTravel::Process(state.m_voice, v1992);
                            const bool v1993 = (v1850 == 1);
                            bool v1994;
                            if (v1993)
                            {
                                v1994 = true;
                            }
                            else
                            {
                                v1994 = false;
                            }

                            const bool v1995 = (v1994 == true);
                            size_t v2088;
                            double v2089;
                            double v2090;
                            double v2091;
                            double v2092;
                            bool v2093;
                            bool v2094;
                            bool v2095;
                            bool v2096;
                            double v2097;
                            double v2098;
                            if (v1995)
                            {
                                const bool v1996 = (state.m_voice.m_core.m_rawOutput < v1853);
                                double v1997;
                                if (v1996)
                                {
                                    v1997 = state.m_voice.m_core.m_rawOutput;
                                }
                                else
                                {
                                    v1997 = v1853;
                                }

                                v2088 = 1;
                                v2089 = state.m_voice.m_core.m_rawOutput;
                                v2090 = v1997;
                                v2091 = state.m_voice.m_core.m_rawOutput;
                                v2092 = state.m_voice.m_core.m_idlePhase;
                                v2093 = false;
                                v2094 = false;
                                v2095 = bool{};
                                v2096 = bool{};
                                v2097 = double{};
                                v2098 = double{};
                            }
                            else
                            {
                                const bool v1998 = (v1850 == 3);
                                bool v1999;
                                if (v1998)
                                {
                                    v1999 = true;
                                }
                                else
                                {
                                    v1999 = false;
                                }

                                const bool v2000 = (v1999 == true);
                                size_t v2077;
                                double v2078;
                                double v2079;
                                double v2080;
                                double v2081;
                                bool v2082;
                                bool v2083;
                                bool v2084;
                                bool v2085;
                                double v2086;
                                double v2087;
                                if (v2000)
                                {
                                    const double v2001 = (1.0 - state.m_voice.m_core.m_rawOutput);
                                    v2077 = 3;
                                    v2078 = v2001;
                                    v2079 = v1853;
                                    v2080 = state.m_voice.m_core.m_rawOutput;
                                    v2081 = state.m_voice.m_core.m_idlePhase;
                                    v2082 = false;
                                    v2083 = false;
                                    v2084 = bool{};
                                    v2085 = bool{};
                                    v2086 = double{};
                                    v2087 = double{};
                                }
                                else
                                {
                                    const bool v2002 = (v1850 == 4);
                                    bool v2003;
                                    if (v2002)
                                    {
                                        v2003 = true;
                                    }
                                    else
                                    {
                                        v2003 = false;
                                    }

                                    const bool v2004 = (v2003 == true);
                                    size_t v2066;
                                    double v2067;
                                    double v2068;
                                    double v2069;
                                    double v2070;
                                    bool v2071;
                                    bool v2072;
                                    bool v2073;
                                    bool v2074;
                                    double v2075;
                                    double v2076;
                                    if (v2004)
                                    {
                                        v2066 = 4;
                                        v2067 = state.m_voice.m_core.m_position;
                                        v2068 = v1853;
                                        v2069 = state.m_voice.m_core.m_rawOutput;
                                        v2070 = state.m_voice.m_core.m_idlePhase;
                                        v2071 = false;
                                        v2072 = false;
                                        v2073 = bool{};
                                        v2074 = bool{};
                                        v2075 = double{};
                                        v2076 = double{};
                                    }
                                    else
                                    {
                                        const bool v2005 = (v1850 == 2);
                                        bool v2006;
                                        if (v2005)
                                        {
                                            v2006 = true;
                                        }
                                        else
                                        {
                                            v2006 = false;
                                        }

                                        bool v2009;
                                        if (v2006)
                                        {
                                            v2009 = true;
                                        }
                                        else
                                        {
                                            const bool v2007 = (v1850 == 6);
                                            bool v2008;
                                            if (v2007)
                                            {
                                                v2008 = true;
                                            }
                                            else
                                            {
                                                v2008 = false;
                                            }

                                            v2009 = v2008;
                                        }

                                        const bool v2010 = (v2009 == true);
                                        size_t v2055;
                                        double v2056;
                                        double v2057;
                                        double v2058;
                                        double v2059;
                                        bool v2060;
                                        bool v2061;
                                        bool v2062;
                                        bool v2063;
                                        double v2064;
                                        double v2065;
                                        if (v2010)
                                        {
                                            const bool v2011 = (1.0 <= state.m_voice.m_core.m_rawOutput);
                                            size_t v2024;
                                            double v2025;
                                            double v2026;
                                            bool v2027;
                                            bool v2028;
                                            bool v2029;
                                            double v2030;
                                            double v2031;
                                            if (v2011)
                                            {
                                                const double v2012 = (input.m_settings.m_holdLoops * v1852);
                                                const bool v2013 = (0.0 < v2012);
                                                double v2022;
                                                if (v2013)
                                                {
                                                    const double v2014 = (input.m_edgePhase - v1851);
                                                    const double v2015 = (v2014 / v2012);
                                                    const bool v2016 = (v2015 < 0.0);
                                                    double v2019;
                                                    if (v2016)
                                                    {
                                                        v2019 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const double v2017 = (input.m_edgePhase - v1851);
                                                        const double v2018 = (v2017 / v2012);
                                                        v2019 = v2018;
                                                    }

                                                    const bool v2020 = (1.0 < v2019);
                                                    double v2021;
                                                    if (v2020)
                                                    {
                                                        v2021 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        v2021 = v2019;
                                                    }

                                                    v2022 = v2021;
                                                }
                                                else
                                                {
                                                    v2022 = 0.0;
                                                }

                                                v2024 = 2;
                                                v2025 = v2022;
                                                v2026 = 1.0;
                                                v2027 = false;
                                                v2028 = bool{};
                                                v2029 = bool{};
                                                v2030 = double{};
                                                v2031 = double{};
                                            }
                                            else
                                            {
                                                const double v2023 = (1.0 - state.m_voice.m_core.m_rawOutput);
                                                v2024 = 3;
                                                v2025 = v2023;
                                                v2026 = state.m_voice.m_core.m_rawOutput;
                                                v2027 = true;
                                                v2028 = false;
                                                v2029 = false;
                                                v2030 = v1851;
                                                v2031 = v1853;
                                            }

                                            v2055 = v2024;
                                            v2056 = v2025;
                                            v2057 = v1853;
                                            v2058 = v2026;
                                            v2059 = state.m_voice.m_core.m_idlePhase;
                                            v2060 = false;
                                            v2061 = v2027;
                                            v2062 = v2028;
                                            v2063 = v2029;
                                            v2064 = v2030;
                                            v2065 = v2031;
                                        }
                                        else
                                        {
                                            const bool v2032 = (v1850 == 0);
                                            bool v2033;
                                            if (v2032)
                                            {
                                                v2033 = true;
                                            }
                                            else
                                            {
                                                v2033 = false;
                                            }

                                            bool v2036;
                                            if (v2033)
                                            {
                                                v2036 = true;
                                            }
                                            else
                                            {
                                                const bool v2034 = (v1850 == 5);
                                                bool v2035;
                                                if (v2034)
                                                {
                                                    v2035 = true;
                                                }
                                                else
                                                {
                                                    v2035 = false;
                                                }

                                                v2036 = v2035;
                                            }

                                            const bool v2037 = (state.m_voice.m_core.m_rawOutput <= 0.0);
                                            size_t v2044;
                                            double v2045;
                                            double v2046;
                                            double v2047;
                                            double v2048;
                                            bool v2049;
                                            bool v2050;
                                            bool v2051;
                                            bool v2052;
                                            double v2053;
                                            double v2054;
                                            if (v2037)
                                            {
                                                const bool v2038 = (v2036 == true);
                                                double v2043;
                                                if (v2038)
                                                {
                                                    const double v2039 = (input.m_edgePhase - v1851);
                                                    const bool v2040 = (v2039 < 0.0);
                                                    double v2042;
                                                    if (v2040)
                                                    {
                                                        v2042 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        const double v2041 = (input.m_edgePhase - v1851);
                                                        v2042 = v2041;
                                                    }

                                                    v2043 = v2042;
                                                }
                                                else
                                                {
                                                    v2043 = 0.0;
                                                }

                                                v2044 = 0;
                                                v2045 = 0.0;
                                                v2046 = v1853;
                                                v2047 = 0.0;
                                                v2048 = v2043;
                                                v2049 = v2036;
                                                v2050 = false;
                                                v2051 = bool{};
                                                v2052 = bool{};
                                                v2053 = double{};
                                                v2054 = double{};
                                            }
                                            else
                                            {
                                                v2044 = 1;
                                                v2045 = state.m_voice.m_core.m_rawOutput;
                                                v2046 = 0.0;
                                                v2047 = state.m_voice.m_core.m_rawOutput;
                                                v2048 = state.m_voice.m_core.m_idlePhase;
                                                v2049 = false;
                                                v2050 = true;
                                                v2051 = true;
                                                v2052 = v2036;
                                                v2053 = v1851;
                                                v2054 = v1853;
                                            }

                                            v2055 = v2044;
                                            v2056 = v2045;
                                            v2057 = v2046;
                                            v2058 = v2047;
                                            v2059 = v2048;
                                            v2060 = v2049;
                                            v2061 = v2050;
                                            v2062 = v2051;
                                            v2063 = v2052;
                                            v2064 = v2053;
                                            v2065 = v2054;
                                        }

                                        v2066 = v2055;
                                        v2067 = v2056;
                                        v2068 = v2057;
                                        v2069 = v2058;
                                        v2070 = v2059;
                                        v2071 = v2060;
                                        v2072 = v2061;
                                        v2073 = v2062;
                                        v2074 = v2063;
                                        v2075 = v2064;
                                        v2076 = v2065;
                                    }

                                    v2077 = v2066;
                                    v2078 = v2067;
                                    v2079 = v2068;
                                    v2080 = v2069;
                                    v2081 = v2070;
                                    v2082 = v2071;
                                    v2083 = v2072;
                                    v2084 = v2073;
                                    v2085 = v2074;
                                    v2086 = v2075;
                                    v2087 = v2076;
                                }

                                v2088 = v2077;
                                v2089 = v2078;
                                v2090 = v2079;
                                v2091 = v2080;
                                v2092 = v2081;
                                v2093 = v2082;
                                v2094 = v2083;
                                v2095 = v2084;
                                v2096 = v2085;
                                v2097 = v2086;
                                v2098 = v2087;
                            }

                            state.m_voice.m_core.m_stage = v2088;
                            state.m_voice.m_core.m_position = v2089;
                            state.m_voice.m_core.m_startOutput = v2090;
                            state.m_voice.m_core.m_rawOutput = v2091;
                            state.m_voice.m_core.m_holdFactor = v1852;
                            state.m_voice.m_core.m_idlePhase = v2092;
                            state.m_voice.m_core.m_armed = v2093;
                            state.m_voice.m_recovery.m_present = v2094;
                            state.m_voice.m_recovery.m_value.m_toIdle = v2095;
                            state.m_voice.m_recovery.m_value.m_armed = v2096;
                            state.m_voice.m_recovery.m_value.m_anchor = v2097;
                            state.m_voice.m_recovery.m_value.m_startOutput = v2098;
                            const size_t v2099 = state.m_voice.m_core.m_stage;
                            const bool v2111 = (v2099 == 4);
                            bool v2112;
                            if (v2111)
                            {
                                v2112 = true;
                            }
                            else
                            {
                                v2112 = false;
                            }

                            const bool v2113 = (v2112 == true);
                            if (v2113)
                            {
                                const size_t v2114 = state.m_voice.m_core.m_stage;
                                const bool v2120 = state.m_voice.m_core.m_armed;
                                const bool v2126 = (input.m_releaseRequested == true);
                                size_t v2131;
                                bool v2132;
                                if (v2126)
                                {
                                    const bool v2127 = (v2114 == 0);
                                    bool v2128;
                                    if (v2127)
                                    {
                                        v2128 = true;
                                    }
                                    else
                                    {
                                        v2128 = false;
                                    }

                                    const bool v2129 = (v2128 == true);
                                    size_t v2130;
                                    if (v2129)
                                    {
                                        v2130 = 0;
                                    }
                                    else
                                    {
                                        v2130 = 4;
                                    }

                                    v2131 = v2130;
                                    v2132 = false;
                                }
                                else
                                {
                                    v2131 = v2114;
                                    v2132 = v2120;
                                }

                                const bool v2133 = false;
                                const bool v2134 = bool{};
                                const bool v2135 = bool{};
                                const double v2136 = double{};
                                const double v2137 = double{};
                                state.m_voice.m_core.m_stage = v2131;
                                state.m_voice.m_core.m_armed = v2132;
                                state.m_voice.m_recovery.m_present = v2133;
                                state.m_voice.m_recovery.m_value.m_toIdle = v2134;
                                state.m_voice.m_recovery.m_value.m_armed = v2135;
                                state.m_voice.m_recovery.m_value.m_anchor = v2136;
                                state.m_voice.m_recovery.m_value.m_startOutput = v2137;
                                const bool v2138 = (v2131 == 4);
                                bool v2139;
                                if (v2138)
                                {
                                    v2139 = true;
                                }
                                else
                                {
                                    v2139 = false;
                                }

                                const bool v2140 = (v2139 == true);
                                if (v2140)
                                {
                                    const double v2144 = state.m_voice.m_core.m_rawOutput;
                                    const double v2148 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                                    const double v2149 = (input.m_settings.m_decayIncrement * v2148);
                                    const double v2150 = (v2144 - v2149);
                                    const bool v2151 = (v2150 <= 0.0);
                                    if (v2151)
                                    {
                                        const size_t v2152 = 0;
                                        const double v2153 = 0.0;
                                        state.m_voice.m_core.m_stage = v2152;
                                        state.m_voice.m_core.m_rawOutput = v2153;
                                    }
                                    else
                                    {
                                        state.m_voice.m_core.m_rawOutput = v2150;
                                    }

                                }
                                else
                                {
                                }

                            }
                            else
                            {
                                AHDHistoryTravel::Input v2154;
                                v2154.m_input.m_deltaPhase = v1117;
                                v2154.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                                v2154.m_input.m_holdFactor = input.m_holdFactor;
                                v2154.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                                v2154.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                                v2154.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                                v2154.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                                v2154.m_input.m_trigger = false;
                                v2154.m_input.m_releaseRequested = input.m_releaseRequested;
                                v2154.m_phase = input.m_phase;
                                AHDHistoryTravel::Process(state.m_voice, v2154);
                            }

                        }
                        else
                        {
                            const bool v2155 = (input.m_forwardCrossing == true);
                            if (v2155)
                            {
                                state.m_voice.m_core.m_stage = v1094;
                                state.m_voice.m_core.m_position = v1095;
                                state.m_voice.m_core.m_startOutput = v1096;
                                state.m_voice.m_core.m_rawOutput = v1097;
                                state.m_voice.m_core.m_holdFactor = v1098;
                                state.m_voice.m_core.m_idlePhase = v1099;
                                state.m_voice.m_core.m_armed = v1100;
                                state.m_voice.m_recovery.m_present = v1101;
                                state.m_voice.m_recovery.m_value.m_toIdle = v1102;
                                state.m_voice.m_recovery.m_value.m_armed = v1103;
                                state.m_voice.m_recovery.m_value.m_anchor = v1104;
                                state.m_voice.m_recovery.m_value.m_startOutput = v1105;
                                AHDHistoryTravel::Input v2156;
                                v2156.m_input.m_deltaPhase = input.m_deltas.m_deltaPhase;
                                v2156.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                                v2156.m_input.m_holdFactor = input.m_holdFactor;
                                v2156.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                                v2156.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                                v2156.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                                v2156.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                                v2156.m_input.m_trigger = false;
                                v2156.m_input.m_releaseRequested = input.m_releaseRequested;
                                v2156.m_phase = input.m_phase;
                                AHDHistoryTravel::Process(state.m_voice, v2156);
                            }
                            else
                            {
                                AHDHistoryTravel::Input v2157;
                                v2157.m_input.m_deltaPhase = input.m_deltas.m_deltaPhase;
                                v2157.m_input.m_releaseDelta = input.m_deltas.m_releaseDelta;
                                v2157.m_input.m_holdFactor = input.m_holdFactor;
                                v2157.m_input.m_attackIncrement = input.m_settings.m_attackIncrement;
                                v2157.m_input.m_holdLoops = input.m_settings.m_holdLoops;
                                v2157.m_input.m_decayIncrement = input.m_settings.m_decayIncrement;
                                v2157.m_input.m_releaseFactor = input.m_settings.m_releaseFactor;
                                v2157.m_input.m_trigger = false;
                                v2157.m_input.m_releaseRequested = input.m_releaseRequested;
                                v2157.m_phase = input.m_phase;
                                AHDHistoryTravel::Process(state.m_voice, v2157);
                            }

                        }

                    }

                }

            }

            const size_t v2158 = state.m_voice.m_core.m_stage;
            const double v2161 = state.m_voice.m_core.m_rawOutput;
            const bool v2170 = (v2158 == 0);
            bool v2171;
            if (v2170)
            {
                v2171 = true;
            }
            else
            {
                v2171 = false;
            }

            const bool v2172 = (v2158 == 4);
            bool v2173;
            if (v2172)
            {
                v2173 = true;
            }
            else
            {
                v2173 = false;
            }

            v2174 = v2161;
            v2175 = v2171;
            v2176 = v2173;
        }

        Output output;
        output.m_level = v2174;
        output.m_idle = v2175;
        output.m_releasing = v2176;
        return output;
    }

};
