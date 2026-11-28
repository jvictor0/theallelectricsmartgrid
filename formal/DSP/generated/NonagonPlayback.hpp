#pragma once

// Generated from Nonagon.Runtime.playback. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "NonagonRecovery.hpp"
struct NonagonPlayback
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            size_t m_mode;
            double m_coordinate;
            struct
            {
                bool m_present;
                double m_value;
            } m_previous{};

            struct
            {
                bool m_present;
                double m_value;
            } m_next{};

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

    };

    struct Input
    {
        struct
        {
            struct
            {
                std::array<size_t, 6> m_period;
                struct m_rhythm_Element
                {
                    struct
                    {
                        size_t m_size;
                        unsigned short m_gate;
                    } m_gates;

                    struct
                    {
                        bool m_present;
                        size_t m_value;
                    } m_reset{};

                };

                std::array<m_rhythm_Element, 6> m_rhythm;
            } m_time;

            struct
            {
                struct m_settings_Element
                {
                    double m_offset;
                    double m_interval;
                    double m_pageInterval;
                    double m_min;
                    double m_max;
                    bool m_invert;
                    bool m_retro;
                    bool m_cycle;
                    struct
                    {
                        size_t m_size;
                        unsigned char m_gate;
                    } m_rhythm;

                };

                std::array<m_settings_Element, 9> m_settings;
                struct m_clock_Element
                {
                    bool m_present;
                    size_t m_value;
                };

                std::array<m_clock_Element, 3> m_clock{};
                struct m_reset_Element
                {
                    bool m_present;
                    size_t m_value;
                };

                std::array<m_reset_Element, 3> m_reset{};
            } m_arp;

            struct
            {
                std::array<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, size_t, double>>, 64> m_entries;
                struct m_chooser_Element
                {
                    unsigned char m_lens;
                    unsigned m_baseStrategy;
                    unsigned m_strategy;
                };

                std::array<m_chooser_Element, 9> m_chooser;
                std::array<size_t, 64> m_pitchOrder;
            } m_harmonic;

        } m_config;

        struct
        {
            unsigned char m_onPitchChange;
            unsigned char m_onSubTrigger;
            unsigned short m_muted;
            struct m_unisonMaster_Element
            {
                bool m_present;
                size_t m_value;
            };

            std::array<m_unisonMaster_Element, 3> m_unisonMaster{};
            std::array<unsigned char, 3> m_interrupts;
        } m_routing;

        struct
        {
            bool m_present;
            struct
            {
                struct m_events_Element
                {
                    unsigned char m_trigger;
                    unsigned char m_release;
                    double m_holdFactor;
                    bool m_voiceCellCrossed;
                    double m_subsampleTrigger;
                };

                std::array<m_events_Element, 3> m_events;
                unsigned short m_noteStarted;
                struct m_crossings_Element
                {
                    bool m_present;
                    struct
                    {
                        std::int64_t m_tick;
                        unsigned m_direction;
                    } m_value;

                };

                std::array<m_crossings_Element, 3> m_crossings{};
                struct m_enteredCellTrigger_Element
                {
                    bool m_present;
                    unsigned char m_value;
                };

                std::array<m_enteredCellTrigger_Element, 3> m_enteredCellTrigger{};
                unsigned char m_rowGates;
                bool m_rebased;
            } m_value;

        } m_change{};

        struct
        {
            unsigned short m_gate;
            struct m_ahd_Element
            {
                struct
                {
                    unsigned char m_trigger;
                    unsigned char m_release;
                    double m_holdFactor;
                    bool m_voiceCellCrossed;
                    double m_subsampleTrigger;
                } m_events;

                struct
                {
                    double m_deltaPhase;
                    double m_releaseDelta;
                } m_deltas;

            };

            std::array<m_ahd_Element, 3> m_ahd;
        } m_controls;

        size_t m_voice;
        struct
        {
            double m_attackIncrement;
            double m_holdLoops;
            double m_decayIncrement;
            double m_releaseFactor;
        } m_settings;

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
        const size_t v0 = state.m_envelope.m_mode;
        const double v1 = state.m_envelope.m_coordinate;
        const bool v2 = state.m_envelope.m_previous.m_present;
        const double v3 = state.m_envelope.m_previous.m_value;
        const bool v4 = state.m_envelope.m_next.m_present;
        const double v5 = state.m_envelope.m_next.m_value;
        const double v6 = state.m_holdFactor;
        const bool v7 = state.m_lastCurve.m_present;
        const double v8 = state.m_lastCurve.m_value.m_attackIncrement;
        const double v9 = state.m_lastCurve.m_value.m_decayIncrement;
        const double v10 = state.m_lastCurve.m_value.m_attackEnd;
        const double v11 = state.m_lastCurve.m_value.m_holdEnd;
        const double v12 = state.m_lastCurve.m_value.m_decayEnd;
        const size_t v13 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
        const size_t v14 = (static_cast<size_t>(input.m_voice) % static_cast<size_t>(3));
        bool v15;
        std::int64_t v16;
        unsigned v17;
        if (input.m_change.m_present)
        {
            v15 = input.m_change.m_value.m_crossings[v13].m_present;
            v16 = input.m_change.m_value.m_crossings[v13].m_value.m_tick;
            v17 = input.m_change.m_value.m_crossings[v13].m_value.m_direction;
        }
        else
        {
            v15 = false;
            v16 = std::int64_t{};
            v17 = unsigned{};
        }

        bool v20;
        if (v15)
        {
            const bool v18 = (v17 == 0u);
            bool v19;
            if (v18)
            {
                v19 = true;
            }
            else
            {
                v19 = false;
            }

            v20 = v19;
        }
        else
        {
            v20 = false;
        }

        bool v23;
        if (v15)
        {
            const bool v21 = (v17 == 1u);
            bool v22;
            if (v21)
            {
                v22 = true;
            }
            else
            {
                v22 = false;
            }

            v23 = v22;
        }
        else
        {
            v23 = false;
        }

        bool v25;
        if (v23)
        {
            bool v24;
            if (input.m_change.m_present)
            {
                v24 = ((((input.m_change.m_value.m_noteStarted) >> input.m_voice) & 1u) != 0);
            }
            else
            {
                v24 = false;
            }

            v25 = v24;
        }
        else
        {
            v25 = false;
        }

        bool v26;
        if (input.m_change.m_present)
        {
            v26 = input.m_change.m_value.m_rebased;
        }
        else
        {
            v26 = false;
        }

        const bool v27 = (v26 == true);
        bool v28;
        double v29;
        bool v30;
        double v31;
        if (v27)
        {
            v28 = false;
            v29 = double{};
            v30 = false;
            v31 = double{};
        }
        else
        {
            v28 = v2;
            v29 = v3;
            v30 = v4;
            v31 = v5;
        }

        const double v32 = (1.0 / input.m_settings.m_attackIncrement);
        const double v33 = (input.m_settings.m_holdLoops * v6);
        const bool v34 = (0.0 < v33);
        double v35;
        if (v34)
        {
            v35 = v33;
        }
        else
        {
            v35 = 0.0;
        }

        const double v36 = (v32 + v35);
        const double v37 = (1.0 / input.m_settings.m_decayIncrement);
        const double v38 = (v36 + v37);
        size_t v151;
        double v152;
        bool v153;
        double v154;
        bool v155;
        double v156;
        if (v7)
        {
            const bool v39 = (v0 == 1);
            bool v40;
            if (v39)
            {
                v40 = true;
            }
            else
            {
                v40 = false;
            }

            const bool v41 = !v40;
            const bool v42 = (v41 == true);
            size_t v145;
            double v146;
            bool v147;
            double v148;
            bool v149;
            double v150;
            if (v42)
            {
                v145 = v0;
                v146 = v1;
                v147 = v28;
                v148 = v29;
                v149 = v30;
                v150 = v31;
            }
            else
            {
                const bool v43 = (v1 <= v10);
                size_t v139;
                double v140;
                bool v141;
                double v142;
                bool v143;
                double v144;
                if (v43)
                {
                    const bool v44 = (v10 <= v32);
                    bool v45;
                    if (v44)
                    {
                        v45 = true;
                    }
                    else
                    {
                        v45 = false;
                    }

                    bool v48;
                    if (v45)
                    {
                        const bool v46 = (v32 <= v10);
                        bool v47;
                        if (v46)
                        {
                            v47 = true;
                        }
                        else
                        {
                            v47 = false;
                        }

                        v48 = v47;
                    }
                    else
                    {
                        v48 = false;
                    }

                    const bool v49 = (v48 == true);
                    size_t v52;
                    double v53;
                    bool v54;
                    double v55;
                    bool v56;
                    double v57;
                    if (v49)
                    {
                        v52 = v0;
                        v53 = v1;
                        v54 = v28;
                        v55 = v29;
                        v56 = v30;
                        v57 = v31;
                    }
                    else
                    {
                        const double v50 = (v1 * v8);
                        const double v51 = (v50 / input.m_settings.m_attackIncrement);
                        v52 = 1;
                        v53 = v51;
                        v54 = false;
                        v55 = double{};
                        v56 = false;
                        v57 = double{};
                    }

                    v139 = v52;
                    v140 = v53;
                    v141 = v54;
                    v142 = v55;
                    v143 = v56;
                    v144 = v57;
                }
                else
                {
                    const bool v58 = (v1 <= v11);
                    size_t v133;
                    double v134;
                    bool v135;
                    double v136;
                    bool v137;
                    double v138;
                    if (v58)
                    {
                        const double v59 = (v11 - v10);
                        const double v60 = (v36 - v32);
                        const bool v61 = (v59 <= 0.0);
                        size_t v84;
                        double v85;
                        bool v86;
                        double v87;
                        bool v88;
                        double v89;
                        if (v61)
                        {
                            v84 = 1;
                            v85 = v36;
                            v86 = false;
                            v87 = double{};
                            v88 = false;
                            v89 = double{};
                        }
                        else
                        {
                            const bool v62 = (v10 <= v32);
                            bool v63;
                            if (v62)
                            {
                                v63 = true;
                            }
                            else
                            {
                                v63 = false;
                            }

                            bool v66;
                            if (v63)
                            {
                                const bool v64 = (v32 <= v10);
                                bool v65;
                                if (v64)
                                {
                                    v65 = true;
                                }
                                else
                                {
                                    v65 = false;
                                }

                                v66 = v65;
                            }
                            else
                            {
                                v66 = false;
                            }

                            bool v69;
                            if (v66)
                            {
                                const bool v67 = (v59 <= v60);
                                bool v68;
                                if (v67)
                                {
                                    v68 = true;
                                }
                                else
                                {
                                    v68 = false;
                                }

                                v69 = v68;
                            }
                            else
                            {
                                v69 = false;
                            }

                            bool v72;
                            if (v69)
                            {
                                const bool v70 = (v60 <= v59);
                                bool v71;
                                if (v70)
                                {
                                    v71 = true;
                                }
                                else
                                {
                                    v71 = false;
                                }

                                v72 = v71;
                            }
                            else
                            {
                                v72 = false;
                            }

                            const bool v73 = (v72 == true);
                            size_t v78;
                            double v79;
                            bool v80;
                            double v81;
                            bool v82;
                            double v83;
                            if (v73)
                            {
                                v78 = v0;
                                v79 = v1;
                                v80 = v28;
                                v81 = v29;
                                v82 = v30;
                                v83 = v31;
                            }
                            else
                            {
                                const double v74 = (v1 - v10);
                                const double v75 = (v74 / v59);
                                const double v76 = (v75 * v60);
                                const double v77 = (v32 + v76);
                                v78 = 1;
                                v79 = v77;
                                v80 = false;
                                v81 = double{};
                                v82 = false;
                                v83 = double{};
                            }

                            v84 = v78;
                            v85 = v79;
                            v86 = v80;
                            v87 = v81;
                            v88 = v82;
                            v89 = v83;
                        }

                        v133 = v84;
                        v134 = v85;
                        v135 = v86;
                        v136 = v87;
                        v137 = v88;
                        v138 = v89;
                    }
                    else
                    {
                        const bool v90 = (v1 <= v12);
                        size_t v127;
                        double v128;
                        bool v129;
                        double v130;
                        bool v131;
                        double v132;
                        if (v90)
                        {
                            const bool v91 = (v11 <= v36);
                            bool v92;
                            if (v91)
                            {
                                v92 = true;
                            }
                            else
                            {
                                v92 = false;
                            }

                            bool v95;
                            if (v92)
                            {
                                const bool v93 = (v36 <= v11);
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

                            bool v98;
                            if (v95)
                            {
                                const bool v96 = (v12 <= v38);
                                bool v97;
                                if (v96)
                                {
                                    v97 = true;
                                }
                                else
                                {
                                    v97 = false;
                                }

                                v98 = v97;
                            }
                            else
                            {
                                v98 = false;
                            }

                            bool v101;
                            if (v98)
                            {
                                const bool v99 = (v38 <= v12);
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
                            size_t v107;
                            double v108;
                            bool v109;
                            double v110;
                            bool v111;
                            double v112;
                            if (v102)
                            {
                                v107 = v0;
                                v108 = v1;
                                v109 = v28;
                                v110 = v29;
                                v111 = v30;
                                v112 = v31;
                            }
                            else
                            {
                                const double v103 = (v1 - v11);
                                const double v104 = (v103 * v9);
                                const double v105 = (v104 / input.m_settings.m_decayIncrement);
                                const double v106 = (v36 + v105);
                                v107 = 1;
                                v108 = v106;
                                v109 = false;
                                v110 = double{};
                                v111 = false;
                                v112 = double{};
                            }

                            v127 = v107;
                            v128 = v108;
                            v129 = v109;
                            v130 = v110;
                            v131 = v111;
                            v132 = v112;
                        }
                        else
                        {
                            const bool v113 = (v12 <= v38);
                            bool v114;
                            if (v113)
                            {
                                v114 = true;
                            }
                            else
                            {
                                v114 = false;
                            }

                            bool v117;
                            if (v114)
                            {
                                const bool v115 = (v38 <= v12);
                                bool v116;
                                if (v115)
                                {
                                    v116 = true;
                                }
                                else
                                {
                                    v116 = false;
                                }

                                v117 = v116;
                            }
                            else
                            {
                                v117 = false;
                            }

                            const bool v118 = (v117 == true);
                            size_t v121;
                            double v122;
                            bool v123;
                            double v124;
                            bool v125;
                            double v126;
                            if (v118)
                            {
                                v121 = v0;
                                v122 = v1;
                                v123 = v28;
                                v124 = v29;
                                v125 = v30;
                                v126 = v31;
                            }
                            else
                            {
                                const double v119 = (v1 - v12);
                                const double v120 = (v38 + v119);
                                v121 = 1;
                                v122 = v120;
                                v123 = false;
                                v124 = double{};
                                v125 = false;
                                v126 = double{};
                            }

                            v127 = v121;
                            v128 = v122;
                            v129 = v123;
                            v130 = v124;
                            v131 = v125;
                            v132 = v126;
                        }

                        v133 = v127;
                        v134 = v128;
                        v135 = v129;
                        v136 = v130;
                        v137 = v131;
                        v138 = v132;
                    }

                    v139 = v133;
                    v140 = v134;
                    v141 = v135;
                    v142 = v136;
                    v143 = v137;
                    v144 = v138;
                }

                v145 = v139;
                v146 = v140;
                v147 = v141;
                v148 = v142;
                v149 = v143;
                v150 = v144;
            }

            v151 = v145;
            v152 = v146;
            v153 = v147;
            v154 = v148;
            v155 = v149;
            v156 = v150;
        }
        else
        {
            v151 = v0;
            v152 = v1;
            v153 = v28;
            v154 = v29;
            v155 = v30;
            v156 = v31;
        }

        const bool v157 = !((((input.m_controls.m_ahd[v13].m_events.m_trigger) >> v14) & 1u) != 0);
        bool v161;
        if (v157)
        {
            bool v160;
            if (((((input.m_controls.m_ahd[v13].m_events.m_release) >> v14) & 1u) != 0))
            {
                v160 = true;
            }
            else
            {
                const bool v158 = (v151 == 4);
                bool v159;
                if (v158)
                {
                    v159 = true;
                }
                else
                {
                    v159 = false;
                }

                v160 = v159;
            }

            v161 = v160;
        }
        else
        {
            v161 = false;
        }

        const bool v162 = (v161 == true);
        size_t v878;
        double v879;
        bool v880;
        double v881;
        bool v882;
        double v883;
        double v884;
        double v885;
        double v886;
        double v887;
        if (v162)
        {
            const bool v163 = (v151 == 1);
            bool v164;
            if (v163)
            {
                v164 = true;
            }
            else
            {
                v164 = false;
            }

            const bool v165 = (v164 == true);
            double v198;
            if (v165)
            {
                const bool v166 = (v152 <= v32);
                double v173;
                if (v166)
                {
                    const double v167 = (v152 * input.m_settings.m_attackIncrement);
                    v173 = v167;
                }
                else
                {
                    const bool v168 = (v152 <= v36);
                    double v172;
                    if (v168)
                    {
                        v172 = 1.0;
                    }
                    else
                    {
                        const double v169 = (v152 - v36);
                        const double v170 = (v169 * input.m_settings.m_decayIncrement);
                        const double v171 = (1.0 - v170);
                        v172 = v171;
                    }

                    v173 = v172;
                }

                const bool v174 = (v173 < 0.0);
                double v183;
                if (v174)
                {
                    v183 = 0.0;
                }
                else
                {
                    const bool v175 = (v152 <= v32);
                    double v182;
                    if (v175)
                    {
                        const double v176 = (v152 * input.m_settings.m_attackIncrement);
                        v182 = v176;
                    }
                    else
                    {
                        const bool v177 = (v152 <= v36);
                        double v181;
                        if (v177)
                        {
                            v181 = 1.0;
                        }
                        else
                        {
                            const double v178 = (v152 - v36);
                            const double v179 = (v178 * input.m_settings.m_decayIncrement);
                            const double v180 = (1.0 - v179);
                            v181 = v180;
                        }

                        v182 = v181;
                    }

                    v183 = v182;
                }

                const bool v184 = (1.0 < v183);
                double v185;
                if (v184)
                {
                    v185 = 1.0;
                }
                else
                {
                    v185 = v183;
                }

                v198 = v185;
            }
            else
            {
                const bool v186 = (v151 == 3);
                bool v187;
                if (v186)
                {
                    v187 = true;
                }
                else
                {
                    v187 = false;
                }

                const bool v188 = (v187 == true);
                double v197;
                if (v188)
                {
                    v197 = 1.0;
                }
                else
                {
                    const bool v189 = (v151 == 4);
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
                    double v196;
                    if (v191)
                    {
                        const bool v192 = (v152 < 0.0);
                        double v193;
                        if (v192)
                        {
                            v193 = 0.0;
                        }
                        else
                        {
                            v193 = v152;
                        }

                        const bool v194 = (1.0 < v193);
                        double v195;
                        if (v194)
                        {
                            v195 = 1.0;
                        }
                        else
                        {
                            v195 = v193;
                        }

                        v196 = v195;
                    }
                    else
                    {
                        v196 = 0.0;
                    }

                    v197 = v196;
                }

                v198 = v197;
            }

            const double v199 = (input.m_controls.m_ahd[v13].m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
            const double v200 = (v199 * input.m_settings.m_decayIncrement);
            const double v201 = (v198 - v200);
            const bool v202 = (v201 < 0.0);
            double v242;
            if (v202)
            {
                v242 = 0.0;
            }
            else
            {
                const bool v203 = (v151 == 1);
                bool v204;
                if (v203)
                {
                    v204 = true;
                }
                else
                {
                    v204 = false;
                }

                const bool v205 = (v204 == true);
                double v238;
                if (v205)
                {
                    const bool v206 = (v152 <= v32);
                    double v213;
                    if (v206)
                    {
                        const double v207 = (v152 * input.m_settings.m_attackIncrement);
                        v213 = v207;
                    }
                    else
                    {
                        const bool v208 = (v152 <= v36);
                        double v212;
                        if (v208)
                        {
                            v212 = 1.0;
                        }
                        else
                        {
                            const double v209 = (v152 - v36);
                            const double v210 = (v209 * input.m_settings.m_decayIncrement);
                            const double v211 = (1.0 - v210);
                            v212 = v211;
                        }

                        v213 = v212;
                    }

                    const bool v214 = (v213 < 0.0);
                    double v223;
                    if (v214)
                    {
                        v223 = 0.0;
                    }
                    else
                    {
                        const bool v215 = (v152 <= v32);
                        double v222;
                        if (v215)
                        {
                            const double v216 = (v152 * input.m_settings.m_attackIncrement);
                            v222 = v216;
                        }
                        else
                        {
                            const bool v217 = (v152 <= v36);
                            double v221;
                            if (v217)
                            {
                                v221 = 1.0;
                            }
                            else
                            {
                                const double v218 = (v152 - v36);
                                const double v219 = (v218 * input.m_settings.m_decayIncrement);
                                const double v220 = (1.0 - v219);
                                v221 = v220;
                            }

                            v222 = v221;
                        }

                        v223 = v222;
                    }

                    const bool v224 = (1.0 < v223);
                    double v225;
                    if (v224)
                    {
                        v225 = 1.0;
                    }
                    else
                    {
                        v225 = v223;
                    }

                    v238 = v225;
                }
                else
                {
                    const bool v226 = (v151 == 3);
                    bool v227;
                    if (v226)
                    {
                        v227 = true;
                    }
                    else
                    {
                        v227 = false;
                    }

                    const bool v228 = (v227 == true);
                    double v237;
                    if (v228)
                    {
                        v237 = 1.0;
                    }
                    else
                    {
                        const bool v229 = (v151 == 4);
                        bool v230;
                        if (v229)
                        {
                            v230 = true;
                        }
                        else
                        {
                            v230 = false;
                        }

                        const bool v231 = (v230 == true);
                        double v236;
                        if (v231)
                        {
                            const bool v232 = (v152 < 0.0);
                            double v233;
                            if (v232)
                            {
                                v233 = 0.0;
                            }
                            else
                            {
                                v233 = v152;
                            }

                            const bool v234 = (1.0 < v233);
                            double v235;
                            if (v234)
                            {
                                v235 = 1.0;
                            }
                            else
                            {
                                v235 = v233;
                            }

                            v236 = v235;
                        }
                        else
                        {
                            v236 = 0.0;
                        }

                        v237 = v236;
                    }

                    v238 = v237;
                }

                const double v239 = (input.m_controls.m_ahd[v13].m_deltas.m_releaseDelta * input.m_settings.m_releaseFactor);
                const double v240 = (v239 * input.m_settings.m_decayIncrement);
                const double v241 = (v238 - v240);
                v242 = v241;
            }

            const bool v243 = (1.0 < v242);
            double v244;
            if (v243)
            {
                v244 = 1.0;
            }
            else
            {
                v244 = v242;
            }

            v878 = 4;
            v879 = v244;
            v880 = false;
            v881 = double{};
            v882 = false;
            v883 = double{};
            v884 = v6;
            v885 = v32;
            v886 = v36;
            v887 = v38;
        }
        else
        {
            bool v245;
            if (v23)
            {
                v245 = true;
            }
            else
            {
                v245 = v20;
            }

            bool v246;
            if (v245)
            {
                v246 = true;
            }
            else
            {
                v246 = ((((input.m_controls.m_ahd[v13].m_events.m_trigger) >> v14) & 1u) != 0);
            }

            const bool v247 = (v246 == true);
            size_t v868;
            double v869;
            bool v870;
            double v871;
            bool v872;
            double v873;
            double v874;
            double v875;
            double v876;
            double v877;
            if (v247)
            {
                const bool v248 = (v23 == true);
                double v259;
                if (v248)
                {
                    const bool v249 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase <= input.m_controls.m_ahd[v13].m_events.m_subsampleTrigger);
                    double v252;
                    if (v249)
                    {
                        const bool v250 = (input.m_controls.m_ahd[v13].m_events.m_subsampleTrigger <= 0.0);
                        double v251;
                        if (v250)
                        {
                            v251 = input.m_controls.m_ahd[v13].m_events.m_subsampleTrigger;
                        }
                        else
                        {
                            v251 = input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase;
                        }

                        v252 = v251;
                    }
                    else
                    {
                        v252 = input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase;
                    }

                    v259 = v252;
                }
                else
                {
                    const bool v253 = (v20 == true);
                    double v258;
                    if (v253)
                    {
                        const bool v254 = (0.0 <= input.m_controls.m_ahd[v13].m_events.m_subsampleTrigger);
                        double v257;
                        if (v254)
                        {
                            const bool v255 = (input.m_controls.m_ahd[v13].m_events.m_subsampleTrigger <= input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                            double v256;
                            if (v255)
                            {
                                v256 = input.m_controls.m_ahd[v13].m_events.m_subsampleTrigger;
                            }
                            else
                            {
                                v256 = 0.0;
                            }

                            v257 = v256;
                        }
                        else
                        {
                            v257 = 0.0;
                        }

                        v258 = v257;
                    }
                    else
                    {
                        v258 = 0.0;
                    }

                    v259 = v258;
                }

                const double v260 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v259);
                const bool v261 = (v260 < 0.0);
                bool v262;
                if (v261)
                {
                    v262 = true;
                }
                else
                {
                    v262 = false;
                }

                bool v266;
                if (v262)
                {
                    v266 = true;
                }
                else
                {
                    const double v263 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v259);
                    const bool v264 = (0.0 < v263);
                    bool v265;
                    if (v264)
                    {
                        v265 = true;
                    }
                    else
                    {
                        v265 = false;
                    }

                    v266 = v265;
                }

                const bool v267 = (v266 == true);
                size_t v352;
                double v353;
                bool v354;
                double v355;
                bool v356;
                double v357;
                if (v267)
                {
                    const bool v268 = (v151 == 1);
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
                    size_t v346;
                    double v347;
                    bool v348;
                    double v349;
                    bool v350;
                    double v351;
                    if (v270)
                    {
                        const double v271 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v259);
                        const double v272 = (v152 + v271);
                        v346 = 1;
                        v347 = v272;
                        v348 = false;
                        v349 = double{};
                        v350 = false;
                        v351 = double{};
                    }
                    else
                    {
                        const bool v273 = (v151 == 2);
                        bool v274;
                        if (v273)
                        {
                            v274 = true;
                        }
                        else
                        {
                            v274 = false;
                        }

                        bool v277;
                        if (v274)
                        {
                            v277 = true;
                        }
                        else
                        {
                            const bool v275 = (v151 == 3);
                            bool v276;
                            if (v275)
                            {
                                v276 = true;
                            }
                            else
                            {
                                v276 = false;
                            }

                            v277 = v276;
                        }

                        const bool v278 = (v277 == true);
                        size_t v340;
                        double v341;
                        bool v342;
                        double v343;
                        bool v344;
                        double v345;
                        if (v278)
                        {
                            const bool v279 = (v151 == 3);
                            bool v280;
                            if (v279)
                            {
                                v280 = true;
                            }
                            else
                            {
                                v280 = false;
                            }

                            const double v281 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v259);
                            const bool v282 = (0.0 < v281);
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
                            bool v285;
                            double v286;
                            if (v284)
                            {
                                v285 = v155;
                                v286 = v156;
                            }
                            else
                            {
                                v285 = v153;
                                v286 = v154;
                            }

                            size_t v334;
                            double v335;
                            bool v336;
                            double v337;
                            bool v338;
                            double v339;
                            if (v285)
                            {
                                const bool v287 = (v283 == true);
                                bool v300;
                                if (v287)
                                {
                                    const bool v288 = (0.0 <= v286);
                                    bool v289;
                                    if (v288)
                                    {
                                        v289 = true;
                                    }
                                    else
                                    {
                                        v289 = false;
                                    }

                                    bool v293;
                                    if (v289)
                                    {
                                        const double v290 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v259);
                                        const bool v291 = (v286 <= v290);
                                        bool v292;
                                        if (v291)
                                        {
                                            v292 = true;
                                        }
                                        else
                                        {
                                            v292 = false;
                                        }

                                        v293 = v292;
                                    }
                                    else
                                    {
                                        v293 = false;
                                    }

                                    v300 = v293;
                                }
                                else
                                {
                                    const double v294 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v259);
                                    const bool v295 = (v294 <= v286);
                                    bool v296;
                                    if (v295)
                                    {
                                        v296 = true;
                                    }
                                    else
                                    {
                                        v296 = false;
                                    }

                                    bool v299;
                                    if (v296)
                                    {
                                        const bool v297 = (v286 <= 0.0);
                                        bool v298;
                                        if (v297)
                                        {
                                            v298 = true;
                                        }
                                        else
                                        {
                                            v298 = false;
                                        }

                                        v299 = v298;
                                    }
                                    else
                                    {
                                        v299 = false;
                                    }

                                    v300 = v299;
                                }

                                bool v303;
                                if (v300)
                                {
                                    const bool v301 = !v283;
                                    bool v302;
                                    if (v301)
                                    {
                                        v302 = true;
                                    }
                                    else
                                    {
                                        v302 = v280;
                                    }

                                    v303 = v302;
                                }
                                else
                                {
                                    v303 = false;
                                }

                                const bool v304 = (v303 == true);
                                size_t v320;
                                double v321;
                                bool v322;
                                double v323;
                                bool v324;
                                double v325;
                                if (v304)
                                {
                                    const bool v305 = (v283 == true);
                                    double v308;
                                    if (v305)
                                    {
                                        v308 = v36;
                                    }
                                    else
                                    {
                                        const bool v306 = (v280 == true);
                                        double v307;
                                        if (v306)
                                        {
                                            v307 = v32;
                                        }
                                        else
                                        {
                                            v307 = v38;
                                        }

                                        v308 = v307;
                                    }

                                    const double v309 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v259);
                                    const double v310 = (v309 - v286);
                                    const double v311 = (v308 + v310);
                                    v320 = 1;
                                    v321 = v311;
                                    v322 = false;
                                    v323 = double{};
                                    v324 = false;
                                    v325 = double{};
                                }
                                else
                                {
                                    bool v314;
                                    double v315;
                                    if (v153)
                                    {
                                        const double v312 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v259);
                                        const double v313 = (v154 - v312);
                                        v314 = true;
                                        v315 = v313;
                                    }
                                    else
                                    {
                                        v314 = false;
                                        v315 = double{};
                                    }

                                    bool v318;
                                    double v319;
                                    if (v155)
                                    {
                                        const double v316 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v259);
                                        const double v317 = (v156 - v316);
                                        v318 = true;
                                        v319 = v317;
                                    }
                                    else
                                    {
                                        v318 = false;
                                        v319 = double{};
                                    }

                                    v320 = v151;
                                    v321 = v152;
                                    v322 = v314;
                                    v323 = v315;
                                    v324 = v318;
                                    v325 = v319;
                                }

                                v334 = v320;
                                v335 = v321;
                                v336 = v322;
                                v337 = v323;
                                v338 = v324;
                                v339 = v325;
                            }
                            else
                            {
                                bool v328;
                                double v329;
                                if (v153)
                                {
                                    const double v326 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v259);
                                    const double v327 = (v154 - v326);
                                    v328 = true;
                                    v329 = v327;
                                }
                                else
                                {
                                    v328 = false;
                                    v329 = double{};
                                }

                                bool v332;
                                double v333;
                                if (v155)
                                {
                                    const double v330 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v259);
                                    const double v331 = (v156 - v330);
                                    v332 = true;
                                    v333 = v331;
                                }
                                else
                                {
                                    v332 = false;
                                    v333 = double{};
                                }

                                v334 = v151;
                                v335 = v152;
                                v336 = v328;
                                v337 = v329;
                                v338 = v332;
                                v339 = v333;
                            }

                            v340 = v334;
                            v341 = v335;
                            v342 = v336;
                            v343 = v337;
                            v344 = v338;
                            v345 = v339;
                        }
                        else
                        {
                            v340 = v151;
                            v341 = v152;
                            v342 = v153;
                            v343 = v154;
                            v344 = v155;
                            v345 = v156;
                        }

                        v346 = v340;
                        v347 = v341;
                        v348 = v342;
                        v349 = v343;
                        v350 = v344;
                        v351 = v345;
                    }

                    v352 = v346;
                    v353 = v347;
                    v354 = v348;
                    v355 = v349;
                    v356 = v350;
                    v357 = v351;
                }
                else
                {
                    v352 = v151;
                    v353 = v152;
                    v354 = v153;
                    v355 = v154;
                    v356 = v155;
                    v357 = v156;
                }

                const bool v358 = (((((input.m_controls.m_ahd[v13].m_events.m_trigger) >> v14) & 1u) != 0) == true);
                size_t v771;
                double v772;
                bool v773;
                double v774;
                bool v775;
                double v776;
                double v777;
                double v778;
                double v779;
                double v780;
                if (v358)
                {
                    const double v359 = (1.0 / input.m_settings.m_attackIncrement);
                    const double v360 = (input.m_settings.m_holdLoops * input.m_controls.m_ahd[v13].m_events.m_holdFactor);
                    const bool v361 = (0.0 < v360);
                    double v362;
                    if (v361)
                    {
                        v362 = v360;
                    }
                    else
                    {
                        v362 = 0.0;
                    }

                    const double v363 = (v359 + v362);
                    const double v364 = (1.0 / input.m_settings.m_decayIncrement);
                    const double v365 = (v363 + v364);
                    const bool v366 = (v352 == 1);
                    bool v367;
                    if (v366)
                    {
                        v367 = true;
                    }
                    else
                    {
                        v367 = false;
                    }

                    const bool v368 = (v367 == true);
                    double v401;
                    if (v368)
                    {
                        const bool v369 = (v353 <= v32);
                        double v376;
                        if (v369)
                        {
                            const double v370 = (v353 * input.m_settings.m_attackIncrement);
                            v376 = v370;
                        }
                        else
                        {
                            const bool v371 = (v353 <= v36);
                            double v375;
                            if (v371)
                            {
                                v375 = 1.0;
                            }
                            else
                            {
                                const double v372 = (v353 - v36);
                                const double v373 = (v372 * input.m_settings.m_decayIncrement);
                                const double v374 = (1.0 - v373);
                                v375 = v374;
                            }

                            v376 = v375;
                        }

                        const bool v377 = (v376 < 0.0);
                        double v386;
                        if (v377)
                        {
                            v386 = 0.0;
                        }
                        else
                        {
                            const bool v378 = (v353 <= v32);
                            double v385;
                            if (v378)
                            {
                                const double v379 = (v353 * input.m_settings.m_attackIncrement);
                                v385 = v379;
                            }
                            else
                            {
                                const bool v380 = (v353 <= v36);
                                double v384;
                                if (v380)
                                {
                                    v384 = 1.0;
                                }
                                else
                                {
                                    const double v381 = (v353 - v36);
                                    const double v382 = (v381 * input.m_settings.m_decayIncrement);
                                    const double v383 = (1.0 - v382);
                                    v384 = v383;
                                }

                                v385 = v384;
                            }

                            v386 = v385;
                        }

                        const bool v387 = (1.0 < v386);
                        double v388;
                        if (v387)
                        {
                            v388 = 1.0;
                        }
                        else
                        {
                            v388 = v386;
                        }

                        v401 = v388;
                    }
                    else
                    {
                        const bool v389 = (v352 == 3);
                        bool v390;
                        if (v389)
                        {
                            v390 = true;
                        }
                        else
                        {
                            v390 = false;
                        }

                        const bool v391 = (v390 == true);
                        double v400;
                        if (v391)
                        {
                            v400 = 1.0;
                        }
                        else
                        {
                            const bool v392 = (v352 == 4);
                            bool v393;
                            if (v392)
                            {
                                v393 = true;
                            }
                            else
                            {
                                v393 = false;
                            }

                            const bool v394 = (v393 == true);
                            double v399;
                            if (v394)
                            {
                                const bool v395 = (v353 < 0.0);
                                double v396;
                                if (v395)
                                {
                                    v396 = 0.0;
                                }
                                else
                                {
                                    v396 = v353;
                                }

                                const bool v397 = (1.0 < v396);
                                double v398;
                                if (v397)
                                {
                                    v398 = 1.0;
                                }
                                else
                                {
                                    v398 = v396;
                                }

                                v399 = v398;
                            }
                            else
                            {
                                v399 = 0.0;
                            }

                            v400 = v399;
                        }

                        v401 = v400;
                    }

                    const double v402 = (v401 / input.m_settings.m_attackIncrement);
                    const bool v403 = (v259 < 0.0);
                    bool v404;
                    if (v403)
                    {
                        v404 = true;
                    }
                    else
                    {
                        v404 = false;
                    }

                    bool v407;
                    if (v404)
                    {
                        v407 = true;
                    }
                    else
                    {
                        const bool v405 = (0.0 < v259);
                        bool v406;
                        if (v405)
                        {
                            v406 = true;
                        }
                        else
                        {
                            v406 = false;
                        }

                        v407 = v406;
                    }

                    const bool v408 = (v407 == true);
                    double v425;
                    if (v408)
                    {
                        const bool v409 = (1 == 1);
                        bool v410;
                        if (v409)
                        {
                            v410 = true;
                        }
                        else
                        {
                            v410 = false;
                        }

                        const bool v411 = (v410 == true);
                        double v424;
                        if (v411)
                        {
                            const double v412 = (v402 + v259);
                            v424 = v412;
                        }
                        else
                        {
                            const bool v413 = (1 == 2);
                            bool v414;
                            if (v413)
                            {
                                v414 = true;
                            }
                            else
                            {
                                v414 = false;
                            }

                            bool v417;
                            if (v414)
                            {
                                v417 = true;
                            }
                            else
                            {
                                const bool v415 = (1 == 3);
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
                            if (v418)
                            {
                                const bool v419 = (1 == 3);
                                if (v419)
                                {
                                }
                                else
                                {
                                }

                                const bool v421 = (0.0 < v259);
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
                                if (v423)
                                {
                                }
                                else
                                {
                                }

                            }
                            else
                            {
                            }

                            v424 = v402;
                        }

                        v425 = v424;
                    }
                    else
                    {
                        v425 = v402;
                    }

                    v771 = 1;
                    v772 = v425;
                    v773 = false;
                    v774 = double{};
                    v775 = false;
                    v776 = double{};
                    v777 = input.m_controls.m_ahd[v13].m_events.m_holdFactor;
                    v778 = v359;
                    v779 = v363;
                    v780 = v365;
                }
                else
                {
                    const bool v426 = (v23 == true);
                    size_t v678;
                    double v679;
                    bool v680;
                    double v681;
                    bool v682;
                    double v683;
                    if (v426)
                    {
                        const bool v427 = (v352 == 4);
                        bool v428;
                        if (v427)
                        {
                            v428 = true;
                        }
                        else
                        {
                            v428 = false;
                        }

                        const bool v429 = (v428 == true);
                        size_t v620;
                        double v621;
                        bool v622;
                        double v623;
                        bool v624;
                        double v625;
                        if (v429)
                        {
                            v620 = v352;
                            v621 = v353;
                            v622 = v354;
                            v623 = v355;
                            v624 = v356;
                            v625 = v357;
                        }
                        else
                        {
                            const bool v430 = (v25 == true);
                            size_t v614;
                            double v615;
                            bool v616;
                            double v617;
                            bool v618;
                            double v619;
                            if (v430)
                            {
                                const bool v431 = (v352 == 1);
                                bool v432;
                                if (v431)
                                {
                                    v432 = true;
                                }
                                else
                                {
                                    v432 = false;
                                }

                                const bool v433 = (v432 == true);
                                double v466;
                                if (v433)
                                {
                                    const bool v434 = (v353 <= v32);
                                    double v441;
                                    if (v434)
                                    {
                                        const double v435 = (v353 * input.m_settings.m_attackIncrement);
                                        v441 = v435;
                                    }
                                    else
                                    {
                                        const bool v436 = (v353 <= v36);
                                        double v440;
                                        if (v436)
                                        {
                                            v440 = 1.0;
                                        }
                                        else
                                        {
                                            const double v437 = (v353 - v36);
                                            const double v438 = (v437 * input.m_settings.m_decayIncrement);
                                            const double v439 = (1.0 - v438);
                                            v440 = v439;
                                        }

                                        v441 = v440;
                                    }

                                    const bool v442 = (v441 < 0.0);
                                    double v451;
                                    if (v442)
                                    {
                                        v451 = 0.0;
                                    }
                                    else
                                    {
                                        const bool v443 = (v353 <= v32);
                                        double v450;
                                        if (v443)
                                        {
                                            const double v444 = (v353 * input.m_settings.m_attackIncrement);
                                            v450 = v444;
                                        }
                                        else
                                        {
                                            const bool v445 = (v353 <= v36);
                                            double v449;
                                            if (v445)
                                            {
                                                v449 = 1.0;
                                            }
                                            else
                                            {
                                                const double v446 = (v353 - v36);
                                                const double v447 = (v446 * input.m_settings.m_decayIncrement);
                                                const double v448 = (1.0 - v447);
                                                v449 = v448;
                                            }

                                            v450 = v449;
                                        }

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

                                    v466 = v453;
                                }
                                else
                                {
                                    const bool v454 = (v352 == 3);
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
                                    double v465;
                                    if (v456)
                                    {
                                        v465 = 1.0;
                                    }
                                    else
                                    {
                                        const bool v457 = (v352 == 4);
                                        bool v458;
                                        if (v457)
                                        {
                                            v458 = true;
                                        }
                                        else
                                        {
                                            v458 = false;
                                        }

                                        const bool v459 = (v458 == true);
                                        double v464;
                                        if (v459)
                                        {
                                            const bool v460 = (v353 < 0.0);
                                            double v461;
                                            if (v460)
                                            {
                                                v461 = 0.0;
                                            }
                                            else
                                            {
                                                v461 = v353;
                                            }

                                            const bool v462 = (1.0 < v461);
                                            double v463;
                                            if (v462)
                                            {
                                                v463 = 1.0;
                                            }
                                            else
                                            {
                                                v463 = v461;
                                            }

                                            v464 = v463;
                                        }
                                        else
                                        {
                                            v464 = 0.0;
                                        }

                                        v465 = v464;
                                    }

                                    v466 = v465;
                                }

                                const bool v467 = (v466 <= 0.0);
                                size_t v563;
                                double v564;
                                bool v565;
                                double v566;
                                bool v567;
                                double v568;
                                if (v467)
                                {
                                    const bool v468 = (2 == 2);
                                    bool v469;
                                    if (v468)
                                    {
                                        v469 = true;
                                    }
                                    else
                                    {
                                        v469 = false;
                                    }

                                    const bool v470 = (v469 == true);
                                    size_t v506;
                                    bool v507;
                                    double v508;
                                    bool v509;
                                    double v510;
                                    if (v470)
                                    {
                                        bool v478;
                                        double v479;
                                        if (v15)
                                        {
                                            bool v473;
                                            bool v474;
                                            if (input.m_change.m_present)
                                            {
                                                bool v471;
                                                bool v472;
                                                if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                                {
                                                    v471 = true;
                                                    v472 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v471 = false;
                                                    v472 = bool{};
                                                }

                                                v473 = v471;
                                                v474 = v472;
                                            }
                                            else
                                            {
                                                v473 = false;
                                                v474 = bool{};
                                            }

                                            decltype(NonagonRecovery::Input::m_crossing) v475;
                                            v475.m_tick = v16;
                                            v475.m_direction = v17;
                                            decltype(NonagonRecovery::Input::m_enteredCellTrigger) v476;
                                            v476.m_present = v473;
                                            v476.m_value = v474;
                                            [[maybe_unused]] const auto v477 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v475, input.m_voice, false, v38, v476);
                                            v478 = v477.m_present;
                                            v479 = v477.m_value;
                                        }
                                        else
                                        {
                                            v478 = false;
                                            v479 = double{};
                                        }

                                        v506 = 2;
                                        v507 = v478;
                                        v508 = v479;
                                        v509 = false;
                                        v510 = double{};
                                    }
                                    else
                                    {
                                        const bool v480 = (2 == 3);
                                        bool v481;
                                        if (v480)
                                        {
                                            v481 = true;
                                        }
                                        else
                                        {
                                            v481 = false;
                                        }

                                        const bool v482 = (v481 == true);
                                        size_t v501;
                                        bool v502;
                                        double v503;
                                        bool v504;
                                        double v505;
                                        if (v482)
                                        {
                                            bool v490;
                                            double v491;
                                            if (v15)
                                            {
                                                bool v485;
                                                bool v486;
                                                if (input.m_change.m_present)
                                                {
                                                    bool v483;
                                                    bool v484;
                                                    if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                                    {
                                                        v483 = true;
                                                        v484 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v483 = false;
                                                        v484 = bool{};
                                                    }

                                                    v485 = v483;
                                                    v486 = v484;
                                                }
                                                else
                                                {
                                                    v485 = false;
                                                    v486 = bool{};
                                                }

                                                decltype(NonagonRecovery::Input::m_crossing) v487;
                                                v487.m_tick = v16;
                                                v487.m_direction = v17;
                                                decltype(NonagonRecovery::Input::m_enteredCellTrigger) v488;
                                                v488.m_present = v485;
                                                v488.m_value = v486;
                                                [[maybe_unused]] const auto v489 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v487, input.m_voice, false, v32, v488);
                                                v490 = v489.m_present;
                                                v491 = v489.m_value;
                                            }
                                            else
                                            {
                                                v490 = false;
                                                v491 = double{};
                                            }

                                            bool v499;
                                            double v500;
                                            if (v15)
                                            {
                                                bool v494;
                                                bool v495;
                                                if (input.m_change.m_present)
                                                {
                                                    bool v492;
                                                    bool v493;
                                                    if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                                    {
                                                        v492 = true;
                                                        v493 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v492 = false;
                                                        v493 = bool{};
                                                    }

                                                    v494 = v492;
                                                    v495 = v493;
                                                }
                                                else
                                                {
                                                    v494 = false;
                                                    v495 = bool{};
                                                }

                                                decltype(NonagonRecovery::Input::m_crossing) v496;
                                                v496.m_tick = v16;
                                                v496.m_direction = v17;
                                                decltype(NonagonRecovery::Input::m_enteredCellTrigger) v497;
                                                v497.m_present = v494;
                                                v497.m_value = v495;
                                                [[maybe_unused]] const auto v498 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v496, input.m_voice, true, v36, v497);
                                                v499 = v498.m_present;
                                                v500 = v498.m_value;
                                            }
                                            else
                                            {
                                                v499 = false;
                                                v500 = double{};
                                            }

                                            v501 = 3;
                                            v502 = v490;
                                            v503 = v491;
                                            v504 = v499;
                                            v505 = v500;
                                        }
                                        else
                                        {
                                            v501 = 2;
                                            v502 = false;
                                            v503 = double{};
                                            v504 = false;
                                            v505 = double{};
                                        }

                                        v506 = v501;
                                        v507 = v502;
                                        v508 = v503;
                                        v509 = v504;
                                        v510 = v505;
                                    }

                                    v563 = v506;
                                    v564 = 0.0;
                                    v565 = v507;
                                    v566 = v508;
                                    v567 = v509;
                                    v568 = v510;
                                }
                                else
                                {
                                    const bool v511 = (1.0 <= v466);
                                    size_t v557;
                                    double v558;
                                    bool v559;
                                    double v560;
                                    bool v561;
                                    double v562;
                                    if (v511)
                                    {
                                        const bool v512 = (3 == 2);
                                        bool v513;
                                        if (v512)
                                        {
                                            v513 = true;
                                        }
                                        else
                                        {
                                            v513 = false;
                                        }

                                        const bool v514 = (v513 == true);
                                        size_t v549;
                                        bool v550;
                                        double v551;
                                        bool v552;
                                        double v553;
                                        if (v514)
                                        {
                                            bool v522;
                                            double v523;
                                            if (v15)
                                            {
                                                bool v517;
                                                bool v518;
                                                if (input.m_change.m_present)
                                                {
                                                    bool v515;
                                                    bool v516;
                                                    if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                                    {
                                                        v515 = true;
                                                        v516 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v515 = false;
                                                        v516 = bool{};
                                                    }

                                                    v517 = v515;
                                                    v518 = v516;
                                                }
                                                else
                                                {
                                                    v517 = false;
                                                    v518 = bool{};
                                                }

                                                decltype(NonagonRecovery::Input::m_crossing) v519;
                                                v519.m_tick = v16;
                                                v519.m_direction = v17;
                                                decltype(NonagonRecovery::Input::m_enteredCellTrigger) v520;
                                                v520.m_present = v517;
                                                v520.m_value = v518;
                                                [[maybe_unused]] const auto v521 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v519, input.m_voice, false, v38, v520);
                                                v522 = v521.m_present;
                                                v523 = v521.m_value;
                                            }
                                            else
                                            {
                                                v522 = false;
                                                v523 = double{};
                                            }

                                            v549 = 2;
                                            v550 = v522;
                                            v551 = v523;
                                            v552 = false;
                                            v553 = double{};
                                        }
                                        else
                                        {
                                            const bool v524 = (3 == 3);
                                            bool v525;
                                            if (v524)
                                            {
                                                v525 = true;
                                            }
                                            else
                                            {
                                                v525 = false;
                                            }

                                            const bool v526 = (v525 == true);
                                            bool v545;
                                            double v546;
                                            bool v547;
                                            double v548;
                                            if (v526)
                                            {
                                                bool v534;
                                                double v535;
                                                if (v15)
                                                {
                                                    bool v529;
                                                    bool v530;
                                                    if (input.m_change.m_present)
                                                    {
                                                        bool v527;
                                                        bool v528;
                                                        if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                                        {
                                                            v527 = true;
                                                            v528 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                                        }
                                                        else
                                                        {
                                                            v527 = false;
                                                            v528 = bool{};
                                                        }

                                                        v529 = v527;
                                                        v530 = v528;
                                                    }
                                                    else
                                                    {
                                                        v529 = false;
                                                        v530 = bool{};
                                                    }

                                                    decltype(NonagonRecovery::Input::m_crossing) v531;
                                                    v531.m_tick = v16;
                                                    v531.m_direction = v17;
                                                    decltype(NonagonRecovery::Input::m_enteredCellTrigger) v532;
                                                    v532.m_present = v529;
                                                    v532.m_value = v530;
                                                    [[maybe_unused]] const auto v533 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v531, input.m_voice, false, v32, v532);
                                                    v534 = v533.m_present;
                                                    v535 = v533.m_value;
                                                }
                                                else
                                                {
                                                    v534 = false;
                                                    v535 = double{};
                                                }

                                                bool v543;
                                                double v544;
                                                if (v15)
                                                {
                                                    bool v538;
                                                    bool v539;
                                                    if (input.m_change.m_present)
                                                    {
                                                        bool v536;
                                                        bool v537;
                                                        if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                                        {
                                                            v536 = true;
                                                            v537 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                                        }
                                                        else
                                                        {
                                                            v536 = false;
                                                            v537 = bool{};
                                                        }

                                                        v538 = v536;
                                                        v539 = v537;
                                                    }
                                                    else
                                                    {
                                                        v538 = false;
                                                        v539 = bool{};
                                                    }

                                                    decltype(NonagonRecovery::Input::m_crossing) v540;
                                                    v540.m_tick = v16;
                                                    v540.m_direction = v17;
                                                    decltype(NonagonRecovery::Input::m_enteredCellTrigger) v541;
                                                    v541.m_present = v538;
                                                    v541.m_value = v539;
                                                    [[maybe_unused]] const auto v542 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v540, input.m_voice, true, v36, v541);
                                                    v543 = v542.m_present;
                                                    v544 = v542.m_value;
                                                }
                                                else
                                                {
                                                    v543 = false;
                                                    v544 = double{};
                                                }

                                                v545 = v534;
                                                v546 = v535;
                                                v547 = v543;
                                                v548 = v544;
                                            }
                                            else
                                            {
                                                v545 = false;
                                                v546 = double{};
                                                v547 = false;
                                                v548 = double{};
                                            }

                                            v549 = 3;
                                            v550 = v545;
                                            v551 = v546;
                                            v552 = v547;
                                            v553 = v548;
                                        }

                                        v557 = v549;
                                        v558 = 0.0;
                                        v559 = v550;
                                        v560 = v551;
                                        v561 = v552;
                                        v562 = v553;
                                    }
                                    else
                                    {
                                        const double v554 = (1.0 - v466);
                                        const double v555 = (v554 / input.m_settings.m_decayIncrement);
                                        const double v556 = (v36 + v555);
                                        v557 = 1;
                                        v558 = v556;
                                        v559 = false;
                                        v560 = double{};
                                        v561 = false;
                                        v562 = double{};
                                    }

                                    v563 = v557;
                                    v564 = v558;
                                    v565 = v559;
                                    v566 = v560;
                                    v567 = v561;
                                    v568 = v562;
                                }

                                v614 = v563;
                                v615 = v564;
                                v616 = v565;
                                v617 = v566;
                                v618 = v567;
                                v619 = v568;
                            }
                            else
                            {
                                const bool v569 = (v352 == 2);
                                bool v570;
                                if (v569)
                                {
                                    v570 = true;
                                }
                                else
                                {
                                    v570 = false;
                                }

                                const bool v571 = (v570 == true);
                                size_t v608;
                                double v609;
                                bool v610;
                                double v611;
                                bool v612;
                                double v613;
                                if (v571)
                                {
                                    bool v579;
                                    double v580;
                                    if (v15)
                                    {
                                        bool v574;
                                        bool v575;
                                        if (input.m_change.m_present)
                                        {
                                            bool v572;
                                            bool v573;
                                            if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                            {
                                                v572 = true;
                                                v573 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v572 = false;
                                                v573 = bool{};
                                            }

                                            v574 = v572;
                                            v575 = v573;
                                        }
                                        else
                                        {
                                            v574 = false;
                                            v575 = bool{};
                                        }

                                        decltype(NonagonRecovery::Input::m_crossing) v576;
                                        v576.m_tick = v16;
                                        v576.m_direction = v17;
                                        decltype(NonagonRecovery::Input::m_enteredCellTrigger) v577;
                                        v577.m_present = v574;
                                        v577.m_value = v575;
                                        [[maybe_unused]] const auto v578 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v576, input.m_voice, false, v38, v577);
                                        v579 = v578.m_present;
                                        v580 = v578.m_value;
                                    }
                                    else
                                    {
                                        v579 = false;
                                        v580 = double{};
                                    }

                                    v608 = 2;
                                    v609 = 0.0;
                                    v610 = v579;
                                    v611 = v580;
                                    v612 = false;
                                    v613 = double{};
                                }
                                else
                                {
                                    const bool v581 = (v352 == 3);
                                    bool v582;
                                    if (v581)
                                    {
                                        v582 = true;
                                    }
                                    else
                                    {
                                        v582 = false;
                                    }

                                    const bool v583 = (v582 == true);
                                    size_t v602;
                                    double v603;
                                    bool v604;
                                    double v605;
                                    bool v606;
                                    double v607;
                                    if (v583)
                                    {
                                        bool v591;
                                        double v592;
                                        if (v15)
                                        {
                                            bool v586;
                                            bool v587;
                                            if (input.m_change.m_present)
                                            {
                                                bool v584;
                                                bool v585;
                                                if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                                {
                                                    v584 = true;
                                                    v585 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v584 = false;
                                                    v585 = bool{};
                                                }

                                                v586 = v584;
                                                v587 = v585;
                                            }
                                            else
                                            {
                                                v586 = false;
                                                v587 = bool{};
                                            }

                                            decltype(NonagonRecovery::Input::m_crossing) v588;
                                            v588.m_tick = v16;
                                            v588.m_direction = v17;
                                            decltype(NonagonRecovery::Input::m_enteredCellTrigger) v589;
                                            v589.m_present = v586;
                                            v589.m_value = v587;
                                            [[maybe_unused]] const auto v590 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v588, input.m_voice, false, v32, v589);
                                            v591 = v590.m_present;
                                            v592 = v590.m_value;
                                        }
                                        else
                                        {
                                            v591 = false;
                                            v592 = double{};
                                        }

                                        bool v600;
                                        double v601;
                                        if (v15)
                                        {
                                            bool v595;
                                            bool v596;
                                            if (input.m_change.m_present)
                                            {
                                                bool v593;
                                                bool v594;
                                                if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                                {
                                                    v593 = true;
                                                    v594 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v593 = false;
                                                    v594 = bool{};
                                                }

                                                v595 = v593;
                                                v596 = v594;
                                            }
                                            else
                                            {
                                                v595 = false;
                                                v596 = bool{};
                                            }

                                            decltype(NonagonRecovery::Input::m_crossing) v597;
                                            v597.m_tick = v16;
                                            v597.m_direction = v17;
                                            decltype(NonagonRecovery::Input::m_enteredCellTrigger) v598;
                                            v598.m_present = v595;
                                            v598.m_value = v596;
                                            [[maybe_unused]] const auto v599 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v597, input.m_voice, true, v36, v598);
                                            v600 = v599.m_present;
                                            v601 = v599.m_value;
                                        }
                                        else
                                        {
                                            v600 = false;
                                            v601 = double{};
                                        }

                                        v602 = 3;
                                        v603 = 0.0;
                                        v604 = v591;
                                        v605 = v592;
                                        v606 = v600;
                                        v607 = v601;
                                    }
                                    else
                                    {
                                        v602 = v352;
                                        v603 = v353;
                                        v604 = v354;
                                        v605 = v355;
                                        v606 = v356;
                                        v607 = v357;
                                    }

                                    v608 = v602;
                                    v609 = v603;
                                    v610 = v604;
                                    v611 = v605;
                                    v612 = v606;
                                    v613 = v607;
                                }

                                v614 = v608;
                                v615 = v609;
                                v616 = v610;
                                v617 = v611;
                                v618 = v612;
                                v619 = v613;
                            }

                            v620 = v614;
                            v621 = v615;
                            v622 = v616;
                            v623 = v617;
                            v624 = v618;
                            v625 = v619;
                        }

                        v678 = v620;
                        v679 = v621;
                        v680 = v622;
                        v681 = v623;
                        v682 = v624;
                        v683 = v625;
                    }
                    else
                    {
                        const bool v626 = (v20 == true);
                        size_t v672;
                        double v673;
                        bool v674;
                        double v675;
                        bool v676;
                        double v677;
                        if (v626)
                        {
                            const bool v627 = (v352 == 2);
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
                            size_t v666;
                            double v667;
                            bool v668;
                            double v669;
                            bool v670;
                            double v671;
                            if (v629)
                            {
                                bool v637;
                                double v638;
                                if (v15)
                                {
                                    bool v632;
                                    bool v633;
                                    if (input.m_change.m_present)
                                    {
                                        bool v630;
                                        bool v631;
                                        if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                        {
                                            v630 = true;
                                            v631 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                        }
                                        else
                                        {
                                            v630 = false;
                                            v631 = bool{};
                                        }

                                        v632 = v630;
                                        v633 = v631;
                                    }
                                    else
                                    {
                                        v632 = false;
                                        v633 = bool{};
                                    }

                                    decltype(NonagonRecovery::Input::m_crossing) v634;
                                    v634.m_tick = v16;
                                    v634.m_direction = v17;
                                    decltype(NonagonRecovery::Input::m_enteredCellTrigger) v635;
                                    v635.m_present = v632;
                                    v635.m_value = v633;
                                    [[maybe_unused]] const auto v636 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v634, input.m_voice, false, v38, v635);
                                    v637 = v636.m_present;
                                    v638 = v636.m_value;
                                }
                                else
                                {
                                    v637 = false;
                                    v638 = double{};
                                }

                                v666 = 2;
                                v667 = 0.0;
                                v668 = v637;
                                v669 = v638;
                                v670 = false;
                                v671 = double{};
                            }
                            else
                            {
                                const bool v639 = (v352 == 3);
                                bool v640;
                                if (v639)
                                {
                                    v640 = true;
                                }
                                else
                                {
                                    v640 = false;
                                }

                                const bool v641 = (v640 == true);
                                size_t v660;
                                double v661;
                                bool v662;
                                double v663;
                                bool v664;
                                double v665;
                                if (v641)
                                {
                                    bool v649;
                                    double v650;
                                    if (v15)
                                    {
                                        bool v644;
                                        bool v645;
                                        if (input.m_change.m_present)
                                        {
                                            bool v642;
                                            bool v643;
                                            if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                            {
                                                v642 = true;
                                                v643 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v642 = false;
                                                v643 = bool{};
                                            }

                                            v644 = v642;
                                            v645 = v643;
                                        }
                                        else
                                        {
                                            v644 = false;
                                            v645 = bool{};
                                        }

                                        decltype(NonagonRecovery::Input::m_crossing) v646;
                                        v646.m_tick = v16;
                                        v646.m_direction = v17;
                                        decltype(NonagonRecovery::Input::m_enteredCellTrigger) v647;
                                        v647.m_present = v644;
                                        v647.m_value = v645;
                                        [[maybe_unused]] const auto v648 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v646, input.m_voice, false, v32, v647);
                                        v649 = v648.m_present;
                                        v650 = v648.m_value;
                                    }
                                    else
                                    {
                                        v649 = false;
                                        v650 = double{};
                                    }

                                    bool v658;
                                    double v659;
                                    if (v15)
                                    {
                                        bool v653;
                                        bool v654;
                                        if (input.m_change.m_present)
                                        {
                                            bool v651;
                                            bool v652;
                                            if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                            {
                                                v651 = true;
                                                v652 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v651 = false;
                                                v652 = bool{};
                                            }

                                            v653 = v651;
                                            v654 = v652;
                                        }
                                        else
                                        {
                                            v653 = false;
                                            v654 = bool{};
                                        }

                                        decltype(NonagonRecovery::Input::m_crossing) v655;
                                        v655.m_tick = v16;
                                        v655.m_direction = v17;
                                        decltype(NonagonRecovery::Input::m_enteredCellTrigger) v656;
                                        v656.m_present = v653;
                                        v656.m_value = v654;
                                        [[maybe_unused]] const auto v657 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v655, input.m_voice, true, v36, v656);
                                        v658 = v657.m_present;
                                        v659 = v657.m_value;
                                    }
                                    else
                                    {
                                        v658 = false;
                                        v659 = double{};
                                    }

                                    v660 = 3;
                                    v661 = 0.0;
                                    v662 = v649;
                                    v663 = v650;
                                    v664 = v658;
                                    v665 = v659;
                                }
                                else
                                {
                                    v660 = v352;
                                    v661 = v353;
                                    v662 = v354;
                                    v663 = v355;
                                    v664 = v356;
                                    v665 = v357;
                                }

                                v666 = v660;
                                v667 = v661;
                                v668 = v662;
                                v669 = v663;
                                v670 = v664;
                                v671 = v665;
                            }

                            v672 = v666;
                            v673 = v667;
                            v674 = v668;
                            v675 = v669;
                            v676 = v670;
                            v677 = v671;
                        }
                        else
                        {
                            v672 = v352;
                            v673 = v353;
                            v674 = v354;
                            v675 = v355;
                            v676 = v356;
                            v677 = v357;
                        }

                        v678 = v672;
                        v679 = v673;
                        v680 = v674;
                        v681 = v675;
                        v682 = v676;
                        v683 = v677;
                    }

                    const bool v684 = (v259 < 0.0);
                    bool v685;
                    if (v684)
                    {
                        v685 = true;
                    }
                    else
                    {
                        v685 = false;
                    }

                    bool v688;
                    if (v685)
                    {
                        v688 = true;
                    }
                    else
                    {
                        const bool v686 = (0.0 < v259);
                        bool v687;
                        if (v686)
                        {
                            v687 = true;
                        }
                        else
                        {
                            v687 = false;
                        }

                        v688 = v687;
                    }

                    const bool v689 = (v688 == true);
                    size_t v765;
                    double v766;
                    bool v767;
                    double v768;
                    bool v769;
                    double v770;
                    if (v689)
                    {
                        const bool v690 = (v678 == 1);
                        bool v691;
                        if (v690)
                        {
                            v691 = true;
                        }
                        else
                        {
                            v691 = false;
                        }

                        const bool v692 = (v691 == true);
                        size_t v759;
                        double v760;
                        bool v761;
                        double v762;
                        bool v763;
                        double v764;
                        if (v692)
                        {
                            const double v693 = (v679 + v259);
                            v759 = 1;
                            v760 = v693;
                            v761 = false;
                            v762 = double{};
                            v763 = false;
                            v764 = double{};
                        }
                        else
                        {
                            const bool v694 = (v678 == 2);
                            bool v695;
                            if (v694)
                            {
                                v695 = true;
                            }
                            else
                            {
                                v695 = false;
                            }

                            bool v698;
                            if (v695)
                            {
                                v698 = true;
                            }
                            else
                            {
                                const bool v696 = (v678 == 3);
                                bool v697;
                                if (v696)
                                {
                                    v697 = true;
                                }
                                else
                                {
                                    v697 = false;
                                }

                                v698 = v697;
                            }

                            const bool v699 = (v698 == true);
                            size_t v753;
                            double v754;
                            bool v755;
                            double v756;
                            bool v757;
                            double v758;
                            if (v699)
                            {
                                const bool v700 = (v678 == 3);
                                bool v701;
                                if (v700)
                                {
                                    v701 = true;
                                }
                                else
                                {
                                    v701 = false;
                                }

                                const bool v702 = (0.0 < v259);
                                bool v703;
                                if (v702)
                                {
                                    v703 = true;
                                }
                                else
                                {
                                    v703 = false;
                                }

                                const bool v704 = (v703 == true);
                                bool v705;
                                double v706;
                                if (v704)
                                {
                                    v705 = v682;
                                    v706 = v683;
                                }
                                else
                                {
                                    v705 = v680;
                                    v706 = v681;
                                }

                                size_t v747;
                                double v748;
                                bool v749;
                                double v750;
                                bool v751;
                                double v752;
                                if (v705)
                                {
                                    const bool v707 = (v703 == true);
                                    bool v718;
                                    if (v707)
                                    {
                                        const bool v708 = (0.0 <= v706);
                                        bool v709;
                                        if (v708)
                                        {
                                            v709 = true;
                                        }
                                        else
                                        {
                                            v709 = false;
                                        }

                                        bool v712;
                                        if (v709)
                                        {
                                            const bool v710 = (v706 <= v259);
                                            bool v711;
                                            if (v710)
                                            {
                                                v711 = true;
                                            }
                                            else
                                            {
                                                v711 = false;
                                            }

                                            v712 = v711;
                                        }
                                        else
                                        {
                                            v712 = false;
                                        }

                                        v718 = v712;
                                    }
                                    else
                                    {
                                        const bool v713 = (v259 <= v706);
                                        bool v714;
                                        if (v713)
                                        {
                                            v714 = true;
                                        }
                                        else
                                        {
                                            v714 = false;
                                        }

                                        bool v717;
                                        if (v714)
                                        {
                                            const bool v715 = (v706 <= 0.0);
                                            bool v716;
                                            if (v715)
                                            {
                                                v716 = true;
                                            }
                                            else
                                            {
                                                v716 = false;
                                            }

                                            v717 = v716;
                                        }
                                        else
                                        {
                                            v717 = false;
                                        }

                                        v718 = v717;
                                    }

                                    bool v721;
                                    if (v718)
                                    {
                                        const bool v719 = !v703;
                                        bool v720;
                                        if (v719)
                                        {
                                            v720 = true;
                                        }
                                        else
                                        {
                                            v720 = v701;
                                        }

                                        v721 = v720;
                                    }
                                    else
                                    {
                                        v721 = false;
                                    }

                                    const bool v722 = (v721 == true);
                                    size_t v735;
                                    double v736;
                                    bool v737;
                                    double v738;
                                    bool v739;
                                    double v740;
                                    if (v722)
                                    {
                                        const bool v723 = (v703 == true);
                                        double v726;
                                        if (v723)
                                        {
                                            v726 = v36;
                                        }
                                        else
                                        {
                                            const bool v724 = (v701 == true);
                                            double v725;
                                            if (v724)
                                            {
                                                v725 = v32;
                                            }
                                            else
                                            {
                                                v725 = v38;
                                            }

                                            v726 = v725;
                                        }

                                        const double v727 = (v259 - v706);
                                        const double v728 = (v726 + v727);
                                        v735 = 1;
                                        v736 = v728;
                                        v737 = false;
                                        v738 = double{};
                                        v739 = false;
                                        v740 = double{};
                                    }
                                    else
                                    {
                                        bool v730;
                                        double v731;
                                        if (v680)
                                        {
                                            const double v729 = (v681 - v259);
                                            v730 = true;
                                            v731 = v729;
                                        }
                                        else
                                        {
                                            v730 = false;
                                            v731 = double{};
                                        }

                                        bool v733;
                                        double v734;
                                        if (v682)
                                        {
                                            const double v732 = (v683 - v259);
                                            v733 = true;
                                            v734 = v732;
                                        }
                                        else
                                        {
                                            v733 = false;
                                            v734 = double{};
                                        }

                                        v735 = v678;
                                        v736 = v679;
                                        v737 = v730;
                                        v738 = v731;
                                        v739 = v733;
                                        v740 = v734;
                                    }

                                    v747 = v735;
                                    v748 = v736;
                                    v749 = v737;
                                    v750 = v738;
                                    v751 = v739;
                                    v752 = v740;
                                }
                                else
                                {
                                    bool v742;
                                    double v743;
                                    if (v680)
                                    {
                                        const double v741 = (v681 - v259);
                                        v742 = true;
                                        v743 = v741;
                                    }
                                    else
                                    {
                                        v742 = false;
                                        v743 = double{};
                                    }

                                    bool v745;
                                    double v746;
                                    if (v682)
                                    {
                                        const double v744 = (v683 - v259);
                                        v745 = true;
                                        v746 = v744;
                                    }
                                    else
                                    {
                                        v745 = false;
                                        v746 = double{};
                                    }

                                    v747 = v678;
                                    v748 = v679;
                                    v749 = v742;
                                    v750 = v743;
                                    v751 = v745;
                                    v752 = v746;
                                }

                                v753 = v747;
                                v754 = v748;
                                v755 = v749;
                                v756 = v750;
                                v757 = v751;
                                v758 = v752;
                            }
                            else
                            {
                                v753 = v678;
                                v754 = v679;
                                v755 = v680;
                                v756 = v681;
                                v757 = v682;
                                v758 = v683;
                            }

                            v759 = v753;
                            v760 = v754;
                            v761 = v755;
                            v762 = v756;
                            v763 = v757;
                            v764 = v758;
                        }

                        v765 = v759;
                        v766 = v760;
                        v767 = v761;
                        v768 = v762;
                        v769 = v763;
                        v770 = v764;
                    }
                    else
                    {
                        v765 = v678;
                        v766 = v679;
                        v767 = v680;
                        v768 = v681;
                        v769 = v682;
                        v770 = v683;
                    }

                    v771 = v765;
                    v772 = v766;
                    v773 = v767;
                    v774 = v768;
                    v775 = v769;
                    v776 = v770;
                    v777 = v6;
                    v778 = v32;
                    v779 = v36;
                    v780 = v38;
                }

                v868 = v771;
                v869 = v772;
                v870 = v773;
                v871 = v774;
                v872 = v775;
                v873 = v776;
                v874 = v777;
                v875 = v778;
                v876 = v779;
                v877 = v780;
            }
            else
            {
                const bool v781 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase < 0.0);
                bool v782;
                if (v781)
                {
                    v782 = true;
                }
                else
                {
                    v782 = false;
                }

                bool v785;
                if (v782)
                {
                    v785 = true;
                }
                else
                {
                    const bool v783 = (0.0 < input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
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
                size_t v862;
                double v863;
                bool v864;
                double v865;
                bool v866;
                double v867;
                if (v786)
                {
                    const bool v787 = (v151 == 1);
                    bool v788;
                    if (v787)
                    {
                        v788 = true;
                    }
                    else
                    {
                        v788 = false;
                    }

                    const bool v789 = (v788 == true);
                    size_t v856;
                    double v857;
                    bool v858;
                    double v859;
                    bool v860;
                    double v861;
                    if (v789)
                    {
                        const double v790 = (v152 + input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                        v856 = 1;
                        v857 = v790;
                        v858 = false;
                        v859 = double{};
                        v860 = false;
                        v861 = double{};
                    }
                    else
                    {
                        const bool v791 = (v151 == 2);
                        bool v792;
                        if (v791)
                        {
                            v792 = true;
                        }
                        else
                        {
                            v792 = false;
                        }

                        bool v795;
                        if (v792)
                        {
                            v795 = true;
                        }
                        else
                        {
                            const bool v793 = (v151 == 3);
                            bool v794;
                            if (v793)
                            {
                                v794 = true;
                            }
                            else
                            {
                                v794 = false;
                            }

                            v795 = v794;
                        }

                        const bool v796 = (v795 == true);
                        size_t v850;
                        double v851;
                        bool v852;
                        double v853;
                        bool v854;
                        double v855;
                        if (v796)
                        {
                            const bool v797 = (v151 == 3);
                            bool v798;
                            if (v797)
                            {
                                v798 = true;
                            }
                            else
                            {
                                v798 = false;
                            }

                            const bool v799 = (0.0 < input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                            bool v800;
                            if (v799)
                            {
                                v800 = true;
                            }
                            else
                            {
                                v800 = false;
                            }

                            const bool v801 = (v800 == true);
                            bool v802;
                            double v803;
                            if (v801)
                            {
                                v802 = v155;
                                v803 = v156;
                            }
                            else
                            {
                                v802 = v153;
                                v803 = v154;
                            }

                            size_t v844;
                            double v845;
                            bool v846;
                            double v847;
                            bool v848;
                            double v849;
                            if (v802)
                            {
                                const bool v804 = (v800 == true);
                                bool v815;
                                if (v804)
                                {
                                    const bool v805 = (0.0 <= v803);
                                    bool v806;
                                    if (v805)
                                    {
                                        v806 = true;
                                    }
                                    else
                                    {
                                        v806 = false;
                                    }

                                    bool v809;
                                    if (v806)
                                    {
                                        const bool v807 = (v803 <= input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                        bool v808;
                                        if (v807)
                                        {
                                            v808 = true;
                                        }
                                        else
                                        {
                                            v808 = false;
                                        }

                                        v809 = v808;
                                    }
                                    else
                                    {
                                        v809 = false;
                                    }

                                    v815 = v809;
                                }
                                else
                                {
                                    const bool v810 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase <= v803);
                                    bool v811;
                                    if (v810)
                                    {
                                        v811 = true;
                                    }
                                    else
                                    {
                                        v811 = false;
                                    }

                                    bool v814;
                                    if (v811)
                                    {
                                        const bool v812 = (v803 <= 0.0);
                                        bool v813;
                                        if (v812)
                                        {
                                            v813 = true;
                                        }
                                        else
                                        {
                                            v813 = false;
                                        }

                                        v814 = v813;
                                    }
                                    else
                                    {
                                        v814 = false;
                                    }

                                    v815 = v814;
                                }

                                bool v818;
                                if (v815)
                                {
                                    const bool v816 = !v800;
                                    bool v817;
                                    if (v816)
                                    {
                                        v817 = true;
                                    }
                                    else
                                    {
                                        v817 = v798;
                                    }

                                    v818 = v817;
                                }
                                else
                                {
                                    v818 = false;
                                }

                                const bool v819 = (v818 == true);
                                size_t v832;
                                double v833;
                                bool v834;
                                double v835;
                                bool v836;
                                double v837;
                                if (v819)
                                {
                                    const bool v820 = (v800 == true);
                                    double v823;
                                    if (v820)
                                    {
                                        v823 = v36;
                                    }
                                    else
                                    {
                                        const bool v821 = (v798 == true);
                                        double v822;
                                        if (v821)
                                        {
                                            v822 = v32;
                                        }
                                        else
                                        {
                                            v822 = v38;
                                        }

                                        v823 = v822;
                                    }

                                    const double v824 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v803);
                                    const double v825 = (v823 + v824);
                                    v832 = 1;
                                    v833 = v825;
                                    v834 = false;
                                    v835 = double{};
                                    v836 = false;
                                    v837 = double{};
                                }
                                else
                                {
                                    bool v827;
                                    double v828;
                                    if (v153)
                                    {
                                        const double v826 = (v154 - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                        v827 = true;
                                        v828 = v826;
                                    }
                                    else
                                    {
                                        v827 = false;
                                        v828 = double{};
                                    }

                                    bool v830;
                                    double v831;
                                    if (v155)
                                    {
                                        const double v829 = (v156 - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                        v830 = true;
                                        v831 = v829;
                                    }
                                    else
                                    {
                                        v830 = false;
                                        v831 = double{};
                                    }

                                    v832 = v151;
                                    v833 = v152;
                                    v834 = v827;
                                    v835 = v828;
                                    v836 = v830;
                                    v837 = v831;
                                }

                                v844 = v832;
                                v845 = v833;
                                v846 = v834;
                                v847 = v835;
                                v848 = v836;
                                v849 = v837;
                            }
                            else
                            {
                                bool v839;
                                double v840;
                                if (v153)
                                {
                                    const double v838 = (v154 - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                    v839 = true;
                                    v840 = v838;
                                }
                                else
                                {
                                    v839 = false;
                                    v840 = double{};
                                }

                                bool v842;
                                double v843;
                                if (v155)
                                {
                                    const double v841 = (v156 - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                    v842 = true;
                                    v843 = v841;
                                }
                                else
                                {
                                    v842 = false;
                                    v843 = double{};
                                }

                                v844 = v151;
                                v845 = v152;
                                v846 = v839;
                                v847 = v840;
                                v848 = v842;
                                v849 = v843;
                            }

                            v850 = v844;
                            v851 = v845;
                            v852 = v846;
                            v853 = v847;
                            v854 = v848;
                            v855 = v849;
                        }
                        else
                        {
                            v850 = v151;
                            v851 = v152;
                            v852 = v153;
                            v853 = v154;
                            v854 = v155;
                            v855 = v156;
                        }

                        v856 = v850;
                        v857 = v851;
                        v858 = v852;
                        v859 = v853;
                        v860 = v854;
                        v861 = v855;
                    }

                    v862 = v856;
                    v863 = v857;
                    v864 = v858;
                    v865 = v859;
                    v866 = v860;
                    v867 = v861;
                }
                else
                {
                    v862 = v151;
                    v863 = v152;
                    v864 = v153;
                    v865 = v154;
                    v866 = v155;
                    v867 = v156;
                }

                v868 = v862;
                v869 = v863;
                v870 = v864;
                v871 = v865;
                v872 = v866;
                v873 = v867;
                v874 = v6;
                v875 = v32;
                v876 = v36;
                v877 = v38;
            }

            v878 = v868;
            v879 = v869;
            v880 = v870;
            v881 = v871;
            v882 = v872;
            v883 = v873;
            v884 = v874;
            v885 = v875;
            v886 = v876;
            v887 = v877;
        }

        const bool v888 = (v878 == 1);
        bool v889;
        if (v888)
        {
            v889 = true;
        }
        else
        {
            v889 = false;
        }

        const bool v890 = (v889 == true);
        double v923;
        if (v890)
        {
            const bool v891 = (v879 <= v885);
            double v898;
            if (v891)
            {
                const double v892 = (v879 * input.m_settings.m_attackIncrement);
                v898 = v892;
            }
            else
            {
                const bool v893 = (v879 <= v886);
                double v897;
                if (v893)
                {
                    v897 = 1.0;
                }
                else
                {
                    const double v894 = (v879 - v886);
                    const double v895 = (v894 * input.m_settings.m_decayIncrement);
                    const double v896 = (1.0 - v895);
                    v897 = v896;
                }

                v898 = v897;
            }

            const bool v899 = (v898 < 0.0);
            double v908;
            if (v899)
            {
                v908 = 0.0;
            }
            else
            {
                const bool v900 = (v879 <= v885);
                double v907;
                if (v900)
                {
                    const double v901 = (v879 * input.m_settings.m_attackIncrement);
                    v907 = v901;
                }
                else
                {
                    const bool v902 = (v879 <= v886);
                    double v906;
                    if (v902)
                    {
                        v906 = 1.0;
                    }
                    else
                    {
                        const double v903 = (v879 - v886);
                        const double v904 = (v903 * input.m_settings.m_decayIncrement);
                        const double v905 = (1.0 - v904);
                        v906 = v905;
                    }

                    v907 = v906;
                }

                v908 = v907;
            }

            const bool v909 = (1.0 < v908);
            double v910;
            if (v909)
            {
                v910 = 1.0;
            }
            else
            {
                v910 = v908;
            }

            v923 = v910;
        }
        else
        {
            const bool v911 = (v878 == 3);
            bool v912;
            if (v911)
            {
                v912 = true;
            }
            else
            {
                v912 = false;
            }

            const bool v913 = (v912 == true);
            double v922;
            if (v913)
            {
                v922 = 1.0;
            }
            else
            {
                const bool v914 = (v878 == 4);
                bool v915;
                if (v914)
                {
                    v915 = true;
                }
                else
                {
                    v915 = false;
                }

                const bool v916 = (v915 == true);
                double v921;
                if (v916)
                {
                    const bool v917 = (v879 < 0.0);
                    double v918;
                    if (v917)
                    {
                        v918 = 0.0;
                    }
                    else
                    {
                        v918 = v879;
                    }

                    const bool v919 = (1.0 < v918);
                    double v920;
                    if (v919)
                    {
                        v920 = 1.0;
                    }
                    else
                    {
                        v920 = v918;
                    }

                    v921 = v920;
                }
                else
                {
                    v921 = 0.0;
                }

                v922 = v921;
            }

            v923 = v922;
        }

        const bool v924 = (v878 == 1);
        bool v925;
        if (v924)
        {
            v925 = true;
        }
        else
        {
            v925 = false;
        }

        const bool v926 = (v925 == true);
        bool v934;
        if (v926)
        {
            const bool v927 = (v879 < 0.0);
            bool v928;
            if (v927)
            {
                v928 = true;
            }
            else
            {
                v928 = false;
            }

            bool v931;
            if (v928)
            {
                v931 = true;
            }
            else
            {
                const bool v929 = (v887 <= v879);
                bool v930;
                if (v929)
                {
                    v930 = true;
                }
                else
                {
                    v930 = false;
                }

                v931 = v930;
            }

            v934 = v931;
        }
        else
        {
            const bool v932 = (v923 <= 0.0);
            bool v933;
            if (v932)
            {
                v933 = true;
            }
            else
            {
                v933 = false;
            }

            v934 = v933;
        }

        const bool v935 = (v878 == 4);
        bool v936;
        if (v935)
        {
            v936 = true;
        }
        else
        {
            v936 = false;
        }

        bool v939;
        if (v936)
        {
            const bool v937 = (0.0 < v923);
            bool v938;
            if (v937)
            {
                v938 = true;
            }
            else
            {
                v938 = false;
            }

            v939 = v938;
        }
        else
        {
            v939 = false;
        }

        const bool v940 = true;
        const double v941 = input.m_settings.m_attackIncrement;
        const double v942 = input.m_settings.m_decayIncrement;
        state.m_envelope.m_mode = v878;
        state.m_envelope.m_coordinate = v879;
        state.m_envelope.m_previous.m_present = v880;
        state.m_envelope.m_previous.m_value = v881;
        state.m_envelope.m_next.m_present = v882;
        state.m_envelope.m_next.m_value = v883;
        state.m_holdFactor = v884;
        state.m_lastCurve.m_present = v940;
        state.m_lastCurve.m_value.m_attackIncrement = v941;
        state.m_lastCurve.m_value.m_decayIncrement = v942;
        state.m_lastCurve.m_value.m_attackEnd = v885;
        state.m_lastCurve.m_value.m_holdEnd = v886;
        state.m_lastCurve.m_value.m_decayEnd = v887;
        Output output;
        output.m_level = v923;
        output.m_idle = v934;
        output.m_releasing = v939;
        return output;
    }

};
