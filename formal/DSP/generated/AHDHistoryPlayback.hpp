#pragma once

// Generated from DSP.AHD.Playback.processFloat. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "AHDHistoryEvents.hpp"
struct AHDHistoryPlayback
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            struct
            {
                size_t m_stage;
                double m_position;
                double m_startOutput;
                double m_rawOutput;
                double m_holdFactor;
                double m_idlePhase;
                bool m_armed;
            } m_core;

            struct
            {
                bool m_present;
                struct
                {
                    bool m_toIdle;
                    bool m_armed;
                    double m_anchor;
                    double m_startOutput;
                } m_value;

            } m_recovery{};

        } m_voice;

        struct
        {
            std::array<std::tuple<double, size_t, double, double, double>, 32541> m_data;
            size_t m_first;
            size_t m_count;
        } m_history;

    };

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

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const size_t v0 = state.m_voice.m_core.m_stage;
        const bool v7 = state.m_voice.m_recovery.m_present;
        bool v13;
        if (input.m_transportRunning)
        {
            const bool v12 = !input.m_started;
            v13 = v12;
        }
        else
        {
            v13 = false;
        }

        bool v15;
        if (v13)
        {
            const bool v14 = !input.m_forwardCrossing;
            v15 = v14;
        }
        else
        {
            v15 = false;
        }

        bool v17;
        if (v15)
        {
            const bool v16 = !input.m_backwardCrossing;
            v17 = v16;
        }
        else
        {
            v17 = false;
        }

        bool v19;
        if (v17)
        {
            const bool v18 = !input.m_trigger;
            v19 = v18;
        }
        else
        {
            v19 = false;
        }

        bool v21;
        if (v19)
        {
            const bool v20 = !input.m_releaseRequested;
            v21 = v20;
        }
        else
        {
            v21 = false;
        }

        bool v25;
        if (v21)
        {
            const bool v22 = (v0 == 4);
            bool v23;
            if (v22)
            {
                v23 = true;
            }
            else
            {
                v23 = false;
            }

            const bool v24 = !v23;
            v25 = v24;
        }
        else
        {
            v25 = false;
        }

        bool v27;
        if (v25)
        {
            const bool v26 = !v7;
            v27 = v26;
        }
        else
        {
            v27 = false;
        }

        bool v29;
        if (v27)
        {
            const bool v28 = !input.m_turnaroundPhase.m_present;
            v29 = v28;
        }
        else
        {
            v29 = false;
        }

        const bool v30 = (v29 == true);
        double v288;
        bool v289;
        bool v290;
        if (v30)
        {
            const size_t v31 = state.m_voice.m_core.m_stage;
            const double v35 = state.m_voice.m_core.m_holdFactor;
            const double v36 = state.m_voice.m_core.m_idlePhase;
            const bool v37 = state.m_voice.m_core.m_armed;
            const bool v38 = (v31 == 0);
            bool v39;
            if (v38)
            {
                v39 = true;
            }
            else
            {
                v39 = false;
            }

            bool v41;
            if (v39)
            {
                const bool v40 = !v37;
                v41 = v40;
            }
            else
            {
                v41 = false;
            }

            const bool v42 = (v41 == true);
            if (v42)
            {
            }
            else
            {
                const bool v43 = (v31 == 0);
                bool v44;
                if (v43)
                {
                    v44 = true;
                }
                else
                {
                    v44 = false;
                }

                const bool v45 = (v44 == true);
                if (v45)
                {
                    const double v46 = (v36 + input.m_deltas.m_deltaPhase);
                    const bool v47 = (v46 < 0.0);
                    if (v47)
                    {
                        const size_t v48 = 3;
                        const double v49 = 1.0;
                        const double v50 = 0.0;
                        const bool v51 = false;
                        state.m_voice.m_core.m_stage = v48;
                        state.m_voice.m_core.m_position = v49;
                        state.m_voice.m_core.m_rawOutput = v50;
                        state.m_voice.m_core.m_armed = v51;
                        [[maybe_unused]] double loop_v52;
                        loop_v52 = v46;
                        for (std::size_t v53 = 0; v53 < 3; ++v53)
                        {
                            const bool v54 = (loop_v52 <= 0.0);
                            bool v55;
                            if (v54)
                            {
                                v55 = true;
                            }
                            else
                            {
                                v55 = false;
                            }

                            bool v58;
                            if (v55)
                            {
                                const bool v56 = (0.0 <= loop_v52);
                                bool v57;
                                if (v56)
                                {
                                    v57 = true;
                                }
                                else
                                {
                                    v57 = false;
                                }

                                v58 = v57;
                            }
                            else
                            {
                                v58 = false;
                            }

                            const bool v59 = (v58 == true);
                            bool v144;
                            double v145;
                            if (v59)
                            {
                                v144 = true;
                                v145 = 0.0;
                            }
                            else
                            {
                                const size_t v60 = state.m_voice.m_core.m_stage;
                                const double v61 = state.m_voice.m_core.m_position;
                                const double v62 = state.m_voice.m_core.m_startOutput;
                                const bool v67 = (0.0 < loop_v52);
                                bool v68;
                                if (v67)
                                {
                                    v68 = true;
                                }
                                else
                                {
                                    v68 = false;
                                }

                                const double v69 = (input.m_settings.m_holdLoops * v35);
                                const bool v70 = (v60 == 2);
                                bool v71;
                                if (v70)
                                {
                                    v71 = true;
                                }
                                else
                                {
                                    v71 = false;
                                }

                                bool v74;
                                if (v71)
                                {
                                    const bool v72 = (v69 <= 0.0);
                                    bool v73;
                                    if (v72)
                                    {
                                        v73 = true;
                                    }
                                    else
                                    {
                                        v73 = false;
                                    }

                                    v74 = v73;
                                }
                                else
                                {
                                    v74 = false;
                                }

                                const bool v75 = (v74 == true);
                                bool v142;
                                double v143;
                                if (v75)
                                {
                                    const bool v76 = (v68 == true);
                                    size_t v77;
                                    if (v76)
                                    {
                                        v77 = 3;
                                    }
                                    else
                                    {
                                        v77 = 1;
                                    }

                                    const bool v78 = (v68 == true);
                                    double v79;
                                    if (v78)
                                    {
                                        v79 = 0.0;
                                    }
                                    else
                                    {
                                        v79 = 1.0;
                                    }

                                    state.m_voice.m_core.m_stage = v77;
                                    state.m_voice.m_core.m_position = v79;
                                    v142 = false;
                                    v143 = loop_v52;
                                }
                                else
                                {
                                    const bool v80 = (v60 == 1);
                                    bool v81;
                                    if (v80)
                                    {
                                        v81 = true;
                                    }
                                    else
                                    {
                                        v81 = false;
                                    }

                                    const bool v82 = (v81 == true);
                                    double v88;
                                    if (v82)
                                    {
                                        v88 = input.m_settings.m_attackIncrement;
                                    }
                                    else
                                    {
                                        const bool v83 = (v60 == 2);
                                        bool v84;
                                        if (v83)
                                        {
                                            v84 = true;
                                        }
                                        else
                                        {
                                            v84 = false;
                                        }

                                        const bool v85 = (v84 == true);
                                        double v87;
                                        if (v85)
                                        {
                                            const double v86 = (1.0 / v69);
                                            v87 = v86;
                                        }
                                        else
                                        {
                                            v87 = input.m_settings.m_decayIncrement;
                                        }

                                        v88 = v87;
                                    }

                                    const bool v89 = (v88 <= 0.0);
                                    bool v140;
                                    double v141;
                                    if (v89)
                                    {
                                        v140 = true;
                                        v141 = 0.0;
                                    }
                                    else
                                    {
                                        const double v90 = (loop_v52 * v88);
                                        const double v91 = (v61 + v90);
                                        const bool v92 = !v68;
                                        bool v95;
                                        if (v92)
                                        {
                                            const bool v93 = (v60 == 1);
                                            bool v94;
                                            if (v93)
                                            {
                                                v94 = true;
                                            }
                                            else
                                            {
                                                v94 = false;
                                            }

                                            v95 = v94;
                                        }
                                        else
                                        {
                                            v95 = false;
                                        }

                                        const bool v96 = (v95 == true);
                                        bool v138;
                                        double v139;
                                        if (v96)
                                        {
                                            const bool v97 = (v91 < v62);
                                            bool v98;
                                            if (v97)
                                            {
                                                v98 = true;
                                            }
                                            else
                                            {
                                                v98 = false;
                                            }

                                            const bool v99 = (v98 == true);
                                            if (v99)
                                            {
                                                state.m_voice.m_core.m_position = v62;
                                            }
                                            else
                                            {
                                                state.m_voice.m_core.m_position = v91;
                                            }

                                            v138 = true;
                                            v139 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v100 = (v68 == true);
                                            bool v105;
                                            if (v100)
                                            {
                                                const bool v101 = (v91 < 1.0);
                                                bool v102;
                                                if (v101)
                                                {
                                                    v102 = true;
                                                }
                                                else
                                                {
                                                    v102 = false;
                                                }

                                                v105 = v102;
                                            }
                                            else
                                            {
                                                const bool v103 = (0.0 < v91);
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

                                            const bool v106 = (v105 == true);
                                            bool v136;
                                            double v137;
                                            if (v106)
                                            {
                                                state.m_voice.m_core.m_position = v91;
                                                v136 = true;
                                                v137 = 0.0;
                                            }
                                            else
                                            {
                                                const bool v107 = (v68 == true);
                                                double v108;
                                                if (v107)
                                                {
                                                    v108 = 1.0;
                                                }
                                                else
                                                {
                                                    v108 = 0.0;
                                                }

                                                const double v109 = (v108 - v61);
                                                const double v110 = (v109 / v88);
                                                const double v111 = (loop_v52 - v110);
                                                const bool v112 = (v68 == true);
                                                double v117;
                                                if (v112)
                                                {
                                                    const bool v113 = (v111 < 0.0);
                                                    double v114;
                                                    if (v113)
                                                    {
                                                        v114 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v114 = v111;
                                                    }

                                                    v117 = v114;
                                                }
                                                else
                                                {
                                                    const bool v115 = (0.0 < v111);
                                                    double v116;
                                                    if (v115)
                                                    {
                                                        v116 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v116 = v111;
                                                    }

                                                    v117 = v116;
                                                }

                                                bool v120;
                                                if (v68)
                                                {
                                                    const bool v118 = (v60 == 3);
                                                    bool v119;
                                                    if (v118)
                                                    {
                                                        v119 = true;
                                                    }
                                                    else
                                                    {
                                                        v119 = false;
                                                    }

                                                    v120 = v119;
                                                }
                                                else
                                                {
                                                    v120 = false;
                                                }

                                                const bool v121 = (v120 == true);
                                                bool v134;
                                                double v135;
                                                if (v121)
                                                {
                                                    const size_t v122 = 0;
                                                    const double v123 = 0.0;
                                                    const double v124 = 0.0;
                                                    const bool v125 = true;
                                                    state.m_voice.m_core.m_stage = v122;
                                                    state.m_voice.m_core.m_position = v123;
                                                    state.m_voice.m_core.m_rawOutput = v124;
                                                    state.m_voice.m_core.m_idlePhase = v117;
                                                    state.m_voice.m_core.m_armed = v125;
                                                    v134 = true;
                                                    v135 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v126 = (v60 == 2);
                                                    bool v127;
                                                    if (v126)
                                                    {
                                                        v127 = true;
                                                    }
                                                    else
                                                    {
                                                        v127 = false;
                                                    }

                                                    const bool v128 = (v127 == true);
                                                    size_t v131;
                                                    if (v128)
                                                    {
                                                        const bool v129 = (v68 == true);
                                                        size_t v130;
                                                        if (v129)
                                                        {
                                                            v130 = 3;
                                                        }
                                                        else
                                                        {
                                                            v130 = 1;
                                                        }

                                                        v131 = v130;
                                                    }
                                                    else
                                                    {
                                                        v131 = 2;
                                                    }

                                                    const bool v132 = (v68 == true);
                                                    double v133;
                                                    if (v132)
                                                    {
                                                        v133 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v133 = 1.0;
                                                    }

                                                    state.m_voice.m_core.m_stage = v131;
                                                    state.m_voice.m_core.m_position = v133;
                                                    v134 = false;
                                                    v135 = v117;
                                                }

                                                v136 = v134;
                                                v137 = v135;
                                            }

                                            v138 = v136;
                                            v139 = v137;
                                        }

                                        v140 = v138;
                                        v141 = v139;
                                    }

                                    v142 = v140;
                                    v143 = v141;
                                }

                                v144 = v142;
                                v145 = v143;
                            }

                            loop_v52 = v145;
                            if (v144)
                            {
                                break;
                            }
                        }

                        const bool v146 = (state.m_voice.m_core.m_stage == 1);
                        bool v147;
                        if (v146)
                        {
                            v147 = true;
                        }
                        else
                        {
                            v147 = false;
                        }

                        const bool v148 = (v147 == true);
                        double v158;
                        if (v148)
                        {
                            v158 = state.m_voice.m_core.m_position;
                        }
                        else
                        {
                            const bool v149 = (state.m_voice.m_core.m_stage == 2);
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
                            double v157;
                            if (v151)
                            {
                                v157 = 1.0;
                            }
                            else
                            {
                                const bool v152 = (state.m_voice.m_core.m_stage == 3);
                                bool v153;
                                if (v152)
                                {
                                    v153 = true;
                                }
                                else
                                {
                                    v153 = false;
                                }

                                const bool v154 = (v153 == true);
                                double v156;
                                if (v154)
                                {
                                    const double v155 = (1.0 - state.m_voice.m_core.m_position);
                                    v156 = v155;
                                }
                                else
                                {
                                    v156 = 0.0;
                                }

                                v157 = v156;
                            }

                            v158 = v157;
                        }

                        const float v159 = static_cast<float>(v158);
                        const double v160 = static_cast<double>(v159);
                        state.m_voice.m_core.m_rawOutput = v160;
                    }
                    else
                    {
                        state.m_voice.m_core.m_idlePhase = v46;
                    }

                }
                else
                {
                    [[maybe_unused]] double loop_v161;
                    loop_v161 = input.m_deltas.m_deltaPhase;
                    for (std::size_t v162 = 0; v162 < 3; ++v162)
                    {
                        const bool v163 = (loop_v161 <= 0.0);
                        bool v164;
                        if (v163)
                        {
                            v164 = true;
                        }
                        else
                        {
                            v164 = false;
                        }

                        bool v167;
                        if (v164)
                        {
                            const bool v165 = (0.0 <= loop_v161);
                            bool v166;
                            if (v165)
                            {
                                v166 = true;
                            }
                            else
                            {
                                v166 = false;
                            }

                            v167 = v166;
                        }
                        else
                        {
                            v167 = false;
                        }

                        const bool v168 = (v167 == true);
                        bool v253;
                        double v254;
                        if (v168)
                        {
                            v253 = true;
                            v254 = 0.0;
                        }
                        else
                        {
                            const size_t v169 = state.m_voice.m_core.m_stage;
                            const double v170 = state.m_voice.m_core.m_position;
                            const double v171 = state.m_voice.m_core.m_startOutput;
                            const bool v176 = (0.0 < loop_v161);
                            bool v177;
                            if (v176)
                            {
                                v177 = true;
                            }
                            else
                            {
                                v177 = false;
                            }

                            const double v178 = (input.m_settings.m_holdLoops * v35);
                            const bool v179 = (v169 == 2);
                            bool v180;
                            if (v179)
                            {
                                v180 = true;
                            }
                            else
                            {
                                v180 = false;
                            }

                            bool v183;
                            if (v180)
                            {
                                const bool v181 = (v178 <= 0.0);
                                bool v182;
                                if (v181)
                                {
                                    v182 = true;
                                }
                                else
                                {
                                    v182 = false;
                                }

                                v183 = v182;
                            }
                            else
                            {
                                v183 = false;
                            }

                            const bool v184 = (v183 == true);
                            bool v251;
                            double v252;
                            if (v184)
                            {
                                const bool v185 = (v177 == true);
                                size_t v186;
                                if (v185)
                                {
                                    v186 = 3;
                                }
                                else
                                {
                                    v186 = 1;
                                }

                                const bool v187 = (v177 == true);
                                double v188;
                                if (v187)
                                {
                                    v188 = 0.0;
                                }
                                else
                                {
                                    v188 = 1.0;
                                }

                                state.m_voice.m_core.m_stage = v186;
                                state.m_voice.m_core.m_position = v188;
                                v251 = false;
                                v252 = loop_v161;
                            }
                            else
                            {
                                const bool v189 = (v169 == 1);
                                bool v190;
                                if (v189)
                                {
                                    v190 = true;
                                }
                                else
                                {
                                    v190 = false;
                                }

                                const bool v191 = (v190 == true);
                                double v197;
                                if (v191)
                                {
                                    v197 = input.m_settings.m_attackIncrement;
                                }
                                else
                                {
                                    const bool v192 = (v169 == 2);
                                    bool v193;
                                    if (v192)
                                    {
                                        v193 = true;
                                    }
                                    else
                                    {
                                        v193 = false;
                                    }

                                    const bool v194 = (v193 == true);
                                    double v196;
                                    if (v194)
                                    {
                                        const double v195 = (1.0 / v178);
                                        v196 = v195;
                                    }
                                    else
                                    {
                                        v196 = input.m_settings.m_decayIncrement;
                                    }

                                    v197 = v196;
                                }

                                const bool v198 = (v197 <= 0.0);
                                bool v249;
                                double v250;
                                if (v198)
                                {
                                    v249 = true;
                                    v250 = 0.0;
                                }
                                else
                                {
                                    const double v199 = (loop_v161 * v197);
                                    const double v200 = (v170 + v199);
                                    const bool v201 = !v177;
                                    bool v204;
                                    if (v201)
                                    {
                                        const bool v202 = (v169 == 1);
                                        bool v203;
                                        if (v202)
                                        {
                                            v203 = true;
                                        }
                                        else
                                        {
                                            v203 = false;
                                        }

                                        v204 = v203;
                                    }
                                    else
                                    {
                                        v204 = false;
                                    }

                                    const bool v205 = (v204 == true);
                                    bool v247;
                                    double v248;
                                    if (v205)
                                    {
                                        const bool v206 = (v200 < v171);
                                        bool v207;
                                        if (v206)
                                        {
                                            v207 = true;
                                        }
                                        else
                                        {
                                            v207 = false;
                                        }

                                        const bool v208 = (v207 == true);
                                        if (v208)
                                        {
                                            state.m_voice.m_core.m_position = v171;
                                        }
                                        else
                                        {
                                            state.m_voice.m_core.m_position = v200;
                                        }

                                        v247 = true;
                                        v248 = 0.0;
                                    }
                                    else
                                    {
                                        const bool v209 = (v177 == true);
                                        bool v214;
                                        if (v209)
                                        {
                                            const bool v210 = (v200 < 1.0);
                                            bool v211;
                                            if (v210)
                                            {
                                                v211 = true;
                                            }
                                            else
                                            {
                                                v211 = false;
                                            }

                                            v214 = v211;
                                        }
                                        else
                                        {
                                            const bool v212 = (0.0 < v200);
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

                                        const bool v215 = (v214 == true);
                                        bool v245;
                                        double v246;
                                        if (v215)
                                        {
                                            state.m_voice.m_core.m_position = v200;
                                            v245 = true;
                                            v246 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v216 = (v177 == true);
                                            double v217;
                                            if (v216)
                                            {
                                                v217 = 1.0;
                                            }
                                            else
                                            {
                                                v217 = 0.0;
                                            }

                                            const double v218 = (v217 - v170);
                                            const double v219 = (v218 / v197);
                                            const double v220 = (loop_v161 - v219);
                                            const bool v221 = (v177 == true);
                                            double v226;
                                            if (v221)
                                            {
                                                const bool v222 = (v220 < 0.0);
                                                double v223;
                                                if (v222)
                                                {
                                                    v223 = 0.0;
                                                }
                                                else
                                                {
                                                    v223 = v220;
                                                }

                                                v226 = v223;
                                            }
                                            else
                                            {
                                                const bool v224 = (0.0 < v220);
                                                double v225;
                                                if (v224)
                                                {
                                                    v225 = 0.0;
                                                }
                                                else
                                                {
                                                    v225 = v220;
                                                }

                                                v226 = v225;
                                            }

                                            bool v229;
                                            if (v177)
                                            {
                                                const bool v227 = (v169 == 3);
                                                bool v228;
                                                if (v227)
                                                {
                                                    v228 = true;
                                                }
                                                else
                                                {
                                                    v228 = false;
                                                }

                                                v229 = v228;
                                            }
                                            else
                                            {
                                                v229 = false;
                                            }

                                            const bool v230 = (v229 == true);
                                            bool v243;
                                            double v244;
                                            if (v230)
                                            {
                                                const size_t v231 = 0;
                                                const double v232 = 0.0;
                                                const double v233 = 0.0;
                                                const bool v234 = true;
                                                state.m_voice.m_core.m_stage = v231;
                                                state.m_voice.m_core.m_position = v232;
                                                state.m_voice.m_core.m_rawOutput = v233;
                                                state.m_voice.m_core.m_idlePhase = v226;
                                                state.m_voice.m_core.m_armed = v234;
                                                v243 = true;
                                                v244 = 0.0;
                                            }
                                            else
                                            {
                                                const bool v235 = (v169 == 2);
                                                bool v236;
                                                if (v235)
                                                {
                                                    v236 = true;
                                                }
                                                else
                                                {
                                                    v236 = false;
                                                }

                                                const bool v237 = (v236 == true);
                                                size_t v240;
                                                if (v237)
                                                {
                                                    const bool v238 = (v177 == true);
                                                    size_t v239;
                                                    if (v238)
                                                    {
                                                        v239 = 3;
                                                    }
                                                    else
                                                    {
                                                        v239 = 1;
                                                    }

                                                    v240 = v239;
                                                }
                                                else
                                                {
                                                    v240 = 2;
                                                }

                                                const bool v241 = (v177 == true);
                                                double v242;
                                                if (v241)
                                                {
                                                    v242 = 0.0;
                                                }
                                                else
                                                {
                                                    v242 = 1.0;
                                                }

                                                state.m_voice.m_core.m_stage = v240;
                                                state.m_voice.m_core.m_position = v242;
                                                v243 = false;
                                                v244 = v226;
                                            }

                                            v245 = v243;
                                            v246 = v244;
                                        }

                                        v247 = v245;
                                        v248 = v246;
                                    }

                                    v249 = v247;
                                    v250 = v248;
                                }

                                v251 = v249;
                                v252 = v250;
                            }

                            v253 = v251;
                            v254 = v252;
                        }

                        loop_v161 = v254;
                        if (v253)
                        {
                            break;
                        }
                    }

                    const bool v255 = (state.m_voice.m_core.m_stage == 1);
                    bool v256;
                    if (v255)
                    {
                        v256 = true;
                    }
                    else
                    {
                        v256 = false;
                    }

                    const bool v257 = (v256 == true);
                    double v267;
                    if (v257)
                    {
                        v267 = state.m_voice.m_core.m_position;
                    }
                    else
                    {
                        const bool v258 = (state.m_voice.m_core.m_stage == 2);
                        bool v259;
                        if (v258)
                        {
                            v259 = true;
                        }
                        else
                        {
                            v259 = false;
                        }

                        const bool v260 = (v259 == true);
                        double v266;
                        if (v260)
                        {
                            v266 = 1.0;
                        }
                        else
                        {
                            const bool v261 = (state.m_voice.m_core.m_stage == 3);
                            bool v262;
                            if (v261)
                            {
                                v262 = true;
                            }
                            else
                            {
                                v262 = false;
                            }

                            const bool v263 = (v262 == true);
                            double v265;
                            if (v263)
                            {
                                const double v264 = (1.0 - state.m_voice.m_core.m_position);
                                v265 = v264;
                            }
                            else
                            {
                                v265 = 0.0;
                            }

                            v266 = v265;
                        }

                        v267 = v266;
                    }

                    const float v268 = static_cast<float>(v267);
                    const double v269 = static_cast<double>(v268);
                    state.m_voice.m_core.m_rawOutput = v269;
                }

            }

            const size_t v270 = state.m_voice.m_core.m_stage;
            const double v273 = state.m_voice.m_core.m_rawOutput;
            const bool v282 = (v270 == 0);
            bool v283;
            if (v282)
            {
                v283 = true;
            }
            else
            {
                v283 = false;
            }

            const bool v284 = (v270 == 4);
            bool v285;
            if (v284)
            {
                v285 = true;
            }
            else
            {
                v285 = false;
            }

            v288 = v273;
            v289 = v283;
            v290 = v285;
        }
        else
        {
            AHDHistoryEvents::Input v286;
            v286.m_settings.m_attackIncrement = input.m_settings.m_attackIncrement;
            v286.m_settings.m_holdLoops = input.m_settings.m_holdLoops;
            v286.m_settings.m_decayIncrement = input.m_settings.m_decayIncrement;
            v286.m_settings.m_releaseFactor = input.m_settings.m_releaseFactor;
            v286.m_deltas.m_deltaPhase = input.m_deltas.m_deltaPhase;
            v286.m_deltas.m_releaseDelta = input.m_deltas.m_releaseDelta;
            v286.m_holdFactor = input.m_holdFactor;
            v286.m_forwardCrossing = input.m_forwardCrossing;
            v286.m_backwardCrossing = input.m_backwardCrossing;
            v286.m_trigger = input.m_trigger;
            v286.m_reverseTrigger = input.m_reverseTrigger;
            v286.m_releaseRequested = input.m_releaseRequested;
            v286.m_subsampleTrigger = input.m_subsampleTrigger;
            v286.m_edgePhase = input.m_edgePhase;
            v286.m_phase = input.m_phase;
            v286.m_transportRunning = input.m_transportRunning;
            v286.m_started = input.m_started;
            v286.m_turnaroundPhase.m_present = input.m_turnaroundPhase.m_present;
            v286.m_turnaroundPhase.m_value = input.m_turnaroundPhase.m_value;
            [[maybe_unused]] const auto v287 = AHDHistoryEvents::Process(state, v286);
            v288 = v287.m_level;
            v289 = v287.m_idle;
            v290 = v287.m_releasing;
        }

        Output output;
        output.m_level = v288;
        output.m_idle = v289;
        output.m_releasing = v290;
        return output;
    }

};
