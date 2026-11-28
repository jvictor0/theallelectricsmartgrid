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
                } m_events;

                struct
                {
                    double m_deltaPhase;
                    double m_releaseDelta;
                } m_deltas;

            };

            std::array<m_ahd_Element, 3> m_ahd;
        } m_controls;

        double m_phase;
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
        const size_t v13 = CodegenInteger::NatDiv(input.m_voice, 3);
        const size_t v14 = CodegenInteger::NatMod(input.m_voice, 3);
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
        size_t v765;
        double v766;
        bool v767;
        double v768;
        bool v769;
        double v770;
        double v771;
        double v772;
        double v773;
        double v774;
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

            v765 = 4;
            v766 = v244;
            v767 = false;
            v768 = double{};
            v769 = false;
            v770 = double{};
            v771 = v6;
            v772 = v32;
            v773 = v36;
            v774 = v38;
        }
        else
        {
            const bool v245 = (v23 == true);
            size_t v535;
            double v536;
            bool v537;
            double v538;
            bool v539;
            double v540;
            if (v245)
            {
                const bool v246 = (v151 == 4);
                bool v247;
                if (v246)
                {
                    v247 = true;
                }
                else
                {
                    v247 = false;
                }

                const bool v248 = (v247 == true);
                size_t v529;
                double v530;
                bool v531;
                double v532;
                bool v533;
                double v534;
                if (v248)
                {
                    v529 = v151;
                    v530 = v152;
                    v531 = v153;
                    v532 = v154;
                    v533 = v155;
                    v534 = v156;
                }
                else
                {
                    const bool v249 = (v25 == true);
                    size_t v523;
                    double v524;
                    bool v525;
                    double v526;
                    bool v527;
                    double v528;
                    if (v249)
                    {
                        const bool v250 = (v151 == 1);
                        bool v251;
                        if (v250)
                        {
                            v251 = true;
                        }
                        else
                        {
                            v251 = false;
                        }

                        const bool v252 = (v251 == true);
                        double v285;
                        if (v252)
                        {
                            const bool v253 = (v152 <= v32);
                            double v260;
                            if (v253)
                            {
                                const double v254 = (v152 * input.m_settings.m_attackIncrement);
                                v260 = v254;
                            }
                            else
                            {
                                const bool v255 = (v152 <= v36);
                                double v259;
                                if (v255)
                                {
                                    v259 = 1.0;
                                }
                                else
                                {
                                    const double v256 = (v152 - v36);
                                    const double v257 = (v256 * input.m_settings.m_decayIncrement);
                                    const double v258 = (1.0 - v257);
                                    v259 = v258;
                                }

                                v260 = v259;
                            }

                            const bool v261 = (v260 < 0.0);
                            double v270;
                            if (v261)
                            {
                                v270 = 0.0;
                            }
                            else
                            {
                                const bool v262 = (v152 <= v32);
                                double v269;
                                if (v262)
                                {
                                    const double v263 = (v152 * input.m_settings.m_attackIncrement);
                                    v269 = v263;
                                }
                                else
                                {
                                    const bool v264 = (v152 <= v36);
                                    double v268;
                                    if (v264)
                                    {
                                        v268 = 1.0;
                                    }
                                    else
                                    {
                                        const double v265 = (v152 - v36);
                                        const double v266 = (v265 * input.m_settings.m_decayIncrement);
                                        const double v267 = (1.0 - v266);
                                        v268 = v267;
                                    }

                                    v269 = v268;
                                }

                                v270 = v269;
                            }

                            const bool v271 = (1.0 < v270);
                            double v272;
                            if (v271)
                            {
                                v272 = 1.0;
                            }
                            else
                            {
                                v272 = v270;
                            }

                            v285 = v272;
                        }
                        else
                        {
                            const bool v273 = (v151 == 3);
                            bool v274;
                            if (v273)
                            {
                                v274 = true;
                            }
                            else
                            {
                                v274 = false;
                            }

                            const bool v275 = (v274 == true);
                            double v284;
                            if (v275)
                            {
                                v284 = 1.0;
                            }
                            else
                            {
                                const bool v276 = (v151 == 4);
                                bool v277;
                                if (v276)
                                {
                                    v277 = true;
                                }
                                else
                                {
                                    v277 = false;
                                }

                                const bool v278 = (v277 == true);
                                double v283;
                                if (v278)
                                {
                                    const bool v279 = (v152 < 0.0);
                                    double v280;
                                    if (v279)
                                    {
                                        v280 = 0.0;
                                    }
                                    else
                                    {
                                        v280 = v152;
                                    }

                                    const bool v281 = (1.0 < v280);
                                    double v282;
                                    if (v281)
                                    {
                                        v282 = 1.0;
                                    }
                                    else
                                    {
                                        v282 = v280;
                                    }

                                    v283 = v282;
                                }
                                else
                                {
                                    v283 = 0.0;
                                }

                                v284 = v283;
                            }

                            v285 = v284;
                        }

                        const bool v286 = (v285 <= 0.0);
                        size_t v442;
                        double v443;
                        bool v444;
                        double v445;
                        bool v446;
                        double v447;
                        if (v286)
                        {
                            const bool v287 = (2 == 2);
                            bool v288;
                            if (v287)
                            {
                                v288 = true;
                            }
                            else
                            {
                                v288 = false;
                            }

                            const bool v289 = (v288 == true);
                            size_t v355;
                            bool v356;
                            double v357;
                            bool v358;
                            double v359;
                            if (v289)
                            {
                                bool v307;
                                double v308;
                                if (v15)
                                {
                                    bool v292;
                                    bool v293;
                                    if (input.m_change.m_present)
                                    {
                                        bool v290;
                                        bool v291;
                                        if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                        {
                                            v290 = true;
                                            v291 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                        }
                                        else
                                        {
                                            v290 = false;
                                            v291 = bool{};
                                        }

                                        v292 = v290;
                                        v293 = v291;
                                    }
                                    else
                                    {
                                        v292 = false;
                                        v293 = bool{};
                                    }

                                    decltype(NonagonRecovery::Input::m_crossing) v294;
                                    v294.m_tick = v16;
                                    v294.m_direction = v17;
                                    decltype(NonagonRecovery::Input::m_enteredCellTrigger) v295;
                                    v295.m_present = v292;
                                    v295.m_value = v293;
                                    [[maybe_unused]] const auto v296 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v294, input.m_voice, false, v38, v295);
                                    bool v305;
                                    double v306;
                                    if (v296.m_present)
                                    {
                                        const double v297 = static_cast<double>(v16);
                                        const double v298 = static_cast<double>(input.m_config.m_time.m_period[5]);
                                        const double v299 = (v297 / v298);
                                        const bool v300 = (v23 == true);
                                        double v302;
                                        if (v300)
                                        {
                                            const double v301 = (input.m_phase - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                            v302 = v301;
                                        }
                                        else
                                        {
                                            v302 = input.m_phase;
                                        }

                                        const double v303 = (v299 - v302);
                                        const double v304 = (v296.m_value + v303);
                                        v305 = true;
                                        v306 = v304;
                                    }
                                    else
                                    {
                                        v305 = false;
                                        v306 = double{};
                                    }

                                    v307 = v305;
                                    v308 = v306;
                                }
                                else
                                {
                                    v307 = false;
                                    v308 = double{};
                                }

                                v355 = 2;
                                v356 = v307;
                                v357 = v308;
                                v358 = false;
                                v359 = double{};
                            }
                            else
                            {
                                const bool v309 = (2 == 3);
                                bool v310;
                                if (v309)
                                {
                                    v310 = true;
                                }
                                else
                                {
                                    v310 = false;
                                }

                                const bool v311 = (v310 == true);
                                size_t v350;
                                bool v351;
                                double v352;
                                bool v353;
                                double v354;
                                if (v311)
                                {
                                    bool v329;
                                    double v330;
                                    if (v15)
                                    {
                                        bool v314;
                                        bool v315;
                                        if (input.m_change.m_present)
                                        {
                                            bool v312;
                                            bool v313;
                                            if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                            {
                                                v312 = true;
                                                v313 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v312 = false;
                                                v313 = bool{};
                                            }

                                            v314 = v312;
                                            v315 = v313;
                                        }
                                        else
                                        {
                                            v314 = false;
                                            v315 = bool{};
                                        }

                                        decltype(NonagonRecovery::Input::m_crossing) v316;
                                        v316.m_tick = v16;
                                        v316.m_direction = v17;
                                        decltype(NonagonRecovery::Input::m_enteredCellTrigger) v317;
                                        v317.m_present = v314;
                                        v317.m_value = v315;
                                        [[maybe_unused]] const auto v318 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v316, input.m_voice, false, v32, v317);
                                        bool v327;
                                        double v328;
                                        if (v318.m_present)
                                        {
                                            const double v319 = static_cast<double>(v16);
                                            const double v320 = static_cast<double>(input.m_config.m_time.m_period[5]);
                                            const double v321 = (v319 / v320);
                                            const bool v322 = (v23 == true);
                                            double v324;
                                            if (v322)
                                            {
                                                const double v323 = (input.m_phase - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                                v324 = v323;
                                            }
                                            else
                                            {
                                                v324 = input.m_phase;
                                            }

                                            const double v325 = (v321 - v324);
                                            const double v326 = (v318.m_value + v325);
                                            v327 = true;
                                            v328 = v326;
                                        }
                                        else
                                        {
                                            v327 = false;
                                            v328 = double{};
                                        }

                                        v329 = v327;
                                        v330 = v328;
                                    }
                                    else
                                    {
                                        v329 = false;
                                        v330 = double{};
                                    }

                                    bool v348;
                                    double v349;
                                    if (v15)
                                    {
                                        bool v333;
                                        bool v334;
                                        if (input.m_change.m_present)
                                        {
                                            bool v331;
                                            bool v332;
                                            if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                            {
                                                v331 = true;
                                                v332 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v331 = false;
                                                v332 = bool{};
                                            }

                                            v333 = v331;
                                            v334 = v332;
                                        }
                                        else
                                        {
                                            v333 = false;
                                            v334 = bool{};
                                        }

                                        decltype(NonagonRecovery::Input::m_crossing) v335;
                                        v335.m_tick = v16;
                                        v335.m_direction = v17;
                                        decltype(NonagonRecovery::Input::m_enteredCellTrigger) v336;
                                        v336.m_present = v333;
                                        v336.m_value = v334;
                                        [[maybe_unused]] const auto v337 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v335, input.m_voice, true, v36, v336);
                                        bool v346;
                                        double v347;
                                        if (v337.m_present)
                                        {
                                            const double v338 = static_cast<double>(v16);
                                            const double v339 = static_cast<double>(input.m_config.m_time.m_period[5]);
                                            const double v340 = (v338 / v339);
                                            const bool v341 = (v23 == true);
                                            double v343;
                                            if (v341)
                                            {
                                                const double v342 = (input.m_phase - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                                v343 = v342;
                                            }
                                            else
                                            {
                                                v343 = input.m_phase;
                                            }

                                            const double v344 = (v340 - v343);
                                            const double v345 = (v337.m_value + v344);
                                            v346 = true;
                                            v347 = v345;
                                        }
                                        else
                                        {
                                            v346 = false;
                                            v347 = double{};
                                        }

                                        v348 = v346;
                                        v349 = v347;
                                    }
                                    else
                                    {
                                        v348 = false;
                                        v349 = double{};
                                    }

                                    v350 = 3;
                                    v351 = v329;
                                    v352 = v330;
                                    v353 = v348;
                                    v354 = v349;
                                }
                                else
                                {
                                    v350 = 2;
                                    v351 = false;
                                    v352 = double{};
                                    v353 = false;
                                    v354 = double{};
                                }

                                v355 = v350;
                                v356 = v351;
                                v357 = v352;
                                v358 = v353;
                                v359 = v354;
                            }

                            v442 = v355;
                            v443 = 0.0;
                            v444 = v356;
                            v445 = v357;
                            v446 = v358;
                            v447 = v359;
                        }
                        else
                        {
                            const bool v360 = (1.0 <= v285);
                            size_t v436;
                            double v437;
                            bool v438;
                            double v439;
                            bool v440;
                            double v441;
                            if (v360)
                            {
                                const bool v361 = (3 == 2);
                                bool v362;
                                if (v361)
                                {
                                    v362 = true;
                                }
                                else
                                {
                                    v362 = false;
                                }

                                const bool v363 = (v362 == true);
                                size_t v428;
                                bool v429;
                                double v430;
                                bool v431;
                                double v432;
                                if (v363)
                                {
                                    bool v381;
                                    double v382;
                                    if (v15)
                                    {
                                        bool v366;
                                        bool v367;
                                        if (input.m_change.m_present)
                                        {
                                            bool v364;
                                            bool v365;
                                            if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                            {
                                                v364 = true;
                                                v365 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v364 = false;
                                                v365 = bool{};
                                            }

                                            v366 = v364;
                                            v367 = v365;
                                        }
                                        else
                                        {
                                            v366 = false;
                                            v367 = bool{};
                                        }

                                        decltype(NonagonRecovery::Input::m_crossing) v368;
                                        v368.m_tick = v16;
                                        v368.m_direction = v17;
                                        decltype(NonagonRecovery::Input::m_enteredCellTrigger) v369;
                                        v369.m_present = v366;
                                        v369.m_value = v367;
                                        [[maybe_unused]] const auto v370 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v368, input.m_voice, false, v38, v369);
                                        bool v379;
                                        double v380;
                                        if (v370.m_present)
                                        {
                                            const double v371 = static_cast<double>(v16);
                                            const double v372 = static_cast<double>(input.m_config.m_time.m_period[5]);
                                            const double v373 = (v371 / v372);
                                            const bool v374 = (v23 == true);
                                            double v376;
                                            if (v374)
                                            {
                                                const double v375 = (input.m_phase - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                                v376 = v375;
                                            }
                                            else
                                            {
                                                v376 = input.m_phase;
                                            }

                                            const double v377 = (v373 - v376);
                                            const double v378 = (v370.m_value + v377);
                                            v379 = true;
                                            v380 = v378;
                                        }
                                        else
                                        {
                                            v379 = false;
                                            v380 = double{};
                                        }

                                        v381 = v379;
                                        v382 = v380;
                                    }
                                    else
                                    {
                                        v381 = false;
                                        v382 = double{};
                                    }

                                    v428 = 2;
                                    v429 = v381;
                                    v430 = v382;
                                    v431 = false;
                                    v432 = double{};
                                }
                                else
                                {
                                    const bool v383 = (3 == 3);
                                    bool v384;
                                    if (v383)
                                    {
                                        v384 = true;
                                    }
                                    else
                                    {
                                        v384 = false;
                                    }

                                    const bool v385 = (v384 == true);
                                    bool v424;
                                    double v425;
                                    bool v426;
                                    double v427;
                                    if (v385)
                                    {
                                        bool v403;
                                        double v404;
                                        if (v15)
                                        {
                                            bool v388;
                                            bool v389;
                                            if (input.m_change.m_present)
                                            {
                                                bool v386;
                                                bool v387;
                                                if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                                {
                                                    v386 = true;
                                                    v387 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v386 = false;
                                                    v387 = bool{};
                                                }

                                                v388 = v386;
                                                v389 = v387;
                                            }
                                            else
                                            {
                                                v388 = false;
                                                v389 = bool{};
                                            }

                                            decltype(NonagonRecovery::Input::m_crossing) v390;
                                            v390.m_tick = v16;
                                            v390.m_direction = v17;
                                            decltype(NonagonRecovery::Input::m_enteredCellTrigger) v391;
                                            v391.m_present = v388;
                                            v391.m_value = v389;
                                            [[maybe_unused]] const auto v392 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v390, input.m_voice, false, v32, v391);
                                            bool v401;
                                            double v402;
                                            if (v392.m_present)
                                            {
                                                const double v393 = static_cast<double>(v16);
                                                const double v394 = static_cast<double>(input.m_config.m_time.m_period[5]);
                                                const double v395 = (v393 / v394);
                                                const bool v396 = (v23 == true);
                                                double v398;
                                                if (v396)
                                                {
                                                    const double v397 = (input.m_phase - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                                    v398 = v397;
                                                }
                                                else
                                                {
                                                    v398 = input.m_phase;
                                                }

                                                const double v399 = (v395 - v398);
                                                const double v400 = (v392.m_value + v399);
                                                v401 = true;
                                                v402 = v400;
                                            }
                                            else
                                            {
                                                v401 = false;
                                                v402 = double{};
                                            }

                                            v403 = v401;
                                            v404 = v402;
                                        }
                                        else
                                        {
                                            v403 = false;
                                            v404 = double{};
                                        }

                                        bool v422;
                                        double v423;
                                        if (v15)
                                        {
                                            bool v407;
                                            bool v408;
                                            if (input.m_change.m_present)
                                            {
                                                bool v405;
                                                bool v406;
                                                if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                                {
                                                    v405 = true;
                                                    v406 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v405 = false;
                                                    v406 = bool{};
                                                }

                                                v407 = v405;
                                                v408 = v406;
                                            }
                                            else
                                            {
                                                v407 = false;
                                                v408 = bool{};
                                            }

                                            decltype(NonagonRecovery::Input::m_crossing) v409;
                                            v409.m_tick = v16;
                                            v409.m_direction = v17;
                                            decltype(NonagonRecovery::Input::m_enteredCellTrigger) v410;
                                            v410.m_present = v407;
                                            v410.m_value = v408;
                                            [[maybe_unused]] const auto v411 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v409, input.m_voice, true, v36, v410);
                                            bool v420;
                                            double v421;
                                            if (v411.m_present)
                                            {
                                                const double v412 = static_cast<double>(v16);
                                                const double v413 = static_cast<double>(input.m_config.m_time.m_period[5]);
                                                const double v414 = (v412 / v413);
                                                const bool v415 = (v23 == true);
                                                double v417;
                                                if (v415)
                                                {
                                                    const double v416 = (input.m_phase - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                                    v417 = v416;
                                                }
                                                else
                                                {
                                                    v417 = input.m_phase;
                                                }

                                                const double v418 = (v414 - v417);
                                                const double v419 = (v411.m_value + v418);
                                                v420 = true;
                                                v421 = v419;
                                            }
                                            else
                                            {
                                                v420 = false;
                                                v421 = double{};
                                            }

                                            v422 = v420;
                                            v423 = v421;
                                        }
                                        else
                                        {
                                            v422 = false;
                                            v423 = double{};
                                        }

                                        v424 = v403;
                                        v425 = v404;
                                        v426 = v422;
                                        v427 = v423;
                                    }
                                    else
                                    {
                                        v424 = false;
                                        v425 = double{};
                                        v426 = false;
                                        v427 = double{};
                                    }

                                    v428 = 3;
                                    v429 = v424;
                                    v430 = v425;
                                    v431 = v426;
                                    v432 = v427;
                                }

                                v436 = v428;
                                v437 = 0.0;
                                v438 = v429;
                                v439 = v430;
                                v440 = v431;
                                v441 = v432;
                            }
                            else
                            {
                                const double v433 = (1.0 - v285);
                                const double v434 = (v433 / input.m_settings.m_decayIncrement);
                                const double v435 = (v36 + v434);
                                v436 = 1;
                                v437 = v435;
                                v438 = false;
                                v439 = double{};
                                v440 = false;
                                v441 = double{};
                            }

                            v442 = v436;
                            v443 = v437;
                            v444 = v438;
                            v445 = v439;
                            v446 = v440;
                            v447 = v441;
                        }

                        v523 = v442;
                        v524 = v443;
                        v525 = v444;
                        v526 = v445;
                        v527 = v446;
                        v528 = v447;
                    }
                    else
                    {
                        const bool v448 = (v151 == 2);
                        bool v449;
                        if (v448)
                        {
                            v449 = true;
                        }
                        else
                        {
                            v449 = false;
                        }

                        const bool v450 = (v449 == true);
                        size_t v517;
                        double v518;
                        bool v519;
                        double v520;
                        bool v521;
                        double v522;
                        if (v450)
                        {
                            bool v468;
                            double v469;
                            if (v15)
                            {
                                bool v453;
                                bool v454;
                                if (input.m_change.m_present)
                                {
                                    bool v451;
                                    bool v452;
                                    if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                    {
                                        v451 = true;
                                        v452 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v451 = false;
                                        v452 = bool{};
                                    }

                                    v453 = v451;
                                    v454 = v452;
                                }
                                else
                                {
                                    v453 = false;
                                    v454 = bool{};
                                }

                                decltype(NonagonRecovery::Input::m_crossing) v455;
                                v455.m_tick = v16;
                                v455.m_direction = v17;
                                decltype(NonagonRecovery::Input::m_enteredCellTrigger) v456;
                                v456.m_present = v453;
                                v456.m_value = v454;
                                [[maybe_unused]] const auto v457 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v455, input.m_voice, false, v38, v456);
                                bool v466;
                                double v467;
                                if (v457.m_present)
                                {
                                    const double v458 = static_cast<double>(v16);
                                    const double v459 = static_cast<double>(input.m_config.m_time.m_period[5]);
                                    const double v460 = (v458 / v459);
                                    const bool v461 = (v23 == true);
                                    double v463;
                                    if (v461)
                                    {
                                        const double v462 = (input.m_phase - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                        v463 = v462;
                                    }
                                    else
                                    {
                                        v463 = input.m_phase;
                                    }

                                    const double v464 = (v460 - v463);
                                    const double v465 = (v457.m_value + v464);
                                    v466 = true;
                                    v467 = v465;
                                }
                                else
                                {
                                    v466 = false;
                                    v467 = double{};
                                }

                                v468 = v466;
                                v469 = v467;
                            }
                            else
                            {
                                v468 = false;
                                v469 = double{};
                            }

                            v517 = 2;
                            v518 = 0.0;
                            v519 = v468;
                            v520 = v469;
                            v521 = false;
                            v522 = double{};
                        }
                        else
                        {
                            const bool v470 = (v151 == 3);
                            bool v471;
                            if (v470)
                            {
                                v471 = true;
                            }
                            else
                            {
                                v471 = false;
                            }

                            const bool v472 = (v471 == true);
                            size_t v511;
                            double v512;
                            bool v513;
                            double v514;
                            bool v515;
                            double v516;
                            if (v472)
                            {
                                bool v490;
                                double v491;
                                if (v15)
                                {
                                    bool v475;
                                    bool v476;
                                    if (input.m_change.m_present)
                                    {
                                        bool v473;
                                        bool v474;
                                        if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                        {
                                            v473 = true;
                                            v474 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                        }
                                        else
                                        {
                                            v473 = false;
                                            v474 = bool{};
                                        }

                                        v475 = v473;
                                        v476 = v474;
                                    }
                                    else
                                    {
                                        v475 = false;
                                        v476 = bool{};
                                    }

                                    decltype(NonagonRecovery::Input::m_crossing) v477;
                                    v477.m_tick = v16;
                                    v477.m_direction = v17;
                                    decltype(NonagonRecovery::Input::m_enteredCellTrigger) v478;
                                    v478.m_present = v475;
                                    v478.m_value = v476;
                                    [[maybe_unused]] const auto v479 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v477, input.m_voice, false, v32, v478);
                                    bool v488;
                                    double v489;
                                    if (v479.m_present)
                                    {
                                        const double v480 = static_cast<double>(v16);
                                        const double v481 = static_cast<double>(input.m_config.m_time.m_period[5]);
                                        const double v482 = (v480 / v481);
                                        const bool v483 = (v23 == true);
                                        double v485;
                                        if (v483)
                                        {
                                            const double v484 = (input.m_phase - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                            v485 = v484;
                                        }
                                        else
                                        {
                                            v485 = input.m_phase;
                                        }

                                        const double v486 = (v482 - v485);
                                        const double v487 = (v479.m_value + v486);
                                        v488 = true;
                                        v489 = v487;
                                    }
                                    else
                                    {
                                        v488 = false;
                                        v489 = double{};
                                    }

                                    v490 = v488;
                                    v491 = v489;
                                }
                                else
                                {
                                    v490 = false;
                                    v491 = double{};
                                }

                                bool v509;
                                double v510;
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
                                    bool v507;
                                    double v508;
                                    if (v498.m_present)
                                    {
                                        const double v499 = static_cast<double>(v16);
                                        const double v500 = static_cast<double>(input.m_config.m_time.m_period[5]);
                                        const double v501 = (v499 / v500);
                                        const bool v502 = (v23 == true);
                                        double v504;
                                        if (v502)
                                        {
                                            const double v503 = (input.m_phase - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                            v504 = v503;
                                        }
                                        else
                                        {
                                            v504 = input.m_phase;
                                        }

                                        const double v505 = (v501 - v504);
                                        const double v506 = (v498.m_value + v505);
                                        v507 = true;
                                        v508 = v506;
                                    }
                                    else
                                    {
                                        v507 = false;
                                        v508 = double{};
                                    }

                                    v509 = v507;
                                    v510 = v508;
                                }
                                else
                                {
                                    v509 = false;
                                    v510 = double{};
                                }

                                v511 = 3;
                                v512 = 0.0;
                                v513 = v490;
                                v514 = v491;
                                v515 = v509;
                                v516 = v510;
                            }
                            else
                            {
                                v511 = v151;
                                v512 = v152;
                                v513 = v153;
                                v514 = v154;
                                v515 = v155;
                                v516 = v156;
                            }

                            v517 = v511;
                            v518 = v512;
                            v519 = v513;
                            v520 = v514;
                            v521 = v515;
                            v522 = v516;
                        }

                        v523 = v517;
                        v524 = v518;
                        v525 = v519;
                        v526 = v520;
                        v527 = v521;
                        v528 = v522;
                    }

                    v529 = v523;
                    v530 = v524;
                    v531 = v525;
                    v532 = v526;
                    v533 = v527;
                    v534 = v528;
                }

                v535 = v529;
                v536 = v530;
                v537 = v531;
                v538 = v532;
                v539 = v533;
                v540 = v534;
            }
            else
            {
                v535 = v151;
                v536 = v152;
                v537 = v153;
                v538 = v154;
                v539 = v155;
                v540 = v156;
            }

            const bool v541 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase < 0.0);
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
                v545 = true;
            }
            else
            {
                const bool v543 = (0.0 < input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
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

            const bool v546 = (v545 == true);
            size_t v622;
            double v623;
            bool v624;
            double v625;
            bool v626;
            double v627;
            if (v546)
            {
                const bool v547 = (v535 == 1);
                bool v548;
                if (v547)
                {
                    v548 = true;
                }
                else
                {
                    v548 = false;
                }

                const bool v549 = (v548 == true);
                size_t v616;
                double v617;
                bool v618;
                double v619;
                bool v620;
                double v621;
                if (v549)
                {
                    const double v550 = (v536 + input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                    v616 = 1;
                    v617 = v550;
                    v618 = false;
                    v619 = double{};
                    v620 = false;
                    v621 = double{};
                }
                else
                {
                    const bool v551 = (v535 == 2);
                    bool v552;
                    if (v551)
                    {
                        v552 = true;
                    }
                    else
                    {
                        v552 = false;
                    }

                    bool v555;
                    if (v552)
                    {
                        v555 = true;
                    }
                    else
                    {
                        const bool v553 = (v535 == 3);
                        bool v554;
                        if (v553)
                        {
                            v554 = true;
                        }
                        else
                        {
                            v554 = false;
                        }

                        v555 = v554;
                    }

                    const bool v556 = (v555 == true);
                    size_t v610;
                    double v611;
                    bool v612;
                    double v613;
                    bool v614;
                    double v615;
                    if (v556)
                    {
                        const bool v557 = (v535 == 3);
                        bool v558;
                        if (v557)
                        {
                            v558 = true;
                        }
                        else
                        {
                            v558 = false;
                        }

                        const bool v559 = (0.0 < input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                        bool v560;
                        if (v559)
                        {
                            v560 = true;
                        }
                        else
                        {
                            v560 = false;
                        }

                        const bool v561 = (v560 == true);
                        bool v562;
                        double v563;
                        if (v561)
                        {
                            v562 = v539;
                            v563 = v540;
                        }
                        else
                        {
                            v562 = v537;
                            v563 = v538;
                        }

                        size_t v604;
                        double v605;
                        bool v606;
                        double v607;
                        bool v608;
                        double v609;
                        if (v562)
                        {
                            const bool v564 = (v560 == true);
                            bool v575;
                            if (v564)
                            {
                                const bool v565 = (0.0 <= v563);
                                bool v566;
                                if (v565)
                                {
                                    v566 = true;
                                }
                                else
                                {
                                    v566 = false;
                                }

                                bool v569;
                                if (v566)
                                {
                                    const bool v567 = (v563 <= input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                    bool v568;
                                    if (v567)
                                    {
                                        v568 = true;
                                    }
                                    else
                                    {
                                        v568 = false;
                                    }

                                    v569 = v568;
                                }
                                else
                                {
                                    v569 = false;
                                }

                                v575 = v569;
                            }
                            else
                            {
                                const bool v570 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase <= v563);
                                bool v571;
                                if (v570)
                                {
                                    v571 = true;
                                }
                                else
                                {
                                    v571 = false;
                                }

                                bool v574;
                                if (v571)
                                {
                                    const bool v572 = (v563 <= 0.0);
                                    bool v573;
                                    if (v572)
                                    {
                                        v573 = true;
                                    }
                                    else
                                    {
                                        v573 = false;
                                    }

                                    v574 = v573;
                                }
                                else
                                {
                                    v574 = false;
                                }

                                v575 = v574;
                            }

                            bool v578;
                            if (v575)
                            {
                                const bool v576 = !v560;
                                bool v577;
                                if (v576)
                                {
                                    v577 = true;
                                }
                                else
                                {
                                    v577 = v558;
                                }

                                v578 = v577;
                            }
                            else
                            {
                                v578 = false;
                            }

                            const bool v579 = (v578 == true);
                            size_t v592;
                            double v593;
                            bool v594;
                            double v595;
                            bool v596;
                            double v597;
                            if (v579)
                            {
                                const bool v580 = (v560 == true);
                                double v583;
                                if (v580)
                                {
                                    v583 = v36;
                                }
                                else
                                {
                                    const bool v581 = (v558 == true);
                                    double v582;
                                    if (v581)
                                    {
                                        v582 = v32;
                                    }
                                    else
                                    {
                                        v582 = v38;
                                    }

                                    v583 = v582;
                                }

                                const double v584 = (input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase - v563);
                                const double v585 = (v583 + v584);
                                v592 = 1;
                                v593 = v585;
                                v594 = false;
                                v595 = double{};
                                v596 = false;
                                v597 = double{};
                            }
                            else
                            {
                                bool v587;
                                double v588;
                                if (v537)
                                {
                                    const double v586 = (v538 - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                    v587 = true;
                                    v588 = v586;
                                }
                                else
                                {
                                    v587 = false;
                                    v588 = double{};
                                }

                                bool v590;
                                double v591;
                                if (v539)
                                {
                                    const double v589 = (v540 - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                    v590 = true;
                                    v591 = v589;
                                }
                                else
                                {
                                    v590 = false;
                                    v591 = double{};
                                }

                                v592 = v535;
                                v593 = v536;
                                v594 = v587;
                                v595 = v588;
                                v596 = v590;
                                v597 = v591;
                            }

                            v604 = v592;
                            v605 = v593;
                            v606 = v594;
                            v607 = v595;
                            v608 = v596;
                            v609 = v597;
                        }
                        else
                        {
                            bool v599;
                            double v600;
                            if (v537)
                            {
                                const double v598 = (v538 - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                v599 = true;
                                v600 = v598;
                            }
                            else
                            {
                                v599 = false;
                                v600 = double{};
                            }

                            bool v602;
                            double v603;
                            if (v539)
                            {
                                const double v601 = (v540 - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                v602 = true;
                                v603 = v601;
                            }
                            else
                            {
                                v602 = false;
                                v603 = double{};
                            }

                            v604 = v535;
                            v605 = v536;
                            v606 = v599;
                            v607 = v600;
                            v608 = v602;
                            v609 = v603;
                        }

                        v610 = v604;
                        v611 = v605;
                        v612 = v606;
                        v613 = v607;
                        v614 = v608;
                        v615 = v609;
                    }
                    else
                    {
                        v610 = v535;
                        v611 = v536;
                        v612 = v537;
                        v613 = v538;
                        v614 = v539;
                        v615 = v540;
                    }

                    v616 = v610;
                    v617 = v611;
                    v618 = v612;
                    v619 = v613;
                    v620 = v614;
                    v621 = v615;
                }

                v622 = v616;
                v623 = v617;
                v624 = v618;
                v625 = v619;
                v626 = v620;
                v627 = v621;
            }
            else
            {
                v622 = v535;
                v623 = v536;
                v624 = v537;
                v625 = v538;
                v626 = v539;
                v627 = v540;
            }

            const bool v628 = (((((input.m_controls.m_ahd[v13].m_events.m_trigger) >> v14) & 1u) != 0) == true);
            size_t v755;
            double v756;
            bool v757;
            double v758;
            bool v759;
            double v760;
            double v761;
            double v762;
            double v763;
            double v764;
            if (v628)
            {
                const double v629 = (1.0 / input.m_settings.m_attackIncrement);
                const double v630 = (input.m_settings.m_holdLoops * input.m_controls.m_ahd[v13].m_events.m_holdFactor);
                const bool v631 = (0.0 < v630);
                double v632;
                if (v631)
                {
                    v632 = v630;
                }
                else
                {
                    v632 = 0.0;
                }

                const double v633 = (v629 + v632);
                const double v634 = (1.0 / input.m_settings.m_decayIncrement);
                const double v635 = (v633 + v634);
                const bool v636 = (v622 == 1);
                bool v637;
                if (v636)
                {
                    v637 = true;
                }
                else
                {
                    v637 = false;
                }

                const bool v638 = (v637 == true);
                double v671;
                if (v638)
                {
                    const bool v639 = (v623 <= v32);
                    double v646;
                    if (v639)
                    {
                        const double v640 = (v623 * input.m_settings.m_attackIncrement);
                        v646 = v640;
                    }
                    else
                    {
                        const bool v641 = (v623 <= v36);
                        double v645;
                        if (v641)
                        {
                            v645 = 1.0;
                        }
                        else
                        {
                            const double v642 = (v623 - v36);
                            const double v643 = (v642 * input.m_settings.m_decayIncrement);
                            const double v644 = (1.0 - v643);
                            v645 = v644;
                        }

                        v646 = v645;
                    }

                    const bool v647 = (v646 < 0.0);
                    double v656;
                    if (v647)
                    {
                        v656 = 0.0;
                    }
                    else
                    {
                        const bool v648 = (v623 <= v32);
                        double v655;
                        if (v648)
                        {
                            const double v649 = (v623 * input.m_settings.m_attackIncrement);
                            v655 = v649;
                        }
                        else
                        {
                            const bool v650 = (v623 <= v36);
                            double v654;
                            if (v650)
                            {
                                v654 = 1.0;
                            }
                            else
                            {
                                const double v651 = (v623 - v36);
                                const double v652 = (v651 * input.m_settings.m_decayIncrement);
                                const double v653 = (1.0 - v652);
                                v654 = v653;
                            }

                            v655 = v654;
                        }

                        v656 = v655;
                    }

                    const bool v657 = (1.0 < v656);
                    double v658;
                    if (v657)
                    {
                        v658 = 1.0;
                    }
                    else
                    {
                        v658 = v656;
                    }

                    v671 = v658;
                }
                else
                {
                    const bool v659 = (v622 == 3);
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
                    double v670;
                    if (v661)
                    {
                        v670 = 1.0;
                    }
                    else
                    {
                        const bool v662 = (v622 == 4);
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
                        double v669;
                        if (v664)
                        {
                            const bool v665 = (v623 < 0.0);
                            double v666;
                            if (v665)
                            {
                                v666 = 0.0;
                            }
                            else
                            {
                                v666 = v623;
                            }

                            const bool v667 = (1.0 < v666);
                            double v668;
                            if (v667)
                            {
                                v668 = 1.0;
                            }
                            else
                            {
                                v668 = v666;
                            }

                            v669 = v668;
                        }
                        else
                        {
                            v669 = 0.0;
                        }

                        v670 = v669;
                    }

                    v671 = v670;
                }

                const double v672 = (v671 / input.m_settings.m_attackIncrement);
                v755 = 1;
                v756 = v672;
                v757 = false;
                v758 = double{};
                v759 = false;
                v760 = double{};
                v761 = input.m_controls.m_ahd[v13].m_events.m_holdFactor;
                v762 = v629;
                v763 = v633;
                v764 = v635;
            }
            else
            {
                const bool v673 = (v20 == true);
                size_t v749;
                double v750;
                bool v751;
                double v752;
                bool v753;
                double v754;
                if (v673)
                {
                    const bool v674 = (v622 == 2);
                    bool v675;
                    if (v674)
                    {
                        v675 = true;
                    }
                    else
                    {
                        v675 = false;
                    }

                    const bool v676 = (v675 == true);
                    size_t v743;
                    double v744;
                    bool v745;
                    double v746;
                    bool v747;
                    double v748;
                    if (v676)
                    {
                        bool v694;
                        double v695;
                        if (v15)
                        {
                            bool v679;
                            bool v680;
                            if (input.m_change.m_present)
                            {
                                bool v677;
                                bool v678;
                                if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                {
                                    v677 = true;
                                    v678 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                }
                                else
                                {
                                    v677 = false;
                                    v678 = bool{};
                                }

                                v679 = v677;
                                v680 = v678;
                            }
                            else
                            {
                                v679 = false;
                                v680 = bool{};
                            }

                            decltype(NonagonRecovery::Input::m_crossing) v681;
                            v681.m_tick = v16;
                            v681.m_direction = v17;
                            decltype(NonagonRecovery::Input::m_enteredCellTrigger) v682;
                            v682.m_present = v679;
                            v682.m_value = v680;
                            [[maybe_unused]] const auto v683 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v681, input.m_voice, false, v38, v682);
                            bool v692;
                            double v693;
                            if (v683.m_present)
                            {
                                const double v684 = static_cast<double>(v16);
                                const double v685 = static_cast<double>(input.m_config.m_time.m_period[5]);
                                const double v686 = (v684 / v685);
                                const bool v687 = (v23 == true);
                                double v689;
                                if (v687)
                                {
                                    const double v688 = (input.m_phase - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                    v689 = v688;
                                }
                                else
                                {
                                    v689 = input.m_phase;
                                }

                                const double v690 = (v686 - v689);
                                const double v691 = (v683.m_value + v690);
                                v692 = true;
                                v693 = v691;
                            }
                            else
                            {
                                v692 = false;
                                v693 = double{};
                            }

                            v694 = v692;
                            v695 = v693;
                        }
                        else
                        {
                            v694 = false;
                            v695 = double{};
                        }

                        v743 = 2;
                        v744 = 0.0;
                        v745 = v694;
                        v746 = v695;
                        v747 = false;
                        v748 = double{};
                    }
                    else
                    {
                        const bool v696 = (v622 == 3);
                        bool v697;
                        if (v696)
                        {
                            v697 = true;
                        }
                        else
                        {
                            v697 = false;
                        }

                        const bool v698 = (v697 == true);
                        size_t v737;
                        double v738;
                        bool v739;
                        double v740;
                        bool v741;
                        double v742;
                        if (v698)
                        {
                            bool v716;
                            double v717;
                            if (v15)
                            {
                                bool v701;
                                bool v702;
                                if (input.m_change.m_present)
                                {
                                    bool v699;
                                    bool v700;
                                    if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                    {
                                        v699 = true;
                                        v700 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v699 = false;
                                        v700 = bool{};
                                    }

                                    v701 = v699;
                                    v702 = v700;
                                }
                                else
                                {
                                    v701 = false;
                                    v702 = bool{};
                                }

                                decltype(NonagonRecovery::Input::m_crossing) v703;
                                v703.m_tick = v16;
                                v703.m_direction = v17;
                                decltype(NonagonRecovery::Input::m_enteredCellTrigger) v704;
                                v704.m_present = v701;
                                v704.m_value = v702;
                                [[maybe_unused]] const auto v705 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v703, input.m_voice, false, v32, v704);
                                bool v714;
                                double v715;
                                if (v705.m_present)
                                {
                                    const double v706 = static_cast<double>(v16);
                                    const double v707 = static_cast<double>(input.m_config.m_time.m_period[5]);
                                    const double v708 = (v706 / v707);
                                    const bool v709 = (v23 == true);
                                    double v711;
                                    if (v709)
                                    {
                                        const double v710 = (input.m_phase - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                        v711 = v710;
                                    }
                                    else
                                    {
                                        v711 = input.m_phase;
                                    }

                                    const double v712 = (v708 - v711);
                                    const double v713 = (v705.m_value + v712);
                                    v714 = true;
                                    v715 = v713;
                                }
                                else
                                {
                                    v714 = false;
                                    v715 = double{};
                                }

                                v716 = v714;
                                v717 = v715;
                            }
                            else
                            {
                                v716 = false;
                                v717 = double{};
                            }

                            bool v735;
                            double v736;
                            if (v15)
                            {
                                bool v720;
                                bool v721;
                                if (input.m_change.m_present)
                                {
                                    bool v718;
                                    bool v719;
                                    if (input.m_change.m_value.m_enteredCellTrigger[v13].m_present)
                                    {
                                        v718 = true;
                                        v719 = ((((input.m_change.m_value.m_enteredCellTrigger[v13].m_value) >> v14) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v718 = false;
                                        v719 = bool{};
                                    }

                                    v720 = v718;
                                    v721 = v719;
                                }
                                else
                                {
                                    v720 = false;
                                    v721 = bool{};
                                }

                                decltype(NonagonRecovery::Input::m_crossing) v722;
                                v722.m_tick = v16;
                                v722.m_direction = v17;
                                decltype(NonagonRecovery::Input::m_enteredCellTrigger) v723;
                                v723.m_present = v720;
                                v723.m_value = v721;
                                [[maybe_unused]] const auto v724 = NonagonRecovery::EvaluateFields(input.m_config, input.m_routing, v722, input.m_voice, true, v36, v723);
                                bool v733;
                                double v734;
                                if (v724.m_present)
                                {
                                    const double v725 = static_cast<double>(v16);
                                    const double v726 = static_cast<double>(input.m_config.m_time.m_period[5]);
                                    const double v727 = (v725 / v726);
                                    const bool v728 = (v23 == true);
                                    double v730;
                                    if (v728)
                                    {
                                        const double v729 = (input.m_phase - input.m_controls.m_ahd[v13].m_deltas.m_deltaPhase);
                                        v730 = v729;
                                    }
                                    else
                                    {
                                        v730 = input.m_phase;
                                    }

                                    const double v731 = (v727 - v730);
                                    const double v732 = (v724.m_value + v731);
                                    v733 = true;
                                    v734 = v732;
                                }
                                else
                                {
                                    v733 = false;
                                    v734 = double{};
                                }

                                v735 = v733;
                                v736 = v734;
                            }
                            else
                            {
                                v735 = false;
                                v736 = double{};
                            }

                            v737 = 3;
                            v738 = 0.0;
                            v739 = v716;
                            v740 = v717;
                            v741 = v735;
                            v742 = v736;
                        }
                        else
                        {
                            v737 = v622;
                            v738 = v623;
                            v739 = v624;
                            v740 = v625;
                            v741 = v626;
                            v742 = v627;
                        }

                        v743 = v737;
                        v744 = v738;
                        v745 = v739;
                        v746 = v740;
                        v747 = v741;
                        v748 = v742;
                    }

                    v749 = v743;
                    v750 = v744;
                    v751 = v745;
                    v752 = v746;
                    v753 = v747;
                    v754 = v748;
                }
                else
                {
                    v749 = v622;
                    v750 = v623;
                    v751 = v624;
                    v752 = v625;
                    v753 = v626;
                    v754 = v627;
                }

                v755 = v749;
                v756 = v750;
                v757 = v751;
                v758 = v752;
                v759 = v753;
                v760 = v754;
                v761 = v6;
                v762 = v32;
                v763 = v36;
                v764 = v38;
            }

            v765 = v755;
            v766 = v756;
            v767 = v757;
            v768 = v758;
            v769 = v759;
            v770 = v760;
            v771 = v761;
            v772 = v762;
            v773 = v763;
            v774 = v764;
        }

        const bool v775 = (v765 == 1);
        bool v776;
        if (v775)
        {
            v776 = true;
        }
        else
        {
            v776 = false;
        }

        const bool v777 = (v776 == true);
        double v810;
        if (v777)
        {
            const bool v778 = (v766 <= v772);
            double v785;
            if (v778)
            {
                const double v779 = (v766 * input.m_settings.m_attackIncrement);
                v785 = v779;
            }
            else
            {
                const bool v780 = (v766 <= v773);
                double v784;
                if (v780)
                {
                    v784 = 1.0;
                }
                else
                {
                    const double v781 = (v766 - v773);
                    const double v782 = (v781 * input.m_settings.m_decayIncrement);
                    const double v783 = (1.0 - v782);
                    v784 = v783;
                }

                v785 = v784;
            }

            const bool v786 = (v785 < 0.0);
            double v795;
            if (v786)
            {
                v795 = 0.0;
            }
            else
            {
                const bool v787 = (v766 <= v772);
                double v794;
                if (v787)
                {
                    const double v788 = (v766 * input.m_settings.m_attackIncrement);
                    v794 = v788;
                }
                else
                {
                    const bool v789 = (v766 <= v773);
                    double v793;
                    if (v789)
                    {
                        v793 = 1.0;
                    }
                    else
                    {
                        const double v790 = (v766 - v773);
                        const double v791 = (v790 * input.m_settings.m_decayIncrement);
                        const double v792 = (1.0 - v791);
                        v793 = v792;
                    }

                    v794 = v793;
                }

                v795 = v794;
            }

            const bool v796 = (1.0 < v795);
            double v797;
            if (v796)
            {
                v797 = 1.0;
            }
            else
            {
                v797 = v795;
            }

            v810 = v797;
        }
        else
        {
            const bool v798 = (v765 == 3);
            bool v799;
            if (v798)
            {
                v799 = true;
            }
            else
            {
                v799 = false;
            }

            const bool v800 = (v799 == true);
            double v809;
            if (v800)
            {
                v809 = 1.0;
            }
            else
            {
                const bool v801 = (v765 == 4);
                bool v802;
                if (v801)
                {
                    v802 = true;
                }
                else
                {
                    v802 = false;
                }

                const bool v803 = (v802 == true);
                double v808;
                if (v803)
                {
                    const bool v804 = (v766 < 0.0);
                    double v805;
                    if (v804)
                    {
                        v805 = 0.0;
                    }
                    else
                    {
                        v805 = v766;
                    }

                    const bool v806 = (1.0 < v805);
                    double v807;
                    if (v806)
                    {
                        v807 = 1.0;
                    }
                    else
                    {
                        v807 = v805;
                    }

                    v808 = v807;
                }
                else
                {
                    v808 = 0.0;
                }

                v809 = v808;
            }

            v810 = v809;
        }

        const bool v811 = (v765 == 1);
        bool v812;
        if (v811)
        {
            v812 = true;
        }
        else
        {
            v812 = false;
        }

        const bool v813 = (v812 == true);
        bool v821;
        if (v813)
        {
            const bool v814 = (v766 < 0.0);
            bool v815;
            if (v814)
            {
                v815 = true;
            }
            else
            {
                v815 = false;
            }

            bool v818;
            if (v815)
            {
                v818 = true;
            }
            else
            {
                const bool v816 = (v774 <= v766);
                bool v817;
                if (v816)
                {
                    v817 = true;
                }
                else
                {
                    v817 = false;
                }

                v818 = v817;
            }

            v821 = v818;
        }
        else
        {
            const bool v819 = (v810 <= 0.0);
            bool v820;
            if (v819)
            {
                v820 = true;
            }
            else
            {
                v820 = false;
            }

            v821 = v820;
        }

        const bool v822 = (v765 == 4);
        bool v823;
        if (v822)
        {
            v823 = true;
        }
        else
        {
            v823 = false;
        }

        bool v826;
        if (v823)
        {
            const bool v824 = (0.0 < v810);
            bool v825;
            if (v824)
            {
                v825 = true;
            }
            else
            {
                v825 = false;
            }

            v826 = v825;
        }
        else
        {
            v826 = false;
        }

        const bool v827 = true;
        const double v828 = input.m_settings.m_attackIncrement;
        const double v829 = input.m_settings.m_decayIncrement;
        state.m_envelope.m_mode = v765;
        state.m_envelope.m_coordinate = v766;
        state.m_envelope.m_previous.m_present = v767;
        state.m_envelope.m_previous.m_value = v768;
        state.m_envelope.m_next.m_present = v769;
        state.m_envelope.m_next.m_value = v770;
        state.m_holdFactor = v771;
        state.m_lastCurve.m_present = v827;
        state.m_lastCurve.m_value.m_attackIncrement = v828;
        state.m_lastCurve.m_value.m_decayIncrement = v829;
        state.m_lastCurve.m_value.m_attackEnd = v772;
        state.m_lastCurve.m_value.m_holdEnd = v773;
        state.m_lastCurve.m_value.m_decayEnd = v774;
        Output output;
        output.m_level = v810;
        output.m_idle = v821;
        output.m_releasing = v826;
        return output;
    }

};
