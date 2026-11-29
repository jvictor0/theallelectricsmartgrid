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
struct AHDHistoryPlayback
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            struct
            {
                size_t m_mode;
                double m_coordinate;
                double m_targetEntry;
            } m_envelope;

            double m_holdFactor;
            struct
            {
                bool m_present;
                struct
                {
                    double m_attackIncrement;
                    double m_decayIncrement;
                    double m_attackEnd;
                    double m_holdEnd;
                    double m_decayEnd;
                } m_value;

            } m_lastCurve{};

            struct
            {
                bool m_present;
                double m_value;
            } m_lowestPhase{};

        } m_voice;

        struct
        {
            std::array<std::tuple<double, size_t, double, double>, 32541> m_data;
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
        const bool v0 = (input.m_started == true);
        double v2406;
        bool v2407;
        bool v2408;
        if (v0)
        {
            const size_t v1 = 0;
            state.m_history.m_count = v1;
            const size_t v2 = state.m_voice.m_envelope.m_mode;
            const double v3 = state.m_voice.m_envelope.m_coordinate;
            const double v4 = state.m_voice.m_envelope.m_targetEntry;
            const double v5 = state.m_voice.m_holdFactor;
            const bool v6 = state.m_voice.m_lastCurve.m_present;
            const double v7 = state.m_voice.m_lastCurve.m_value.m_attackIncrement;
            const double v8 = state.m_voice.m_lastCurve.m_value.m_decayIncrement;
            const double v9 = state.m_voice.m_lastCurve.m_value.m_attackEnd;
            const double v10 = state.m_voice.m_lastCurve.m_value.m_holdEnd;
            const double v11 = state.m_voice.m_lastCurve.m_value.m_decayEnd;
            const bool v12 = state.m_voice.m_lowestPhase.m_present;
            const double v13 = state.m_voice.m_lowestPhase.m_value;
            const bool v14 = (input.m_started == true);
            size_t v15;
            double v16;
            double v17;
            double v18;
            bool v19;
            double v20;
            double v21;
            double v22;
            double v23;
            double v24;
            bool v25;
            double v26;
            if (v14)
            {
                v15 = 0;
                v16 = 0.0;
                v17 = 0.0;
                v18 = 1.0;
                v19 = false;
                v20 = double{};
                v21 = double{};
                v22 = double{};
                v23 = double{};
                v24 = double{};
                v25 = false;
                v26 = double{};
            }
            else
            {
                v15 = v2;
                v16 = v3;
                v17 = v4;
                v18 = v5;
                v19 = v6;
                v20 = v7;
                v21 = v8;
                v22 = v9;
                v23 = v10;
                v24 = v11;
                v25 = v12;
                v26 = v13;
            }

            const double v27 = (1.0 / input.m_settings.m_attackIncrement);
            const double v28 = (input.m_settings.m_holdLoops * v18);
            const bool v29 = (0.0 < v28);
            double v30;
            if (v29)
            {
                v30 = v28;
            }
            else
            {
                v30 = 0.0;
            }

            const double v31 = (v27 + v30);
            const double v32 = (1.0 / input.m_settings.m_decayIncrement);
            const double v33 = (v31 + v32);
            double v110;
            if (v19)
            {
                const bool v34 = (v15 == 1);
                bool v35;
                if (v34)
                {
                    v35 = true;
                }
                else
                {
                    v35 = false;
                }

                bool v38;
                if (v35)
                {
                    v38 = true;
                }
                else
                {
                    const bool v36 = (v15 == 3);
                    bool v37;
                    if (v36)
                    {
                        v37 = true;
                    }
                    else
                    {
                        v37 = false;
                    }

                    v38 = v37;
                }

                bool v41;
                if (v38)
                {
                    v41 = true;
                }
                else
                {
                    const bool v39 = (v15 == 4);
                    bool v40;
                    if (v39)
                    {
                        v40 = true;
                    }
                    else
                    {
                        v40 = false;
                    }

                    v41 = v40;
                }

                bool v44;
                if (v41)
                {
                    v44 = true;
                }
                else
                {
                    const bool v42 = (v15 == 5);
                    bool v43;
                    if (v42)
                    {
                        v43 = true;
                    }
                    else
                    {
                        v43 = false;
                    }

                    v44 = v43;
                }

                const bool v45 = !v44;
                const bool v46 = (v45 == true);
                double v109;
                if (v46)
                {
                    v109 = v16;
                }
                else
                {
                    const bool v47 = (v16 <= v22);
                    double v108;
                    if (v47)
                    {
                        const bool v48 = (v22 <= v27);
                        bool v49;
                        if (v48)
                        {
                            v49 = true;
                        }
                        else
                        {
                            v49 = false;
                        }

                        bool v52;
                        if (v49)
                        {
                            const bool v50 = (v27 <= v22);
                            bool v51;
                            if (v50)
                            {
                                v51 = true;
                            }
                            else
                            {
                                v51 = false;
                            }

                            v52 = v51;
                        }
                        else
                        {
                            v52 = false;
                        }

                        const bool v53 = (v52 == true);
                        double v56;
                        if (v53)
                        {
                            v56 = v16;
                        }
                        else
                        {
                            const double v54 = (v16 * v20);
                            const double v55 = (v54 / input.m_settings.m_attackIncrement);
                            v56 = v55;
                        }

                        v108 = v56;
                    }
                    else
                    {
                        const bool v57 = (v16 <= v23);
                        double v107;
                        if (v57)
                        {
                            const double v58 = (v23 - v22);
                            const double v59 = (v31 - v27);
                            const bool v60 = (v58 <= 0.0);
                            double v78;
                            if (v60)
                            {
                                v78 = v31;
                            }
                            else
                            {
                                const bool v61 = (v22 <= v27);
                                bool v62;
                                if (v61)
                                {
                                    v62 = true;
                                }
                                else
                                {
                                    v62 = false;
                                }

                                bool v65;
                                if (v62)
                                {
                                    const bool v63 = (v27 <= v22);
                                    bool v64;
                                    if (v63)
                                    {
                                        v64 = true;
                                    }
                                    else
                                    {
                                        v64 = false;
                                    }

                                    v65 = v64;
                                }
                                else
                                {
                                    v65 = false;
                                }

                                bool v68;
                                if (v65)
                                {
                                    const bool v66 = (v58 <= v59);
                                    bool v67;
                                    if (v66)
                                    {
                                        v67 = true;
                                    }
                                    else
                                    {
                                        v67 = false;
                                    }

                                    v68 = v67;
                                }
                                else
                                {
                                    v68 = false;
                                }

                                bool v71;
                                if (v68)
                                {
                                    const bool v69 = (v59 <= v58);
                                    bool v70;
                                    if (v69)
                                    {
                                        v70 = true;
                                    }
                                    else
                                    {
                                        v70 = false;
                                    }

                                    v71 = v70;
                                }
                                else
                                {
                                    v71 = false;
                                }

                                const bool v72 = (v71 == true);
                                double v77;
                                if (v72)
                                {
                                    v77 = v16;
                                }
                                else
                                {
                                    const double v73 = (v16 - v22);
                                    const double v74 = (v73 / v58);
                                    const double v75 = (v74 * v59);
                                    const double v76 = (v27 + v75);
                                    v77 = v76;
                                }

                                v78 = v77;
                            }

                            v107 = v78;
                        }
                        else
                        {
                            const bool v79 = (v16 <= v24);
                            double v106;
                            if (v79)
                            {
                                const bool v80 = (v23 <= v31);
                                bool v81;
                                if (v80)
                                {
                                    v81 = true;
                                }
                                else
                                {
                                    v81 = false;
                                }

                                bool v84;
                                if (v81)
                                {
                                    const bool v82 = (v31 <= v23);
                                    bool v83;
                                    if (v82)
                                    {
                                        v83 = true;
                                    }
                                    else
                                    {
                                        v83 = false;
                                    }

                                    v84 = v83;
                                }
                                else
                                {
                                    v84 = false;
                                }

                                bool v87;
                                if (v84)
                                {
                                    const bool v85 = (v24 <= v33);
                                    bool v86;
                                    if (v85)
                                    {
                                        v86 = true;
                                    }
                                    else
                                    {
                                        v86 = false;
                                    }

                                    v87 = v86;
                                }
                                else
                                {
                                    v87 = false;
                                }

                                bool v90;
                                if (v87)
                                {
                                    const bool v88 = (v33 <= v24);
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
                                double v96;
                                if (v91)
                                {
                                    v96 = v16;
                                }
                                else
                                {
                                    const double v92 = (v16 - v23);
                                    const double v93 = (v92 * v21);
                                    const double v94 = (v93 / input.m_settings.m_decayIncrement);
                                    const double v95 = (v31 + v94);
                                    v96 = v95;
                                }

                                v106 = v96;
                            }
                            else
                            {
                                const bool v97 = (v24 <= v33);
                                bool v98;
                                if (v97)
                                {
                                    v98 = true;
                                }
                                else
                                {
                                    v98 = false;
                                }

                                bool v101;
                                if (v98)
                                {
                                    const bool v99 = (v33 <= v24);
                                    bool v100;
                                    if (v99)
                                    {
                                        v100 = true;
                                    }
                                    else
                                    {
                                        v100 = false;
                                    }

                                    v101 = v100;
                                }
                                else
                                {
                                    v101 = false;
                                }

                                const bool v102 = (v101 == true);
                                double v105;
                                if (v102)
                                {
                                    v105 = v16;
                                }
                                else
                                {
                                    const double v103 = (v16 - v24);
                                    const double v104 = (v33 + v103);
                                    v105 = v104;
                                }

                                v106 = v105;
                            }

                            v107 = v106;
                        }

                        v108 = v107;
                    }

                    v109 = v108;
                }

                v110 = v109;
            }
            else
            {
                v110 = v16;
            }

            const bool v111 = (input.m_backwardCrossing == true);
            double v122;
            if (v111)
            {
                const bool v112 = (input.m_deltas.m_deltaPhase <= input.m_subsampleTrigger);
                double v115;
                if (v112)
                {
                    const bool v113 = (input.m_subsampleTrigger <= 0.0);
                    double v114;
                    if (v113)
                    {
                        v114 = input.m_subsampleTrigger;
                    }
                    else
                    {
                        v114 = input.m_deltas.m_deltaPhase;
                    }

                    v115 = v114;
                }
                else
                {
                    v115 = input.m_deltas.m_deltaPhase;
                }

                v122 = v115;
            }
            else
            {
                const bool v116 = (input.m_forwardCrossing == true);
                double v121;
                if (v116)
                {
                    const bool v117 = (0.0 <= input.m_subsampleTrigger);
                    double v120;
                    if (v117)
                    {
                        const bool v118 = (input.m_subsampleTrigger <= input.m_deltas.m_deltaPhase);
                        double v119;
                        if (v118)
                        {
                            v119 = input.m_subsampleTrigger;
                        }
                        else
                        {
                            v119 = 0.0;
                        }

                        v120 = v119;
                    }
                    else
                    {
                        v120 = 0.0;
                    }

                    v121 = v120;
                }
                else
                {
                    v121 = 0.0;
                }

                v122 = v121;
            }

            const double v123 = (input.m_deltas.m_deltaPhase - v122);
            bool v124;
            if (input.m_forwardCrossing)
            {
                v124 = true;
            }
            else
            {
                v124 = input.m_backwardCrossing;
            }

            bool v125;
            if (v124)
            {
                v125 = true;
            }
            else
            {
                v125 = input.m_trigger;
            }

            const bool v126 = (v125 == true);
            size_t v204;
            double v205;
            double v206;
            if (v126)
            {
                const bool v127 = (v15 == 1);
                bool v128;
                if (v127)
                {
                    v128 = true;
                }
                else
                {
                    v128 = false;
                }

                const bool v129 = (v128 == true);
                size_t v201;
                double v202;
                double v203;
                if (v129)
                {
                    const double v130 = (v110 + v123);
                    v201 = 1;
                    v202 = v130;
                    v203 = 0.0;
                }
                else
                {
                    const bool v131 = (v15 == 3);
                    bool v132;
                    if (v131)
                    {
                        v132 = true;
                    }
                    else
                    {
                        v132 = false;
                    }

                    bool v135;
                    if (v132)
                    {
                        v135 = true;
                    }
                    else
                    {
                        const bool v133 = (v15 == 5);
                        bool v134;
                        if (v133)
                        {
                            v134 = true;
                        }
                        else
                        {
                            v134 = false;
                        }

                        v135 = v134;
                    }

                    const bool v136 = (v135 == true);
                    size_t v198;
                    double v199;
                    double v200;
                    if (v136)
                    {
                        const double v137 = (v110 + v123);
                        const bool v138 = (v123 < 0.0);
                        bool v139;
                        if (v138)
                        {
                            v139 = true;
                        }
                        else
                        {
                            v139 = false;
                        }

                        bool v142;
                        if (v139)
                        {
                            const bool v140 = (v137 <= 0.0);
                            bool v141;
                            if (v140)
                            {
                                v141 = true;
                            }
                            else
                            {
                                v141 = false;
                            }

                            v142 = v141;
                        }
                        else
                        {
                            v142 = false;
                        }

                        const bool v143 = (v142 == true);
                        size_t v162;
                        double v163;
                        double v164;
                        if (v143)
                        {
                            const bool v144 = (v15 == 5);
                            bool v145;
                            if (v144)
                            {
                                v145 = true;
                            }
                            else
                            {
                                v145 = false;
                            }

                            const bool v146 = (v145 == true);
                            size_t v157;
                            double v158;
                            if (v146)
                            {
                                v157 = 0;
                                v158 = 0.0;
                            }
                            else
                            {
                                const double v147 = (input.m_phase - v122);
                                const double v148 = (v147 - v137);
                                const double v149 = (v148 - v17);
                                const bool v150 = (v149 < 0.0);
                                double v154;
                                if (v150)
                                {
                                    v154 = 0.0;
                                }
                                else
                                {
                                    const double v151 = (input.m_phase - v122);
                                    const double v152 = (v151 - v137);
                                    const double v153 = (v152 - v17);
                                    v154 = v153;
                                }

                                const double v155 = (v33 + v154);
                                const double v156 = (v155 + v137);
                                v157 = 1;
                                v158 = v156;
                            }

                            v162 = v157;
                            v163 = v158;
                            v164 = 0.0;
                        }
                        else
                        {
                            const bool v159 = (v27 < v137);
                            size_t v160;
                            double v161;
                            if (v159)
                            {
                                v160 = 1;
                                v161 = 0.0;
                            }
                            else
                            {
                                v160 = v15;
                                v161 = v17;
                            }

                            v162 = v160;
                            v163 = v137;
                            v164 = v161;
                        }

                        v198 = v162;
                        v199 = v163;
                        v200 = v164;
                    }
                    else
                    {
                        const bool v165 = (v15 == 4);
                        bool v166;
                        if (v165)
                        {
                            v166 = true;
                        }
                        else
                        {
                            v166 = false;
                        }

                        const bool v167 = (v166 == true);
                        size_t v195;
                        double v196;
                        double v197;
                        if (v167)
                        {
                            const double v168 = (v110 + v123);
                            const bool v169 = (v123 < 0.0);
                            bool v170;
                            if (v169)
                            {
                                v170 = true;
                            }
                            else
                            {
                                v170 = false;
                            }

                            bool v173;
                            if (v170)
                            {
                                const bool v171 = (v168 <= v31);
                                bool v172;
                                if (v171)
                                {
                                    v172 = true;
                                }
                                else
                                {
                                    v172 = false;
                                }

                                v173 = v172;
                            }
                            else
                            {
                                v173 = false;
                            }

                            const bool v174 = (v173 == true);
                            size_t v192;
                            double v193;
                            double v194;
                            if (v174)
                            {
                                const double v175 = (v168 - v31);
                                const double v176 = (input.m_phase - v122);
                                const double v177 = (v176 - v175);
                                const double v178 = (v177 - v17);
                                const bool v179 = (v178 < 0.0);
                                double v183;
                                if (v179)
                                {
                                    v183 = 0.0;
                                }
                                else
                                {
                                    const double v180 = (input.m_phase - v122);
                                    const double v181 = (v180 - v175);
                                    const double v182 = (v181 - v17);
                                    v183 = v182;
                                }

                                const double v184 = (v31 - v27);
                                const bool v185 = (v184 < v183);
                                double v186;
                                if (v185)
                                {
                                    v186 = v184;
                                }
                                else
                                {
                                    v186 = v183;
                                }

                                const double v187 = (v27 + v186);
                                const double v188 = (v187 + v175);
                                v192 = 1;
                                v193 = v188;
                                v194 = 0.0;
                            }
                            else
                            {
                                const bool v189 = (v33 < v168);
                                size_t v190;
                                double v191;
                                if (v189)
                                {
                                    v190 = 1;
                                    v191 = 0.0;
                                }
                                else
                                {
                                    v190 = v15;
                                    v191 = v17;
                                }

                                v192 = v190;
                                v193 = v168;
                                v194 = v191;
                            }

                            v195 = v192;
                            v196 = v193;
                            v197 = v194;
                        }
                        else
                        {
                            v195 = v15;
                            v196 = v110;
                            v197 = v17;
                        }

                        v198 = v195;
                        v199 = v196;
                        v200 = v197;
                    }

                    v201 = v198;
                    v202 = v199;
                    v203 = v200;
                }

                v204 = v201;
                v205 = v202;
                v206 = v203;
            }
            else
            {
                v204 = v15;
                v205 = v110;
                v206 = v17;
            }

            bool v207;
            if (input.m_transportRunning)
            {
                v207 = input.m_trigger;
            }
            else
            {
                v207 = false;
            }

            const bool v208 = !input.m_transportRunning;
            const bool v209 = (v208 == true);
            bool v350;
            size_t v351;
            double v352;
            double v353;
            if (v209)
            {
                const size_t v210 = 0;
                state.m_history.m_count = v210;
                v350 = false;
                v351 = size_t{};
                v352 = double{};
                v353 = double{};
            }
            else
            {
                bool v211;
                if (input.m_forwardCrossing)
                {
                    v211 = true;
                }
                else
                {
                    v211 = input.m_backwardCrossing;
                }

                const bool v212 = (v211 == true);
                bool v346;
                size_t v347;
                double v348;
                double v349;
                if (v212)
                {
                    const size_t v214 = state.m_history.m_first;
                    const size_t v215 = state.m_history.m_count;
                    const bool v216 = (0 < v215);
                    if (v216)
                    {
                        const size_t v217 = (static_cast<size_t>(v215) - static_cast<size_t>(1));
                        const size_t v218 = (static_cast<size_t>(v214) + static_cast<size_t>(v217));
                        const size_t v219 = (static_cast<size_t>(v218) % static_cast<size_t>(32541));
                        const double v220 = std::get<0>(state.m_history.m_data[v219]);
                        double v226;
                        if (v25)
                        {
                            const bool v224 = (v26 < input.m_edgePhase);
                            double v225;
                            if (v224)
                            {
                                v225 = v26;
                            }
                            else
                            {
                                v225 = input.m_edgePhase;
                            }

                            v226 = v225;
                        }
                        else
                        {
                            v226 = input.m_edgePhase;
                        }

                        const bool v227 = (v220 <= v226);
                        if (v227)
                        {
                        }
                        else
                        {
                            struct loop_v228_Type
                            {
                                size_t m_lower;
                                size_t m_upper;
                            };

                            [[maybe_unused]] loop_v228_Type loop_v228;
                            loop_v228.m_lower = 0;
                            loop_v228.m_upper = v215;
                            for (std::size_t v229 = 0; v229 < 16; ++v229)
                            {
                                const bool v230 = (loop_v228.m_lower < loop_v228.m_upper);
                                bool v247;
                                size_t v248;
                                size_t v249;
                                if (v230)
                                {
                                    const size_t v231 = (static_cast<size_t>(loop_v228.m_upper) - static_cast<size_t>(loop_v228.m_lower));
                                    const size_t v232 = (static_cast<size_t>(v231) / static_cast<size_t>(2));
                                    const size_t v233 = (static_cast<size_t>(loop_v228.m_lower) + static_cast<size_t>(v232));
                                    const size_t v234 = (static_cast<size_t>(v214) + static_cast<size_t>(v233));
                                    const size_t v235 = (static_cast<size_t>(v234) % static_cast<size_t>(32541));
                                    const double v236 = std::get<0>(state.m_history.m_data[v235]);
                                    double v242;
                                    if (v25)
                                    {
                                        const bool v240 = (v26 < input.m_edgePhase);
                                        double v241;
                                        if (v240)
                                        {
                                            v241 = v26;
                                        }
                                        else
                                        {
                                            v241 = input.m_edgePhase;
                                        }

                                        v242 = v241;
                                    }
                                    else
                                    {
                                        v242 = input.m_edgePhase;
                                    }

                                    const bool v243 = (v236 <= v242);
                                    size_t v245;
                                    size_t v246;
                                    if (v243)
                                    {
                                        const size_t v244 = (static_cast<size_t>(v233) + static_cast<size_t>(1));
                                        v245 = v244;
                                        v246 = loop_v228.m_upper;
                                    }
                                    else
                                    {
                                        v245 = loop_v228.m_lower;
                                        v246 = v233;
                                    }

                                    v247 = false;
                                    v248 = v245;
                                    v249 = v246;
                                }
                                else
                                {
                                    v247 = true;
                                    v248 = loop_v228.m_lower;
                                    v249 = loop_v228.m_upper;
                                }

                                loop_v228.m_lower = v248;
                                loop_v228.m_upper = v249;
                                if (v247)
                                {
                                    break;
                                }
                            }

                            const size_t v250 = loop_v228.m_lower;
                            state.m_history.m_count = v250;
                        }

                    }
                    else
                    {
                    }

                    const size_t v252 = state.m_history.m_first;
                    const size_t v253 = state.m_history.m_count;
                    const bool v254 = (input.m_forwardCrossing == true);
                    bool v342;
                    size_t v343;
                    double v344;
                    double v345;
                    if (v254)
                    {
                        const bool v255 = (0 < v253);
                        bool v265;
                        if (v255)
                        {
                            const size_t v256 = (static_cast<size_t>(v253) - static_cast<size_t>(1));
                            const size_t v257 = (static_cast<size_t>(v252) + static_cast<size_t>(v256));
                            const size_t v258 = (static_cast<size_t>(v257) % static_cast<size_t>(32541));
                            const double v259 = std::get<0>(state.m_history.m_data[v258]);
                            const bool v263 = (input.m_edgePhase <= v259);
                            bool v264;
                            if (v263)
                            {
                                v264 = true;
                            }
                            else
                            {
                                v264 = false;
                            }

                            v265 = v264;
                        }
                        else
                        {
                            v265 = false;
                        }

                        const size_t v267 = state.m_history.m_first;
                        const size_t v268 = state.m_history.m_count;
                        const bool v269 = (v268 == 32541);
                        bool v270;
                        if (v269)
                        {
                            v270 = true;
                        }
                        else
                        {
                            v270 = false;
                        }

                        const bool v271 = (v265 == true);
                        size_t v281;
                        if (v271)
                        {
                            const bool v272 = (0 < v268);
                            size_t v276;
                            if (v272)
                            {
                                const size_t v273 = (static_cast<size_t>(v268) - static_cast<size_t>(1));
                                const size_t v274 = (static_cast<size_t>(v267) + static_cast<size_t>(v273));
                                const size_t v275 = (static_cast<size_t>(v274) % static_cast<size_t>(32541));
                                v276 = v275;
                            }
                            else
                            {
                                v276 = v267;
                            }

                            v281 = v276;
                        }
                        else
                        {
                            const bool v277 = (v268 < 32541);
                            size_t v280;
                            if (v277)
                            {
                                const size_t v278 = (static_cast<size_t>(v267) + static_cast<size_t>(v268));
                                const size_t v279 = (static_cast<size_t>(v278) % static_cast<size_t>(32541));
                                v280 = v279;
                            }
                            else
                            {
                                v280 = v267;
                            }

                            v281 = v280;
                        }

                        const bool v282 = (v204 == 1);
                        bool v283;
                        if (v282)
                        {
                            v283 = true;
                        }
                        else
                        {
                            v283 = false;
                        }

                        const bool v284 = (v283 == true);
                        size_t v301;
                        double v302;
                        if (v284)
                        {
                            const bool v285 = (v205 < 0.0);
                            size_t v299;
                            double v300;
                            if (v285)
                            {
                                v299 = 0;
                                v300 = 0.0;
                            }
                            else
                            {
                                const bool v286 = (v205 < v27);
                                size_t v297;
                                double v298;
                                if (v286)
                                {
                                    v297 = 6;
                                    v298 = 0.0;
                                }
                                else
                                {
                                    const bool v287 = (v205 < v31);
                                    size_t v295;
                                    double v296;
                                    if (v287)
                                    {
                                        const double v288 = (v205 - v27);
                                        const double v289 = (input.m_edgePhase - v288);
                                        v295 = 7;
                                        v296 = v289;
                                    }
                                    else
                                    {
                                        const bool v290 = (v205 < v33);
                                        size_t v293;
                                        double v294;
                                        if (v290)
                                        {
                                            v293 = 8;
                                            v294 = 0.0;
                                        }
                                        else
                                        {
                                            const double v291 = (v205 - v33);
                                            const double v292 = (input.m_edgePhase - v291);
                                            v293 = 1;
                                            v294 = v292;
                                        }

                                        v295 = v293;
                                        v296 = v294;
                                    }

                                    v297 = v295;
                                    v298 = v296;
                                }

                                v299 = v297;
                                v300 = v298;
                            }

                            v301 = v299;
                            v302 = v300;
                        }
                        else
                        {
                            v301 = v204;
                            v302 = v206;
                        }

                        const double v303 = input.m_edgePhase;
                        std::get<0>(state.m_history.m_data[v281]) = v303;
                        std::get<1>(state.m_history.m_data[v281]) = v301;
                        std::get<2>(state.m_history.m_data[v281]) = v302;
                        std::get<3>(state.m_history.m_data[v281]) = v18;
                        const bool v304 = !v265;
                        const bool v305 = (v304 == true);
                        if (v305)
                        {
                            const bool v306 = (v270 == true);
                            if (v306)
                            {
                                const size_t v307 = (static_cast<size_t>(v267) + static_cast<size_t>(1));
                                const size_t v308 = (static_cast<size_t>(v307) % static_cast<size_t>(32541));
                                state.m_history.m_first = v308;
                            }
                            else
                            {
                                const bool v309 = (v268 < 32541);
                                if (v309)
                                {
                                    const size_t v310 = (static_cast<size_t>(v268) + static_cast<size_t>(1));
                                    state.m_history.m_count = v310;
                                }
                                else
                                {
                                }

                            }

                        }
                        else
                        {
                        }

                        v342 = false;
                        v343 = size_t{};
                        v344 = double{};
                        v345 = double{};
                    }
                    else
                    {
                        const bool v311 = (input.m_reverseTrigger == true);
                        bool v338;
                        size_t v339;
                        double v340;
                        double v341;
                        if (v311)
                        {
                            const bool v312 = (0 < v253);
                            bool v334;
                            size_t v335;
                            double v336;
                            double v337;
                            if (v312)
                            {
                                const size_t v313 = (static_cast<size_t>(v253) - static_cast<size_t>(1));
                                const size_t v314 = (static_cast<size_t>(v252) + static_cast<size_t>(v313));
                                const size_t v315 = (static_cast<size_t>(v314) % static_cast<size_t>(32541));
                                const size_t v317 = std::get<1>(state.m_history.m_data[v315]);
                                const size_t v320 = (static_cast<size_t>(v253) - static_cast<size_t>(1));
                                const size_t v321 = (static_cast<size_t>(v252) + static_cast<size_t>(v320));
                                const size_t v322 = (static_cast<size_t>(v321) % static_cast<size_t>(32541));
                                const double v325 = std::get<2>(state.m_history.m_data[v322]);
                                const size_t v327 = (static_cast<size_t>(v253) - static_cast<size_t>(1));
                                const size_t v328 = (static_cast<size_t>(v252) + static_cast<size_t>(v327));
                                const size_t v329 = (static_cast<size_t>(v328) % static_cast<size_t>(32541));
                                const double v333 = std::get<3>(state.m_history.m_data[v329]);
                                v334 = true;
                                v335 = v317;
                                v336 = v325;
                                v337 = v333;
                            }
                            else
                            {
                                v334 = false;
                                v335 = size_t{};
                                v336 = double{};
                                v337 = double{};
                            }

                            v338 = v334;
                            v339 = v335;
                            v340 = v336;
                            v341 = v337;
                        }
                        else
                        {
                            v338 = false;
                            v339 = size_t{};
                            v340 = double{};
                            v341 = double{};
                        }

                        v342 = v338;
                        v343 = v339;
                        v344 = v340;
                        v345 = v341;
                    }

                    v346 = v342;
                    v347 = v343;
                    v348 = v344;
                    v349 = v345;
                }
                else
                {
                    v346 = false;
                    v347 = size_t{};
                    v348 = double{};
                    v349 = double{};
                }

                v350 = v346;
                v351 = v347;
                v352 = v348;
                v353 = v349;
            }

            const bool v354 = !v207;
            bool v360;
            if (v354)
            {
                bool v359;
                if (input.m_releaseRequested)
                {
                    v359 = true;
                }
                else
                {
                    const bool v355 = !v350;
                    bool v358;
                    if (v355)
                    {
                        const bool v356 = (v15 == 2);
                        bool v357;
                        if (v356)
                        {
                            v357 = true;
                        }
                        else
                        {
                            v357 = false;
                        }

                        v358 = v357;
                    }
                    else
                    {
                        v358 = false;
                    }

                    v359 = v358;
                }

                v360 = v359;
            }
            else
            {
                v360 = false;
            }

            const bool v361 = (v360 == true);
            size_t v1123;
            double v1124;
            double v1125;
            double v1126;
            double v1127;
            double v1128;
            double v1129;
            if (v361)
            {
                const bool v362 = (v15 == 1);
                bool v363;
                if (v362)
                {
                    v363 = true;
                }
                else
                {
                    v363 = false;
                }

                bool v366;
                if (v363)
                {
                    v366 = true;
                }
                else
                {
                    const bool v364 = (v15 == 3);
                    bool v365;
                    if (v364)
                    {
                        v365 = true;
                    }
                    else
                    {
                        v365 = false;
                    }

                    v366 = v365;
                }

                bool v369;
                if (v366)
                {
                    v369 = true;
                }
                else
                {
                    const bool v367 = (v15 == 4);
                    bool v368;
                    if (v367)
                    {
                        v368 = true;
                    }
                    else
                    {
                        v368 = false;
                    }

                    v369 = v368;
                }

                bool v372;
                if (v369)
                {
                    v372 = true;
                }
                else
                {
                    const bool v370 = (v15 == 5);
                    bool v371;
                    if (v370)
                    {
                        v371 = true;
                    }
                    else
                    {
                        v371 = false;
                    }

                    v372 = v371;
                }

                const bool v373 = (v372 == true);
                double v402;
                if (v373)
                {
                    const bool v374 = (v110 <= v27);
                    double v381;
                    if (v374)
                    {
                        const double v375 = (v110 * input.m_settings.m_attackIncrement);
                        v381 = v375;
                    }
                    else
                    {
                        const bool v376 = (v110 <= v31);
                        double v380;
                        if (v376)
                        {
                            v380 = 1.0;
                        }
                        else
                        {
                            const double v377 = (v110 - v31);
                            const double v378 = (v377 * input.m_settings.m_decayIncrement);
                            const double v379 = (1.0 - v378);
                            v380 = v379;
                        }

                        v381 = v380;
                    }

                    const bool v382 = (v381 < 0.0);
                    double v391;
                    if (v382)
                    {
                        v391 = 0.0;
                    }
                    else
                    {
                        const bool v383 = (v110 <= v27);
                        double v390;
                        if (v383)
                        {
                            const double v384 = (v110 * input.m_settings.m_attackIncrement);
                            v390 = v384;
                        }
                        else
                        {
                            const bool v385 = (v110 <= v31);
                            double v389;
                            if (v385)
                            {
                                v389 = 1.0;
                            }
                            else
                            {
                                const double v386 = (v110 - v31);
                                const double v387 = (v386 * input.m_settings.m_decayIncrement);
                                const double v388 = (1.0 - v387);
                                v389 = v388;
                            }

                            v390 = v389;
                        }

                        v391 = v390;
                    }

                    const bool v392 = (1.0 < v391);
                    double v393;
                    if (v392)
                    {
                        v393 = 1.0;
                    }
                    else
                    {
                        v393 = v391;
                    }

                    v402 = v393;
                }
                else
                {
                    const bool v394 = (v15 == 2);
                    bool v395;
                    if (v394)
                    {
                        v395 = true;
                    }
                    else
                    {
                        v395 = false;
                    }

                    const bool v396 = (v395 == true);
                    double v401;
                    if (v396)
                    {
                        const bool v397 = (v110 < 0.0);
                        double v398;
                        if (v397)
                        {
                            v398 = 0.0;
                        }
                        else
                        {
                            v398 = v110;
                        }

                        const bool v399 = (1.0 < v398);
                        double v400;
                        if (v399)
                        {
                            v400 = 1.0;
                        }
                        else
                        {
                            v400 = v398;
                        }

                        v401 = v400;
                    }
                    else
                    {
                        v401 = 0.0;
                    }

                    v402 = v401;
                }

                const double v403 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                const double v404 = (v403 * input.m_settings.m_decayIncrement);
                const double v405 = (v402 - v404);
                const bool v406 = (v405 < 0.0);
                double v451;
                if (v406)
                {
                    v451 = 0.0;
                }
                else
                {
                    const bool v407 = (v15 == 1);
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
                        const bool v409 = (v15 == 3);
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

                    bool v414;
                    if (v411)
                    {
                        v414 = true;
                    }
                    else
                    {
                        const bool v412 = (v15 == 4);
                        bool v413;
                        if (v412)
                        {
                            v413 = true;
                        }
                        else
                        {
                            v413 = false;
                        }

                        v414 = v413;
                    }

                    bool v417;
                    if (v414)
                    {
                        v417 = true;
                    }
                    else
                    {
                        const bool v415 = (v15 == 5);
                        bool v416;
                        if (v415)
                        {
                            v416 = true;
                        }
                        else
                        {
                            v416 = false;
                        }

                        v417 = v416;
                    }

                    const bool v418 = (v417 == true);
                    double v447;
                    if (v418)
                    {
                        const bool v419 = (v110 <= v27);
                        double v426;
                        if (v419)
                        {
                            const double v420 = (v110 * input.m_settings.m_attackIncrement);
                            v426 = v420;
                        }
                        else
                        {
                            const bool v421 = (v110 <= v31);
                            double v425;
                            if (v421)
                            {
                                v425 = 1.0;
                            }
                            else
                            {
                                const double v422 = (v110 - v31);
                                const double v423 = (v422 * input.m_settings.m_decayIncrement);
                                const double v424 = (1.0 - v423);
                                v425 = v424;
                            }

                            v426 = v425;
                        }

                        const bool v427 = (v426 < 0.0);
                        double v436;
                        if (v427)
                        {
                            v436 = 0.0;
                        }
                        else
                        {
                            const bool v428 = (v110 <= v27);
                            double v435;
                            if (v428)
                            {
                                const double v429 = (v110 * input.m_settings.m_attackIncrement);
                                v435 = v429;
                            }
                            else
                            {
                                const bool v430 = (v110 <= v31);
                                double v434;
                                if (v430)
                                {
                                    v434 = 1.0;
                                }
                                else
                                {
                                    const double v431 = (v110 - v31);
                                    const double v432 = (v431 * input.m_settings.m_decayIncrement);
                                    const double v433 = (1.0 - v432);
                                    v434 = v433;
                                }

                                v435 = v434;
                            }

                            v436 = v435;
                        }

                        const bool v437 = (1.0 < v436);
                        double v438;
                        if (v437)
                        {
                            v438 = 1.0;
                        }
                        else
                        {
                            v438 = v436;
                        }

                        v447 = v438;
                    }
                    else
                    {
                        const bool v439 = (v15 == 2);
                        bool v440;
                        if (v439)
                        {
                            v440 = true;
                        }
                        else
                        {
                            v440 = false;
                        }

                        const bool v441 = (v440 == true);
                        double v446;
                        if (v441)
                        {
                            const bool v442 = (v110 < 0.0);
                            double v443;
                            if (v442)
                            {
                                v443 = 0.0;
                            }
                            else
                            {
                                v443 = v110;
                            }

                            const bool v444 = (1.0 < v443);
                            double v445;
                            if (v444)
                            {
                                v445 = 1.0;
                            }
                            else
                            {
                                v445 = v443;
                            }

                            v446 = v445;
                        }
                        else
                        {
                            v446 = 0.0;
                        }

                        v447 = v446;
                    }

                    const double v448 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                    const double v449 = (v448 * input.m_settings.m_decayIncrement);
                    const double v450 = (v447 - v449);
                    v451 = v450;
                }

                const bool v452 = (1.0 < v451);
                double v453;
                if (v452)
                {
                    v453 = 1.0;
                }
                else
                {
                    v453 = v451;
                }

                v1123 = 2;
                v1124 = v453;
                v1125 = 0.0;
                v1126 = v18;
                v1127 = v27;
                v1128 = v31;
                v1129 = v33;
            }
            else
            {
                const bool v454 = (v207 == true);
                size_t v1116;
                double v1117;
                double v1118;
                double v1119;
                double v1120;
                double v1121;
                double v1122;
                if (v454)
                {
                    const double v455 = (1.0 / input.m_settings.m_attackIncrement);
                    const double v456 = (input.m_settings.m_holdLoops * input.m_holdFactor);
                    const bool v457 = (0.0 < v456);
                    double v458;
                    if (v457)
                    {
                        v458 = v456;
                    }
                    else
                    {
                        v458 = 0.0;
                    }

                    const double v459 = (v455 + v458);
                    const double v460 = (1.0 / input.m_settings.m_decayIncrement);
                    const double v461 = (v459 + v460);
                    const bool v462 = (v204 == 1);
                    bool v463;
                    if (v462)
                    {
                        v463 = true;
                    }
                    else
                    {
                        v463 = false;
                    }

                    bool v466;
                    if (v463)
                    {
                        v466 = true;
                    }
                    else
                    {
                        const bool v464 = (v204 == 3);
                        bool v465;
                        if (v464)
                        {
                            v465 = true;
                        }
                        else
                        {
                            v465 = false;
                        }

                        v466 = v465;
                    }

                    bool v469;
                    if (v466)
                    {
                        v469 = true;
                    }
                    else
                    {
                        const bool v467 = (v204 == 4);
                        bool v468;
                        if (v467)
                        {
                            v468 = true;
                        }
                        else
                        {
                            v468 = false;
                        }

                        v469 = v468;
                    }

                    bool v472;
                    if (v469)
                    {
                        v472 = true;
                    }
                    else
                    {
                        const bool v470 = (v204 == 5);
                        bool v471;
                        if (v470)
                        {
                            v471 = true;
                        }
                        else
                        {
                            v471 = false;
                        }

                        v472 = v471;
                    }

                    const bool v473 = (v472 == true);
                    double v502;
                    if (v473)
                    {
                        const bool v474 = (v205 <= v27);
                        double v481;
                        if (v474)
                        {
                            const double v475 = (v205 * input.m_settings.m_attackIncrement);
                            v481 = v475;
                        }
                        else
                        {
                            const bool v476 = (v205 <= v31);
                            double v480;
                            if (v476)
                            {
                                v480 = 1.0;
                            }
                            else
                            {
                                const double v477 = (v205 - v31);
                                const double v478 = (v477 * input.m_settings.m_decayIncrement);
                                const double v479 = (1.0 - v478);
                                v480 = v479;
                            }

                            v481 = v480;
                        }

                        const bool v482 = (v481 < 0.0);
                        double v491;
                        if (v482)
                        {
                            v491 = 0.0;
                        }
                        else
                        {
                            const bool v483 = (v205 <= v27);
                            double v490;
                            if (v483)
                            {
                                const double v484 = (v205 * input.m_settings.m_attackIncrement);
                                v490 = v484;
                            }
                            else
                            {
                                const bool v485 = (v205 <= v31);
                                double v489;
                                if (v485)
                                {
                                    v489 = 1.0;
                                }
                                else
                                {
                                    const double v486 = (v205 - v31);
                                    const double v487 = (v486 * input.m_settings.m_decayIncrement);
                                    const double v488 = (1.0 - v487);
                                    v489 = v488;
                                }

                                v490 = v489;
                            }

                            v491 = v490;
                        }

                        const bool v492 = (1.0 < v491);
                        double v493;
                        if (v492)
                        {
                            v493 = 1.0;
                        }
                        else
                        {
                            v493 = v491;
                        }

                        v502 = v493;
                    }
                    else
                    {
                        const bool v494 = (v204 == 2);
                        bool v495;
                        if (v494)
                        {
                            v495 = true;
                        }
                        else
                        {
                            v495 = false;
                        }

                        const bool v496 = (v495 == true);
                        double v501;
                        if (v496)
                        {
                            const bool v497 = (v205 < 0.0);
                            double v498;
                            if (v497)
                            {
                                v498 = 0.0;
                            }
                            else
                            {
                                v498 = v205;
                            }

                            const bool v499 = (1.0 < v498);
                            double v500;
                            if (v499)
                            {
                                v500 = 1.0;
                            }
                            else
                            {
                                v500 = v498;
                            }

                            v501 = v500;
                        }
                        else
                        {
                            v501 = 0.0;
                        }

                        v502 = v501;
                    }

                    const double v503 = (v502 / input.m_settings.m_attackIncrement);
                    const bool v504 = (1 == 1);
                    bool v505;
                    if (v504)
                    {
                        v505 = true;
                    }
                    else
                    {
                        v505 = false;
                    }

                    const bool v506 = (v505 == true);
                    size_t v564;
                    double v565;
                    if (v506)
                    {
                        const double v507 = (v503 + v122);
                        v564 = 1;
                        v565 = v507;
                    }
                    else
                    {
                        const bool v508 = (1 == 3);
                        bool v509;
                        if (v508)
                        {
                            v509 = true;
                        }
                        else
                        {
                            v509 = false;
                        }

                        bool v512;
                        if (v509)
                        {
                            v512 = true;
                        }
                        else
                        {
                            const bool v510 = (1 == 5);
                            bool v511;
                            if (v510)
                            {
                                v511 = true;
                            }
                            else
                            {
                                v511 = false;
                            }

                            v512 = v511;
                        }

                        const bool v513 = (v512 == true);
                        size_t v562;
                        double v563;
                        if (v513)
                        {
                            const double v514 = (v503 + v122);
                            const bool v515 = (v122 < 0.0);
                            bool v516;
                            if (v515)
                            {
                                v516 = true;
                            }
                            else
                            {
                                v516 = false;
                            }

                            bool v519;
                            if (v516)
                            {
                                const bool v517 = (v514 <= 0.0);
                                bool v518;
                                if (v517)
                                {
                                    v518 = true;
                                }
                                else
                                {
                                    v518 = false;
                                }

                                v519 = v518;
                            }
                            else
                            {
                                v519 = false;
                            }

                            const bool v520 = (v519 == true);
                            size_t v535;
                            double v536;
                            if (v520)
                            {
                                const bool v521 = (1 == 5);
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
                                size_t v532;
                                double v533;
                                if (v523)
                                {
                                    v532 = 0;
                                    v533 = 0.0;
                                }
                                else
                                {
                                    const double v524 = (input.m_phase - v514);
                                    const double v525 = (v524 - 0.0);
                                    const bool v526 = (v525 < 0.0);
                                    double v529;
                                    if (v526)
                                    {
                                        v529 = 0.0;
                                    }
                                    else
                                    {
                                        const double v527 = (input.m_phase - v514);
                                        const double v528 = (v527 - 0.0);
                                        v529 = v528;
                                    }

                                    const double v530 = (v461 + v529);
                                    const double v531 = (v530 + v514);
                                    v532 = 1;
                                    v533 = v531;
                                }

                                v535 = v532;
                                v536 = v533;
                            }
                            else
                            {
                                const bool v534 = (v455 < v514);
                                if (v534)
                                {
                                }
                                else
                                {
                                }

                                v535 = 1;
                                v536 = v514;
                            }

                            v562 = v535;
                            v563 = v536;
                        }
                        else
                        {
                            const bool v537 = (1 == 4);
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
                            double v561;
                            if (v539)
                            {
                                const double v540 = (v503 + v122);
                                const bool v541 = (v122 < 0.0);
                                bool v542;
                                if (v541)
                                {
                                    v542 = true;
                                }
                                else
                                {
                                    v542 = false;
                                }

                                bool v545;
                                if (v542)
                                {
                                    const bool v543 = (v540 <= v459);
                                    bool v544;
                                    if (v543)
                                    {
                                        v544 = true;
                                    }
                                    else
                                    {
                                        v544 = false;
                                    }

                                    v545 = v544;
                                }
                                else
                                {
                                    v545 = false;
                                }

                                const bool v546 = (v545 == true);
                                double v560;
                                if (v546)
                                {
                                    const double v547 = (v540 - v459);
                                    const double v548 = (input.m_phase - v547);
                                    const double v549 = (v548 - 0.0);
                                    const bool v550 = (v549 < 0.0);
                                    double v553;
                                    if (v550)
                                    {
                                        v553 = 0.0;
                                    }
                                    else
                                    {
                                        const double v551 = (input.m_phase - v547);
                                        const double v552 = (v551 - 0.0);
                                        v553 = v552;
                                    }

                                    const double v554 = (v459 - v455);
                                    const bool v555 = (v554 < v553);
                                    double v556;
                                    if (v555)
                                    {
                                        v556 = v554;
                                    }
                                    else
                                    {
                                        v556 = v553;
                                    }

                                    const double v557 = (v455 + v556);
                                    const double v558 = (v557 + v547);
                                    v560 = v558;
                                }
                                else
                                {
                                    const bool v559 = (v461 < v540);
                                    if (v559)
                                    {
                                    }
                                    else
                                    {
                                    }

                                    v560 = v540;
                                }

                                v561 = v560;
                            }
                            else
                            {
                                v561 = v503;
                            }

                            v562 = 1;
                            v563 = v561;
                        }

                        v564 = v562;
                        v565 = v563;
                    }

                    v1116 = v564;
                    v1117 = v565;
                    v1118 = 0.0;
                    v1119 = input.m_holdFactor;
                    v1120 = v455;
                    v1121 = v459;
                    v1122 = v461;
                }
                else
                {
                    size_t v1109;
                    double v1110;
                    double v1111;
                    double v1112;
                    double v1113;
                    double v1114;
                    double v1115;
                    if (v350)
                    {
                        const double v566 = (1.0 / input.m_settings.m_attackIncrement);
                        const double v567 = (input.m_settings.m_holdLoops * v353);
                        const bool v568 = (0.0 < v567);
                        double v569;
                        if (v568)
                        {
                            v569 = v567;
                        }
                        else
                        {
                            v569 = 0.0;
                        }

                        const double v570 = (v566 + v569);
                        const double v571 = (1.0 / input.m_settings.m_decayIncrement);
                        const double v572 = (v570 + v571);
                        const bool v573 = (v204 == 1);
                        bool v574;
                        if (v573)
                        {
                            v574 = true;
                        }
                        else
                        {
                            v574 = false;
                        }

                        bool v577;
                        if (v574)
                        {
                            v577 = true;
                        }
                        else
                        {
                            const bool v575 = (v204 == 3);
                            bool v576;
                            if (v575)
                            {
                                v576 = true;
                            }
                            else
                            {
                                v576 = false;
                            }

                            v577 = v576;
                        }

                        bool v580;
                        if (v577)
                        {
                            v580 = true;
                        }
                        else
                        {
                            const bool v578 = (v204 == 4);
                            bool v579;
                            if (v578)
                            {
                                v579 = true;
                            }
                            else
                            {
                                v579 = false;
                            }

                            v580 = v579;
                        }

                        bool v583;
                        if (v580)
                        {
                            v583 = true;
                        }
                        else
                        {
                            const bool v581 = (v204 == 5);
                            bool v582;
                            if (v581)
                            {
                                v582 = true;
                            }
                            else
                            {
                                v582 = false;
                            }

                            v583 = v582;
                        }

                        const bool v584 = (v583 == true);
                        double v613;
                        if (v584)
                        {
                            const bool v585 = (v205 <= v27);
                            double v592;
                            if (v585)
                            {
                                const double v586 = (v205 * input.m_settings.m_attackIncrement);
                                v592 = v586;
                            }
                            else
                            {
                                const bool v587 = (v205 <= v31);
                                double v591;
                                if (v587)
                                {
                                    v591 = 1.0;
                                }
                                else
                                {
                                    const double v588 = (v205 - v31);
                                    const double v589 = (v588 * input.m_settings.m_decayIncrement);
                                    const double v590 = (1.0 - v589);
                                    v591 = v590;
                                }

                                v592 = v591;
                            }

                            const bool v593 = (v592 < 0.0);
                            double v602;
                            if (v593)
                            {
                                v602 = 0.0;
                            }
                            else
                            {
                                const bool v594 = (v205 <= v27);
                                double v601;
                                if (v594)
                                {
                                    const double v595 = (v205 * input.m_settings.m_attackIncrement);
                                    v601 = v595;
                                }
                                else
                                {
                                    const bool v596 = (v205 <= v31);
                                    double v600;
                                    if (v596)
                                    {
                                        v600 = 1.0;
                                    }
                                    else
                                    {
                                        const double v597 = (v205 - v31);
                                        const double v598 = (v597 * input.m_settings.m_decayIncrement);
                                        const double v599 = (1.0 - v598);
                                        v600 = v599;
                                    }

                                    v601 = v600;
                                }

                                v602 = v601;
                            }

                            const bool v603 = (1.0 < v602);
                            double v604;
                            if (v603)
                            {
                                v604 = 1.0;
                            }
                            else
                            {
                                v604 = v602;
                            }

                            v613 = v604;
                        }
                        else
                        {
                            const bool v605 = (v204 == 2);
                            bool v606;
                            if (v605)
                            {
                                v606 = true;
                            }
                            else
                            {
                                v606 = false;
                            }

                            const bool v607 = (v606 == true);
                            double v612;
                            if (v607)
                            {
                                const bool v608 = (v205 < 0.0);
                                double v609;
                                if (v608)
                                {
                                    v609 = 0.0;
                                }
                                else
                                {
                                    v609 = v205;
                                }

                                const bool v610 = (1.0 < v609);
                                double v611;
                                if (v610)
                                {
                                    v611 = 1.0;
                                }
                                else
                                {
                                    v611 = v609;
                                }

                                v612 = v611;
                            }
                            else
                            {
                                v612 = 0.0;
                            }

                            v613 = v612;
                        }

                        const double v614 = (v613 / input.m_settings.m_attackIncrement);
                        const bool v615 = (v204 == 1);
                        bool v616;
                        if (v615)
                        {
                            v616 = true;
                        }
                        else
                        {
                            v616 = false;
                        }

                        bool v619;
                        if (v616)
                        {
                            v619 = true;
                        }
                        else
                        {
                            const bool v617 = (v204 == 3);
                            bool v618;
                            if (v617)
                            {
                                v618 = true;
                            }
                            else
                            {
                                v618 = false;
                            }

                            v619 = v618;
                        }

                        bool v622;
                        if (v619)
                        {
                            v622 = true;
                        }
                        else
                        {
                            const bool v620 = (v204 == 4);
                            bool v621;
                            if (v620)
                            {
                                v621 = true;
                            }
                            else
                            {
                                v621 = false;
                            }

                            v622 = v621;
                        }

                        bool v625;
                        if (v622)
                        {
                            v625 = true;
                        }
                        else
                        {
                            const bool v623 = (v204 == 5);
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

                        const bool v626 = (v625 == true);
                        double v655;
                        if (v626)
                        {
                            const bool v627 = (v205 <= v27);
                            double v634;
                            if (v627)
                            {
                                const double v628 = (v205 * input.m_settings.m_attackIncrement);
                                v634 = v628;
                            }
                            else
                            {
                                const bool v629 = (v205 <= v31);
                                double v633;
                                if (v629)
                                {
                                    v633 = 1.0;
                                }
                                else
                                {
                                    const double v630 = (v205 - v31);
                                    const double v631 = (v630 * input.m_settings.m_decayIncrement);
                                    const double v632 = (1.0 - v631);
                                    v633 = v632;
                                }

                                v634 = v633;
                            }

                            const bool v635 = (v634 < 0.0);
                            double v644;
                            if (v635)
                            {
                                v644 = 0.0;
                            }
                            else
                            {
                                const bool v636 = (v205 <= v27);
                                double v643;
                                if (v636)
                                {
                                    const double v637 = (v205 * input.m_settings.m_attackIncrement);
                                    v643 = v637;
                                }
                                else
                                {
                                    const bool v638 = (v205 <= v31);
                                    double v642;
                                    if (v638)
                                    {
                                        v642 = 1.0;
                                    }
                                    else
                                    {
                                        const double v639 = (v205 - v31);
                                        const double v640 = (v639 * input.m_settings.m_decayIncrement);
                                        const double v641 = (1.0 - v640);
                                        v642 = v641;
                                    }

                                    v643 = v642;
                                }

                                v644 = v643;
                            }

                            const bool v645 = (1.0 < v644);
                            double v646;
                            if (v645)
                            {
                                v646 = 1.0;
                            }
                            else
                            {
                                v646 = v644;
                            }

                            v655 = v646;
                        }
                        else
                        {
                            const bool v647 = (v204 == 2);
                            bool v648;
                            if (v647)
                            {
                                v648 = true;
                            }
                            else
                            {
                                v648 = false;
                            }

                            const bool v649 = (v648 == true);
                            double v654;
                            if (v649)
                            {
                                const bool v650 = (v205 < 0.0);
                                double v651;
                                if (v650)
                                {
                                    v651 = 0.0;
                                }
                                else
                                {
                                    v651 = v205;
                                }

                                const bool v652 = (1.0 < v651);
                                double v653;
                                if (v652)
                                {
                                    v653 = 1.0;
                                }
                                else
                                {
                                    v653 = v651;
                                }

                                v654 = v653;
                            }
                            else
                            {
                                v654 = 0.0;
                            }

                            v655 = v654;
                        }

                        const double v656 = (1.0 - v655);
                        const double v657 = (v656 / input.m_settings.m_decayIncrement);
                        const double v658 = (v570 + v657);
                        const bool v659 = (v351 == 6);
                        bool v660;
                        if (v659)
                        {
                            v660 = true;
                        }
                        else
                        {
                            v660 = false;
                        }

                        const bool v661 = (v660 == true);
                        size_t v882;
                        double v883;
                        double v884;
                        if (v661)
                        {
                            v882 = 1;
                            v883 = v614;
                            v884 = 0.0;
                        }
                        else
                        {
                            const bool v662 = (v351 == 8);
                            bool v663;
                            if (v662)
                            {
                                v663 = true;
                            }
                            else
                            {
                                v663 = false;
                            }

                            const bool v664 = (v663 == true);
                            size_t v879;
                            double v880;
                            double v881;
                            if (v664)
                            {
                                v879 = 1;
                                v880 = v658;
                                v881 = 0.0;
                            }
                            else
                            {
                                const bool v665 = (v351 == 2);
                                bool v666;
                                if (v665)
                                {
                                    v666 = true;
                                }
                                else
                                {
                                    v666 = false;
                                }

                                const bool v667 = (v666 == true);
                                size_t v876;
                                double v877;
                                double v878;
                                if (v667)
                                {
                                    const bool v668 = (v204 == 1);
                                    bool v669;
                                    if (v668)
                                    {
                                        v669 = true;
                                    }
                                    else
                                    {
                                        v669 = false;
                                    }

                                    bool v672;
                                    if (v669)
                                    {
                                        v672 = true;
                                    }
                                    else
                                    {
                                        const bool v670 = (v204 == 3);
                                        bool v671;
                                        if (v670)
                                        {
                                            v671 = true;
                                        }
                                        else
                                        {
                                            v671 = false;
                                        }

                                        v672 = v671;
                                    }

                                    bool v675;
                                    if (v672)
                                    {
                                        v675 = true;
                                    }
                                    else
                                    {
                                        const bool v673 = (v204 == 4);
                                        bool v674;
                                        if (v673)
                                        {
                                            v674 = true;
                                        }
                                        else
                                        {
                                            v674 = false;
                                        }

                                        v675 = v674;
                                    }

                                    bool v678;
                                    if (v675)
                                    {
                                        v678 = true;
                                    }
                                    else
                                    {
                                        const bool v676 = (v204 == 5);
                                        bool v677;
                                        if (v676)
                                        {
                                            v677 = true;
                                        }
                                        else
                                        {
                                            v677 = false;
                                        }

                                        v678 = v677;
                                    }

                                    const bool v679 = (v678 == true);
                                    double v708;
                                    if (v679)
                                    {
                                        const bool v680 = (v205 <= v27);
                                        double v687;
                                        if (v680)
                                        {
                                            const double v681 = (v205 * input.m_settings.m_attackIncrement);
                                            v687 = v681;
                                        }
                                        else
                                        {
                                            const bool v682 = (v205 <= v31);
                                            double v686;
                                            if (v682)
                                            {
                                                v686 = 1.0;
                                            }
                                            else
                                            {
                                                const double v683 = (v205 - v31);
                                                const double v684 = (v683 * input.m_settings.m_decayIncrement);
                                                const double v685 = (1.0 - v684);
                                                v686 = v685;
                                            }

                                            v687 = v686;
                                        }

                                        const bool v688 = (v687 < 0.0);
                                        double v697;
                                        if (v688)
                                        {
                                            v697 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v689 = (v205 <= v27);
                                            double v696;
                                            if (v689)
                                            {
                                                const double v690 = (v205 * input.m_settings.m_attackIncrement);
                                                v696 = v690;
                                            }
                                            else
                                            {
                                                const bool v691 = (v205 <= v31);
                                                double v695;
                                                if (v691)
                                                {
                                                    v695 = 1.0;
                                                }
                                                else
                                                {
                                                    const double v692 = (v205 - v31);
                                                    const double v693 = (v692 * input.m_settings.m_decayIncrement);
                                                    const double v694 = (1.0 - v693);
                                                    v695 = v694;
                                                }

                                                v696 = v695;
                                            }

                                            v697 = v696;
                                        }

                                        const bool v698 = (1.0 < v697);
                                        double v699;
                                        if (v698)
                                        {
                                            v699 = 1.0;
                                        }
                                        else
                                        {
                                            v699 = v697;
                                        }

                                        v708 = v699;
                                    }
                                    else
                                    {
                                        const bool v700 = (v204 == 2);
                                        bool v701;
                                        if (v700)
                                        {
                                            v701 = true;
                                        }
                                        else
                                        {
                                            v701 = false;
                                        }

                                        const bool v702 = (v701 == true);
                                        double v707;
                                        if (v702)
                                        {
                                            const bool v703 = (v205 < 0.0);
                                            double v704;
                                            if (v703)
                                            {
                                                v704 = 0.0;
                                            }
                                            else
                                            {
                                                v704 = v205;
                                            }

                                            const bool v705 = (1.0 < v704);
                                            double v706;
                                            if (v705)
                                            {
                                                v706 = 1.0;
                                            }
                                            else
                                            {
                                                v706 = v704;
                                            }

                                            v707 = v706;
                                        }
                                        else
                                        {
                                            v707 = 0.0;
                                        }

                                        v708 = v707;
                                    }

                                    v876 = 2;
                                    v877 = v708;
                                    v878 = 0.0;
                                }
                                else
                                {
                                    const bool v709 = (v351 == 7);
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
                                        v713 = true;
                                    }
                                    else
                                    {
                                        const bool v711 = (v351 == 4);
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

                                    const bool v714 = (v713 == true);
                                    size_t v873;
                                    double v874;
                                    double v875;
                                    if (v714)
                                    {
                                        const bool v715 = (v204 == 1);
                                        bool v716;
                                        if (v715)
                                        {
                                            v716 = true;
                                        }
                                        else
                                        {
                                            v716 = false;
                                        }

                                        bool v719;
                                        if (v716)
                                        {
                                            v719 = true;
                                        }
                                        else
                                        {
                                            const bool v717 = (v204 == 3);
                                            bool v718;
                                            if (v717)
                                            {
                                                v718 = true;
                                            }
                                            else
                                            {
                                                v718 = false;
                                            }

                                            v719 = v718;
                                        }

                                        bool v722;
                                        if (v719)
                                        {
                                            v722 = true;
                                        }
                                        else
                                        {
                                            const bool v720 = (v204 == 4);
                                            bool v721;
                                            if (v720)
                                            {
                                                v721 = true;
                                            }
                                            else
                                            {
                                                v721 = false;
                                            }

                                            v722 = v721;
                                        }

                                        bool v725;
                                        if (v722)
                                        {
                                            v725 = true;
                                        }
                                        else
                                        {
                                            const bool v723 = (v204 == 5);
                                            bool v724;
                                            if (v723)
                                            {
                                                v724 = true;
                                            }
                                            else
                                            {
                                                v724 = false;
                                            }

                                            v725 = v724;
                                        }

                                        const bool v726 = (v725 == true);
                                        double v755;
                                        if (v726)
                                        {
                                            const bool v727 = (v205 <= v27);
                                            double v734;
                                            if (v727)
                                            {
                                                const double v728 = (v205 * input.m_settings.m_attackIncrement);
                                                v734 = v728;
                                            }
                                            else
                                            {
                                                const bool v729 = (v205 <= v31);
                                                double v733;
                                                if (v729)
                                                {
                                                    v733 = 1.0;
                                                }
                                                else
                                                {
                                                    const double v730 = (v205 - v31);
                                                    const double v731 = (v730 * input.m_settings.m_decayIncrement);
                                                    const double v732 = (1.0 - v731);
                                                    v733 = v732;
                                                }

                                                v734 = v733;
                                            }

                                            const bool v735 = (v734 < 0.0);
                                            double v744;
                                            if (v735)
                                            {
                                                v744 = 0.0;
                                            }
                                            else
                                            {
                                                const bool v736 = (v205 <= v27);
                                                double v743;
                                                if (v736)
                                                {
                                                    const double v737 = (v205 * input.m_settings.m_attackIncrement);
                                                    v743 = v737;
                                                }
                                                else
                                                {
                                                    const bool v738 = (v205 <= v31);
                                                    double v742;
                                                    if (v738)
                                                    {
                                                        v742 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        const double v739 = (v205 - v31);
                                                        const double v740 = (v739 * input.m_settings.m_decayIncrement);
                                                        const double v741 = (1.0 - v740);
                                                        v742 = v741;
                                                    }

                                                    v743 = v742;
                                                }

                                                v744 = v743;
                                            }

                                            const bool v745 = (1.0 < v744);
                                            double v746;
                                            if (v745)
                                            {
                                                v746 = 1.0;
                                            }
                                            else
                                            {
                                                v746 = v744;
                                            }

                                            v755 = v746;
                                        }
                                        else
                                        {
                                            const bool v747 = (v204 == 2);
                                            bool v748;
                                            if (v747)
                                            {
                                                v748 = true;
                                            }
                                            else
                                            {
                                                v748 = false;
                                            }

                                            const bool v749 = (v748 == true);
                                            double v754;
                                            if (v749)
                                            {
                                                const bool v750 = (v205 < 0.0);
                                                double v751;
                                                if (v750)
                                                {
                                                    v751 = 0.0;
                                                }
                                                else
                                                {
                                                    v751 = v205;
                                                }

                                                const bool v752 = (1.0 < v751);
                                                double v753;
                                                if (v752)
                                                {
                                                    v753 = 1.0;
                                                }
                                                else
                                                {
                                                    v753 = v751;
                                                }

                                                v754 = v753;
                                            }
                                            else
                                            {
                                                v754 = 0.0;
                                            }

                                            v755 = v754;
                                        }

                                        const bool v756 = (1.0 <= v755);
                                        size_t v766;
                                        double v767;
                                        double v768;
                                        if (v756)
                                        {
                                            const double v757 = (input.m_edgePhase - v352);
                                            const bool v758 = (v757 < 0.0);
                                            double v760;
                                            if (v758)
                                            {
                                                v760 = 0.0;
                                            }
                                            else
                                            {
                                                const double v759 = (input.m_edgePhase - v352);
                                                v760 = v759;
                                            }

                                            const double v761 = (v570 - v566);
                                            const bool v762 = (v761 < v760);
                                            double v763;
                                            if (v762)
                                            {
                                                v763 = v761;
                                            }
                                            else
                                            {
                                                v763 = v760;
                                            }

                                            const double v764 = (v566 + v763);
                                            const double v765 = (v764 + 0.0);
                                            v766 = 1;
                                            v767 = v765;
                                            v768 = 0.0;
                                        }
                                        else
                                        {
                                            v766 = 4;
                                            v767 = v658;
                                            v768 = v352;
                                        }

                                        v873 = v766;
                                        v874 = v767;
                                        v875 = v768;
                                    }
                                    else
                                    {
                                        const bool v769 = (v351 == 1);
                                        bool v770;
                                        if (v769)
                                        {
                                            v770 = true;
                                        }
                                        else
                                        {
                                            v770 = false;
                                        }

                                        bool v773;
                                        if (v770)
                                        {
                                            v773 = true;
                                        }
                                        else
                                        {
                                            const bool v771 = (v351 == 3);
                                            bool v772;
                                            if (v771)
                                            {
                                                v772 = true;
                                            }
                                            else
                                            {
                                                v772 = false;
                                            }

                                            v773 = v772;
                                        }

                                        const bool v774 = (v773 == true);
                                        size_t v870;
                                        double v871;
                                        double v872;
                                        if (v774)
                                        {
                                            const bool v775 = (v204 == 1);
                                            bool v776;
                                            if (v775)
                                            {
                                                v776 = true;
                                            }
                                            else
                                            {
                                                v776 = false;
                                            }

                                            bool v779;
                                            if (v776)
                                            {
                                                v779 = true;
                                            }
                                            else
                                            {
                                                const bool v777 = (v204 == 3);
                                                bool v778;
                                                if (v777)
                                                {
                                                    v778 = true;
                                                }
                                                else
                                                {
                                                    v778 = false;
                                                }

                                                v779 = v778;
                                            }

                                            bool v782;
                                            if (v779)
                                            {
                                                v782 = true;
                                            }
                                            else
                                            {
                                                const bool v780 = (v204 == 4);
                                                bool v781;
                                                if (v780)
                                                {
                                                    v781 = true;
                                                }
                                                else
                                                {
                                                    v781 = false;
                                                }

                                                v782 = v781;
                                            }

                                            bool v785;
                                            if (v782)
                                            {
                                                v785 = true;
                                            }
                                            else
                                            {
                                                const bool v783 = (v204 == 5);
                                                bool v784;
                                                if (v783)
                                                {
                                                    v784 = true;
                                                }
                                                else
                                                {
                                                    v784 = false;
                                                }

                                                v785 = v784;
                                            }

                                            const bool v786 = (v785 == true);
                                            double v815;
                                            if (v786)
                                            {
                                                const bool v787 = (v205 <= v27);
                                                double v794;
                                                if (v787)
                                                {
                                                    const double v788 = (v205 * input.m_settings.m_attackIncrement);
                                                    v794 = v788;
                                                }
                                                else
                                                {
                                                    const bool v789 = (v205 <= v31);
                                                    double v793;
                                                    if (v789)
                                                    {
                                                        v793 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        const double v790 = (v205 - v31);
                                                        const double v791 = (v790 * input.m_settings.m_decayIncrement);
                                                        const double v792 = (1.0 - v791);
                                                        v793 = v792;
                                                    }

                                                    v794 = v793;
                                                }

                                                const bool v795 = (v794 < 0.0);
                                                double v804;
                                                if (v795)
                                                {
                                                    v804 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v796 = (v205 <= v27);
                                                    double v803;
                                                    if (v796)
                                                    {
                                                        const double v797 = (v205 * input.m_settings.m_attackIncrement);
                                                        v803 = v797;
                                                    }
                                                    else
                                                    {
                                                        const bool v798 = (v205 <= v31);
                                                        double v802;
                                                        if (v798)
                                                        {
                                                            v802 = 1.0;
                                                        }
                                                        else
                                                        {
                                                            const double v799 = (v205 - v31);
                                                            const double v800 = (v799 * input.m_settings.m_decayIncrement);
                                                            const double v801 = (1.0 - v800);
                                                            v802 = v801;
                                                        }

                                                        v803 = v802;
                                                    }

                                                    v804 = v803;
                                                }

                                                const bool v805 = (1.0 < v804);
                                                double v806;
                                                if (v805)
                                                {
                                                    v806 = 1.0;
                                                }
                                                else
                                                {
                                                    v806 = v804;
                                                }

                                                v815 = v806;
                                            }
                                            else
                                            {
                                                const bool v807 = (v204 == 2);
                                                bool v808;
                                                if (v807)
                                                {
                                                    v808 = true;
                                                }
                                                else
                                                {
                                                    v808 = false;
                                                }

                                                const bool v809 = (v808 == true);
                                                double v814;
                                                if (v809)
                                                {
                                                    const bool v810 = (v205 < 0.0);
                                                    double v811;
                                                    if (v810)
                                                    {
                                                        v811 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v811 = v205;
                                                    }

                                                    const bool v812 = (1.0 < v811);
                                                    double v813;
                                                    if (v812)
                                                    {
                                                        v813 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        v813 = v811;
                                                    }

                                                    v814 = v813;
                                                }
                                                else
                                                {
                                                    v814 = 0.0;
                                                }

                                                v815 = v814;
                                            }

                                            const bool v816 = (v815 <= 0.0);
                                            size_t v823;
                                            double v824;
                                            double v825;
                                            if (v816)
                                            {
                                                const double v817 = (input.m_edgePhase - v352);
                                                const bool v818 = (v817 < 0.0);
                                                double v820;
                                                if (v818)
                                                {
                                                    v820 = 0.0;
                                                }
                                                else
                                                {
                                                    const double v819 = (input.m_edgePhase - v352);
                                                    v820 = v819;
                                                }

                                                const double v821 = (v572 + v820);
                                                const double v822 = (v821 + 0.0);
                                                v823 = 1;
                                                v824 = v822;
                                                v825 = 0.0;
                                            }
                                            else
                                            {
                                                v823 = 3;
                                                v824 = v614;
                                                v825 = v352;
                                            }

                                            v870 = v823;
                                            v871 = v824;
                                            v872 = v825;
                                        }
                                        else
                                        {
                                            const bool v826 = (v204 == 1);
                                            bool v827;
                                            if (v826)
                                            {
                                                v827 = true;
                                            }
                                            else
                                            {
                                                v827 = false;
                                            }

                                            bool v830;
                                            if (v827)
                                            {
                                                v830 = true;
                                            }
                                            else
                                            {
                                                const bool v828 = (v204 == 3);
                                                bool v829;
                                                if (v828)
                                                {
                                                    v829 = true;
                                                }
                                                else
                                                {
                                                    v829 = false;
                                                }

                                                v830 = v829;
                                            }

                                            bool v833;
                                            if (v830)
                                            {
                                                v833 = true;
                                            }
                                            else
                                            {
                                                const bool v831 = (v204 == 4);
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

                                            bool v836;
                                            if (v833)
                                            {
                                                v836 = true;
                                            }
                                            else
                                            {
                                                const bool v834 = (v204 == 5);
                                                bool v835;
                                                if (v834)
                                                {
                                                    v835 = true;
                                                }
                                                else
                                                {
                                                    v835 = false;
                                                }

                                                v836 = v835;
                                            }

                                            const bool v837 = (v836 == true);
                                            double v866;
                                            if (v837)
                                            {
                                                const bool v838 = (v205 <= v27);
                                                double v845;
                                                if (v838)
                                                {
                                                    const double v839 = (v205 * input.m_settings.m_attackIncrement);
                                                    v845 = v839;
                                                }
                                                else
                                                {
                                                    const bool v840 = (v205 <= v31);
                                                    double v844;
                                                    if (v840)
                                                    {
                                                        v844 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        const double v841 = (v205 - v31);
                                                        const double v842 = (v841 * input.m_settings.m_decayIncrement);
                                                        const double v843 = (1.0 - v842);
                                                        v844 = v843;
                                                    }

                                                    v845 = v844;
                                                }

                                                const bool v846 = (v845 < 0.0);
                                                double v855;
                                                if (v846)
                                                {
                                                    v855 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v847 = (v205 <= v27);
                                                    double v854;
                                                    if (v847)
                                                    {
                                                        const double v848 = (v205 * input.m_settings.m_attackIncrement);
                                                        v854 = v848;
                                                    }
                                                    else
                                                    {
                                                        const bool v849 = (v205 <= v31);
                                                        double v853;
                                                        if (v849)
                                                        {
                                                            v853 = 1.0;
                                                        }
                                                        else
                                                        {
                                                            const double v850 = (v205 - v31);
                                                            const double v851 = (v850 * input.m_settings.m_decayIncrement);
                                                            const double v852 = (1.0 - v851);
                                                            v853 = v852;
                                                        }

                                                        v854 = v853;
                                                    }

                                                    v855 = v854;
                                                }

                                                const bool v856 = (1.0 < v855);
                                                double v857;
                                                if (v856)
                                                {
                                                    v857 = 1.0;
                                                }
                                                else
                                                {
                                                    v857 = v855;
                                                }

                                                v866 = v857;
                                            }
                                            else
                                            {
                                                const bool v858 = (v204 == 2);
                                                bool v859;
                                                if (v858)
                                                {
                                                    v859 = true;
                                                }
                                                else
                                                {
                                                    v859 = false;
                                                }

                                                const bool v860 = (v859 == true);
                                                double v865;
                                                if (v860)
                                                {
                                                    const bool v861 = (v205 < 0.0);
                                                    double v862;
                                                    if (v861)
                                                    {
                                                        v862 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v862 = v205;
                                                    }

                                                    const bool v863 = (1.0 < v862);
                                                    double v864;
                                                    if (v863)
                                                    {
                                                        v864 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        v864 = v862;
                                                    }

                                                    v865 = v864;
                                                }
                                                else
                                                {
                                                    v865 = 0.0;
                                                }

                                                v866 = v865;
                                            }

                                            const bool v867 = (v866 <= 0.0);
                                            size_t v868;
                                            double v869;
                                            if (v867)
                                            {
                                                v868 = 0;
                                                v869 = 0.0;
                                            }
                                            else
                                            {
                                                v868 = 5;
                                                v869 = v614;
                                            }

                                            v870 = v868;
                                            v871 = v869;
                                            v872 = 0.0;
                                        }

                                        v873 = v870;
                                        v874 = v871;
                                        v875 = v872;
                                    }

                                    v876 = v873;
                                    v877 = v874;
                                    v878 = v875;
                                }

                                v879 = v876;
                                v880 = v877;
                                v881 = v878;
                            }

                            v882 = v879;
                            v883 = v880;
                            v884 = v881;
                        }

                        const bool v885 = (v882 == 1);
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
                        size_t v955;
                        double v956;
                        double v957;
                        if (v887)
                        {
                            const double v888 = (v883 + v122);
                            v955 = 1;
                            v956 = v888;
                            v957 = 0.0;
                        }
                        else
                        {
                            const bool v889 = (v882 == 3);
                            bool v890;
                            if (v889)
                            {
                                v890 = true;
                            }
                            else
                            {
                                v890 = false;
                            }

                            bool v893;
                            if (v890)
                            {
                                v893 = true;
                            }
                            else
                            {
                                const bool v891 = (v882 == 5);
                                bool v892;
                                if (v891)
                                {
                                    v892 = true;
                                }
                                else
                                {
                                    v892 = false;
                                }

                                v893 = v892;
                            }

                            const bool v894 = (v893 == true);
                            size_t v952;
                            double v953;
                            double v954;
                            if (v894)
                            {
                                const double v895 = (v883 + v122);
                                const bool v896 = (v122 < 0.0);
                                bool v897;
                                if (v896)
                                {
                                    v897 = true;
                                }
                                else
                                {
                                    v897 = false;
                                }

                                bool v900;
                                if (v897)
                                {
                                    const bool v898 = (v895 <= 0.0);
                                    bool v899;
                                    if (v898)
                                    {
                                        v899 = true;
                                    }
                                    else
                                    {
                                        v899 = false;
                                    }

                                    v900 = v899;
                                }
                                else
                                {
                                    v900 = false;
                                }

                                const bool v901 = (v900 == true);
                                size_t v918;
                                double v919;
                                double v920;
                                if (v901)
                                {
                                    const bool v902 = (v882 == 5);
                                    bool v903;
                                    if (v902)
                                    {
                                        v903 = true;
                                    }
                                    else
                                    {
                                        v903 = false;
                                    }

                                    const bool v904 = (v903 == true);
                                    size_t v913;
                                    double v914;
                                    if (v904)
                                    {
                                        v913 = 0;
                                        v914 = 0.0;
                                    }
                                    else
                                    {
                                        const double v905 = (input.m_phase - v895);
                                        const double v906 = (v905 - v884);
                                        const bool v907 = (v906 < 0.0);
                                        double v910;
                                        if (v907)
                                        {
                                            v910 = 0.0;
                                        }
                                        else
                                        {
                                            const double v908 = (input.m_phase - v895);
                                            const double v909 = (v908 - v884);
                                            v910 = v909;
                                        }

                                        const double v911 = (v572 + v910);
                                        const double v912 = (v911 + v895);
                                        v913 = 1;
                                        v914 = v912;
                                    }

                                    v918 = v913;
                                    v919 = v914;
                                    v920 = 0.0;
                                }
                                else
                                {
                                    const bool v915 = (v566 < v895);
                                    size_t v916;
                                    double v917;
                                    if (v915)
                                    {
                                        v916 = 1;
                                        v917 = 0.0;
                                    }
                                    else
                                    {
                                        v916 = v882;
                                        v917 = v884;
                                    }

                                    v918 = v916;
                                    v919 = v895;
                                    v920 = v917;
                                }

                                v952 = v918;
                                v953 = v919;
                                v954 = v920;
                            }
                            else
                            {
                                const bool v921 = (v882 == 4);
                                bool v922;
                                if (v921)
                                {
                                    v922 = true;
                                }
                                else
                                {
                                    v922 = false;
                                }

                                const bool v923 = (v922 == true);
                                size_t v949;
                                double v950;
                                double v951;
                                if (v923)
                                {
                                    const double v924 = (v883 + v122);
                                    const bool v925 = (v122 < 0.0);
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
                                        const bool v927 = (v924 <= v570);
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
                                    else
                                    {
                                        v929 = false;
                                    }

                                    const bool v930 = (v929 == true);
                                    size_t v946;
                                    double v947;
                                    double v948;
                                    if (v930)
                                    {
                                        const double v931 = (v924 - v570);
                                        const double v932 = (input.m_phase - v931);
                                        const double v933 = (v932 - v884);
                                        const bool v934 = (v933 < 0.0);
                                        double v937;
                                        if (v934)
                                        {
                                            v937 = 0.0;
                                        }
                                        else
                                        {
                                            const double v935 = (input.m_phase - v931);
                                            const double v936 = (v935 - v884);
                                            v937 = v936;
                                        }

                                        const double v938 = (v570 - v566);
                                        const bool v939 = (v938 < v937);
                                        double v940;
                                        if (v939)
                                        {
                                            v940 = v938;
                                        }
                                        else
                                        {
                                            v940 = v937;
                                        }

                                        const double v941 = (v566 + v940);
                                        const double v942 = (v941 + v931);
                                        v946 = 1;
                                        v947 = v942;
                                        v948 = 0.0;
                                    }
                                    else
                                    {
                                        const bool v943 = (v572 < v924);
                                        size_t v944;
                                        double v945;
                                        if (v943)
                                        {
                                            v944 = 1;
                                            v945 = 0.0;
                                        }
                                        else
                                        {
                                            v944 = v882;
                                            v945 = v884;
                                        }

                                        v946 = v944;
                                        v947 = v924;
                                        v948 = v945;
                                    }

                                    v949 = v946;
                                    v950 = v947;
                                    v951 = v948;
                                }
                                else
                                {
                                    v949 = v882;
                                    v950 = v883;
                                    v951 = v884;
                                }

                                v952 = v949;
                                v953 = v950;
                                v954 = v951;
                            }

                            v955 = v952;
                            v956 = v953;
                            v957 = v954;
                        }

                        v1109 = v955;
                        v1110 = v956;
                        v1111 = v957;
                        v1112 = v353;
                        v1113 = v566;
                        v1114 = v570;
                        v1115 = v572;
                    }
                    else
                    {
                        bool v958;
                        if (input.m_forwardCrossing)
                        {
                            v958 = true;
                        }
                        else
                        {
                            v958 = input.m_backwardCrossing;
                        }

                        const bool v959 = (v958 == true);
                        size_t v1106;
                        double v1107;
                        double v1108;
                        if (v959)
                        {
                            const bool v960 = (v204 == 1);
                            bool v961;
                            if (v960)
                            {
                                v961 = true;
                            }
                            else
                            {
                                v961 = false;
                            }

                            const bool v962 = (v961 == true);
                            size_t v1030;
                            double v1031;
                            double v1032;
                            if (v962)
                            {
                                const double v963 = (v205 + v122);
                                v1030 = 1;
                                v1031 = v963;
                                v1032 = 0.0;
                            }
                            else
                            {
                                const bool v964 = (v204 == 3);
                                bool v965;
                                if (v964)
                                {
                                    v965 = true;
                                }
                                else
                                {
                                    v965 = false;
                                }

                                bool v968;
                                if (v965)
                                {
                                    v968 = true;
                                }
                                else
                                {
                                    const bool v966 = (v204 == 5);
                                    bool v967;
                                    if (v966)
                                    {
                                        v967 = true;
                                    }
                                    else
                                    {
                                        v967 = false;
                                    }

                                    v968 = v967;
                                }

                                const bool v969 = (v968 == true);
                                size_t v1027;
                                double v1028;
                                double v1029;
                                if (v969)
                                {
                                    const double v970 = (v205 + v122);
                                    const bool v971 = (v122 < 0.0);
                                    bool v972;
                                    if (v971)
                                    {
                                        v972 = true;
                                    }
                                    else
                                    {
                                        v972 = false;
                                    }

                                    bool v975;
                                    if (v972)
                                    {
                                        const bool v973 = (v970 <= 0.0);
                                        bool v974;
                                        if (v973)
                                        {
                                            v974 = true;
                                        }
                                        else
                                        {
                                            v974 = false;
                                        }

                                        v975 = v974;
                                    }
                                    else
                                    {
                                        v975 = false;
                                    }

                                    const bool v976 = (v975 == true);
                                    size_t v993;
                                    double v994;
                                    double v995;
                                    if (v976)
                                    {
                                        const bool v977 = (v204 == 5);
                                        bool v978;
                                        if (v977)
                                        {
                                            v978 = true;
                                        }
                                        else
                                        {
                                            v978 = false;
                                        }

                                        const bool v979 = (v978 == true);
                                        size_t v988;
                                        double v989;
                                        if (v979)
                                        {
                                            v988 = 0;
                                            v989 = 0.0;
                                        }
                                        else
                                        {
                                            const double v980 = (input.m_phase - v970);
                                            const double v981 = (v980 - v206);
                                            const bool v982 = (v981 < 0.0);
                                            double v985;
                                            if (v982)
                                            {
                                                v985 = 0.0;
                                            }
                                            else
                                            {
                                                const double v983 = (input.m_phase - v970);
                                                const double v984 = (v983 - v206);
                                                v985 = v984;
                                            }

                                            const double v986 = (v33 + v985);
                                            const double v987 = (v986 + v970);
                                            v988 = 1;
                                            v989 = v987;
                                        }

                                        v993 = v988;
                                        v994 = v989;
                                        v995 = 0.0;
                                    }
                                    else
                                    {
                                        const bool v990 = (v27 < v970);
                                        size_t v991;
                                        double v992;
                                        if (v990)
                                        {
                                            v991 = 1;
                                            v992 = 0.0;
                                        }
                                        else
                                        {
                                            v991 = v204;
                                            v992 = v206;
                                        }

                                        v993 = v991;
                                        v994 = v970;
                                        v995 = v992;
                                    }

                                    v1027 = v993;
                                    v1028 = v994;
                                    v1029 = v995;
                                }
                                else
                                {
                                    const bool v996 = (v204 == 4);
                                    bool v997;
                                    if (v996)
                                    {
                                        v997 = true;
                                    }
                                    else
                                    {
                                        v997 = false;
                                    }

                                    const bool v998 = (v997 == true);
                                    size_t v1024;
                                    double v1025;
                                    double v1026;
                                    if (v998)
                                    {
                                        const double v999 = (v205 + v122);
                                        const bool v1000 = (v122 < 0.0);
                                        bool v1001;
                                        if (v1000)
                                        {
                                            v1001 = true;
                                        }
                                        else
                                        {
                                            v1001 = false;
                                        }

                                        bool v1004;
                                        if (v1001)
                                        {
                                            const bool v1002 = (v999 <= v31);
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
                                        else
                                        {
                                            v1004 = false;
                                        }

                                        const bool v1005 = (v1004 == true);
                                        size_t v1021;
                                        double v1022;
                                        double v1023;
                                        if (v1005)
                                        {
                                            const double v1006 = (v999 - v31);
                                            const double v1007 = (input.m_phase - v1006);
                                            const double v1008 = (v1007 - v206);
                                            const bool v1009 = (v1008 < 0.0);
                                            double v1012;
                                            if (v1009)
                                            {
                                                v1012 = 0.0;
                                            }
                                            else
                                            {
                                                const double v1010 = (input.m_phase - v1006);
                                                const double v1011 = (v1010 - v206);
                                                v1012 = v1011;
                                            }

                                            const double v1013 = (v31 - v27);
                                            const bool v1014 = (v1013 < v1012);
                                            double v1015;
                                            if (v1014)
                                            {
                                                v1015 = v1013;
                                            }
                                            else
                                            {
                                                v1015 = v1012;
                                            }

                                            const double v1016 = (v27 + v1015);
                                            const double v1017 = (v1016 + v1006);
                                            v1021 = 1;
                                            v1022 = v1017;
                                            v1023 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v1018 = (v33 < v999);
                                            size_t v1019;
                                            double v1020;
                                            if (v1018)
                                            {
                                                v1019 = 1;
                                                v1020 = 0.0;
                                            }
                                            else
                                            {
                                                v1019 = v204;
                                                v1020 = v206;
                                            }

                                            v1021 = v1019;
                                            v1022 = v999;
                                            v1023 = v1020;
                                        }

                                        v1024 = v1021;
                                        v1025 = v1022;
                                        v1026 = v1023;
                                    }
                                    else
                                    {
                                        v1024 = v204;
                                        v1025 = v205;
                                        v1026 = v206;
                                    }

                                    v1027 = v1024;
                                    v1028 = v1025;
                                    v1029 = v1026;
                                }

                                v1030 = v1027;
                                v1031 = v1028;
                                v1032 = v1029;
                            }

                            v1106 = v1030;
                            v1107 = v1031;
                            v1108 = v1032;
                        }
                        else
                        {
                            const bool v1033 = (v15 == 1);
                            bool v1034;
                            if (v1033)
                            {
                                v1034 = true;
                            }
                            else
                            {
                                v1034 = false;
                            }

                            const bool v1035 = (v1034 == true);
                            size_t v1103;
                            double v1104;
                            double v1105;
                            if (v1035)
                            {
                                const double v1036 = (v110 + input.m_deltas.m_deltaPhase);
                                v1103 = 1;
                                v1104 = v1036;
                                v1105 = 0.0;
                            }
                            else
                            {
                                const bool v1037 = (v15 == 3);
                                bool v1038;
                                if (v1037)
                                {
                                    v1038 = true;
                                }
                                else
                                {
                                    v1038 = false;
                                }

                                bool v1041;
                                if (v1038)
                                {
                                    v1041 = true;
                                }
                                else
                                {
                                    const bool v1039 = (v15 == 5);
                                    bool v1040;
                                    if (v1039)
                                    {
                                        v1040 = true;
                                    }
                                    else
                                    {
                                        v1040 = false;
                                    }

                                    v1041 = v1040;
                                }

                                const bool v1042 = (v1041 == true);
                                size_t v1100;
                                double v1101;
                                double v1102;
                                if (v1042)
                                {
                                    const double v1043 = (v110 + input.m_deltas.m_deltaPhase);
                                    const bool v1044 = (input.m_deltas.m_deltaPhase < 0.0);
                                    bool v1045;
                                    if (v1044)
                                    {
                                        v1045 = true;
                                    }
                                    else
                                    {
                                        v1045 = false;
                                    }

                                    bool v1048;
                                    if (v1045)
                                    {
                                        const bool v1046 = (v1043 <= 0.0);
                                        bool v1047;
                                        if (v1046)
                                        {
                                            v1047 = true;
                                        }
                                        else
                                        {
                                            v1047 = false;
                                        }

                                        v1048 = v1047;
                                    }
                                    else
                                    {
                                        v1048 = false;
                                    }

                                    const bool v1049 = (v1048 == true);
                                    size_t v1066;
                                    double v1067;
                                    double v1068;
                                    if (v1049)
                                    {
                                        const bool v1050 = (v15 == 5);
                                        bool v1051;
                                        if (v1050)
                                        {
                                            v1051 = true;
                                        }
                                        else
                                        {
                                            v1051 = false;
                                        }

                                        const bool v1052 = (v1051 == true);
                                        size_t v1061;
                                        double v1062;
                                        if (v1052)
                                        {
                                            v1061 = 0;
                                            v1062 = 0.0;
                                        }
                                        else
                                        {
                                            const double v1053 = (input.m_phase - v1043);
                                            const double v1054 = (v1053 - v17);
                                            const bool v1055 = (v1054 < 0.0);
                                            double v1058;
                                            if (v1055)
                                            {
                                                v1058 = 0.0;
                                            }
                                            else
                                            {
                                                const double v1056 = (input.m_phase - v1043);
                                                const double v1057 = (v1056 - v17);
                                                v1058 = v1057;
                                            }

                                            const double v1059 = (v33 + v1058);
                                            const double v1060 = (v1059 + v1043);
                                            v1061 = 1;
                                            v1062 = v1060;
                                        }

                                        v1066 = v1061;
                                        v1067 = v1062;
                                        v1068 = 0.0;
                                    }
                                    else
                                    {
                                        const bool v1063 = (v27 < v1043);
                                        size_t v1064;
                                        double v1065;
                                        if (v1063)
                                        {
                                            v1064 = 1;
                                            v1065 = 0.0;
                                        }
                                        else
                                        {
                                            v1064 = v15;
                                            v1065 = v17;
                                        }

                                        v1066 = v1064;
                                        v1067 = v1043;
                                        v1068 = v1065;
                                    }

                                    v1100 = v1066;
                                    v1101 = v1067;
                                    v1102 = v1068;
                                }
                                else
                                {
                                    const bool v1069 = (v15 == 4);
                                    bool v1070;
                                    if (v1069)
                                    {
                                        v1070 = true;
                                    }
                                    else
                                    {
                                        v1070 = false;
                                    }

                                    const bool v1071 = (v1070 == true);
                                    size_t v1097;
                                    double v1098;
                                    double v1099;
                                    if (v1071)
                                    {
                                        const double v1072 = (v110 + input.m_deltas.m_deltaPhase);
                                        const bool v1073 = (input.m_deltas.m_deltaPhase < 0.0);
                                        bool v1074;
                                        if (v1073)
                                        {
                                            v1074 = true;
                                        }
                                        else
                                        {
                                            v1074 = false;
                                        }

                                        bool v1077;
                                        if (v1074)
                                        {
                                            const bool v1075 = (v1072 <= v31);
                                            bool v1076;
                                            if (v1075)
                                            {
                                                v1076 = true;
                                            }
                                            else
                                            {
                                                v1076 = false;
                                            }

                                            v1077 = v1076;
                                        }
                                        else
                                        {
                                            v1077 = false;
                                        }

                                        const bool v1078 = (v1077 == true);
                                        size_t v1094;
                                        double v1095;
                                        double v1096;
                                        if (v1078)
                                        {
                                            const double v1079 = (v1072 - v31);
                                            const double v1080 = (input.m_phase - v1079);
                                            const double v1081 = (v1080 - v17);
                                            const bool v1082 = (v1081 < 0.0);
                                            double v1085;
                                            if (v1082)
                                            {
                                                v1085 = 0.0;
                                            }
                                            else
                                            {
                                                const double v1083 = (input.m_phase - v1079);
                                                const double v1084 = (v1083 - v17);
                                                v1085 = v1084;
                                            }

                                            const double v1086 = (v31 - v27);
                                            const bool v1087 = (v1086 < v1085);
                                            double v1088;
                                            if (v1087)
                                            {
                                                v1088 = v1086;
                                            }
                                            else
                                            {
                                                v1088 = v1085;
                                            }

                                            const double v1089 = (v27 + v1088);
                                            const double v1090 = (v1089 + v1079);
                                            v1094 = 1;
                                            v1095 = v1090;
                                            v1096 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v1091 = (v33 < v1072);
                                            size_t v1092;
                                            double v1093;
                                            if (v1091)
                                            {
                                                v1092 = 1;
                                                v1093 = 0.0;
                                            }
                                            else
                                            {
                                                v1092 = v15;
                                                v1093 = v17;
                                            }

                                            v1094 = v1092;
                                            v1095 = v1072;
                                            v1096 = v1093;
                                        }

                                        v1097 = v1094;
                                        v1098 = v1095;
                                        v1099 = v1096;
                                    }
                                    else
                                    {
                                        v1097 = v15;
                                        v1098 = v110;
                                        v1099 = v17;
                                    }

                                    v1100 = v1097;
                                    v1101 = v1098;
                                    v1102 = v1099;
                                }

                                v1103 = v1100;
                                v1104 = v1101;
                                v1105 = v1102;
                            }

                            v1106 = v1103;
                            v1107 = v1104;
                            v1108 = v1105;
                        }

                        v1109 = v1106;
                        v1110 = v1107;
                        v1111 = v1108;
                        v1112 = v18;
                        v1113 = v27;
                        v1114 = v31;
                        v1115 = v33;
                    }

                    v1116 = v1109;
                    v1117 = v1110;
                    v1118 = v1111;
                    v1119 = v1112;
                    v1120 = v1113;
                    v1121 = v1114;
                    v1122 = v1115;
                }

                v1123 = v1116;
                v1124 = v1117;
                v1125 = v1118;
                v1126 = v1119;
                v1127 = v1120;
                v1128 = v1121;
                v1129 = v1122;
            }

            bool v1130;
            if (input.m_forwardCrossing)
            {
                v1130 = true;
            }
            else
            {
                v1130 = input.m_backwardCrossing;
            }

            const bool v1131 = (v1130 == true);
            bool v1132;
            double v1133;
            if (v1131)
            {
                v1132 = false;
                v1133 = double{};
            }
            else
            {
                v1132 = v25;
                v1133 = v26;
            }

            const bool v1134 = !input.m_transportRunning;
            const bool v1135 = (v1134 == true);
            bool v1142;
            double v1143;
            if (v1135)
            {
                v1142 = false;
                v1143 = double{};
            }
            else
            {
                const bool v1136 = (input.m_deltas.m_deltaPhase < 0.0);
                bool v1140;
                double v1141;
                if (v1136)
                {
                    double v1139;
                    if (v1132)
                    {
                        const bool v1137 = (v1133 < input.m_phase);
                        double v1138;
                        if (v1137)
                        {
                            v1138 = v1133;
                        }
                        else
                        {
                            v1138 = input.m_phase;
                        }

                        v1139 = v1138;
                    }
                    else
                    {
                        v1139 = input.m_phase;
                    }

                    v1140 = true;
                    v1141 = v1139;
                }
                else
                {
                    v1140 = v1132;
                    v1141 = v1133;
                }

                v1142 = v1140;
                v1143 = v1141;
            }

            const bool v1144 = true;
            const double v1145 = input.m_settings.m_attackIncrement;
            const double v1146 = input.m_settings.m_decayIncrement;
            state.m_voice.m_envelope.m_mode = v1123;
            state.m_voice.m_envelope.m_coordinate = v1124;
            state.m_voice.m_envelope.m_targetEntry = v1125;
            state.m_voice.m_holdFactor = v1126;
            state.m_voice.m_lastCurve.m_present = v1144;
            state.m_voice.m_lastCurve.m_value.m_attackIncrement = v1145;
            state.m_voice.m_lastCurve.m_value.m_decayIncrement = v1146;
            state.m_voice.m_lastCurve.m_value.m_attackEnd = v1127;
            state.m_voice.m_lastCurve.m_value.m_holdEnd = v1128;
            state.m_voice.m_lastCurve.m_value.m_decayEnd = v1129;
            state.m_voice.m_lowestPhase.m_present = v1142;
            state.m_voice.m_lowestPhase.m_value = v1143;
            const bool v1147 = (v1123 == 1);
            bool v1148;
            if (v1147)
            {
                v1148 = true;
            }
            else
            {
                v1148 = false;
            }

            bool v1151;
            if (v1148)
            {
                v1151 = true;
            }
            else
            {
                const bool v1149 = (v1123 == 3);
                bool v1150;
                if (v1149)
                {
                    v1150 = true;
                }
                else
                {
                    v1150 = false;
                }

                v1151 = v1150;
            }

            bool v1154;
            if (v1151)
            {
                v1154 = true;
            }
            else
            {
                const bool v1152 = (v1123 == 4);
                bool v1153;
                if (v1152)
                {
                    v1153 = true;
                }
                else
                {
                    v1153 = false;
                }

                v1154 = v1153;
            }

            bool v1157;
            if (v1154)
            {
                v1157 = true;
            }
            else
            {
                const bool v1155 = (v1123 == 5);
                bool v1156;
                if (v1155)
                {
                    v1156 = true;
                }
                else
                {
                    v1156 = false;
                }

                v1157 = v1156;
            }

            const bool v1158 = (v1157 == true);
            double v1187;
            if (v1158)
            {
                const bool v1159 = (v1124 <= v1127);
                double v1166;
                if (v1159)
                {
                    const double v1160 = (v1124 * input.m_settings.m_attackIncrement);
                    v1166 = v1160;
                }
                else
                {
                    const bool v1161 = (v1124 <= v1128);
                    double v1165;
                    if (v1161)
                    {
                        v1165 = 1.0;
                    }
                    else
                    {
                        const double v1162 = (v1124 - v1128);
                        const double v1163 = (v1162 * input.m_settings.m_decayIncrement);
                        const double v1164 = (1.0 - v1163);
                        v1165 = v1164;
                    }

                    v1166 = v1165;
                }

                const bool v1167 = (v1166 < 0.0);
                double v1176;
                if (v1167)
                {
                    v1176 = 0.0;
                }
                else
                {
                    const bool v1168 = (v1124 <= v1127);
                    double v1175;
                    if (v1168)
                    {
                        const double v1169 = (v1124 * input.m_settings.m_attackIncrement);
                        v1175 = v1169;
                    }
                    else
                    {
                        const bool v1170 = (v1124 <= v1128);
                        double v1174;
                        if (v1170)
                        {
                            v1174 = 1.0;
                        }
                        else
                        {
                            const double v1171 = (v1124 - v1128);
                            const double v1172 = (v1171 * input.m_settings.m_decayIncrement);
                            const double v1173 = (1.0 - v1172);
                            v1174 = v1173;
                        }

                        v1175 = v1174;
                    }

                    v1176 = v1175;
                }

                const bool v1177 = (1.0 < v1176);
                double v1178;
                if (v1177)
                {
                    v1178 = 1.0;
                }
                else
                {
                    v1178 = v1176;
                }

                v1187 = v1178;
            }
            else
            {
                const bool v1179 = (v1123 == 2);
                bool v1180;
                if (v1179)
                {
                    v1180 = true;
                }
                else
                {
                    v1180 = false;
                }

                const bool v1181 = (v1180 == true);
                double v1186;
                if (v1181)
                {
                    const bool v1182 = (v1124 < 0.0);
                    double v1183;
                    if (v1182)
                    {
                        v1183 = 0.0;
                    }
                    else
                    {
                        v1183 = v1124;
                    }

                    const bool v1184 = (1.0 < v1183);
                    double v1185;
                    if (v1184)
                    {
                        v1185 = 1.0;
                    }
                    else
                    {
                        v1185 = v1183;
                    }

                    v1186 = v1185;
                }
                else
                {
                    v1186 = 0.0;
                }

                v1187 = v1186;
            }

            const bool v1188 = (v1123 == 1);
            bool v1189;
            if (v1188)
            {
                v1189 = true;
            }
            else
            {
                v1189 = false;
            }

            const bool v1190 = (v1189 == true);
            bool v1198;
            if (v1190)
            {
                const bool v1191 = (v1124 < 0.0);
                bool v1192;
                if (v1191)
                {
                    v1192 = true;
                }
                else
                {
                    v1192 = false;
                }

                bool v1195;
                if (v1192)
                {
                    v1195 = true;
                }
                else
                {
                    const bool v1193 = (v1129 <= v1124);
                    bool v1194;
                    if (v1193)
                    {
                        v1194 = true;
                    }
                    else
                    {
                        v1194 = false;
                    }

                    v1195 = v1194;
                }

                v1198 = v1195;
            }
            else
            {
                const bool v1196 = (v1187 <= 0.0);
                bool v1197;
                if (v1196)
                {
                    v1197 = true;
                }
                else
                {
                    v1197 = false;
                }

                v1198 = v1197;
            }

            const bool v1199 = (v1123 == 2);
            bool v1200;
            if (v1199)
            {
                v1200 = true;
            }
            else
            {
                v1200 = false;
            }

            bool v1203;
            if (v1200)
            {
                const bool v1201 = (0.0 < v1187);
                bool v1202;
                if (v1201)
                {
                    v1202 = true;
                }
                else
                {
                    v1202 = false;
                }

                v1203 = v1202;
            }
            else
            {
                v1203 = false;
            }

            v2406 = v1187;
            v2407 = v1198;
            v2408 = v1203;
        }
        else
        {
            const size_t v1204 = state.m_voice.m_envelope.m_mode;
            const double v1205 = state.m_voice.m_envelope.m_coordinate;
            const double v1206 = state.m_voice.m_envelope.m_targetEntry;
            const double v1207 = state.m_voice.m_holdFactor;
            const bool v1208 = state.m_voice.m_lastCurve.m_present;
            const double v1209 = state.m_voice.m_lastCurve.m_value.m_attackIncrement;
            const double v1210 = state.m_voice.m_lastCurve.m_value.m_decayIncrement;
            const double v1211 = state.m_voice.m_lastCurve.m_value.m_attackEnd;
            const double v1212 = state.m_voice.m_lastCurve.m_value.m_holdEnd;
            const double v1213 = state.m_voice.m_lastCurve.m_value.m_decayEnd;
            const bool v1214 = state.m_voice.m_lowestPhase.m_present;
            const double v1215 = state.m_voice.m_lowestPhase.m_value;
            const bool v1216 = (input.m_started == true);
            size_t v1217;
            double v1218;
            double v1219;
            double v1220;
            bool v1221;
            double v1222;
            double v1223;
            double v1224;
            double v1225;
            double v1226;
            bool v1227;
            double v1228;
            if (v1216)
            {
                v1217 = 0;
                v1218 = 0.0;
                v1219 = 0.0;
                v1220 = 1.0;
                v1221 = false;
                v1222 = double{};
                v1223 = double{};
                v1224 = double{};
                v1225 = double{};
                v1226 = double{};
                v1227 = false;
                v1228 = double{};
            }
            else
            {
                v1217 = v1204;
                v1218 = v1205;
                v1219 = v1206;
                v1220 = v1207;
                v1221 = v1208;
                v1222 = v1209;
                v1223 = v1210;
                v1224 = v1211;
                v1225 = v1212;
                v1226 = v1213;
                v1227 = v1214;
                v1228 = v1215;
            }

            const double v1229 = (1.0 / input.m_settings.m_attackIncrement);
            const double v1230 = (input.m_settings.m_holdLoops * v1220);
            const bool v1231 = (0.0 < v1230);
            double v1232;
            if (v1231)
            {
                v1232 = v1230;
            }
            else
            {
                v1232 = 0.0;
            }

            const double v1233 = (v1229 + v1232);
            const double v1234 = (1.0 / input.m_settings.m_decayIncrement);
            const double v1235 = (v1233 + v1234);
            double v1312;
            if (v1221)
            {
                const bool v1236 = (v1217 == 1);
                bool v1237;
                if (v1236)
                {
                    v1237 = true;
                }
                else
                {
                    v1237 = false;
                }

                bool v1240;
                if (v1237)
                {
                    v1240 = true;
                }
                else
                {
                    const bool v1238 = (v1217 == 3);
                    bool v1239;
                    if (v1238)
                    {
                        v1239 = true;
                    }
                    else
                    {
                        v1239 = false;
                    }

                    v1240 = v1239;
                }

                bool v1243;
                if (v1240)
                {
                    v1243 = true;
                }
                else
                {
                    const bool v1241 = (v1217 == 4);
                    bool v1242;
                    if (v1241)
                    {
                        v1242 = true;
                    }
                    else
                    {
                        v1242 = false;
                    }

                    v1243 = v1242;
                }

                bool v1246;
                if (v1243)
                {
                    v1246 = true;
                }
                else
                {
                    const bool v1244 = (v1217 == 5);
                    bool v1245;
                    if (v1244)
                    {
                        v1245 = true;
                    }
                    else
                    {
                        v1245 = false;
                    }

                    v1246 = v1245;
                }

                const bool v1247 = !v1246;
                const bool v1248 = (v1247 == true);
                double v1311;
                if (v1248)
                {
                    v1311 = v1218;
                }
                else
                {
                    const bool v1249 = (v1218 <= v1224);
                    double v1310;
                    if (v1249)
                    {
                        const bool v1250 = (v1224 <= v1229);
                        bool v1251;
                        if (v1250)
                        {
                            v1251 = true;
                        }
                        else
                        {
                            v1251 = false;
                        }

                        bool v1254;
                        if (v1251)
                        {
                            const bool v1252 = (v1229 <= v1224);
                            bool v1253;
                            if (v1252)
                            {
                                v1253 = true;
                            }
                            else
                            {
                                v1253 = false;
                            }

                            v1254 = v1253;
                        }
                        else
                        {
                            v1254 = false;
                        }

                        const bool v1255 = (v1254 == true);
                        double v1258;
                        if (v1255)
                        {
                            v1258 = v1218;
                        }
                        else
                        {
                            const double v1256 = (v1218 * v1222);
                            const double v1257 = (v1256 / input.m_settings.m_attackIncrement);
                            v1258 = v1257;
                        }

                        v1310 = v1258;
                    }
                    else
                    {
                        const bool v1259 = (v1218 <= v1225);
                        double v1309;
                        if (v1259)
                        {
                            const double v1260 = (v1225 - v1224);
                            const double v1261 = (v1233 - v1229);
                            const bool v1262 = (v1260 <= 0.0);
                            double v1280;
                            if (v1262)
                            {
                                v1280 = v1233;
                            }
                            else
                            {
                                const bool v1263 = (v1224 <= v1229);
                                bool v1264;
                                if (v1263)
                                {
                                    v1264 = true;
                                }
                                else
                                {
                                    v1264 = false;
                                }

                                bool v1267;
                                if (v1264)
                                {
                                    const bool v1265 = (v1229 <= v1224);
                                    bool v1266;
                                    if (v1265)
                                    {
                                        v1266 = true;
                                    }
                                    else
                                    {
                                        v1266 = false;
                                    }

                                    v1267 = v1266;
                                }
                                else
                                {
                                    v1267 = false;
                                }

                                bool v1270;
                                if (v1267)
                                {
                                    const bool v1268 = (v1260 <= v1261);
                                    bool v1269;
                                    if (v1268)
                                    {
                                        v1269 = true;
                                    }
                                    else
                                    {
                                        v1269 = false;
                                    }

                                    v1270 = v1269;
                                }
                                else
                                {
                                    v1270 = false;
                                }

                                bool v1273;
                                if (v1270)
                                {
                                    const bool v1271 = (v1261 <= v1260);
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
                                else
                                {
                                    v1273 = false;
                                }

                                const bool v1274 = (v1273 == true);
                                double v1279;
                                if (v1274)
                                {
                                    v1279 = v1218;
                                }
                                else
                                {
                                    const double v1275 = (v1218 - v1224);
                                    const double v1276 = (v1275 / v1260);
                                    const double v1277 = (v1276 * v1261);
                                    const double v1278 = (v1229 + v1277);
                                    v1279 = v1278;
                                }

                                v1280 = v1279;
                            }

                            v1309 = v1280;
                        }
                        else
                        {
                            const bool v1281 = (v1218 <= v1226);
                            double v1308;
                            if (v1281)
                            {
                                const bool v1282 = (v1225 <= v1233);
                                bool v1283;
                                if (v1282)
                                {
                                    v1283 = true;
                                }
                                else
                                {
                                    v1283 = false;
                                }

                                bool v1286;
                                if (v1283)
                                {
                                    const bool v1284 = (v1233 <= v1225);
                                    bool v1285;
                                    if (v1284)
                                    {
                                        v1285 = true;
                                    }
                                    else
                                    {
                                        v1285 = false;
                                    }

                                    v1286 = v1285;
                                }
                                else
                                {
                                    v1286 = false;
                                }

                                bool v1289;
                                if (v1286)
                                {
                                    const bool v1287 = (v1226 <= v1235);
                                    bool v1288;
                                    if (v1287)
                                    {
                                        v1288 = true;
                                    }
                                    else
                                    {
                                        v1288 = false;
                                    }

                                    v1289 = v1288;
                                }
                                else
                                {
                                    v1289 = false;
                                }

                                bool v1292;
                                if (v1289)
                                {
                                    const bool v1290 = (v1235 <= v1226);
                                    bool v1291;
                                    if (v1290)
                                    {
                                        v1291 = true;
                                    }
                                    else
                                    {
                                        v1291 = false;
                                    }

                                    v1292 = v1291;
                                }
                                else
                                {
                                    v1292 = false;
                                }

                                const bool v1293 = (v1292 == true);
                                double v1298;
                                if (v1293)
                                {
                                    v1298 = v1218;
                                }
                                else
                                {
                                    const double v1294 = (v1218 - v1225);
                                    const double v1295 = (v1294 * v1223);
                                    const double v1296 = (v1295 / input.m_settings.m_decayIncrement);
                                    const double v1297 = (v1233 + v1296);
                                    v1298 = v1297;
                                }

                                v1308 = v1298;
                            }
                            else
                            {
                                const bool v1299 = (v1226 <= v1235);
                                bool v1300;
                                if (v1299)
                                {
                                    v1300 = true;
                                }
                                else
                                {
                                    v1300 = false;
                                }

                                bool v1303;
                                if (v1300)
                                {
                                    const bool v1301 = (v1235 <= v1226);
                                    bool v1302;
                                    if (v1301)
                                    {
                                        v1302 = true;
                                    }
                                    else
                                    {
                                        v1302 = false;
                                    }

                                    v1303 = v1302;
                                }
                                else
                                {
                                    v1303 = false;
                                }

                                const bool v1304 = (v1303 == true);
                                double v1307;
                                if (v1304)
                                {
                                    v1307 = v1218;
                                }
                                else
                                {
                                    const double v1305 = (v1218 - v1226);
                                    const double v1306 = (v1235 + v1305);
                                    v1307 = v1306;
                                }

                                v1308 = v1307;
                            }

                            v1309 = v1308;
                        }

                        v1310 = v1309;
                    }

                    v1311 = v1310;
                }

                v1312 = v1311;
            }
            else
            {
                v1312 = v1218;
            }

            const bool v1313 = (input.m_backwardCrossing == true);
            double v1324;
            if (v1313)
            {
                const bool v1314 = (input.m_deltas.m_deltaPhase <= input.m_subsampleTrigger);
                double v1317;
                if (v1314)
                {
                    const bool v1315 = (input.m_subsampleTrigger <= 0.0);
                    double v1316;
                    if (v1315)
                    {
                        v1316 = input.m_subsampleTrigger;
                    }
                    else
                    {
                        v1316 = input.m_deltas.m_deltaPhase;
                    }

                    v1317 = v1316;
                }
                else
                {
                    v1317 = input.m_deltas.m_deltaPhase;
                }

                v1324 = v1317;
            }
            else
            {
                const bool v1318 = (input.m_forwardCrossing == true);
                double v1323;
                if (v1318)
                {
                    const bool v1319 = (0.0 <= input.m_subsampleTrigger);
                    double v1322;
                    if (v1319)
                    {
                        const bool v1320 = (input.m_subsampleTrigger <= input.m_deltas.m_deltaPhase);
                        double v1321;
                        if (v1320)
                        {
                            v1321 = input.m_subsampleTrigger;
                        }
                        else
                        {
                            v1321 = 0.0;
                        }

                        v1322 = v1321;
                    }
                    else
                    {
                        v1322 = 0.0;
                    }

                    v1323 = v1322;
                }
                else
                {
                    v1323 = 0.0;
                }

                v1324 = v1323;
            }

            const double v1325 = (input.m_deltas.m_deltaPhase - v1324);
            bool v1326;
            if (input.m_forwardCrossing)
            {
                v1326 = true;
            }
            else
            {
                v1326 = input.m_backwardCrossing;
            }

            bool v1327;
            if (v1326)
            {
                v1327 = true;
            }
            else
            {
                v1327 = input.m_trigger;
            }

            const bool v1328 = (v1327 == true);
            size_t v1406;
            double v1407;
            double v1408;
            if (v1328)
            {
                const bool v1329 = (v1217 == 1);
                bool v1330;
                if (v1329)
                {
                    v1330 = true;
                }
                else
                {
                    v1330 = false;
                }

                const bool v1331 = (v1330 == true);
                size_t v1403;
                double v1404;
                double v1405;
                if (v1331)
                {
                    const double v1332 = (v1312 + v1325);
                    v1403 = 1;
                    v1404 = v1332;
                    v1405 = 0.0;
                }
                else
                {
                    const bool v1333 = (v1217 == 3);
                    bool v1334;
                    if (v1333)
                    {
                        v1334 = true;
                    }
                    else
                    {
                        v1334 = false;
                    }

                    bool v1337;
                    if (v1334)
                    {
                        v1337 = true;
                    }
                    else
                    {
                        const bool v1335 = (v1217 == 5);
                        bool v1336;
                        if (v1335)
                        {
                            v1336 = true;
                        }
                        else
                        {
                            v1336 = false;
                        }

                        v1337 = v1336;
                    }

                    const bool v1338 = (v1337 == true);
                    size_t v1400;
                    double v1401;
                    double v1402;
                    if (v1338)
                    {
                        const double v1339 = (v1312 + v1325);
                        const bool v1340 = (v1325 < 0.0);
                        bool v1341;
                        if (v1340)
                        {
                            v1341 = true;
                        }
                        else
                        {
                            v1341 = false;
                        }

                        bool v1344;
                        if (v1341)
                        {
                            const bool v1342 = (v1339 <= 0.0);
                            bool v1343;
                            if (v1342)
                            {
                                v1343 = true;
                            }
                            else
                            {
                                v1343 = false;
                            }

                            v1344 = v1343;
                        }
                        else
                        {
                            v1344 = false;
                        }

                        const bool v1345 = (v1344 == true);
                        size_t v1364;
                        double v1365;
                        double v1366;
                        if (v1345)
                        {
                            const bool v1346 = (v1217 == 5);
                            bool v1347;
                            if (v1346)
                            {
                                v1347 = true;
                            }
                            else
                            {
                                v1347 = false;
                            }

                            const bool v1348 = (v1347 == true);
                            size_t v1359;
                            double v1360;
                            if (v1348)
                            {
                                v1359 = 0;
                                v1360 = 0.0;
                            }
                            else
                            {
                                const double v1349 = (input.m_phase - v1324);
                                const double v1350 = (v1349 - v1339);
                                const double v1351 = (v1350 - v1219);
                                const bool v1352 = (v1351 < 0.0);
                                double v1356;
                                if (v1352)
                                {
                                    v1356 = 0.0;
                                }
                                else
                                {
                                    const double v1353 = (input.m_phase - v1324);
                                    const double v1354 = (v1353 - v1339);
                                    const double v1355 = (v1354 - v1219);
                                    v1356 = v1355;
                                }

                                const double v1357 = (v1235 + v1356);
                                const double v1358 = (v1357 + v1339);
                                v1359 = 1;
                                v1360 = v1358;
                            }

                            v1364 = v1359;
                            v1365 = v1360;
                            v1366 = 0.0;
                        }
                        else
                        {
                            const bool v1361 = (v1229 < v1339);
                            size_t v1362;
                            double v1363;
                            if (v1361)
                            {
                                v1362 = 1;
                                v1363 = 0.0;
                            }
                            else
                            {
                                v1362 = v1217;
                                v1363 = v1219;
                            }

                            v1364 = v1362;
                            v1365 = v1339;
                            v1366 = v1363;
                        }

                        v1400 = v1364;
                        v1401 = v1365;
                        v1402 = v1366;
                    }
                    else
                    {
                        const bool v1367 = (v1217 == 4);
                        bool v1368;
                        if (v1367)
                        {
                            v1368 = true;
                        }
                        else
                        {
                            v1368 = false;
                        }

                        const bool v1369 = (v1368 == true);
                        size_t v1397;
                        double v1398;
                        double v1399;
                        if (v1369)
                        {
                            const double v1370 = (v1312 + v1325);
                            const bool v1371 = (v1325 < 0.0);
                            bool v1372;
                            if (v1371)
                            {
                                v1372 = true;
                            }
                            else
                            {
                                v1372 = false;
                            }

                            bool v1375;
                            if (v1372)
                            {
                                const bool v1373 = (v1370 <= v1233);
                                bool v1374;
                                if (v1373)
                                {
                                    v1374 = true;
                                }
                                else
                                {
                                    v1374 = false;
                                }

                                v1375 = v1374;
                            }
                            else
                            {
                                v1375 = false;
                            }

                            const bool v1376 = (v1375 == true);
                            size_t v1394;
                            double v1395;
                            double v1396;
                            if (v1376)
                            {
                                const double v1377 = (v1370 - v1233);
                                const double v1378 = (input.m_phase - v1324);
                                const double v1379 = (v1378 - v1377);
                                const double v1380 = (v1379 - v1219);
                                const bool v1381 = (v1380 < 0.0);
                                double v1385;
                                if (v1381)
                                {
                                    v1385 = 0.0;
                                }
                                else
                                {
                                    const double v1382 = (input.m_phase - v1324);
                                    const double v1383 = (v1382 - v1377);
                                    const double v1384 = (v1383 - v1219);
                                    v1385 = v1384;
                                }

                                const double v1386 = (v1233 - v1229);
                                const bool v1387 = (v1386 < v1385);
                                double v1388;
                                if (v1387)
                                {
                                    v1388 = v1386;
                                }
                                else
                                {
                                    v1388 = v1385;
                                }

                                const double v1389 = (v1229 + v1388);
                                const double v1390 = (v1389 + v1377);
                                v1394 = 1;
                                v1395 = v1390;
                                v1396 = 0.0;
                            }
                            else
                            {
                                const bool v1391 = (v1235 < v1370);
                                size_t v1392;
                                double v1393;
                                if (v1391)
                                {
                                    v1392 = 1;
                                    v1393 = 0.0;
                                }
                                else
                                {
                                    v1392 = v1217;
                                    v1393 = v1219;
                                }

                                v1394 = v1392;
                                v1395 = v1370;
                                v1396 = v1393;
                            }

                            v1397 = v1394;
                            v1398 = v1395;
                            v1399 = v1396;
                        }
                        else
                        {
                            v1397 = v1217;
                            v1398 = v1312;
                            v1399 = v1219;
                        }

                        v1400 = v1397;
                        v1401 = v1398;
                        v1402 = v1399;
                    }

                    v1403 = v1400;
                    v1404 = v1401;
                    v1405 = v1402;
                }

                v1406 = v1403;
                v1407 = v1404;
                v1408 = v1405;
            }
            else
            {
                v1406 = v1217;
                v1407 = v1312;
                v1408 = v1219;
            }

            bool v1409;
            if (input.m_transportRunning)
            {
                v1409 = input.m_trigger;
            }
            else
            {
                v1409 = false;
            }

            const bool v1410 = !input.m_transportRunning;
            const bool v1411 = (v1410 == true);
            bool v1552;
            size_t v1553;
            double v1554;
            double v1555;
            if (v1411)
            {
                const size_t v1412 = 0;
                state.m_history.m_count = v1412;
                v1552 = false;
                v1553 = size_t{};
                v1554 = double{};
                v1555 = double{};
            }
            else
            {
                bool v1413;
                if (input.m_forwardCrossing)
                {
                    v1413 = true;
                }
                else
                {
                    v1413 = input.m_backwardCrossing;
                }

                const bool v1414 = (v1413 == true);
                bool v1548;
                size_t v1549;
                double v1550;
                double v1551;
                if (v1414)
                {
                    const size_t v1416 = state.m_history.m_first;
                    const size_t v1417 = state.m_history.m_count;
                    const bool v1418 = (0 < v1417);
                    if (v1418)
                    {
                        const size_t v1419 = (static_cast<size_t>(v1417) - static_cast<size_t>(1));
                        const size_t v1420 = (static_cast<size_t>(v1416) + static_cast<size_t>(v1419));
                        const size_t v1421 = (static_cast<size_t>(v1420) % static_cast<size_t>(32541));
                        const double v1422 = std::get<0>(state.m_history.m_data[v1421]);
                        double v1428;
                        if (v1227)
                        {
                            const bool v1426 = (v1228 < input.m_edgePhase);
                            double v1427;
                            if (v1426)
                            {
                                v1427 = v1228;
                            }
                            else
                            {
                                v1427 = input.m_edgePhase;
                            }

                            v1428 = v1427;
                        }
                        else
                        {
                            v1428 = input.m_edgePhase;
                        }

                        const bool v1429 = (v1422 <= v1428);
                        if (v1429)
                        {
                        }
                        else
                        {
                            struct loop_v1430_Type
                            {
                                size_t m_lower;
                                size_t m_upper;
                            };

                            [[maybe_unused]] loop_v1430_Type loop_v1430;
                            loop_v1430.m_lower = 0;
                            loop_v1430.m_upper = v1417;
                            for (std::size_t v1431 = 0; v1431 < 16; ++v1431)
                            {
                                const bool v1432 = (loop_v1430.m_lower < loop_v1430.m_upper);
                                bool v1449;
                                size_t v1450;
                                size_t v1451;
                                if (v1432)
                                {
                                    const size_t v1433 = (static_cast<size_t>(loop_v1430.m_upper) - static_cast<size_t>(loop_v1430.m_lower));
                                    const size_t v1434 = (static_cast<size_t>(v1433) / static_cast<size_t>(2));
                                    const size_t v1435 = (static_cast<size_t>(loop_v1430.m_lower) + static_cast<size_t>(v1434));
                                    const size_t v1436 = (static_cast<size_t>(v1416) + static_cast<size_t>(v1435));
                                    const size_t v1437 = (static_cast<size_t>(v1436) % static_cast<size_t>(32541));
                                    const double v1438 = std::get<0>(state.m_history.m_data[v1437]);
                                    double v1444;
                                    if (v1227)
                                    {
                                        const bool v1442 = (v1228 < input.m_edgePhase);
                                        double v1443;
                                        if (v1442)
                                        {
                                            v1443 = v1228;
                                        }
                                        else
                                        {
                                            v1443 = input.m_edgePhase;
                                        }

                                        v1444 = v1443;
                                    }
                                    else
                                    {
                                        v1444 = input.m_edgePhase;
                                    }

                                    const bool v1445 = (v1438 <= v1444);
                                    size_t v1447;
                                    size_t v1448;
                                    if (v1445)
                                    {
                                        const size_t v1446 = (static_cast<size_t>(v1435) + static_cast<size_t>(1));
                                        v1447 = v1446;
                                        v1448 = loop_v1430.m_upper;
                                    }
                                    else
                                    {
                                        v1447 = loop_v1430.m_lower;
                                        v1448 = v1435;
                                    }

                                    v1449 = false;
                                    v1450 = v1447;
                                    v1451 = v1448;
                                }
                                else
                                {
                                    v1449 = true;
                                    v1450 = loop_v1430.m_lower;
                                    v1451 = loop_v1430.m_upper;
                                }

                                loop_v1430.m_lower = v1450;
                                loop_v1430.m_upper = v1451;
                                if (v1449)
                                {
                                    break;
                                }
                            }

                            const size_t v1452 = loop_v1430.m_lower;
                            state.m_history.m_count = v1452;
                        }

                    }
                    else
                    {
                    }

                    const size_t v1454 = state.m_history.m_first;
                    const size_t v1455 = state.m_history.m_count;
                    const bool v1456 = (input.m_forwardCrossing == true);
                    bool v1544;
                    size_t v1545;
                    double v1546;
                    double v1547;
                    if (v1456)
                    {
                        const bool v1457 = (0 < v1455);
                        bool v1467;
                        if (v1457)
                        {
                            const size_t v1458 = (static_cast<size_t>(v1455) - static_cast<size_t>(1));
                            const size_t v1459 = (static_cast<size_t>(v1454) + static_cast<size_t>(v1458));
                            const size_t v1460 = (static_cast<size_t>(v1459) % static_cast<size_t>(32541));
                            const double v1461 = std::get<0>(state.m_history.m_data[v1460]);
                            const bool v1465 = (input.m_edgePhase <= v1461);
                            bool v1466;
                            if (v1465)
                            {
                                v1466 = true;
                            }
                            else
                            {
                                v1466 = false;
                            }

                            v1467 = v1466;
                        }
                        else
                        {
                            v1467 = false;
                        }

                        const size_t v1469 = state.m_history.m_first;
                        const size_t v1470 = state.m_history.m_count;
                        const bool v1471 = (v1470 == 32541);
                        bool v1472;
                        if (v1471)
                        {
                            v1472 = true;
                        }
                        else
                        {
                            v1472 = false;
                        }

                        const bool v1473 = (v1467 == true);
                        size_t v1483;
                        if (v1473)
                        {
                            const bool v1474 = (0 < v1470);
                            size_t v1478;
                            if (v1474)
                            {
                                const size_t v1475 = (static_cast<size_t>(v1470) - static_cast<size_t>(1));
                                const size_t v1476 = (static_cast<size_t>(v1469) + static_cast<size_t>(v1475));
                                const size_t v1477 = (static_cast<size_t>(v1476) % static_cast<size_t>(32541));
                                v1478 = v1477;
                            }
                            else
                            {
                                v1478 = v1469;
                            }

                            v1483 = v1478;
                        }
                        else
                        {
                            const bool v1479 = (v1470 < 32541);
                            size_t v1482;
                            if (v1479)
                            {
                                const size_t v1480 = (static_cast<size_t>(v1469) + static_cast<size_t>(v1470));
                                const size_t v1481 = (static_cast<size_t>(v1480) % static_cast<size_t>(32541));
                                v1482 = v1481;
                            }
                            else
                            {
                                v1482 = v1469;
                            }

                            v1483 = v1482;
                        }

                        const bool v1484 = (v1406 == 1);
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
                        size_t v1503;
                        double v1504;
                        if (v1486)
                        {
                            const bool v1487 = (v1407 < 0.0);
                            size_t v1501;
                            double v1502;
                            if (v1487)
                            {
                                v1501 = 0;
                                v1502 = 0.0;
                            }
                            else
                            {
                                const bool v1488 = (v1407 < v1229);
                                size_t v1499;
                                double v1500;
                                if (v1488)
                                {
                                    v1499 = 6;
                                    v1500 = 0.0;
                                }
                                else
                                {
                                    const bool v1489 = (v1407 < v1233);
                                    size_t v1497;
                                    double v1498;
                                    if (v1489)
                                    {
                                        const double v1490 = (v1407 - v1229);
                                        const double v1491 = (input.m_edgePhase - v1490);
                                        v1497 = 7;
                                        v1498 = v1491;
                                    }
                                    else
                                    {
                                        const bool v1492 = (v1407 < v1235);
                                        size_t v1495;
                                        double v1496;
                                        if (v1492)
                                        {
                                            v1495 = 8;
                                            v1496 = 0.0;
                                        }
                                        else
                                        {
                                            const double v1493 = (v1407 - v1235);
                                            const double v1494 = (input.m_edgePhase - v1493);
                                            v1495 = 1;
                                            v1496 = v1494;
                                        }

                                        v1497 = v1495;
                                        v1498 = v1496;
                                    }

                                    v1499 = v1497;
                                    v1500 = v1498;
                                }

                                v1501 = v1499;
                                v1502 = v1500;
                            }

                            v1503 = v1501;
                            v1504 = v1502;
                        }
                        else
                        {
                            v1503 = v1406;
                            v1504 = v1408;
                        }

                        const double v1505 = input.m_edgePhase;
                        std::get<0>(state.m_history.m_data[v1483]) = v1505;
                        std::get<1>(state.m_history.m_data[v1483]) = v1503;
                        std::get<2>(state.m_history.m_data[v1483]) = v1504;
                        std::get<3>(state.m_history.m_data[v1483]) = v1220;
                        const bool v1506 = !v1467;
                        const bool v1507 = (v1506 == true);
                        if (v1507)
                        {
                            const bool v1508 = (v1472 == true);
                            if (v1508)
                            {
                                const size_t v1509 = (static_cast<size_t>(v1469) + static_cast<size_t>(1));
                                const size_t v1510 = (static_cast<size_t>(v1509) % static_cast<size_t>(32541));
                                state.m_history.m_first = v1510;
                            }
                            else
                            {
                                const bool v1511 = (v1470 < 32541);
                                if (v1511)
                                {
                                    const size_t v1512 = (static_cast<size_t>(v1470) + static_cast<size_t>(1));
                                    state.m_history.m_count = v1512;
                                }
                                else
                                {
                                }

                            }

                        }
                        else
                        {
                        }

                        v1544 = false;
                        v1545 = size_t{};
                        v1546 = double{};
                        v1547 = double{};
                    }
                    else
                    {
                        const bool v1513 = (input.m_reverseTrigger == true);
                        bool v1540;
                        size_t v1541;
                        double v1542;
                        double v1543;
                        if (v1513)
                        {
                            const bool v1514 = (0 < v1455);
                            bool v1536;
                            size_t v1537;
                            double v1538;
                            double v1539;
                            if (v1514)
                            {
                                const size_t v1515 = (static_cast<size_t>(v1455) - static_cast<size_t>(1));
                                const size_t v1516 = (static_cast<size_t>(v1454) + static_cast<size_t>(v1515));
                                const size_t v1517 = (static_cast<size_t>(v1516) % static_cast<size_t>(32541));
                                const size_t v1519 = std::get<1>(state.m_history.m_data[v1517]);
                                const size_t v1522 = (static_cast<size_t>(v1455) - static_cast<size_t>(1));
                                const size_t v1523 = (static_cast<size_t>(v1454) + static_cast<size_t>(v1522));
                                const size_t v1524 = (static_cast<size_t>(v1523) % static_cast<size_t>(32541));
                                const double v1527 = std::get<2>(state.m_history.m_data[v1524]);
                                const size_t v1529 = (static_cast<size_t>(v1455) - static_cast<size_t>(1));
                                const size_t v1530 = (static_cast<size_t>(v1454) + static_cast<size_t>(v1529));
                                const size_t v1531 = (static_cast<size_t>(v1530) % static_cast<size_t>(32541));
                                const double v1535 = std::get<3>(state.m_history.m_data[v1531]);
                                v1536 = true;
                                v1537 = v1519;
                                v1538 = v1527;
                                v1539 = v1535;
                            }
                            else
                            {
                                v1536 = false;
                                v1537 = size_t{};
                                v1538 = double{};
                                v1539 = double{};
                            }

                            v1540 = v1536;
                            v1541 = v1537;
                            v1542 = v1538;
                            v1543 = v1539;
                        }
                        else
                        {
                            v1540 = false;
                            v1541 = size_t{};
                            v1542 = double{};
                            v1543 = double{};
                        }

                        v1544 = v1540;
                        v1545 = v1541;
                        v1546 = v1542;
                        v1547 = v1543;
                    }

                    v1548 = v1544;
                    v1549 = v1545;
                    v1550 = v1546;
                    v1551 = v1547;
                }
                else
                {
                    v1548 = false;
                    v1549 = size_t{};
                    v1550 = double{};
                    v1551 = double{};
                }

                v1552 = v1548;
                v1553 = v1549;
                v1554 = v1550;
                v1555 = v1551;
            }

            const bool v1556 = !v1409;
            bool v1562;
            if (v1556)
            {
                bool v1561;
                if (input.m_releaseRequested)
                {
                    v1561 = true;
                }
                else
                {
                    const bool v1557 = !v1552;
                    bool v1560;
                    if (v1557)
                    {
                        const bool v1558 = (v1217 == 2);
                        bool v1559;
                        if (v1558)
                        {
                            v1559 = true;
                        }
                        else
                        {
                            v1559 = false;
                        }

                        v1560 = v1559;
                    }
                    else
                    {
                        v1560 = false;
                    }

                    v1561 = v1560;
                }

                v1562 = v1561;
            }
            else
            {
                v1562 = false;
            }

            const bool v1563 = (v1562 == true);
            size_t v2325;
            double v2326;
            double v2327;
            double v2328;
            double v2329;
            double v2330;
            double v2331;
            if (v1563)
            {
                const bool v1564 = (v1217 == 1);
                bool v1565;
                if (v1564)
                {
                    v1565 = true;
                }
                else
                {
                    v1565 = false;
                }

                bool v1568;
                if (v1565)
                {
                    v1568 = true;
                }
                else
                {
                    const bool v1566 = (v1217 == 3);
                    bool v1567;
                    if (v1566)
                    {
                        v1567 = true;
                    }
                    else
                    {
                        v1567 = false;
                    }

                    v1568 = v1567;
                }

                bool v1571;
                if (v1568)
                {
                    v1571 = true;
                }
                else
                {
                    const bool v1569 = (v1217 == 4);
                    bool v1570;
                    if (v1569)
                    {
                        v1570 = true;
                    }
                    else
                    {
                        v1570 = false;
                    }

                    v1571 = v1570;
                }

                bool v1574;
                if (v1571)
                {
                    v1574 = true;
                }
                else
                {
                    const bool v1572 = (v1217 == 5);
                    bool v1573;
                    if (v1572)
                    {
                        v1573 = true;
                    }
                    else
                    {
                        v1573 = false;
                    }

                    v1574 = v1573;
                }

                const bool v1575 = (v1574 == true);
                double v1604;
                if (v1575)
                {
                    const bool v1576 = (v1312 <= v1229);
                    double v1583;
                    if (v1576)
                    {
                        const double v1577 = (v1312 * input.m_settings.m_attackIncrement);
                        v1583 = v1577;
                    }
                    else
                    {
                        const bool v1578 = (v1312 <= v1233);
                        double v1582;
                        if (v1578)
                        {
                            v1582 = 1.0;
                        }
                        else
                        {
                            const double v1579 = (v1312 - v1233);
                            const double v1580 = (v1579 * input.m_settings.m_decayIncrement);
                            const double v1581 = (1.0 - v1580);
                            v1582 = v1581;
                        }

                        v1583 = v1582;
                    }

                    const bool v1584 = (v1583 < 0.0);
                    double v1593;
                    if (v1584)
                    {
                        v1593 = 0.0;
                    }
                    else
                    {
                        const bool v1585 = (v1312 <= v1229);
                        double v1592;
                        if (v1585)
                        {
                            const double v1586 = (v1312 * input.m_settings.m_attackIncrement);
                            v1592 = v1586;
                        }
                        else
                        {
                            const bool v1587 = (v1312 <= v1233);
                            double v1591;
                            if (v1587)
                            {
                                v1591 = 1.0;
                            }
                            else
                            {
                                const double v1588 = (v1312 - v1233);
                                const double v1589 = (v1588 * input.m_settings.m_decayIncrement);
                                const double v1590 = (1.0 - v1589);
                                v1591 = v1590;
                            }

                            v1592 = v1591;
                        }

                        v1593 = v1592;
                    }

                    const bool v1594 = (1.0 < v1593);
                    double v1595;
                    if (v1594)
                    {
                        v1595 = 1.0;
                    }
                    else
                    {
                        v1595 = v1593;
                    }

                    v1604 = v1595;
                }
                else
                {
                    const bool v1596 = (v1217 == 2);
                    bool v1597;
                    if (v1596)
                    {
                        v1597 = true;
                    }
                    else
                    {
                        v1597 = false;
                    }

                    const bool v1598 = (v1597 == true);
                    double v1603;
                    if (v1598)
                    {
                        const bool v1599 = (v1312 < 0.0);
                        double v1600;
                        if (v1599)
                        {
                            v1600 = 0.0;
                        }
                        else
                        {
                            v1600 = v1312;
                        }

                        const bool v1601 = (1.0 < v1600);
                        double v1602;
                        if (v1601)
                        {
                            v1602 = 1.0;
                        }
                        else
                        {
                            v1602 = v1600;
                        }

                        v1603 = v1602;
                    }
                    else
                    {
                        v1603 = 0.0;
                    }

                    v1604 = v1603;
                }

                const double v1605 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                const double v1606 = (v1605 * input.m_settings.m_decayIncrement);
                const double v1607 = (v1604 - v1606);
                const bool v1608 = (v1607 < 0.0);
                double v1653;
                if (v1608)
                {
                    v1653 = 0.0;
                }
                else
                {
                    const bool v1609 = (v1217 == 1);
                    bool v1610;
                    if (v1609)
                    {
                        v1610 = true;
                    }
                    else
                    {
                        v1610 = false;
                    }

                    bool v1613;
                    if (v1610)
                    {
                        v1613 = true;
                    }
                    else
                    {
                        const bool v1611 = (v1217 == 3);
                        bool v1612;
                        if (v1611)
                        {
                            v1612 = true;
                        }
                        else
                        {
                            v1612 = false;
                        }

                        v1613 = v1612;
                    }

                    bool v1616;
                    if (v1613)
                    {
                        v1616 = true;
                    }
                    else
                    {
                        const bool v1614 = (v1217 == 4);
                        bool v1615;
                        if (v1614)
                        {
                            v1615 = true;
                        }
                        else
                        {
                            v1615 = false;
                        }

                        v1616 = v1615;
                    }

                    bool v1619;
                    if (v1616)
                    {
                        v1619 = true;
                    }
                    else
                    {
                        const bool v1617 = (v1217 == 5);
                        bool v1618;
                        if (v1617)
                        {
                            v1618 = true;
                        }
                        else
                        {
                            v1618 = false;
                        }

                        v1619 = v1618;
                    }

                    const bool v1620 = (v1619 == true);
                    double v1649;
                    if (v1620)
                    {
                        const bool v1621 = (v1312 <= v1229);
                        double v1628;
                        if (v1621)
                        {
                            const double v1622 = (v1312 * input.m_settings.m_attackIncrement);
                            v1628 = v1622;
                        }
                        else
                        {
                            const bool v1623 = (v1312 <= v1233);
                            double v1627;
                            if (v1623)
                            {
                                v1627 = 1.0;
                            }
                            else
                            {
                                const double v1624 = (v1312 - v1233);
                                const double v1625 = (v1624 * input.m_settings.m_decayIncrement);
                                const double v1626 = (1.0 - v1625);
                                v1627 = v1626;
                            }

                            v1628 = v1627;
                        }

                        const bool v1629 = (v1628 < 0.0);
                        double v1638;
                        if (v1629)
                        {
                            v1638 = 0.0;
                        }
                        else
                        {
                            const bool v1630 = (v1312 <= v1229);
                            double v1637;
                            if (v1630)
                            {
                                const double v1631 = (v1312 * input.m_settings.m_attackIncrement);
                                v1637 = v1631;
                            }
                            else
                            {
                                const bool v1632 = (v1312 <= v1233);
                                double v1636;
                                if (v1632)
                                {
                                    v1636 = 1.0;
                                }
                                else
                                {
                                    const double v1633 = (v1312 - v1233);
                                    const double v1634 = (v1633 * input.m_settings.m_decayIncrement);
                                    const double v1635 = (1.0 - v1634);
                                    v1636 = v1635;
                                }

                                v1637 = v1636;
                            }

                            v1638 = v1637;
                        }

                        const bool v1639 = (1.0 < v1638);
                        double v1640;
                        if (v1639)
                        {
                            v1640 = 1.0;
                        }
                        else
                        {
                            v1640 = v1638;
                        }

                        v1649 = v1640;
                    }
                    else
                    {
                        const bool v1641 = (v1217 == 2);
                        bool v1642;
                        if (v1641)
                        {
                            v1642 = true;
                        }
                        else
                        {
                            v1642 = false;
                        }

                        const bool v1643 = (v1642 == true);
                        double v1648;
                        if (v1643)
                        {
                            const bool v1644 = (v1312 < 0.0);
                            double v1645;
                            if (v1644)
                            {
                                v1645 = 0.0;
                            }
                            else
                            {
                                v1645 = v1312;
                            }

                            const bool v1646 = (1.0 < v1645);
                            double v1647;
                            if (v1646)
                            {
                                v1647 = 1.0;
                            }
                            else
                            {
                                v1647 = v1645;
                            }

                            v1648 = v1647;
                        }
                        else
                        {
                            v1648 = 0.0;
                        }

                        v1649 = v1648;
                    }

                    const double v1650 = (input.m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                    const double v1651 = (v1650 * input.m_settings.m_decayIncrement);
                    const double v1652 = (v1649 - v1651);
                    v1653 = v1652;
                }

                const bool v1654 = (1.0 < v1653);
                double v1655;
                if (v1654)
                {
                    v1655 = 1.0;
                }
                else
                {
                    v1655 = v1653;
                }

                v2325 = 2;
                v2326 = v1655;
                v2327 = 0.0;
                v2328 = v1220;
                v2329 = v1229;
                v2330 = v1233;
                v2331 = v1235;
            }
            else
            {
                const bool v1656 = (v1409 == true);
                size_t v2318;
                double v2319;
                double v2320;
                double v2321;
                double v2322;
                double v2323;
                double v2324;
                if (v1656)
                {
                    const double v1657 = (1.0 / input.m_settings.m_attackIncrement);
                    const double v1658 = (input.m_settings.m_holdLoops * input.m_holdFactor);
                    const bool v1659 = (0.0 < v1658);
                    double v1660;
                    if (v1659)
                    {
                        v1660 = v1658;
                    }
                    else
                    {
                        v1660 = 0.0;
                    }

                    const double v1661 = (v1657 + v1660);
                    const double v1662 = (1.0 / input.m_settings.m_decayIncrement);
                    const double v1663 = (v1661 + v1662);
                    const bool v1664 = (v1406 == 1);
                    bool v1665;
                    if (v1664)
                    {
                        v1665 = true;
                    }
                    else
                    {
                        v1665 = false;
                    }

                    bool v1668;
                    if (v1665)
                    {
                        v1668 = true;
                    }
                    else
                    {
                        const bool v1666 = (v1406 == 3);
                        bool v1667;
                        if (v1666)
                        {
                            v1667 = true;
                        }
                        else
                        {
                            v1667 = false;
                        }

                        v1668 = v1667;
                    }

                    bool v1671;
                    if (v1668)
                    {
                        v1671 = true;
                    }
                    else
                    {
                        const bool v1669 = (v1406 == 4);
                        bool v1670;
                        if (v1669)
                        {
                            v1670 = true;
                        }
                        else
                        {
                            v1670 = false;
                        }

                        v1671 = v1670;
                    }

                    bool v1674;
                    if (v1671)
                    {
                        v1674 = true;
                    }
                    else
                    {
                        const bool v1672 = (v1406 == 5);
                        bool v1673;
                        if (v1672)
                        {
                            v1673 = true;
                        }
                        else
                        {
                            v1673 = false;
                        }

                        v1674 = v1673;
                    }

                    const bool v1675 = (v1674 == true);
                    double v1704;
                    if (v1675)
                    {
                        const bool v1676 = (v1407 <= v1229);
                        double v1683;
                        if (v1676)
                        {
                            const double v1677 = (v1407 * input.m_settings.m_attackIncrement);
                            v1683 = v1677;
                        }
                        else
                        {
                            const bool v1678 = (v1407 <= v1233);
                            double v1682;
                            if (v1678)
                            {
                                v1682 = 1.0;
                            }
                            else
                            {
                                const double v1679 = (v1407 - v1233);
                                const double v1680 = (v1679 * input.m_settings.m_decayIncrement);
                                const double v1681 = (1.0 - v1680);
                                v1682 = v1681;
                            }

                            v1683 = v1682;
                        }

                        const bool v1684 = (v1683 < 0.0);
                        double v1693;
                        if (v1684)
                        {
                            v1693 = 0.0;
                        }
                        else
                        {
                            const bool v1685 = (v1407 <= v1229);
                            double v1692;
                            if (v1685)
                            {
                                const double v1686 = (v1407 * input.m_settings.m_attackIncrement);
                                v1692 = v1686;
                            }
                            else
                            {
                                const bool v1687 = (v1407 <= v1233);
                                double v1691;
                                if (v1687)
                                {
                                    v1691 = 1.0;
                                }
                                else
                                {
                                    const double v1688 = (v1407 - v1233);
                                    const double v1689 = (v1688 * input.m_settings.m_decayIncrement);
                                    const double v1690 = (1.0 - v1689);
                                    v1691 = v1690;
                                }

                                v1692 = v1691;
                            }

                            v1693 = v1692;
                        }

                        const bool v1694 = (1.0 < v1693);
                        double v1695;
                        if (v1694)
                        {
                            v1695 = 1.0;
                        }
                        else
                        {
                            v1695 = v1693;
                        }

                        v1704 = v1695;
                    }
                    else
                    {
                        const bool v1696 = (v1406 == 2);
                        bool v1697;
                        if (v1696)
                        {
                            v1697 = true;
                        }
                        else
                        {
                            v1697 = false;
                        }

                        const bool v1698 = (v1697 == true);
                        double v1703;
                        if (v1698)
                        {
                            const bool v1699 = (v1407 < 0.0);
                            double v1700;
                            if (v1699)
                            {
                                v1700 = 0.0;
                            }
                            else
                            {
                                v1700 = v1407;
                            }

                            const bool v1701 = (1.0 < v1700);
                            double v1702;
                            if (v1701)
                            {
                                v1702 = 1.0;
                            }
                            else
                            {
                                v1702 = v1700;
                            }

                            v1703 = v1702;
                        }
                        else
                        {
                            v1703 = 0.0;
                        }

                        v1704 = v1703;
                    }

                    const double v1705 = (v1704 / input.m_settings.m_attackIncrement);
                    const bool v1706 = (1 == 1);
                    bool v1707;
                    if (v1706)
                    {
                        v1707 = true;
                    }
                    else
                    {
                        v1707 = false;
                    }

                    const bool v1708 = (v1707 == true);
                    size_t v1766;
                    double v1767;
                    if (v1708)
                    {
                        const double v1709 = (v1705 + v1324);
                        v1766 = 1;
                        v1767 = v1709;
                    }
                    else
                    {
                        const bool v1710 = (1 == 3);
                        bool v1711;
                        if (v1710)
                        {
                            v1711 = true;
                        }
                        else
                        {
                            v1711 = false;
                        }

                        bool v1714;
                        if (v1711)
                        {
                            v1714 = true;
                        }
                        else
                        {
                            const bool v1712 = (1 == 5);
                            bool v1713;
                            if (v1712)
                            {
                                v1713 = true;
                            }
                            else
                            {
                                v1713 = false;
                            }

                            v1714 = v1713;
                        }

                        const bool v1715 = (v1714 == true);
                        size_t v1764;
                        double v1765;
                        if (v1715)
                        {
                            const double v1716 = (v1705 + v1324);
                            const bool v1717 = (v1324 < 0.0);
                            bool v1718;
                            if (v1717)
                            {
                                v1718 = true;
                            }
                            else
                            {
                                v1718 = false;
                            }

                            bool v1721;
                            if (v1718)
                            {
                                const bool v1719 = (v1716 <= 0.0);
                                bool v1720;
                                if (v1719)
                                {
                                    v1720 = true;
                                }
                                else
                                {
                                    v1720 = false;
                                }

                                v1721 = v1720;
                            }
                            else
                            {
                                v1721 = false;
                            }

                            const bool v1722 = (v1721 == true);
                            size_t v1737;
                            double v1738;
                            if (v1722)
                            {
                                const bool v1723 = (1 == 5);
                                bool v1724;
                                if (v1723)
                                {
                                    v1724 = true;
                                }
                                else
                                {
                                    v1724 = false;
                                }

                                const bool v1725 = (v1724 == true);
                                size_t v1734;
                                double v1735;
                                if (v1725)
                                {
                                    v1734 = 0;
                                    v1735 = 0.0;
                                }
                                else
                                {
                                    const double v1726 = (input.m_phase - v1716);
                                    const double v1727 = (v1726 - 0.0);
                                    const bool v1728 = (v1727 < 0.0);
                                    double v1731;
                                    if (v1728)
                                    {
                                        v1731 = 0.0;
                                    }
                                    else
                                    {
                                        const double v1729 = (input.m_phase - v1716);
                                        const double v1730 = (v1729 - 0.0);
                                        v1731 = v1730;
                                    }

                                    const double v1732 = (v1663 + v1731);
                                    const double v1733 = (v1732 + v1716);
                                    v1734 = 1;
                                    v1735 = v1733;
                                }

                                v1737 = v1734;
                                v1738 = v1735;
                            }
                            else
                            {
                                const bool v1736 = (v1657 < v1716);
                                if (v1736)
                                {
                                }
                                else
                                {
                                }

                                v1737 = 1;
                                v1738 = v1716;
                            }

                            v1764 = v1737;
                            v1765 = v1738;
                        }
                        else
                        {
                            const bool v1739 = (1 == 4);
                            bool v1740;
                            if (v1739)
                            {
                                v1740 = true;
                            }
                            else
                            {
                                v1740 = false;
                            }

                            const bool v1741 = (v1740 == true);
                            double v1763;
                            if (v1741)
                            {
                                const double v1742 = (v1705 + v1324);
                                const bool v1743 = (v1324 < 0.0);
                                bool v1744;
                                if (v1743)
                                {
                                    v1744 = true;
                                }
                                else
                                {
                                    v1744 = false;
                                }

                                bool v1747;
                                if (v1744)
                                {
                                    const bool v1745 = (v1742 <= v1661);
                                    bool v1746;
                                    if (v1745)
                                    {
                                        v1746 = true;
                                    }
                                    else
                                    {
                                        v1746 = false;
                                    }

                                    v1747 = v1746;
                                }
                                else
                                {
                                    v1747 = false;
                                }

                                const bool v1748 = (v1747 == true);
                                double v1762;
                                if (v1748)
                                {
                                    const double v1749 = (v1742 - v1661);
                                    const double v1750 = (input.m_phase - v1749);
                                    const double v1751 = (v1750 - 0.0);
                                    const bool v1752 = (v1751 < 0.0);
                                    double v1755;
                                    if (v1752)
                                    {
                                        v1755 = 0.0;
                                    }
                                    else
                                    {
                                        const double v1753 = (input.m_phase - v1749);
                                        const double v1754 = (v1753 - 0.0);
                                        v1755 = v1754;
                                    }

                                    const double v1756 = (v1661 - v1657);
                                    const bool v1757 = (v1756 < v1755);
                                    double v1758;
                                    if (v1757)
                                    {
                                        v1758 = v1756;
                                    }
                                    else
                                    {
                                        v1758 = v1755;
                                    }

                                    const double v1759 = (v1657 + v1758);
                                    const double v1760 = (v1759 + v1749);
                                    v1762 = v1760;
                                }
                                else
                                {
                                    const bool v1761 = (v1663 < v1742);
                                    if (v1761)
                                    {
                                    }
                                    else
                                    {
                                    }

                                    v1762 = v1742;
                                }

                                v1763 = v1762;
                            }
                            else
                            {
                                v1763 = v1705;
                            }

                            v1764 = 1;
                            v1765 = v1763;
                        }

                        v1766 = v1764;
                        v1767 = v1765;
                    }

                    v2318 = v1766;
                    v2319 = v1767;
                    v2320 = 0.0;
                    v2321 = input.m_holdFactor;
                    v2322 = v1657;
                    v2323 = v1661;
                    v2324 = v1663;
                }
                else
                {
                    size_t v2311;
                    double v2312;
                    double v2313;
                    double v2314;
                    double v2315;
                    double v2316;
                    double v2317;
                    if (v1552)
                    {
                        const double v1768 = (1.0 / input.m_settings.m_attackIncrement);
                        const double v1769 = (input.m_settings.m_holdLoops * v1555);
                        const bool v1770 = (0.0 < v1769);
                        double v1771;
                        if (v1770)
                        {
                            v1771 = v1769;
                        }
                        else
                        {
                            v1771 = 0.0;
                        }

                        const double v1772 = (v1768 + v1771);
                        const double v1773 = (1.0 / input.m_settings.m_decayIncrement);
                        const double v1774 = (v1772 + v1773);
                        const bool v1775 = (v1406 == 1);
                        bool v1776;
                        if (v1775)
                        {
                            v1776 = true;
                        }
                        else
                        {
                            v1776 = false;
                        }

                        bool v1779;
                        if (v1776)
                        {
                            v1779 = true;
                        }
                        else
                        {
                            const bool v1777 = (v1406 == 3);
                            bool v1778;
                            if (v1777)
                            {
                                v1778 = true;
                            }
                            else
                            {
                                v1778 = false;
                            }

                            v1779 = v1778;
                        }

                        bool v1782;
                        if (v1779)
                        {
                            v1782 = true;
                        }
                        else
                        {
                            const bool v1780 = (v1406 == 4);
                            bool v1781;
                            if (v1780)
                            {
                                v1781 = true;
                            }
                            else
                            {
                                v1781 = false;
                            }

                            v1782 = v1781;
                        }

                        bool v1785;
                        if (v1782)
                        {
                            v1785 = true;
                        }
                        else
                        {
                            const bool v1783 = (v1406 == 5);
                            bool v1784;
                            if (v1783)
                            {
                                v1784 = true;
                            }
                            else
                            {
                                v1784 = false;
                            }

                            v1785 = v1784;
                        }

                        const bool v1786 = (v1785 == true);
                        double v1815;
                        if (v1786)
                        {
                            const bool v1787 = (v1407 <= v1229);
                            double v1794;
                            if (v1787)
                            {
                                const double v1788 = (v1407 * input.m_settings.m_attackIncrement);
                                v1794 = v1788;
                            }
                            else
                            {
                                const bool v1789 = (v1407 <= v1233);
                                double v1793;
                                if (v1789)
                                {
                                    v1793 = 1.0;
                                }
                                else
                                {
                                    const double v1790 = (v1407 - v1233);
                                    const double v1791 = (v1790 * input.m_settings.m_decayIncrement);
                                    const double v1792 = (1.0 - v1791);
                                    v1793 = v1792;
                                }

                                v1794 = v1793;
                            }

                            const bool v1795 = (v1794 < 0.0);
                            double v1804;
                            if (v1795)
                            {
                                v1804 = 0.0;
                            }
                            else
                            {
                                const bool v1796 = (v1407 <= v1229);
                                double v1803;
                                if (v1796)
                                {
                                    const double v1797 = (v1407 * input.m_settings.m_attackIncrement);
                                    v1803 = v1797;
                                }
                                else
                                {
                                    const bool v1798 = (v1407 <= v1233);
                                    double v1802;
                                    if (v1798)
                                    {
                                        v1802 = 1.0;
                                    }
                                    else
                                    {
                                        const double v1799 = (v1407 - v1233);
                                        const double v1800 = (v1799 * input.m_settings.m_decayIncrement);
                                        const double v1801 = (1.0 - v1800);
                                        v1802 = v1801;
                                    }

                                    v1803 = v1802;
                                }

                                v1804 = v1803;
                            }

                            const bool v1805 = (1.0 < v1804);
                            double v1806;
                            if (v1805)
                            {
                                v1806 = 1.0;
                            }
                            else
                            {
                                v1806 = v1804;
                            }

                            v1815 = v1806;
                        }
                        else
                        {
                            const bool v1807 = (v1406 == 2);
                            bool v1808;
                            if (v1807)
                            {
                                v1808 = true;
                            }
                            else
                            {
                                v1808 = false;
                            }

                            const bool v1809 = (v1808 == true);
                            double v1814;
                            if (v1809)
                            {
                                const bool v1810 = (v1407 < 0.0);
                                double v1811;
                                if (v1810)
                                {
                                    v1811 = 0.0;
                                }
                                else
                                {
                                    v1811 = v1407;
                                }

                                const bool v1812 = (1.0 < v1811);
                                double v1813;
                                if (v1812)
                                {
                                    v1813 = 1.0;
                                }
                                else
                                {
                                    v1813 = v1811;
                                }

                                v1814 = v1813;
                            }
                            else
                            {
                                v1814 = 0.0;
                            }

                            v1815 = v1814;
                        }

                        const double v1816 = (v1815 / input.m_settings.m_attackIncrement);
                        const bool v1817 = (v1406 == 1);
                        bool v1818;
                        if (v1817)
                        {
                            v1818 = true;
                        }
                        else
                        {
                            v1818 = false;
                        }

                        bool v1821;
                        if (v1818)
                        {
                            v1821 = true;
                        }
                        else
                        {
                            const bool v1819 = (v1406 == 3);
                            bool v1820;
                            if (v1819)
                            {
                                v1820 = true;
                            }
                            else
                            {
                                v1820 = false;
                            }

                            v1821 = v1820;
                        }

                        bool v1824;
                        if (v1821)
                        {
                            v1824 = true;
                        }
                        else
                        {
                            const bool v1822 = (v1406 == 4);
                            bool v1823;
                            if (v1822)
                            {
                                v1823 = true;
                            }
                            else
                            {
                                v1823 = false;
                            }

                            v1824 = v1823;
                        }

                        bool v1827;
                        if (v1824)
                        {
                            v1827 = true;
                        }
                        else
                        {
                            const bool v1825 = (v1406 == 5);
                            bool v1826;
                            if (v1825)
                            {
                                v1826 = true;
                            }
                            else
                            {
                                v1826 = false;
                            }

                            v1827 = v1826;
                        }

                        const bool v1828 = (v1827 == true);
                        double v1857;
                        if (v1828)
                        {
                            const bool v1829 = (v1407 <= v1229);
                            double v1836;
                            if (v1829)
                            {
                                const double v1830 = (v1407 * input.m_settings.m_attackIncrement);
                                v1836 = v1830;
                            }
                            else
                            {
                                const bool v1831 = (v1407 <= v1233);
                                double v1835;
                                if (v1831)
                                {
                                    v1835 = 1.0;
                                }
                                else
                                {
                                    const double v1832 = (v1407 - v1233);
                                    const double v1833 = (v1832 * input.m_settings.m_decayIncrement);
                                    const double v1834 = (1.0 - v1833);
                                    v1835 = v1834;
                                }

                                v1836 = v1835;
                            }

                            const bool v1837 = (v1836 < 0.0);
                            double v1846;
                            if (v1837)
                            {
                                v1846 = 0.0;
                            }
                            else
                            {
                                const bool v1838 = (v1407 <= v1229);
                                double v1845;
                                if (v1838)
                                {
                                    const double v1839 = (v1407 * input.m_settings.m_attackIncrement);
                                    v1845 = v1839;
                                }
                                else
                                {
                                    const bool v1840 = (v1407 <= v1233);
                                    double v1844;
                                    if (v1840)
                                    {
                                        v1844 = 1.0;
                                    }
                                    else
                                    {
                                        const double v1841 = (v1407 - v1233);
                                        const double v1842 = (v1841 * input.m_settings.m_decayIncrement);
                                        const double v1843 = (1.0 - v1842);
                                        v1844 = v1843;
                                    }

                                    v1845 = v1844;
                                }

                                v1846 = v1845;
                            }

                            const bool v1847 = (1.0 < v1846);
                            double v1848;
                            if (v1847)
                            {
                                v1848 = 1.0;
                            }
                            else
                            {
                                v1848 = v1846;
                            }

                            v1857 = v1848;
                        }
                        else
                        {
                            const bool v1849 = (v1406 == 2);
                            bool v1850;
                            if (v1849)
                            {
                                v1850 = true;
                            }
                            else
                            {
                                v1850 = false;
                            }

                            const bool v1851 = (v1850 == true);
                            double v1856;
                            if (v1851)
                            {
                                const bool v1852 = (v1407 < 0.0);
                                double v1853;
                                if (v1852)
                                {
                                    v1853 = 0.0;
                                }
                                else
                                {
                                    v1853 = v1407;
                                }

                                const bool v1854 = (1.0 < v1853);
                                double v1855;
                                if (v1854)
                                {
                                    v1855 = 1.0;
                                }
                                else
                                {
                                    v1855 = v1853;
                                }

                                v1856 = v1855;
                            }
                            else
                            {
                                v1856 = 0.0;
                            }

                            v1857 = v1856;
                        }

                        const double v1858 = (1.0 - v1857);
                        const double v1859 = (v1858 / input.m_settings.m_decayIncrement);
                        const double v1860 = (v1772 + v1859);
                        const bool v1861 = (v1553 == 6);
                        bool v1862;
                        if (v1861)
                        {
                            v1862 = true;
                        }
                        else
                        {
                            v1862 = false;
                        }

                        const bool v1863 = (v1862 == true);
                        size_t v2084;
                        double v2085;
                        double v2086;
                        if (v1863)
                        {
                            v2084 = 1;
                            v2085 = v1816;
                            v2086 = 0.0;
                        }
                        else
                        {
                            const bool v1864 = (v1553 == 8);
                            bool v1865;
                            if (v1864)
                            {
                                v1865 = true;
                            }
                            else
                            {
                                v1865 = false;
                            }

                            const bool v1866 = (v1865 == true);
                            size_t v2081;
                            double v2082;
                            double v2083;
                            if (v1866)
                            {
                                v2081 = 1;
                                v2082 = v1860;
                                v2083 = 0.0;
                            }
                            else
                            {
                                const bool v1867 = (v1553 == 2);
                                bool v1868;
                                if (v1867)
                                {
                                    v1868 = true;
                                }
                                else
                                {
                                    v1868 = false;
                                }

                                const bool v1869 = (v1868 == true);
                                size_t v2078;
                                double v2079;
                                double v2080;
                                if (v1869)
                                {
                                    const bool v1870 = (v1406 == 1);
                                    bool v1871;
                                    if (v1870)
                                    {
                                        v1871 = true;
                                    }
                                    else
                                    {
                                        v1871 = false;
                                    }

                                    bool v1874;
                                    if (v1871)
                                    {
                                        v1874 = true;
                                    }
                                    else
                                    {
                                        const bool v1872 = (v1406 == 3);
                                        bool v1873;
                                        if (v1872)
                                        {
                                            v1873 = true;
                                        }
                                        else
                                        {
                                            v1873 = false;
                                        }

                                        v1874 = v1873;
                                    }

                                    bool v1877;
                                    if (v1874)
                                    {
                                        v1877 = true;
                                    }
                                    else
                                    {
                                        const bool v1875 = (v1406 == 4);
                                        bool v1876;
                                        if (v1875)
                                        {
                                            v1876 = true;
                                        }
                                        else
                                        {
                                            v1876 = false;
                                        }

                                        v1877 = v1876;
                                    }

                                    bool v1880;
                                    if (v1877)
                                    {
                                        v1880 = true;
                                    }
                                    else
                                    {
                                        const bool v1878 = (v1406 == 5);
                                        bool v1879;
                                        if (v1878)
                                        {
                                            v1879 = true;
                                        }
                                        else
                                        {
                                            v1879 = false;
                                        }

                                        v1880 = v1879;
                                    }

                                    const bool v1881 = (v1880 == true);
                                    double v1910;
                                    if (v1881)
                                    {
                                        const bool v1882 = (v1407 <= v1229);
                                        double v1889;
                                        if (v1882)
                                        {
                                            const double v1883 = (v1407 * input.m_settings.m_attackIncrement);
                                            v1889 = v1883;
                                        }
                                        else
                                        {
                                            const bool v1884 = (v1407 <= v1233);
                                            double v1888;
                                            if (v1884)
                                            {
                                                v1888 = 1.0;
                                            }
                                            else
                                            {
                                                const double v1885 = (v1407 - v1233);
                                                const double v1886 = (v1885 * input.m_settings.m_decayIncrement);
                                                const double v1887 = (1.0 - v1886);
                                                v1888 = v1887;
                                            }

                                            v1889 = v1888;
                                        }

                                        const bool v1890 = (v1889 < 0.0);
                                        double v1899;
                                        if (v1890)
                                        {
                                            v1899 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v1891 = (v1407 <= v1229);
                                            double v1898;
                                            if (v1891)
                                            {
                                                const double v1892 = (v1407 * input.m_settings.m_attackIncrement);
                                                v1898 = v1892;
                                            }
                                            else
                                            {
                                                const bool v1893 = (v1407 <= v1233);
                                                double v1897;
                                                if (v1893)
                                                {
                                                    v1897 = 1.0;
                                                }
                                                else
                                                {
                                                    const double v1894 = (v1407 - v1233);
                                                    const double v1895 = (v1894 * input.m_settings.m_decayIncrement);
                                                    const double v1896 = (1.0 - v1895);
                                                    v1897 = v1896;
                                                }

                                                v1898 = v1897;
                                            }

                                            v1899 = v1898;
                                        }

                                        const bool v1900 = (1.0 < v1899);
                                        double v1901;
                                        if (v1900)
                                        {
                                            v1901 = 1.0;
                                        }
                                        else
                                        {
                                            v1901 = v1899;
                                        }

                                        v1910 = v1901;
                                    }
                                    else
                                    {
                                        const bool v1902 = (v1406 == 2);
                                        bool v1903;
                                        if (v1902)
                                        {
                                            v1903 = true;
                                        }
                                        else
                                        {
                                            v1903 = false;
                                        }

                                        const bool v1904 = (v1903 == true);
                                        double v1909;
                                        if (v1904)
                                        {
                                            const bool v1905 = (v1407 < 0.0);
                                            double v1906;
                                            if (v1905)
                                            {
                                                v1906 = 0.0;
                                            }
                                            else
                                            {
                                                v1906 = v1407;
                                            }

                                            const bool v1907 = (1.0 < v1906);
                                            double v1908;
                                            if (v1907)
                                            {
                                                v1908 = 1.0;
                                            }
                                            else
                                            {
                                                v1908 = v1906;
                                            }

                                            v1909 = v1908;
                                        }
                                        else
                                        {
                                            v1909 = 0.0;
                                        }

                                        v1910 = v1909;
                                    }

                                    v2078 = 2;
                                    v2079 = v1910;
                                    v2080 = 0.0;
                                }
                                else
                                {
                                    const bool v1911 = (v1553 == 7);
                                    bool v1912;
                                    if (v1911)
                                    {
                                        v1912 = true;
                                    }
                                    else
                                    {
                                        v1912 = false;
                                    }

                                    bool v1915;
                                    if (v1912)
                                    {
                                        v1915 = true;
                                    }
                                    else
                                    {
                                        const bool v1913 = (v1553 == 4);
                                        bool v1914;
                                        if (v1913)
                                        {
                                            v1914 = true;
                                        }
                                        else
                                        {
                                            v1914 = false;
                                        }

                                        v1915 = v1914;
                                    }

                                    const bool v1916 = (v1915 == true);
                                    size_t v2075;
                                    double v2076;
                                    double v2077;
                                    if (v1916)
                                    {
                                        const bool v1917 = (v1406 == 1);
                                        bool v1918;
                                        if (v1917)
                                        {
                                            v1918 = true;
                                        }
                                        else
                                        {
                                            v1918 = false;
                                        }

                                        bool v1921;
                                        if (v1918)
                                        {
                                            v1921 = true;
                                        }
                                        else
                                        {
                                            const bool v1919 = (v1406 == 3);
                                            bool v1920;
                                            if (v1919)
                                            {
                                                v1920 = true;
                                            }
                                            else
                                            {
                                                v1920 = false;
                                            }

                                            v1921 = v1920;
                                        }

                                        bool v1924;
                                        if (v1921)
                                        {
                                            v1924 = true;
                                        }
                                        else
                                        {
                                            const bool v1922 = (v1406 == 4);
                                            bool v1923;
                                            if (v1922)
                                            {
                                                v1923 = true;
                                            }
                                            else
                                            {
                                                v1923 = false;
                                            }

                                            v1924 = v1923;
                                        }

                                        bool v1927;
                                        if (v1924)
                                        {
                                            v1927 = true;
                                        }
                                        else
                                        {
                                            const bool v1925 = (v1406 == 5);
                                            bool v1926;
                                            if (v1925)
                                            {
                                                v1926 = true;
                                            }
                                            else
                                            {
                                                v1926 = false;
                                            }

                                            v1927 = v1926;
                                        }

                                        const bool v1928 = (v1927 == true);
                                        double v1957;
                                        if (v1928)
                                        {
                                            const bool v1929 = (v1407 <= v1229);
                                            double v1936;
                                            if (v1929)
                                            {
                                                const double v1930 = (v1407 * input.m_settings.m_attackIncrement);
                                                v1936 = v1930;
                                            }
                                            else
                                            {
                                                const bool v1931 = (v1407 <= v1233);
                                                double v1935;
                                                if (v1931)
                                                {
                                                    v1935 = 1.0;
                                                }
                                                else
                                                {
                                                    const double v1932 = (v1407 - v1233);
                                                    const double v1933 = (v1932 * input.m_settings.m_decayIncrement);
                                                    const double v1934 = (1.0 - v1933);
                                                    v1935 = v1934;
                                                }

                                                v1936 = v1935;
                                            }

                                            const bool v1937 = (v1936 < 0.0);
                                            double v1946;
                                            if (v1937)
                                            {
                                                v1946 = 0.0;
                                            }
                                            else
                                            {
                                                const bool v1938 = (v1407 <= v1229);
                                                double v1945;
                                                if (v1938)
                                                {
                                                    const double v1939 = (v1407 * input.m_settings.m_attackIncrement);
                                                    v1945 = v1939;
                                                }
                                                else
                                                {
                                                    const bool v1940 = (v1407 <= v1233);
                                                    double v1944;
                                                    if (v1940)
                                                    {
                                                        v1944 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        const double v1941 = (v1407 - v1233);
                                                        const double v1942 = (v1941 * input.m_settings.m_decayIncrement);
                                                        const double v1943 = (1.0 - v1942);
                                                        v1944 = v1943;
                                                    }

                                                    v1945 = v1944;
                                                }

                                                v1946 = v1945;
                                            }

                                            const bool v1947 = (1.0 < v1946);
                                            double v1948;
                                            if (v1947)
                                            {
                                                v1948 = 1.0;
                                            }
                                            else
                                            {
                                                v1948 = v1946;
                                            }

                                            v1957 = v1948;
                                        }
                                        else
                                        {
                                            const bool v1949 = (v1406 == 2);
                                            bool v1950;
                                            if (v1949)
                                            {
                                                v1950 = true;
                                            }
                                            else
                                            {
                                                v1950 = false;
                                            }

                                            const bool v1951 = (v1950 == true);
                                            double v1956;
                                            if (v1951)
                                            {
                                                const bool v1952 = (v1407 < 0.0);
                                                double v1953;
                                                if (v1952)
                                                {
                                                    v1953 = 0.0;
                                                }
                                                else
                                                {
                                                    v1953 = v1407;
                                                }

                                                const bool v1954 = (1.0 < v1953);
                                                double v1955;
                                                if (v1954)
                                                {
                                                    v1955 = 1.0;
                                                }
                                                else
                                                {
                                                    v1955 = v1953;
                                                }

                                                v1956 = v1955;
                                            }
                                            else
                                            {
                                                v1956 = 0.0;
                                            }

                                            v1957 = v1956;
                                        }

                                        const bool v1958 = (1.0 <= v1957);
                                        size_t v1968;
                                        double v1969;
                                        double v1970;
                                        if (v1958)
                                        {
                                            const double v1959 = (input.m_edgePhase - v1554);
                                            const bool v1960 = (v1959 < 0.0);
                                            double v1962;
                                            if (v1960)
                                            {
                                                v1962 = 0.0;
                                            }
                                            else
                                            {
                                                const double v1961 = (input.m_edgePhase - v1554);
                                                v1962 = v1961;
                                            }

                                            const double v1963 = (v1772 - v1768);
                                            const bool v1964 = (v1963 < v1962);
                                            double v1965;
                                            if (v1964)
                                            {
                                                v1965 = v1963;
                                            }
                                            else
                                            {
                                                v1965 = v1962;
                                            }

                                            const double v1966 = (v1768 + v1965);
                                            const double v1967 = (v1966 + 0.0);
                                            v1968 = 1;
                                            v1969 = v1967;
                                            v1970 = 0.0;
                                        }
                                        else
                                        {
                                            v1968 = 4;
                                            v1969 = v1860;
                                            v1970 = v1554;
                                        }

                                        v2075 = v1968;
                                        v2076 = v1969;
                                        v2077 = v1970;
                                    }
                                    else
                                    {
                                        const bool v1971 = (v1553 == 1);
                                        bool v1972;
                                        if (v1971)
                                        {
                                            v1972 = true;
                                        }
                                        else
                                        {
                                            v1972 = false;
                                        }

                                        bool v1975;
                                        if (v1972)
                                        {
                                            v1975 = true;
                                        }
                                        else
                                        {
                                            const bool v1973 = (v1553 == 3);
                                            bool v1974;
                                            if (v1973)
                                            {
                                                v1974 = true;
                                            }
                                            else
                                            {
                                                v1974 = false;
                                            }

                                            v1975 = v1974;
                                        }

                                        const bool v1976 = (v1975 == true);
                                        size_t v2072;
                                        double v2073;
                                        double v2074;
                                        if (v1976)
                                        {
                                            const bool v1977 = (v1406 == 1);
                                            bool v1978;
                                            if (v1977)
                                            {
                                                v1978 = true;
                                            }
                                            else
                                            {
                                                v1978 = false;
                                            }

                                            bool v1981;
                                            if (v1978)
                                            {
                                                v1981 = true;
                                            }
                                            else
                                            {
                                                const bool v1979 = (v1406 == 3);
                                                bool v1980;
                                                if (v1979)
                                                {
                                                    v1980 = true;
                                                }
                                                else
                                                {
                                                    v1980 = false;
                                                }

                                                v1981 = v1980;
                                            }

                                            bool v1984;
                                            if (v1981)
                                            {
                                                v1984 = true;
                                            }
                                            else
                                            {
                                                const bool v1982 = (v1406 == 4);
                                                bool v1983;
                                                if (v1982)
                                                {
                                                    v1983 = true;
                                                }
                                                else
                                                {
                                                    v1983 = false;
                                                }

                                                v1984 = v1983;
                                            }

                                            bool v1987;
                                            if (v1984)
                                            {
                                                v1987 = true;
                                            }
                                            else
                                            {
                                                const bool v1985 = (v1406 == 5);
                                                bool v1986;
                                                if (v1985)
                                                {
                                                    v1986 = true;
                                                }
                                                else
                                                {
                                                    v1986 = false;
                                                }

                                                v1987 = v1986;
                                            }

                                            const bool v1988 = (v1987 == true);
                                            double v2017;
                                            if (v1988)
                                            {
                                                const bool v1989 = (v1407 <= v1229);
                                                double v1996;
                                                if (v1989)
                                                {
                                                    const double v1990 = (v1407 * input.m_settings.m_attackIncrement);
                                                    v1996 = v1990;
                                                }
                                                else
                                                {
                                                    const bool v1991 = (v1407 <= v1233);
                                                    double v1995;
                                                    if (v1991)
                                                    {
                                                        v1995 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        const double v1992 = (v1407 - v1233);
                                                        const double v1993 = (v1992 * input.m_settings.m_decayIncrement);
                                                        const double v1994 = (1.0 - v1993);
                                                        v1995 = v1994;
                                                    }

                                                    v1996 = v1995;
                                                }

                                                const bool v1997 = (v1996 < 0.0);
                                                double v2006;
                                                if (v1997)
                                                {
                                                    v2006 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v1998 = (v1407 <= v1229);
                                                    double v2005;
                                                    if (v1998)
                                                    {
                                                        const double v1999 = (v1407 * input.m_settings.m_attackIncrement);
                                                        v2005 = v1999;
                                                    }
                                                    else
                                                    {
                                                        const bool v2000 = (v1407 <= v1233);
                                                        double v2004;
                                                        if (v2000)
                                                        {
                                                            v2004 = 1.0;
                                                        }
                                                        else
                                                        {
                                                            const double v2001 = (v1407 - v1233);
                                                            const double v2002 = (v2001 * input.m_settings.m_decayIncrement);
                                                            const double v2003 = (1.0 - v2002);
                                                            v2004 = v2003;
                                                        }

                                                        v2005 = v2004;
                                                    }

                                                    v2006 = v2005;
                                                }

                                                const bool v2007 = (1.0 < v2006);
                                                double v2008;
                                                if (v2007)
                                                {
                                                    v2008 = 1.0;
                                                }
                                                else
                                                {
                                                    v2008 = v2006;
                                                }

                                                v2017 = v2008;
                                            }
                                            else
                                            {
                                                const bool v2009 = (v1406 == 2);
                                                bool v2010;
                                                if (v2009)
                                                {
                                                    v2010 = true;
                                                }
                                                else
                                                {
                                                    v2010 = false;
                                                }

                                                const bool v2011 = (v2010 == true);
                                                double v2016;
                                                if (v2011)
                                                {
                                                    const bool v2012 = (v1407 < 0.0);
                                                    double v2013;
                                                    if (v2012)
                                                    {
                                                        v2013 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v2013 = v1407;
                                                    }

                                                    const bool v2014 = (1.0 < v2013);
                                                    double v2015;
                                                    if (v2014)
                                                    {
                                                        v2015 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        v2015 = v2013;
                                                    }

                                                    v2016 = v2015;
                                                }
                                                else
                                                {
                                                    v2016 = 0.0;
                                                }

                                                v2017 = v2016;
                                            }

                                            const bool v2018 = (v2017 <= 0.0);
                                            size_t v2025;
                                            double v2026;
                                            double v2027;
                                            if (v2018)
                                            {
                                                const double v2019 = (input.m_edgePhase - v1554);
                                                const bool v2020 = (v2019 < 0.0);
                                                double v2022;
                                                if (v2020)
                                                {
                                                    v2022 = 0.0;
                                                }
                                                else
                                                {
                                                    const double v2021 = (input.m_edgePhase - v1554);
                                                    v2022 = v2021;
                                                }

                                                const double v2023 = (v1774 + v2022);
                                                const double v2024 = (v2023 + 0.0);
                                                v2025 = 1;
                                                v2026 = v2024;
                                                v2027 = 0.0;
                                            }
                                            else
                                            {
                                                v2025 = 3;
                                                v2026 = v1816;
                                                v2027 = v1554;
                                            }

                                            v2072 = v2025;
                                            v2073 = v2026;
                                            v2074 = v2027;
                                        }
                                        else
                                        {
                                            const bool v2028 = (v1406 == 1);
                                            bool v2029;
                                            if (v2028)
                                            {
                                                v2029 = true;
                                            }
                                            else
                                            {
                                                v2029 = false;
                                            }

                                            bool v2032;
                                            if (v2029)
                                            {
                                                v2032 = true;
                                            }
                                            else
                                            {
                                                const bool v2030 = (v1406 == 3);
                                                bool v2031;
                                                if (v2030)
                                                {
                                                    v2031 = true;
                                                }
                                                else
                                                {
                                                    v2031 = false;
                                                }

                                                v2032 = v2031;
                                            }

                                            bool v2035;
                                            if (v2032)
                                            {
                                                v2035 = true;
                                            }
                                            else
                                            {
                                                const bool v2033 = (v1406 == 4);
                                                bool v2034;
                                                if (v2033)
                                                {
                                                    v2034 = true;
                                                }
                                                else
                                                {
                                                    v2034 = false;
                                                }

                                                v2035 = v2034;
                                            }

                                            bool v2038;
                                            if (v2035)
                                            {
                                                v2038 = true;
                                            }
                                            else
                                            {
                                                const bool v2036 = (v1406 == 5);
                                                bool v2037;
                                                if (v2036)
                                                {
                                                    v2037 = true;
                                                }
                                                else
                                                {
                                                    v2037 = false;
                                                }

                                                v2038 = v2037;
                                            }

                                            const bool v2039 = (v2038 == true);
                                            double v2068;
                                            if (v2039)
                                            {
                                                const bool v2040 = (v1407 <= v1229);
                                                double v2047;
                                                if (v2040)
                                                {
                                                    const double v2041 = (v1407 * input.m_settings.m_attackIncrement);
                                                    v2047 = v2041;
                                                }
                                                else
                                                {
                                                    const bool v2042 = (v1407 <= v1233);
                                                    double v2046;
                                                    if (v2042)
                                                    {
                                                        v2046 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        const double v2043 = (v1407 - v1233);
                                                        const double v2044 = (v2043 * input.m_settings.m_decayIncrement);
                                                        const double v2045 = (1.0 - v2044);
                                                        v2046 = v2045;
                                                    }

                                                    v2047 = v2046;
                                                }

                                                const bool v2048 = (v2047 < 0.0);
                                                double v2057;
                                                if (v2048)
                                                {
                                                    v2057 = 0.0;
                                                }
                                                else
                                                {
                                                    const bool v2049 = (v1407 <= v1229);
                                                    double v2056;
                                                    if (v2049)
                                                    {
                                                        const double v2050 = (v1407 * input.m_settings.m_attackIncrement);
                                                        v2056 = v2050;
                                                    }
                                                    else
                                                    {
                                                        const bool v2051 = (v1407 <= v1233);
                                                        double v2055;
                                                        if (v2051)
                                                        {
                                                            v2055 = 1.0;
                                                        }
                                                        else
                                                        {
                                                            const double v2052 = (v1407 - v1233);
                                                            const double v2053 = (v2052 * input.m_settings.m_decayIncrement);
                                                            const double v2054 = (1.0 - v2053);
                                                            v2055 = v2054;
                                                        }

                                                        v2056 = v2055;
                                                    }

                                                    v2057 = v2056;
                                                }

                                                const bool v2058 = (1.0 < v2057);
                                                double v2059;
                                                if (v2058)
                                                {
                                                    v2059 = 1.0;
                                                }
                                                else
                                                {
                                                    v2059 = v2057;
                                                }

                                                v2068 = v2059;
                                            }
                                            else
                                            {
                                                const bool v2060 = (v1406 == 2);
                                                bool v2061;
                                                if (v2060)
                                                {
                                                    v2061 = true;
                                                }
                                                else
                                                {
                                                    v2061 = false;
                                                }

                                                const bool v2062 = (v2061 == true);
                                                double v2067;
                                                if (v2062)
                                                {
                                                    const bool v2063 = (v1407 < 0.0);
                                                    double v2064;
                                                    if (v2063)
                                                    {
                                                        v2064 = 0.0;
                                                    }
                                                    else
                                                    {
                                                        v2064 = v1407;
                                                    }

                                                    const bool v2065 = (1.0 < v2064);
                                                    double v2066;
                                                    if (v2065)
                                                    {
                                                        v2066 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        v2066 = v2064;
                                                    }

                                                    v2067 = v2066;
                                                }
                                                else
                                                {
                                                    v2067 = 0.0;
                                                }

                                                v2068 = v2067;
                                            }

                                            const bool v2069 = (v2068 <= 0.0);
                                            size_t v2070;
                                            double v2071;
                                            if (v2069)
                                            {
                                                v2070 = 0;
                                                v2071 = 0.0;
                                            }
                                            else
                                            {
                                                v2070 = 5;
                                                v2071 = v1816;
                                            }

                                            v2072 = v2070;
                                            v2073 = v2071;
                                            v2074 = 0.0;
                                        }

                                        v2075 = v2072;
                                        v2076 = v2073;
                                        v2077 = v2074;
                                    }

                                    v2078 = v2075;
                                    v2079 = v2076;
                                    v2080 = v2077;
                                }

                                v2081 = v2078;
                                v2082 = v2079;
                                v2083 = v2080;
                            }

                            v2084 = v2081;
                            v2085 = v2082;
                            v2086 = v2083;
                        }

                        const bool v2087 = (v2084 == 1);
                        bool v2088;
                        if (v2087)
                        {
                            v2088 = true;
                        }
                        else
                        {
                            v2088 = false;
                        }

                        const bool v2089 = (v2088 == true);
                        size_t v2157;
                        double v2158;
                        double v2159;
                        if (v2089)
                        {
                            const double v2090 = (v2085 + v1324);
                            v2157 = 1;
                            v2158 = v2090;
                            v2159 = 0.0;
                        }
                        else
                        {
                            const bool v2091 = (v2084 == 3);
                            bool v2092;
                            if (v2091)
                            {
                                v2092 = true;
                            }
                            else
                            {
                                v2092 = false;
                            }

                            bool v2095;
                            if (v2092)
                            {
                                v2095 = true;
                            }
                            else
                            {
                                const bool v2093 = (v2084 == 5);
                                bool v2094;
                                if (v2093)
                                {
                                    v2094 = true;
                                }
                                else
                                {
                                    v2094 = false;
                                }

                                v2095 = v2094;
                            }

                            const bool v2096 = (v2095 == true);
                            size_t v2154;
                            double v2155;
                            double v2156;
                            if (v2096)
                            {
                                const double v2097 = (v2085 + v1324);
                                const bool v2098 = (v1324 < 0.0);
                                bool v2099;
                                if (v2098)
                                {
                                    v2099 = true;
                                }
                                else
                                {
                                    v2099 = false;
                                }

                                bool v2102;
                                if (v2099)
                                {
                                    const bool v2100 = (v2097 <= 0.0);
                                    bool v2101;
                                    if (v2100)
                                    {
                                        v2101 = true;
                                    }
                                    else
                                    {
                                        v2101 = false;
                                    }

                                    v2102 = v2101;
                                }
                                else
                                {
                                    v2102 = false;
                                }

                                const bool v2103 = (v2102 == true);
                                size_t v2120;
                                double v2121;
                                double v2122;
                                if (v2103)
                                {
                                    const bool v2104 = (v2084 == 5);
                                    bool v2105;
                                    if (v2104)
                                    {
                                        v2105 = true;
                                    }
                                    else
                                    {
                                        v2105 = false;
                                    }

                                    const bool v2106 = (v2105 == true);
                                    size_t v2115;
                                    double v2116;
                                    if (v2106)
                                    {
                                        v2115 = 0;
                                        v2116 = 0.0;
                                    }
                                    else
                                    {
                                        const double v2107 = (input.m_phase - v2097);
                                        const double v2108 = (v2107 - v2086);
                                        const bool v2109 = (v2108 < 0.0);
                                        double v2112;
                                        if (v2109)
                                        {
                                            v2112 = 0.0;
                                        }
                                        else
                                        {
                                            const double v2110 = (input.m_phase - v2097);
                                            const double v2111 = (v2110 - v2086);
                                            v2112 = v2111;
                                        }

                                        const double v2113 = (v1774 + v2112);
                                        const double v2114 = (v2113 + v2097);
                                        v2115 = 1;
                                        v2116 = v2114;
                                    }

                                    v2120 = v2115;
                                    v2121 = v2116;
                                    v2122 = 0.0;
                                }
                                else
                                {
                                    const bool v2117 = (v1768 < v2097);
                                    size_t v2118;
                                    double v2119;
                                    if (v2117)
                                    {
                                        v2118 = 1;
                                        v2119 = 0.0;
                                    }
                                    else
                                    {
                                        v2118 = v2084;
                                        v2119 = v2086;
                                    }

                                    v2120 = v2118;
                                    v2121 = v2097;
                                    v2122 = v2119;
                                }

                                v2154 = v2120;
                                v2155 = v2121;
                                v2156 = v2122;
                            }
                            else
                            {
                                const bool v2123 = (v2084 == 4);
                                bool v2124;
                                if (v2123)
                                {
                                    v2124 = true;
                                }
                                else
                                {
                                    v2124 = false;
                                }

                                const bool v2125 = (v2124 == true);
                                size_t v2151;
                                double v2152;
                                double v2153;
                                if (v2125)
                                {
                                    const double v2126 = (v2085 + v1324);
                                    const bool v2127 = (v1324 < 0.0);
                                    bool v2128;
                                    if (v2127)
                                    {
                                        v2128 = true;
                                    }
                                    else
                                    {
                                        v2128 = false;
                                    }

                                    bool v2131;
                                    if (v2128)
                                    {
                                        const bool v2129 = (v2126 <= v1772);
                                        bool v2130;
                                        if (v2129)
                                        {
                                            v2130 = true;
                                        }
                                        else
                                        {
                                            v2130 = false;
                                        }

                                        v2131 = v2130;
                                    }
                                    else
                                    {
                                        v2131 = false;
                                    }

                                    const bool v2132 = (v2131 == true);
                                    size_t v2148;
                                    double v2149;
                                    double v2150;
                                    if (v2132)
                                    {
                                        const double v2133 = (v2126 - v1772);
                                        const double v2134 = (input.m_phase - v2133);
                                        const double v2135 = (v2134 - v2086);
                                        const bool v2136 = (v2135 < 0.0);
                                        double v2139;
                                        if (v2136)
                                        {
                                            v2139 = 0.0;
                                        }
                                        else
                                        {
                                            const double v2137 = (input.m_phase - v2133);
                                            const double v2138 = (v2137 - v2086);
                                            v2139 = v2138;
                                        }

                                        const double v2140 = (v1772 - v1768);
                                        const bool v2141 = (v2140 < v2139);
                                        double v2142;
                                        if (v2141)
                                        {
                                            v2142 = v2140;
                                        }
                                        else
                                        {
                                            v2142 = v2139;
                                        }

                                        const double v2143 = (v1768 + v2142);
                                        const double v2144 = (v2143 + v2133);
                                        v2148 = 1;
                                        v2149 = v2144;
                                        v2150 = 0.0;
                                    }
                                    else
                                    {
                                        const bool v2145 = (v1774 < v2126);
                                        size_t v2146;
                                        double v2147;
                                        if (v2145)
                                        {
                                            v2146 = 1;
                                            v2147 = 0.0;
                                        }
                                        else
                                        {
                                            v2146 = v2084;
                                            v2147 = v2086;
                                        }

                                        v2148 = v2146;
                                        v2149 = v2126;
                                        v2150 = v2147;
                                    }

                                    v2151 = v2148;
                                    v2152 = v2149;
                                    v2153 = v2150;
                                }
                                else
                                {
                                    v2151 = v2084;
                                    v2152 = v2085;
                                    v2153 = v2086;
                                }

                                v2154 = v2151;
                                v2155 = v2152;
                                v2156 = v2153;
                            }

                            v2157 = v2154;
                            v2158 = v2155;
                            v2159 = v2156;
                        }

                        v2311 = v2157;
                        v2312 = v2158;
                        v2313 = v2159;
                        v2314 = v1555;
                        v2315 = v1768;
                        v2316 = v1772;
                        v2317 = v1774;
                    }
                    else
                    {
                        bool v2160;
                        if (input.m_forwardCrossing)
                        {
                            v2160 = true;
                        }
                        else
                        {
                            v2160 = input.m_backwardCrossing;
                        }

                        const bool v2161 = (v2160 == true);
                        size_t v2308;
                        double v2309;
                        double v2310;
                        if (v2161)
                        {
                            const bool v2162 = (v1406 == 1);
                            bool v2163;
                            if (v2162)
                            {
                                v2163 = true;
                            }
                            else
                            {
                                v2163 = false;
                            }

                            const bool v2164 = (v2163 == true);
                            size_t v2232;
                            double v2233;
                            double v2234;
                            if (v2164)
                            {
                                const double v2165 = (v1407 + v1324);
                                v2232 = 1;
                                v2233 = v2165;
                                v2234 = 0.0;
                            }
                            else
                            {
                                const bool v2166 = (v1406 == 3);
                                bool v2167;
                                if (v2166)
                                {
                                    v2167 = true;
                                }
                                else
                                {
                                    v2167 = false;
                                }

                                bool v2170;
                                if (v2167)
                                {
                                    v2170 = true;
                                }
                                else
                                {
                                    const bool v2168 = (v1406 == 5);
                                    bool v2169;
                                    if (v2168)
                                    {
                                        v2169 = true;
                                    }
                                    else
                                    {
                                        v2169 = false;
                                    }

                                    v2170 = v2169;
                                }

                                const bool v2171 = (v2170 == true);
                                size_t v2229;
                                double v2230;
                                double v2231;
                                if (v2171)
                                {
                                    const double v2172 = (v1407 + v1324);
                                    const bool v2173 = (v1324 < 0.0);
                                    bool v2174;
                                    if (v2173)
                                    {
                                        v2174 = true;
                                    }
                                    else
                                    {
                                        v2174 = false;
                                    }

                                    bool v2177;
                                    if (v2174)
                                    {
                                        const bool v2175 = (v2172 <= 0.0);
                                        bool v2176;
                                        if (v2175)
                                        {
                                            v2176 = true;
                                        }
                                        else
                                        {
                                            v2176 = false;
                                        }

                                        v2177 = v2176;
                                    }
                                    else
                                    {
                                        v2177 = false;
                                    }

                                    const bool v2178 = (v2177 == true);
                                    size_t v2195;
                                    double v2196;
                                    double v2197;
                                    if (v2178)
                                    {
                                        const bool v2179 = (v1406 == 5);
                                        bool v2180;
                                        if (v2179)
                                        {
                                            v2180 = true;
                                        }
                                        else
                                        {
                                            v2180 = false;
                                        }

                                        const bool v2181 = (v2180 == true);
                                        size_t v2190;
                                        double v2191;
                                        if (v2181)
                                        {
                                            v2190 = 0;
                                            v2191 = 0.0;
                                        }
                                        else
                                        {
                                            const double v2182 = (input.m_phase - v2172);
                                            const double v2183 = (v2182 - v1408);
                                            const bool v2184 = (v2183 < 0.0);
                                            double v2187;
                                            if (v2184)
                                            {
                                                v2187 = 0.0;
                                            }
                                            else
                                            {
                                                const double v2185 = (input.m_phase - v2172);
                                                const double v2186 = (v2185 - v1408);
                                                v2187 = v2186;
                                            }

                                            const double v2188 = (v1235 + v2187);
                                            const double v2189 = (v2188 + v2172);
                                            v2190 = 1;
                                            v2191 = v2189;
                                        }

                                        v2195 = v2190;
                                        v2196 = v2191;
                                        v2197 = 0.0;
                                    }
                                    else
                                    {
                                        const bool v2192 = (v1229 < v2172);
                                        size_t v2193;
                                        double v2194;
                                        if (v2192)
                                        {
                                            v2193 = 1;
                                            v2194 = 0.0;
                                        }
                                        else
                                        {
                                            v2193 = v1406;
                                            v2194 = v1408;
                                        }

                                        v2195 = v2193;
                                        v2196 = v2172;
                                        v2197 = v2194;
                                    }

                                    v2229 = v2195;
                                    v2230 = v2196;
                                    v2231 = v2197;
                                }
                                else
                                {
                                    const bool v2198 = (v1406 == 4);
                                    bool v2199;
                                    if (v2198)
                                    {
                                        v2199 = true;
                                    }
                                    else
                                    {
                                        v2199 = false;
                                    }

                                    const bool v2200 = (v2199 == true);
                                    size_t v2226;
                                    double v2227;
                                    double v2228;
                                    if (v2200)
                                    {
                                        const double v2201 = (v1407 + v1324);
                                        const bool v2202 = (v1324 < 0.0);
                                        bool v2203;
                                        if (v2202)
                                        {
                                            v2203 = true;
                                        }
                                        else
                                        {
                                            v2203 = false;
                                        }

                                        bool v2206;
                                        if (v2203)
                                        {
                                            const bool v2204 = (v2201 <= v1233);
                                            bool v2205;
                                            if (v2204)
                                            {
                                                v2205 = true;
                                            }
                                            else
                                            {
                                                v2205 = false;
                                            }

                                            v2206 = v2205;
                                        }
                                        else
                                        {
                                            v2206 = false;
                                        }

                                        const bool v2207 = (v2206 == true);
                                        size_t v2223;
                                        double v2224;
                                        double v2225;
                                        if (v2207)
                                        {
                                            const double v2208 = (v2201 - v1233);
                                            const double v2209 = (input.m_phase - v2208);
                                            const double v2210 = (v2209 - v1408);
                                            const bool v2211 = (v2210 < 0.0);
                                            double v2214;
                                            if (v2211)
                                            {
                                                v2214 = 0.0;
                                            }
                                            else
                                            {
                                                const double v2212 = (input.m_phase - v2208);
                                                const double v2213 = (v2212 - v1408);
                                                v2214 = v2213;
                                            }

                                            const double v2215 = (v1233 - v1229);
                                            const bool v2216 = (v2215 < v2214);
                                            double v2217;
                                            if (v2216)
                                            {
                                                v2217 = v2215;
                                            }
                                            else
                                            {
                                                v2217 = v2214;
                                            }

                                            const double v2218 = (v1229 + v2217);
                                            const double v2219 = (v2218 + v2208);
                                            v2223 = 1;
                                            v2224 = v2219;
                                            v2225 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v2220 = (v1235 < v2201);
                                            size_t v2221;
                                            double v2222;
                                            if (v2220)
                                            {
                                                v2221 = 1;
                                                v2222 = 0.0;
                                            }
                                            else
                                            {
                                                v2221 = v1406;
                                                v2222 = v1408;
                                            }

                                            v2223 = v2221;
                                            v2224 = v2201;
                                            v2225 = v2222;
                                        }

                                        v2226 = v2223;
                                        v2227 = v2224;
                                        v2228 = v2225;
                                    }
                                    else
                                    {
                                        v2226 = v1406;
                                        v2227 = v1407;
                                        v2228 = v1408;
                                    }

                                    v2229 = v2226;
                                    v2230 = v2227;
                                    v2231 = v2228;
                                }

                                v2232 = v2229;
                                v2233 = v2230;
                                v2234 = v2231;
                            }

                            v2308 = v2232;
                            v2309 = v2233;
                            v2310 = v2234;
                        }
                        else
                        {
                            const bool v2235 = (v1217 == 1);
                            bool v2236;
                            if (v2235)
                            {
                                v2236 = true;
                            }
                            else
                            {
                                v2236 = false;
                            }

                            const bool v2237 = (v2236 == true);
                            size_t v2305;
                            double v2306;
                            double v2307;
                            if (v2237)
                            {
                                const double v2238 = (v1312 + input.m_deltas.m_deltaPhase);
                                v2305 = 1;
                                v2306 = v2238;
                                v2307 = 0.0;
                            }
                            else
                            {
                                const bool v2239 = (v1217 == 3);
                                bool v2240;
                                if (v2239)
                                {
                                    v2240 = true;
                                }
                                else
                                {
                                    v2240 = false;
                                }

                                bool v2243;
                                if (v2240)
                                {
                                    v2243 = true;
                                }
                                else
                                {
                                    const bool v2241 = (v1217 == 5);
                                    bool v2242;
                                    if (v2241)
                                    {
                                        v2242 = true;
                                    }
                                    else
                                    {
                                        v2242 = false;
                                    }

                                    v2243 = v2242;
                                }

                                const bool v2244 = (v2243 == true);
                                size_t v2302;
                                double v2303;
                                double v2304;
                                if (v2244)
                                {
                                    const double v2245 = (v1312 + input.m_deltas.m_deltaPhase);
                                    const bool v2246 = (input.m_deltas.m_deltaPhase < 0.0);
                                    bool v2247;
                                    if (v2246)
                                    {
                                        v2247 = true;
                                    }
                                    else
                                    {
                                        v2247 = false;
                                    }

                                    bool v2250;
                                    if (v2247)
                                    {
                                        const bool v2248 = (v2245 <= 0.0);
                                        bool v2249;
                                        if (v2248)
                                        {
                                            v2249 = true;
                                        }
                                        else
                                        {
                                            v2249 = false;
                                        }

                                        v2250 = v2249;
                                    }
                                    else
                                    {
                                        v2250 = false;
                                    }

                                    const bool v2251 = (v2250 == true);
                                    size_t v2268;
                                    double v2269;
                                    double v2270;
                                    if (v2251)
                                    {
                                        const bool v2252 = (v1217 == 5);
                                        bool v2253;
                                        if (v2252)
                                        {
                                            v2253 = true;
                                        }
                                        else
                                        {
                                            v2253 = false;
                                        }

                                        const bool v2254 = (v2253 == true);
                                        size_t v2263;
                                        double v2264;
                                        if (v2254)
                                        {
                                            v2263 = 0;
                                            v2264 = 0.0;
                                        }
                                        else
                                        {
                                            const double v2255 = (input.m_phase - v2245);
                                            const double v2256 = (v2255 - v1219);
                                            const bool v2257 = (v2256 < 0.0);
                                            double v2260;
                                            if (v2257)
                                            {
                                                v2260 = 0.0;
                                            }
                                            else
                                            {
                                                const double v2258 = (input.m_phase - v2245);
                                                const double v2259 = (v2258 - v1219);
                                                v2260 = v2259;
                                            }

                                            const double v2261 = (v1235 + v2260);
                                            const double v2262 = (v2261 + v2245);
                                            v2263 = 1;
                                            v2264 = v2262;
                                        }

                                        v2268 = v2263;
                                        v2269 = v2264;
                                        v2270 = 0.0;
                                    }
                                    else
                                    {
                                        const bool v2265 = (v1229 < v2245);
                                        size_t v2266;
                                        double v2267;
                                        if (v2265)
                                        {
                                            v2266 = 1;
                                            v2267 = 0.0;
                                        }
                                        else
                                        {
                                            v2266 = v1217;
                                            v2267 = v1219;
                                        }

                                        v2268 = v2266;
                                        v2269 = v2245;
                                        v2270 = v2267;
                                    }

                                    v2302 = v2268;
                                    v2303 = v2269;
                                    v2304 = v2270;
                                }
                                else
                                {
                                    const bool v2271 = (v1217 == 4);
                                    bool v2272;
                                    if (v2271)
                                    {
                                        v2272 = true;
                                    }
                                    else
                                    {
                                        v2272 = false;
                                    }

                                    const bool v2273 = (v2272 == true);
                                    size_t v2299;
                                    double v2300;
                                    double v2301;
                                    if (v2273)
                                    {
                                        const double v2274 = (v1312 + input.m_deltas.m_deltaPhase);
                                        const bool v2275 = (input.m_deltas.m_deltaPhase < 0.0);
                                        bool v2276;
                                        if (v2275)
                                        {
                                            v2276 = true;
                                        }
                                        else
                                        {
                                            v2276 = false;
                                        }

                                        bool v2279;
                                        if (v2276)
                                        {
                                            const bool v2277 = (v2274 <= v1233);
                                            bool v2278;
                                            if (v2277)
                                            {
                                                v2278 = true;
                                            }
                                            else
                                            {
                                                v2278 = false;
                                            }

                                            v2279 = v2278;
                                        }
                                        else
                                        {
                                            v2279 = false;
                                        }

                                        const bool v2280 = (v2279 == true);
                                        size_t v2296;
                                        double v2297;
                                        double v2298;
                                        if (v2280)
                                        {
                                            const double v2281 = (v2274 - v1233);
                                            const double v2282 = (input.m_phase - v2281);
                                            const double v2283 = (v2282 - v1219);
                                            const bool v2284 = (v2283 < 0.0);
                                            double v2287;
                                            if (v2284)
                                            {
                                                v2287 = 0.0;
                                            }
                                            else
                                            {
                                                const double v2285 = (input.m_phase - v2281);
                                                const double v2286 = (v2285 - v1219);
                                                v2287 = v2286;
                                            }

                                            const double v2288 = (v1233 - v1229);
                                            const bool v2289 = (v2288 < v2287);
                                            double v2290;
                                            if (v2289)
                                            {
                                                v2290 = v2288;
                                            }
                                            else
                                            {
                                                v2290 = v2287;
                                            }

                                            const double v2291 = (v1229 + v2290);
                                            const double v2292 = (v2291 + v2281);
                                            v2296 = 1;
                                            v2297 = v2292;
                                            v2298 = 0.0;
                                        }
                                        else
                                        {
                                            const bool v2293 = (v1235 < v2274);
                                            size_t v2294;
                                            double v2295;
                                            if (v2293)
                                            {
                                                v2294 = 1;
                                                v2295 = 0.0;
                                            }
                                            else
                                            {
                                                v2294 = v1217;
                                                v2295 = v1219;
                                            }

                                            v2296 = v2294;
                                            v2297 = v2274;
                                            v2298 = v2295;
                                        }

                                        v2299 = v2296;
                                        v2300 = v2297;
                                        v2301 = v2298;
                                    }
                                    else
                                    {
                                        v2299 = v1217;
                                        v2300 = v1312;
                                        v2301 = v1219;
                                    }

                                    v2302 = v2299;
                                    v2303 = v2300;
                                    v2304 = v2301;
                                }

                                v2305 = v2302;
                                v2306 = v2303;
                                v2307 = v2304;
                            }

                            v2308 = v2305;
                            v2309 = v2306;
                            v2310 = v2307;
                        }

                        v2311 = v2308;
                        v2312 = v2309;
                        v2313 = v2310;
                        v2314 = v1220;
                        v2315 = v1229;
                        v2316 = v1233;
                        v2317 = v1235;
                    }

                    v2318 = v2311;
                    v2319 = v2312;
                    v2320 = v2313;
                    v2321 = v2314;
                    v2322 = v2315;
                    v2323 = v2316;
                    v2324 = v2317;
                }

                v2325 = v2318;
                v2326 = v2319;
                v2327 = v2320;
                v2328 = v2321;
                v2329 = v2322;
                v2330 = v2323;
                v2331 = v2324;
            }

            bool v2332;
            if (input.m_forwardCrossing)
            {
                v2332 = true;
            }
            else
            {
                v2332 = input.m_backwardCrossing;
            }

            const bool v2333 = (v2332 == true);
            bool v2334;
            double v2335;
            if (v2333)
            {
                v2334 = false;
                v2335 = double{};
            }
            else
            {
                v2334 = v1227;
                v2335 = v1228;
            }

            const bool v2336 = !input.m_transportRunning;
            const bool v2337 = (v2336 == true);
            bool v2344;
            double v2345;
            if (v2337)
            {
                v2344 = false;
                v2345 = double{};
            }
            else
            {
                const bool v2338 = (input.m_deltas.m_deltaPhase < 0.0);
                bool v2342;
                double v2343;
                if (v2338)
                {
                    double v2341;
                    if (v2334)
                    {
                        const bool v2339 = (v2335 < input.m_phase);
                        double v2340;
                        if (v2339)
                        {
                            v2340 = v2335;
                        }
                        else
                        {
                            v2340 = input.m_phase;
                        }

                        v2341 = v2340;
                    }
                    else
                    {
                        v2341 = input.m_phase;
                    }

                    v2342 = true;
                    v2343 = v2341;
                }
                else
                {
                    v2342 = v2334;
                    v2343 = v2335;
                }

                v2344 = v2342;
                v2345 = v2343;
            }

            const bool v2346 = true;
            const double v2347 = input.m_settings.m_attackIncrement;
            const double v2348 = input.m_settings.m_decayIncrement;
            state.m_voice.m_envelope.m_mode = v2325;
            state.m_voice.m_envelope.m_coordinate = v2326;
            state.m_voice.m_envelope.m_targetEntry = v2327;
            state.m_voice.m_holdFactor = v2328;
            state.m_voice.m_lastCurve.m_present = v2346;
            state.m_voice.m_lastCurve.m_value.m_attackIncrement = v2347;
            state.m_voice.m_lastCurve.m_value.m_decayIncrement = v2348;
            state.m_voice.m_lastCurve.m_value.m_attackEnd = v2329;
            state.m_voice.m_lastCurve.m_value.m_holdEnd = v2330;
            state.m_voice.m_lastCurve.m_value.m_decayEnd = v2331;
            state.m_voice.m_lowestPhase.m_present = v2344;
            state.m_voice.m_lowestPhase.m_value = v2345;
            const bool v2349 = (v2325 == 1);
            bool v2350;
            if (v2349)
            {
                v2350 = true;
            }
            else
            {
                v2350 = false;
            }

            bool v2353;
            if (v2350)
            {
                v2353 = true;
            }
            else
            {
                const bool v2351 = (v2325 == 3);
                bool v2352;
                if (v2351)
                {
                    v2352 = true;
                }
                else
                {
                    v2352 = false;
                }

                v2353 = v2352;
            }

            bool v2356;
            if (v2353)
            {
                v2356 = true;
            }
            else
            {
                const bool v2354 = (v2325 == 4);
                bool v2355;
                if (v2354)
                {
                    v2355 = true;
                }
                else
                {
                    v2355 = false;
                }

                v2356 = v2355;
            }

            bool v2359;
            if (v2356)
            {
                v2359 = true;
            }
            else
            {
                const bool v2357 = (v2325 == 5);
                bool v2358;
                if (v2357)
                {
                    v2358 = true;
                }
                else
                {
                    v2358 = false;
                }

                v2359 = v2358;
            }

            const bool v2360 = (v2359 == true);
            double v2389;
            if (v2360)
            {
                const bool v2361 = (v2326 <= v2329);
                double v2368;
                if (v2361)
                {
                    const double v2362 = (v2326 * input.m_settings.m_attackIncrement);
                    v2368 = v2362;
                }
                else
                {
                    const bool v2363 = (v2326 <= v2330);
                    double v2367;
                    if (v2363)
                    {
                        v2367 = 1.0;
                    }
                    else
                    {
                        const double v2364 = (v2326 - v2330);
                        const double v2365 = (v2364 * input.m_settings.m_decayIncrement);
                        const double v2366 = (1.0 - v2365);
                        v2367 = v2366;
                    }

                    v2368 = v2367;
                }

                const bool v2369 = (v2368 < 0.0);
                double v2378;
                if (v2369)
                {
                    v2378 = 0.0;
                }
                else
                {
                    const bool v2370 = (v2326 <= v2329);
                    double v2377;
                    if (v2370)
                    {
                        const double v2371 = (v2326 * input.m_settings.m_attackIncrement);
                        v2377 = v2371;
                    }
                    else
                    {
                        const bool v2372 = (v2326 <= v2330);
                        double v2376;
                        if (v2372)
                        {
                            v2376 = 1.0;
                        }
                        else
                        {
                            const double v2373 = (v2326 - v2330);
                            const double v2374 = (v2373 * input.m_settings.m_decayIncrement);
                            const double v2375 = (1.0 - v2374);
                            v2376 = v2375;
                        }

                        v2377 = v2376;
                    }

                    v2378 = v2377;
                }

                const bool v2379 = (1.0 < v2378);
                double v2380;
                if (v2379)
                {
                    v2380 = 1.0;
                }
                else
                {
                    v2380 = v2378;
                }

                v2389 = v2380;
            }
            else
            {
                const bool v2381 = (v2325 == 2);
                bool v2382;
                if (v2381)
                {
                    v2382 = true;
                }
                else
                {
                    v2382 = false;
                }

                const bool v2383 = (v2382 == true);
                double v2388;
                if (v2383)
                {
                    const bool v2384 = (v2326 < 0.0);
                    double v2385;
                    if (v2384)
                    {
                        v2385 = 0.0;
                    }
                    else
                    {
                        v2385 = v2326;
                    }

                    const bool v2386 = (1.0 < v2385);
                    double v2387;
                    if (v2386)
                    {
                        v2387 = 1.0;
                    }
                    else
                    {
                        v2387 = v2385;
                    }

                    v2388 = v2387;
                }
                else
                {
                    v2388 = 0.0;
                }

                v2389 = v2388;
            }

            const bool v2390 = (v2325 == 1);
            bool v2391;
            if (v2390)
            {
                v2391 = true;
            }
            else
            {
                v2391 = false;
            }

            const bool v2392 = (v2391 == true);
            bool v2400;
            if (v2392)
            {
                const bool v2393 = (v2326 < 0.0);
                bool v2394;
                if (v2393)
                {
                    v2394 = true;
                }
                else
                {
                    v2394 = false;
                }

                bool v2397;
                if (v2394)
                {
                    v2397 = true;
                }
                else
                {
                    const bool v2395 = (v2331 <= v2326);
                    bool v2396;
                    if (v2395)
                    {
                        v2396 = true;
                    }
                    else
                    {
                        v2396 = false;
                    }

                    v2397 = v2396;
                }

                v2400 = v2397;
            }
            else
            {
                const bool v2398 = (v2389 <= 0.0);
                bool v2399;
                if (v2398)
                {
                    v2399 = true;
                }
                else
                {
                    v2399 = false;
                }

                v2400 = v2399;
            }

            const bool v2401 = (v2325 == 2);
            bool v2402;
            if (v2401)
            {
                v2402 = true;
            }
            else
            {
                v2402 = false;
            }

            bool v2405;
            if (v2402)
            {
                const bool v2403 = (0.0 < v2389);
                bool v2404;
                if (v2403)
                {
                    v2404 = true;
                }
                else
                {
                    v2404 = false;
                }

                v2405 = v2404;
            }
            else
            {
                v2405 = false;
            }

            v2406 = v2389;
            v2407 = v2400;
            v2408 = v2405;
        }

        Output output;
        output.m_level = v2406;
        output.m_idle = v2407;
        output.m_releasing = v2408;
        return output;
    }

};
