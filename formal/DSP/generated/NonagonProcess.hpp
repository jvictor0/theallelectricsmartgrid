#pragma once

// Generated from Nonagon.Runtime.process. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "SelectNonagonPitch.hpp"
struct NonagonProcess
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            struct
            {
                struct m_operations_Element
                {
                    std::array<unsigned, 6> m_inputs;
                    unsigned char m_rhs;
                    size_t m_target;
                };

                std::array<m_operations_Element, 6> m_operations;
                std::array<unsigned, 3> m_intervals;
                struct m_laneChooser_Element
                {
                    unsigned char m_lens;
                    unsigned m_baseStrategy;
                    unsigned m_strategy;
                };

                std::array<m_laneChooser_Element, 3> m_laneChooser;
            } m_matrix;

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

            std::array<std::int64_t, 9> m_octaveOffset;
        } m_settings;

        bool m_anyChange;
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

            std::int64_t m_currentTick;
            struct
            {
                bool m_present;
                std::int64_t m_value;
            } m_previousTick{};

            bool m_rebased;
        } m_change;

        struct
        {
            double m_modulatedPhase;
            struct
            {
                double m_deltaPhase;
                double m_releaseDelta;
            } m_deltas;

            bool m_transportRunning;
            bool m_clockRunning;
        } m_sample;

    };

    struct Output
    {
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

    };

    template<typename State>
    static Output Process(State& state, [[maybe_unused]] const Input& input)
    {
        const bool v0 = (input.m_anyChange == true);
        bool v4710;
        unsigned char v4711;
        unsigned char v4712;
        double v4713;
        bool v4714;
        double v4715;
        unsigned char v4716;
        unsigned char v4717;
        double v4718;
        bool v4719;
        double v4720;
        unsigned char v4721;
        unsigned char v4722;
        double v4723;
        bool v4724;
        double v4725;
        unsigned short v4726;
        bool v4727;
        std::int64_t v4728;
        unsigned v4729;
        bool v4730;
        std::int64_t v4731;
        unsigned v4732;
        bool v4733;
        std::int64_t v4734;
        unsigned v4735;
        bool v4736;
        unsigned char v4737;
        bool v4738;
        unsigned char v4739;
        bool v4740;
        unsigned char v4741;
        unsigned char v4742;
        bool v4743;
        unsigned short v4744;
        unsigned char v4745;
        unsigned char v4746;
        double v4747;
        bool v4748;
        double v4749;
        unsigned char v4750;
        unsigned char v4751;
        double v4752;
        bool v4753;
        double v4754;
        unsigned char v4755;
        unsigned char v4756;
        double v4757;
        bool v4758;
        double v4759;
        if (v0)
        {
            const bool v1 = !input.m_sample.m_transportRunning;
            const bool v2 = (v1 == true);
            unsigned v196;
            unsigned v197;
            unsigned v198;
            unsigned v199;
            unsigned v200;
            unsigned v201;
            unsigned char v202;
            size_t v203;
            unsigned v204;
            unsigned v205;
            unsigned v206;
            unsigned v207;
            unsigned v208;
            unsigned v209;
            unsigned char v210;
            size_t v211;
            unsigned v212;
            unsigned v213;
            unsigned v214;
            unsigned v215;
            unsigned v216;
            unsigned v217;
            unsigned char v218;
            size_t v219;
            unsigned v220;
            unsigned v221;
            unsigned v222;
            unsigned v223;
            unsigned v224;
            unsigned v225;
            unsigned char v226;
            size_t v227;
            unsigned v228;
            unsigned v229;
            unsigned v230;
            unsigned v231;
            unsigned v232;
            unsigned v233;
            unsigned char v234;
            size_t v235;
            unsigned v236;
            unsigned v237;
            unsigned v238;
            unsigned v239;
            unsigned v240;
            unsigned v241;
            unsigned char v242;
            size_t v243;
            unsigned char v244;
            unsigned v245;
            unsigned v246;
            unsigned char v247;
            unsigned v248;
            unsigned v249;
            unsigned char v250;
            unsigned v251;
            unsigned v252;
            if (v2)
            {
                v196 = input.m_settings.m_matrix.m_operations[0].m_inputs[0];
                v197 = input.m_settings.m_matrix.m_operations[0].m_inputs[1];
                v198 = input.m_settings.m_matrix.m_operations[0].m_inputs[2];
                v199 = input.m_settings.m_matrix.m_operations[0].m_inputs[3];
                v200 = input.m_settings.m_matrix.m_operations[0].m_inputs[4];
                v201 = input.m_settings.m_matrix.m_operations[0].m_inputs[5];
                v202 = input.m_settings.m_matrix.m_operations[0].m_rhs;
                v203 = input.m_settings.m_matrix.m_operations[0].m_target;
                v204 = input.m_settings.m_matrix.m_operations[1].m_inputs[0];
                v205 = input.m_settings.m_matrix.m_operations[1].m_inputs[1];
                v206 = input.m_settings.m_matrix.m_operations[1].m_inputs[2];
                v207 = input.m_settings.m_matrix.m_operations[1].m_inputs[3];
                v208 = input.m_settings.m_matrix.m_operations[1].m_inputs[4];
                v209 = input.m_settings.m_matrix.m_operations[1].m_inputs[5];
                v210 = input.m_settings.m_matrix.m_operations[1].m_rhs;
                v211 = input.m_settings.m_matrix.m_operations[1].m_target;
                v212 = input.m_settings.m_matrix.m_operations[2].m_inputs[0];
                v213 = input.m_settings.m_matrix.m_operations[2].m_inputs[1];
                v214 = input.m_settings.m_matrix.m_operations[2].m_inputs[2];
                v215 = input.m_settings.m_matrix.m_operations[2].m_inputs[3];
                v216 = input.m_settings.m_matrix.m_operations[2].m_inputs[4];
                v217 = input.m_settings.m_matrix.m_operations[2].m_inputs[5];
                v218 = input.m_settings.m_matrix.m_operations[2].m_rhs;
                v219 = input.m_settings.m_matrix.m_operations[2].m_target;
                v220 = input.m_settings.m_matrix.m_operations[3].m_inputs[0];
                v221 = input.m_settings.m_matrix.m_operations[3].m_inputs[1];
                v222 = input.m_settings.m_matrix.m_operations[3].m_inputs[2];
                v223 = input.m_settings.m_matrix.m_operations[3].m_inputs[3];
                v224 = input.m_settings.m_matrix.m_operations[3].m_inputs[4];
                v225 = input.m_settings.m_matrix.m_operations[3].m_inputs[5];
                v226 = input.m_settings.m_matrix.m_operations[3].m_rhs;
                v227 = input.m_settings.m_matrix.m_operations[3].m_target;
                v228 = input.m_settings.m_matrix.m_operations[4].m_inputs[0];
                v229 = input.m_settings.m_matrix.m_operations[4].m_inputs[1];
                v230 = input.m_settings.m_matrix.m_operations[4].m_inputs[2];
                v231 = input.m_settings.m_matrix.m_operations[4].m_inputs[3];
                v232 = input.m_settings.m_matrix.m_operations[4].m_inputs[4];
                v233 = input.m_settings.m_matrix.m_operations[4].m_inputs[5];
                v234 = input.m_settings.m_matrix.m_operations[4].m_rhs;
                v235 = input.m_settings.m_matrix.m_operations[4].m_target;
                v236 = input.m_settings.m_matrix.m_operations[5].m_inputs[0];
                v237 = input.m_settings.m_matrix.m_operations[5].m_inputs[1];
                v238 = input.m_settings.m_matrix.m_operations[5].m_inputs[2];
                v239 = input.m_settings.m_matrix.m_operations[5].m_inputs[3];
                v240 = input.m_settings.m_matrix.m_operations[5].m_inputs[4];
                v241 = input.m_settings.m_matrix.m_operations[5].m_inputs[5];
                v242 = input.m_settings.m_matrix.m_operations[5].m_rhs;
                v243 = input.m_settings.m_matrix.m_operations[5].m_target;
                v244 = input.m_settings.m_matrix.m_laneChooser[0].m_lens;
                v245 = input.m_settings.m_matrix.m_laneChooser[0].m_baseStrategy;
                v246 = input.m_settings.m_matrix.m_laneChooser[0].m_strategy;
                v247 = input.m_settings.m_matrix.m_laneChooser[1].m_lens;
                v248 = input.m_settings.m_matrix.m_laneChooser[1].m_baseStrategy;
                v249 = input.m_settings.m_matrix.m_laneChooser[1].m_strategy;
                v250 = input.m_settings.m_matrix.m_laneChooser[2].m_lens;
                v251 = input.m_settings.m_matrix.m_laneChooser[2].m_baseStrategy;
                v252 = input.m_settings.m_matrix.m_laneChooser[2].m_strategy;
            }
            else
            {
                std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v3;
                for (std::size_t v4 = 0; v4 < 6; ++v4)
                {
                    bool v12;
                    if (input.m_change.m_previousTick.m_present)
                    {
                        const std::int64_t v5 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                        const std::int64_t v6 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v5);
                        const std::int64_t v7 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                        const std::int64_t v8 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v7);
                        const bool v9 = (v6 == v8);
                        bool v10;
                        if (v9)
                        {
                            v10 = true;
                        }
                        else
                        {
                            v10 = false;
                        }

                        const bool v11 = !v10;
                        v12 = v11;
                    }
                    else
                    {
                        v12 = false;
                    }

                    bool v20;
                    if (v12)
                    {
                        const bool v13 = (state.m_logic.m_fst.m_operations[v4].m_inputs[0] == 1u);
                        bool v14;
                        if (v13)
                        {
                            v14 = true;
                        }
                        else
                        {
                            v14 = false;
                        }

                        const bool v15 = !v14;
                        bool v19;
                        if (v15)
                        {
                            v19 = true;
                        }
                        else
                        {
                            const bool v16 = (input.m_settings.m_matrix.m_operations[v4].m_inputs[0] == 1u);
                            bool v17;
                            if (v16)
                            {
                                v17 = true;
                            }
                            else
                            {
                                v17 = false;
                            }

                            const bool v18 = !v17;
                            v19 = v18;
                        }

                        v20 = v19;
                    }
                    else
                    {
                        v20 = false;
                    }

                    bool v106;
                    if (v20)
                    {
                        v106 = true;
                    }
                    else
                    {
                        bool v28;
                        if (input.m_change.m_previousTick.m_present)
                        {
                            const std::int64_t v21 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                            const std::int64_t v22 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v21);
                            const std::int64_t v23 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                            const std::int64_t v24 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v23);
                            const bool v25 = (v22 == v24);
                            bool v26;
                            if (v25)
                            {
                                v26 = true;
                            }
                            else
                            {
                                v26 = false;
                            }

                            const bool v27 = !v26;
                            v28 = v27;
                        }
                        else
                        {
                            v28 = false;
                        }

                        bool v36;
                        if (v28)
                        {
                            const bool v29 = (state.m_logic.m_fst.m_operations[v4].m_inputs[1] == 1u);
                            bool v30;
                            if (v29)
                            {
                                v30 = true;
                            }
                            else
                            {
                                v30 = false;
                            }

                            const bool v31 = !v30;
                            bool v35;
                            if (v31)
                            {
                                v35 = true;
                            }
                            else
                            {
                                const bool v32 = (input.m_settings.m_matrix.m_operations[v4].m_inputs[1] == 1u);
                                bool v33;
                                if (v32)
                                {
                                    v33 = true;
                                }
                                else
                                {
                                    v33 = false;
                                }

                                const bool v34 = !v33;
                                v35 = v34;
                            }

                            v36 = v35;
                        }
                        else
                        {
                            v36 = false;
                        }

                        bool v105;
                        if (v36)
                        {
                            v105 = true;
                        }
                        else
                        {
                            bool v44;
                            if (input.m_change.m_previousTick.m_present)
                            {
                                const std::int64_t v37 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                const std::int64_t v38 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v37);
                                const std::int64_t v39 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                const std::int64_t v40 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v39);
                                const bool v41 = (v38 == v40);
                                bool v42;
                                if (v41)
                                {
                                    v42 = true;
                                }
                                else
                                {
                                    v42 = false;
                                }

                                const bool v43 = !v42;
                                v44 = v43;
                            }
                            else
                            {
                                v44 = false;
                            }

                            bool v52;
                            if (v44)
                            {
                                const bool v45 = (state.m_logic.m_fst.m_operations[v4].m_inputs[2] == 1u);
                                bool v46;
                                if (v45)
                                {
                                    v46 = true;
                                }
                                else
                                {
                                    v46 = false;
                                }

                                const bool v47 = !v46;
                                bool v51;
                                if (v47)
                                {
                                    v51 = true;
                                }
                                else
                                {
                                    const bool v48 = (input.m_settings.m_matrix.m_operations[v4].m_inputs[2] == 1u);
                                    bool v49;
                                    if (v48)
                                    {
                                        v49 = true;
                                    }
                                    else
                                    {
                                        v49 = false;
                                    }

                                    const bool v50 = !v49;
                                    v51 = v50;
                                }

                                v52 = v51;
                            }
                            else
                            {
                                v52 = false;
                            }

                            bool v104;
                            if (v52)
                            {
                                v104 = true;
                            }
                            else
                            {
                                bool v60;
                                if (input.m_change.m_previousTick.m_present)
                                {
                                    const std::int64_t v53 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                    const std::int64_t v54 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v53);
                                    const std::int64_t v55 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                    const std::int64_t v56 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v55);
                                    const bool v57 = (v54 == v56);
                                    bool v58;
                                    if (v57)
                                    {
                                        v58 = true;
                                    }
                                    else
                                    {
                                        v58 = false;
                                    }

                                    const bool v59 = !v58;
                                    v60 = v59;
                                }
                                else
                                {
                                    v60 = false;
                                }

                                bool v68;
                                if (v60)
                                {
                                    const bool v61 = (state.m_logic.m_fst.m_operations[v4].m_inputs[3] == 1u);
                                    bool v62;
                                    if (v61)
                                    {
                                        v62 = true;
                                    }
                                    else
                                    {
                                        v62 = false;
                                    }

                                    const bool v63 = !v62;
                                    bool v67;
                                    if (v63)
                                    {
                                        v67 = true;
                                    }
                                    else
                                    {
                                        const bool v64 = (input.m_settings.m_matrix.m_operations[v4].m_inputs[3] == 1u);
                                        bool v65;
                                        if (v64)
                                        {
                                            v65 = true;
                                        }
                                        else
                                        {
                                            v65 = false;
                                        }

                                        const bool v66 = !v65;
                                        v67 = v66;
                                    }

                                    v68 = v67;
                                }
                                else
                                {
                                    v68 = false;
                                }

                                bool v103;
                                if (v68)
                                {
                                    v103 = true;
                                }
                                else
                                {
                                    bool v76;
                                    if (input.m_change.m_previousTick.m_present)
                                    {
                                        const std::int64_t v69 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                        const std::int64_t v70 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v69);
                                        const std::int64_t v71 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                        const std::int64_t v72 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v71);
                                        const bool v73 = (v70 == v72);
                                        bool v74;
                                        if (v73)
                                        {
                                            v74 = true;
                                        }
                                        else
                                        {
                                            v74 = false;
                                        }

                                        const bool v75 = !v74;
                                        v76 = v75;
                                    }
                                    else
                                    {
                                        v76 = false;
                                    }

                                    bool v84;
                                    if (v76)
                                    {
                                        const bool v77 = (state.m_logic.m_fst.m_operations[v4].m_inputs[4] == 1u);
                                        bool v78;
                                        if (v77)
                                        {
                                            v78 = true;
                                        }
                                        else
                                        {
                                            v78 = false;
                                        }

                                        const bool v79 = !v78;
                                        bool v83;
                                        if (v79)
                                        {
                                            v83 = true;
                                        }
                                        else
                                        {
                                            const bool v80 = (input.m_settings.m_matrix.m_operations[v4].m_inputs[4] == 1u);
                                            bool v81;
                                            if (v80)
                                            {
                                                v81 = true;
                                            }
                                            else
                                            {
                                                v81 = false;
                                            }

                                            const bool v82 = !v81;
                                            v83 = v82;
                                        }

                                        v84 = v83;
                                    }
                                    else
                                    {
                                        v84 = false;
                                    }

                                    bool v102;
                                    if (v84)
                                    {
                                        v102 = true;
                                    }
                                    else
                                    {
                                        bool v92;
                                        if (input.m_change.m_previousTick.m_present)
                                        {
                                            const std::int64_t v85 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                            const std::int64_t v86 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v85);
                                            const std::int64_t v87 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                            const std::int64_t v88 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v87);
                                            const bool v89 = (v86 == v88);
                                            bool v90;
                                            if (v89)
                                            {
                                                v90 = true;
                                            }
                                            else
                                            {
                                                v90 = false;
                                            }

                                            const bool v91 = !v90;
                                            v92 = v91;
                                        }
                                        else
                                        {
                                            v92 = false;
                                        }

                                        bool v100;
                                        if (v92)
                                        {
                                            const bool v93 = (state.m_logic.m_fst.m_operations[v4].m_inputs[5] == 1u);
                                            bool v94;
                                            if (v93)
                                            {
                                                v94 = true;
                                            }
                                            else
                                            {
                                                v94 = false;
                                            }

                                            const bool v95 = !v94;
                                            bool v99;
                                            if (v95)
                                            {
                                                v99 = true;
                                            }
                                            else
                                            {
                                                const bool v96 = (input.m_settings.m_matrix.m_operations[v4].m_inputs[5] == 1u);
                                                bool v97;
                                                if (v96)
                                                {
                                                    v97 = true;
                                                }
                                                else
                                                {
                                                    v97 = false;
                                                }

                                                const bool v98 = !v97;
                                                v99 = v98;
                                            }

                                            v100 = v99;
                                        }
                                        else
                                        {
                                            v100 = false;
                                        }

                                        bool v101;
                                        if (v100)
                                        {
                                            v101 = true;
                                        }
                                        else
                                        {
                                            v101 = false;
                                        }

                                        v102 = v101;
                                    }

                                    v103 = v102;
                                }

                                v104 = v103;
                            }

                            v105 = v104;
                        }

                        v106 = v105;
                    }

                    const bool v107 = (v106 == true);
                    unsigned v168;
                    unsigned v169;
                    unsigned v170;
                    unsigned v171;
                    unsigned v172;
                    unsigned v173;
                    unsigned char v174;
                    size_t v175;
                    if (v107)
                    {
                        bool v115;
                        if (input.m_change.m_previousTick.m_present)
                        {
                            const std::int64_t v108 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                            const std::int64_t v109 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v108);
                            const std::int64_t v110 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                            const std::int64_t v111 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v110);
                            const bool v112 = (v109 == v111);
                            bool v113;
                            if (v112)
                            {
                                v113 = true;
                            }
                            else
                            {
                                v113 = false;
                            }

                            const bool v114 = !v113;
                            v115 = v114;
                        }
                        else
                        {
                            v115 = false;
                        }

                        const bool v116 = (v115 == true);
                        unsigned v117;
                        if (v116)
                        {
                            v117 = input.m_settings.m_matrix.m_operations[v4].m_inputs[0];
                        }
                        else
                        {
                            v117 = state.m_logic.m_fst.m_operations[v4].m_inputs[0];
                        }

                        bool v125;
                        if (input.m_change.m_previousTick.m_present)
                        {
                            const std::int64_t v118 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                            const std::int64_t v119 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v118);
                            const std::int64_t v120 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                            const std::int64_t v121 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v120);
                            const bool v122 = (v119 == v121);
                            bool v123;
                            if (v122)
                            {
                                v123 = true;
                            }
                            else
                            {
                                v123 = false;
                            }

                            const bool v124 = !v123;
                            v125 = v124;
                        }
                        else
                        {
                            v125 = false;
                        }

                        const bool v126 = (v125 == true);
                        unsigned v127;
                        if (v126)
                        {
                            v127 = input.m_settings.m_matrix.m_operations[v4].m_inputs[1];
                        }
                        else
                        {
                            v127 = state.m_logic.m_fst.m_operations[v4].m_inputs[1];
                        }

                        bool v135;
                        if (input.m_change.m_previousTick.m_present)
                        {
                            const std::int64_t v128 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                            const std::int64_t v129 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v128);
                            const std::int64_t v130 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                            const std::int64_t v131 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v130);
                            const bool v132 = (v129 == v131);
                            bool v133;
                            if (v132)
                            {
                                v133 = true;
                            }
                            else
                            {
                                v133 = false;
                            }

                            const bool v134 = !v133;
                            v135 = v134;
                        }
                        else
                        {
                            v135 = false;
                        }

                        const bool v136 = (v135 == true);
                        unsigned v137;
                        if (v136)
                        {
                            v137 = input.m_settings.m_matrix.m_operations[v4].m_inputs[2];
                        }
                        else
                        {
                            v137 = state.m_logic.m_fst.m_operations[v4].m_inputs[2];
                        }

                        bool v145;
                        if (input.m_change.m_previousTick.m_present)
                        {
                            const std::int64_t v138 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                            const std::int64_t v139 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v138);
                            const std::int64_t v140 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                            const std::int64_t v141 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v140);
                            const bool v142 = (v139 == v141);
                            bool v143;
                            if (v142)
                            {
                                v143 = true;
                            }
                            else
                            {
                                v143 = false;
                            }

                            const bool v144 = !v143;
                            v145 = v144;
                        }
                        else
                        {
                            v145 = false;
                        }

                        const bool v146 = (v145 == true);
                        unsigned v147;
                        if (v146)
                        {
                            v147 = input.m_settings.m_matrix.m_operations[v4].m_inputs[3];
                        }
                        else
                        {
                            v147 = state.m_logic.m_fst.m_operations[v4].m_inputs[3];
                        }

                        bool v155;
                        if (input.m_change.m_previousTick.m_present)
                        {
                            const std::int64_t v148 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                            const std::int64_t v149 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v148);
                            const std::int64_t v150 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                            const std::int64_t v151 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v150);
                            const bool v152 = (v149 == v151);
                            bool v153;
                            if (v152)
                            {
                                v153 = true;
                            }
                            else
                            {
                                v153 = false;
                            }

                            const bool v154 = !v153;
                            v155 = v154;
                        }
                        else
                        {
                            v155 = false;
                        }

                        const bool v156 = (v155 == true);
                        unsigned v157;
                        if (v156)
                        {
                            v157 = input.m_settings.m_matrix.m_operations[v4].m_inputs[4];
                        }
                        else
                        {
                            v157 = state.m_logic.m_fst.m_operations[v4].m_inputs[4];
                        }

                        bool v165;
                        if (input.m_change.m_previousTick.m_present)
                        {
                            const std::int64_t v158 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                            const std::int64_t v159 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v158);
                            const std::int64_t v160 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                            const std::int64_t v161 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v160);
                            const bool v162 = (v159 == v161);
                            bool v163;
                            if (v162)
                            {
                                v163 = true;
                            }
                            else
                            {
                                v163 = false;
                            }

                            const bool v164 = !v163;
                            v165 = v164;
                        }
                        else
                        {
                            v165 = false;
                        }

                        const bool v166 = (v165 == true);
                        unsigned v167;
                        if (v166)
                        {
                            v167 = input.m_settings.m_matrix.m_operations[v4].m_inputs[5];
                        }
                        else
                        {
                            v167 = state.m_logic.m_fst.m_operations[v4].m_inputs[5];
                        }

                        v168 = v117;
                        v169 = v127;
                        v170 = v137;
                        v171 = v147;
                        v172 = v157;
                        v173 = v167;
                        v174 = input.m_settings.m_matrix.m_operations[v4].m_rhs;
                        v175 = input.m_settings.m_matrix.m_operations[v4].m_target;
                    }
                    else
                    {
                        v168 = state.m_logic.m_fst.m_operations[v4].m_inputs[0];
                        v169 = state.m_logic.m_fst.m_operations[v4].m_inputs[1];
                        v170 = state.m_logic.m_fst.m_operations[v4].m_inputs[2];
                        v171 = state.m_logic.m_fst.m_operations[v4].m_inputs[3];
                        v172 = state.m_logic.m_fst.m_operations[v4].m_inputs[4];
                        v173 = state.m_logic.m_fst.m_operations[v4].m_inputs[5];
                        v174 = state.m_logic.m_fst.m_operations[v4].m_rhs;
                        v175 = state.m_logic.m_fst.m_operations[v4].m_target;
                    }

                    std::get<0>(v3[v4])[0] = v168;
                    std::get<0>(v3[v4])[1] = v169;
                    std::get<0>(v3[v4])[2] = v170;
                    std::get<0>(v3[v4])[3] = v171;
                    std::get<0>(v3[v4])[4] = v172;
                    std::get<0>(v3[v4])[5] = v173;
                    std::get<1>(v3[v4]) = v174;
                    std::get<2>(v3[v4]) = v175;
                }

                [[maybe_unused]] unsigned char loop_v176;
                loop_v176 = static_cast<unsigned char>(0ULL);
                for (std::size_t v177 = 0; v177 < 6; ++v177)
                {
                    bool v185;
                    if (input.m_change.m_previousTick.m_present)
                    {
                        const std::int64_t v178 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v177]);
                        const std::int64_t v179 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v178);
                        const std::int64_t v180 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v177]);
                        const std::int64_t v181 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v180);
                        const bool v182 = (v179 == v181);
                        bool v183;
                        if (v182)
                        {
                            v183 = true;
                        }
                        else
                        {
                            v183 = false;
                        }

                        const bool v184 = !v183;
                        v185 = v184;
                    }
                    else
                    {
                        v185 = false;
                    }

                    const bool v186 = (v185 == true);
                    unsigned char v189;
                    if (v186)
                    {
                        const unsigned char v187 = static_cast<unsigned char>((v177 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v177 : 0ULL) & 63ULL);
                        const unsigned char v188 = (loop_v176 | v187);
                        v189 = v188;
                    }
                    else
                    {
                        v189 = loop_v176;
                    }

                    loop_v176 = v189;
                }

                std::array<std::tuple<unsigned char, unsigned, unsigned>, 3> v190;
                for (std::size_t v191 = 0; v191 < 3; ++v191)
                {
                    const unsigned char v192 = static_cast<unsigned char>((~static_cast<unsigned long long>(loop_v176)) & 63ULL);
                    const unsigned char v193 = (state.m_logic.m_fst.m_laneChooser[v191].m_lens & v192);
                    const unsigned char v194 = (input.m_settings.m_matrix.m_laneChooser[v191].m_lens & loop_v176);
                    const unsigned char v195 = (v193 | v194);
                    std::get<0>(v190[v191]) = v195;
                    std::get<1>(v190[v191]) = input.m_settings.m_matrix.m_laneChooser[v191].m_baseStrategy;
                    std::get<2>(v190[v191]) = input.m_settings.m_matrix.m_laneChooser[v191].m_strategy;
                }

                v196 = std::get<0>(v3[0])[0];
                v197 = std::get<0>(v3[0])[1];
                v198 = std::get<0>(v3[0])[2];
                v199 = std::get<0>(v3[0])[3];
                v200 = std::get<0>(v3[0])[4];
                v201 = std::get<0>(v3[0])[5];
                v202 = std::get<1>(v3[0]);
                v203 = std::get<2>(v3[0]);
                v204 = std::get<0>(v3[1])[0];
                v205 = std::get<0>(v3[1])[1];
                v206 = std::get<0>(v3[1])[2];
                v207 = std::get<0>(v3[1])[3];
                v208 = std::get<0>(v3[1])[4];
                v209 = std::get<0>(v3[1])[5];
                v210 = std::get<1>(v3[1]);
                v211 = std::get<2>(v3[1]);
                v212 = std::get<0>(v3[2])[0];
                v213 = std::get<0>(v3[2])[1];
                v214 = std::get<0>(v3[2])[2];
                v215 = std::get<0>(v3[2])[3];
                v216 = std::get<0>(v3[2])[4];
                v217 = std::get<0>(v3[2])[5];
                v218 = std::get<1>(v3[2]);
                v219 = std::get<2>(v3[2]);
                v220 = std::get<0>(v3[3])[0];
                v221 = std::get<0>(v3[3])[1];
                v222 = std::get<0>(v3[3])[2];
                v223 = std::get<0>(v3[3])[3];
                v224 = std::get<0>(v3[3])[4];
                v225 = std::get<0>(v3[3])[5];
                v226 = std::get<1>(v3[3]);
                v227 = std::get<2>(v3[3]);
                v228 = std::get<0>(v3[4])[0];
                v229 = std::get<0>(v3[4])[1];
                v230 = std::get<0>(v3[4])[2];
                v231 = std::get<0>(v3[4])[3];
                v232 = std::get<0>(v3[4])[4];
                v233 = std::get<0>(v3[4])[5];
                v234 = std::get<1>(v3[4]);
                v235 = std::get<2>(v3[4]);
                v236 = std::get<0>(v3[5])[0];
                v237 = std::get<0>(v3[5])[1];
                v238 = std::get<0>(v3[5])[2];
                v239 = std::get<0>(v3[5])[3];
                v240 = std::get<0>(v3[5])[4];
                v241 = std::get<0>(v3[5])[5];
                v242 = std::get<1>(v3[5]);
                v243 = std::get<2>(v3[5]);
                v244 = std::get<0>(v190[0]);
                v245 = std::get<1>(v190[0]);
                v246 = std::get<2>(v190[0]);
                v247 = std::get<0>(v190[1]);
                v248 = std::get<1>(v190[1]);
                v249 = std::get<2>(v190[1]);
                v250 = std::get<0>(v190[2]);
                v251 = std::get<1>(v190[2]);
                v252 = std::get<2>(v190[2]);
            }

            const bool v253 = (state.m_logic.m_fst.m_operations[0].m_target == v203);
            bool v254;
            if (v253)
            {
                v254 = true;
            }
            else
            {
                v254 = false;
            }

            const bool v255 = !v254;
            bool v280;
            if (v255)
            {
                v280 = true;
            }
            else
            {
                const bool v256 = (state.m_logic.m_fst.m_operations[0].m_inputs[0] == v196);
                bool v257;
                if (v256)
                {
                    v257 = true;
                }
                else
                {
                    v257 = false;
                }

                const bool v258 = !v257;
                bool v279;
                if (v258)
                {
                    v279 = true;
                }
                else
                {
                    const bool v259 = (state.m_logic.m_fst.m_operations[0].m_inputs[1] == v197);
                    bool v260;
                    if (v259)
                    {
                        v260 = true;
                    }
                    else
                    {
                        v260 = false;
                    }

                    const bool v261 = !v260;
                    bool v278;
                    if (v261)
                    {
                        v278 = true;
                    }
                    else
                    {
                        const bool v262 = (state.m_logic.m_fst.m_operations[0].m_inputs[2] == v198);
                        bool v263;
                        if (v262)
                        {
                            v263 = true;
                        }
                        else
                        {
                            v263 = false;
                        }

                        const bool v264 = !v263;
                        bool v277;
                        if (v264)
                        {
                            v277 = true;
                        }
                        else
                        {
                            const bool v265 = (state.m_logic.m_fst.m_operations[0].m_inputs[3] == v199);
                            bool v266;
                            if (v265)
                            {
                                v266 = true;
                            }
                            else
                            {
                                v266 = false;
                            }

                            const bool v267 = !v266;
                            bool v276;
                            if (v267)
                            {
                                v276 = true;
                            }
                            else
                            {
                                const bool v268 = (state.m_logic.m_fst.m_operations[0].m_inputs[4] == v200);
                                bool v269;
                                if (v268)
                                {
                                    v269 = true;
                                }
                                else
                                {
                                    v269 = false;
                                }

                                const bool v270 = !v269;
                                bool v275;
                                if (v270)
                                {
                                    v275 = true;
                                }
                                else
                                {
                                    const bool v271 = (state.m_logic.m_fst.m_operations[0].m_inputs[5] == v201);
                                    bool v272;
                                    if (v271)
                                    {
                                        v272 = true;
                                    }
                                    else
                                    {
                                        v272 = false;
                                    }

                                    const bool v273 = !v272;
                                    bool v274;
                                    if (v273)
                                    {
                                        v274 = true;
                                    }
                                    else
                                    {
                                        v274 = false;
                                    }

                                    v275 = v274;
                                }

                                v276 = v275;
                            }

                            v277 = v276;
                        }

                        v278 = v277;
                    }

                    v279 = v278;
                }

                v280 = v279;
            }

            bool v309;
            if (v280)
            {
                v309 = true;
            }
            else
            {
                const bool v281 = (((((state.m_logic.m_fst.m_operations[0].m_rhs) >> 0) & 1u) != 0) == ((((v202) >> 0) & 1u) != 0));
                bool v282;
                if (v281)
                {
                    v282 = true;
                }
                else
                {
                    v282 = false;
                }

                const bool v283 = !v282;
                bool v308;
                if (v283)
                {
                    v308 = true;
                }
                else
                {
                    const bool v284 = (((((state.m_logic.m_fst.m_operations[0].m_rhs) >> 1) & 1u) != 0) == ((((v202) >> 1) & 1u) != 0));
                    bool v285;
                    if (v284)
                    {
                        v285 = true;
                    }
                    else
                    {
                        v285 = false;
                    }

                    const bool v286 = !v285;
                    bool v307;
                    if (v286)
                    {
                        v307 = true;
                    }
                    else
                    {
                        const bool v287 = (((((state.m_logic.m_fst.m_operations[0].m_rhs) >> 2) & 1u) != 0) == ((((v202) >> 2) & 1u) != 0));
                        bool v288;
                        if (v287)
                        {
                            v288 = true;
                        }
                        else
                        {
                            v288 = false;
                        }

                        const bool v289 = !v288;
                        bool v306;
                        if (v289)
                        {
                            v306 = true;
                        }
                        else
                        {
                            const bool v290 = (((((state.m_logic.m_fst.m_operations[0].m_rhs) >> 3) & 1u) != 0) == ((((v202) >> 3) & 1u) != 0));
                            bool v291;
                            if (v290)
                            {
                                v291 = true;
                            }
                            else
                            {
                                v291 = false;
                            }

                            const bool v292 = !v291;
                            bool v305;
                            if (v292)
                            {
                                v305 = true;
                            }
                            else
                            {
                                const bool v293 = (((((state.m_logic.m_fst.m_operations[0].m_rhs) >> 4) & 1u) != 0) == ((((v202) >> 4) & 1u) != 0));
                                bool v294;
                                if (v293)
                                {
                                    v294 = true;
                                }
                                else
                                {
                                    v294 = false;
                                }

                                const bool v295 = !v294;
                                bool v304;
                                if (v295)
                                {
                                    v304 = true;
                                }
                                else
                                {
                                    const bool v296 = (((((state.m_logic.m_fst.m_operations[0].m_rhs) >> 5) & 1u) != 0) == ((((v202) >> 5) & 1u) != 0));
                                    bool v297;
                                    if (v296)
                                    {
                                        v297 = true;
                                    }
                                    else
                                    {
                                        v297 = false;
                                    }

                                    const bool v298 = !v297;
                                    bool v303;
                                    if (v298)
                                    {
                                        v303 = true;
                                    }
                                    else
                                    {
                                        const bool v299 = (((((state.m_logic.m_fst.m_operations[0].m_rhs) >> 6) & 1u) != 0) == ((((v202) >> 6) & 1u) != 0));
                                        bool v300;
                                        if (v299)
                                        {
                                            v300 = true;
                                        }
                                        else
                                        {
                                            v300 = false;
                                        }

                                        const bool v301 = !v300;
                                        bool v302;
                                        if (v301)
                                        {
                                            v302 = true;
                                        }
                                        else
                                        {
                                            v302 = false;
                                        }

                                        v303 = v302;
                                    }

                                    v304 = v303;
                                }

                                v305 = v304;
                            }

                            v306 = v305;
                        }

                        v307 = v306;
                    }

                    v308 = v307;
                }

                v309 = v308;
            }

            bool v600;
            if (v309)
            {
                v600 = true;
            }
            else
            {
                const bool v310 = (state.m_logic.m_fst.m_operations[1].m_target == v211);
                bool v311;
                if (v310)
                {
                    v311 = true;
                }
                else
                {
                    v311 = false;
                }

                const bool v312 = !v311;
                bool v337;
                if (v312)
                {
                    v337 = true;
                }
                else
                {
                    const bool v313 = (state.m_logic.m_fst.m_operations[1].m_inputs[0] == v204);
                    bool v314;
                    if (v313)
                    {
                        v314 = true;
                    }
                    else
                    {
                        v314 = false;
                    }

                    const bool v315 = !v314;
                    bool v336;
                    if (v315)
                    {
                        v336 = true;
                    }
                    else
                    {
                        const bool v316 = (state.m_logic.m_fst.m_operations[1].m_inputs[1] == v205);
                        bool v317;
                        if (v316)
                        {
                            v317 = true;
                        }
                        else
                        {
                            v317 = false;
                        }

                        const bool v318 = !v317;
                        bool v335;
                        if (v318)
                        {
                            v335 = true;
                        }
                        else
                        {
                            const bool v319 = (state.m_logic.m_fst.m_operations[1].m_inputs[2] == v206);
                            bool v320;
                            if (v319)
                            {
                                v320 = true;
                            }
                            else
                            {
                                v320 = false;
                            }

                            const bool v321 = !v320;
                            bool v334;
                            if (v321)
                            {
                                v334 = true;
                            }
                            else
                            {
                                const bool v322 = (state.m_logic.m_fst.m_operations[1].m_inputs[3] == v207);
                                bool v323;
                                if (v322)
                                {
                                    v323 = true;
                                }
                                else
                                {
                                    v323 = false;
                                }

                                const bool v324 = !v323;
                                bool v333;
                                if (v324)
                                {
                                    v333 = true;
                                }
                                else
                                {
                                    const bool v325 = (state.m_logic.m_fst.m_operations[1].m_inputs[4] == v208);
                                    bool v326;
                                    if (v325)
                                    {
                                        v326 = true;
                                    }
                                    else
                                    {
                                        v326 = false;
                                    }

                                    const bool v327 = !v326;
                                    bool v332;
                                    if (v327)
                                    {
                                        v332 = true;
                                    }
                                    else
                                    {
                                        const bool v328 = (state.m_logic.m_fst.m_operations[1].m_inputs[5] == v209);
                                        bool v329;
                                        if (v328)
                                        {
                                            v329 = true;
                                        }
                                        else
                                        {
                                            v329 = false;
                                        }

                                        const bool v330 = !v329;
                                        bool v331;
                                        if (v330)
                                        {
                                            v331 = true;
                                        }
                                        else
                                        {
                                            v331 = false;
                                        }

                                        v332 = v331;
                                    }

                                    v333 = v332;
                                }

                                v334 = v333;
                            }

                            v335 = v334;
                        }

                        v336 = v335;
                    }

                    v337 = v336;
                }

                bool v366;
                if (v337)
                {
                    v366 = true;
                }
                else
                {
                    const bool v338 = (((((state.m_logic.m_fst.m_operations[1].m_rhs) >> 0) & 1u) != 0) == ((((v210) >> 0) & 1u) != 0));
                    bool v339;
                    if (v338)
                    {
                        v339 = true;
                    }
                    else
                    {
                        v339 = false;
                    }

                    const bool v340 = !v339;
                    bool v365;
                    if (v340)
                    {
                        v365 = true;
                    }
                    else
                    {
                        const bool v341 = (((((state.m_logic.m_fst.m_operations[1].m_rhs) >> 1) & 1u) != 0) == ((((v210) >> 1) & 1u) != 0));
                        bool v342;
                        if (v341)
                        {
                            v342 = true;
                        }
                        else
                        {
                            v342 = false;
                        }

                        const bool v343 = !v342;
                        bool v364;
                        if (v343)
                        {
                            v364 = true;
                        }
                        else
                        {
                            const bool v344 = (((((state.m_logic.m_fst.m_operations[1].m_rhs) >> 2) & 1u) != 0) == ((((v210) >> 2) & 1u) != 0));
                            bool v345;
                            if (v344)
                            {
                                v345 = true;
                            }
                            else
                            {
                                v345 = false;
                            }

                            const bool v346 = !v345;
                            bool v363;
                            if (v346)
                            {
                                v363 = true;
                            }
                            else
                            {
                                const bool v347 = (((((state.m_logic.m_fst.m_operations[1].m_rhs) >> 3) & 1u) != 0) == ((((v210) >> 3) & 1u) != 0));
                                bool v348;
                                if (v347)
                                {
                                    v348 = true;
                                }
                                else
                                {
                                    v348 = false;
                                }

                                const bool v349 = !v348;
                                bool v362;
                                if (v349)
                                {
                                    v362 = true;
                                }
                                else
                                {
                                    const bool v350 = (((((state.m_logic.m_fst.m_operations[1].m_rhs) >> 4) & 1u) != 0) == ((((v210) >> 4) & 1u) != 0));
                                    bool v351;
                                    if (v350)
                                    {
                                        v351 = true;
                                    }
                                    else
                                    {
                                        v351 = false;
                                    }

                                    const bool v352 = !v351;
                                    bool v361;
                                    if (v352)
                                    {
                                        v361 = true;
                                    }
                                    else
                                    {
                                        const bool v353 = (((((state.m_logic.m_fst.m_operations[1].m_rhs) >> 5) & 1u) != 0) == ((((v210) >> 5) & 1u) != 0));
                                        bool v354;
                                        if (v353)
                                        {
                                            v354 = true;
                                        }
                                        else
                                        {
                                            v354 = false;
                                        }

                                        const bool v355 = !v354;
                                        bool v360;
                                        if (v355)
                                        {
                                            v360 = true;
                                        }
                                        else
                                        {
                                            const bool v356 = (((((state.m_logic.m_fst.m_operations[1].m_rhs) >> 6) & 1u) != 0) == ((((v210) >> 6) & 1u) != 0));
                                            bool v357;
                                            if (v356)
                                            {
                                                v357 = true;
                                            }
                                            else
                                            {
                                                v357 = false;
                                            }

                                            const bool v358 = !v357;
                                            bool v359;
                                            if (v358)
                                            {
                                                v359 = true;
                                            }
                                            else
                                            {
                                                v359 = false;
                                            }

                                            v360 = v359;
                                        }

                                        v361 = v360;
                                    }

                                    v362 = v361;
                                }

                                v363 = v362;
                            }

                            v364 = v363;
                        }

                        v365 = v364;
                    }

                    v366 = v365;
                }

                bool v599;
                if (v366)
                {
                    v599 = true;
                }
                else
                {
                    const bool v367 = (state.m_logic.m_fst.m_operations[2].m_target == v219);
                    bool v368;
                    if (v367)
                    {
                        v368 = true;
                    }
                    else
                    {
                        v368 = false;
                    }

                    const bool v369 = !v368;
                    bool v394;
                    if (v369)
                    {
                        v394 = true;
                    }
                    else
                    {
                        const bool v370 = (state.m_logic.m_fst.m_operations[2].m_inputs[0] == v212);
                        bool v371;
                        if (v370)
                        {
                            v371 = true;
                        }
                        else
                        {
                            v371 = false;
                        }

                        const bool v372 = !v371;
                        bool v393;
                        if (v372)
                        {
                            v393 = true;
                        }
                        else
                        {
                            const bool v373 = (state.m_logic.m_fst.m_operations[2].m_inputs[1] == v213);
                            bool v374;
                            if (v373)
                            {
                                v374 = true;
                            }
                            else
                            {
                                v374 = false;
                            }

                            const bool v375 = !v374;
                            bool v392;
                            if (v375)
                            {
                                v392 = true;
                            }
                            else
                            {
                                const bool v376 = (state.m_logic.m_fst.m_operations[2].m_inputs[2] == v214);
                                bool v377;
                                if (v376)
                                {
                                    v377 = true;
                                }
                                else
                                {
                                    v377 = false;
                                }

                                const bool v378 = !v377;
                                bool v391;
                                if (v378)
                                {
                                    v391 = true;
                                }
                                else
                                {
                                    const bool v379 = (state.m_logic.m_fst.m_operations[2].m_inputs[3] == v215);
                                    bool v380;
                                    if (v379)
                                    {
                                        v380 = true;
                                    }
                                    else
                                    {
                                        v380 = false;
                                    }

                                    const bool v381 = !v380;
                                    bool v390;
                                    if (v381)
                                    {
                                        v390 = true;
                                    }
                                    else
                                    {
                                        const bool v382 = (state.m_logic.m_fst.m_operations[2].m_inputs[4] == v216);
                                        bool v383;
                                        if (v382)
                                        {
                                            v383 = true;
                                        }
                                        else
                                        {
                                            v383 = false;
                                        }

                                        const bool v384 = !v383;
                                        bool v389;
                                        if (v384)
                                        {
                                            v389 = true;
                                        }
                                        else
                                        {
                                            const bool v385 = (state.m_logic.m_fst.m_operations[2].m_inputs[5] == v217);
                                            bool v386;
                                            if (v385)
                                            {
                                                v386 = true;
                                            }
                                            else
                                            {
                                                v386 = false;
                                            }

                                            const bool v387 = !v386;
                                            bool v388;
                                            if (v387)
                                            {
                                                v388 = true;
                                            }
                                            else
                                            {
                                                v388 = false;
                                            }

                                            v389 = v388;
                                        }

                                        v390 = v389;
                                    }

                                    v391 = v390;
                                }

                                v392 = v391;
                            }

                            v393 = v392;
                        }

                        v394 = v393;
                    }

                    bool v423;
                    if (v394)
                    {
                        v423 = true;
                    }
                    else
                    {
                        const bool v395 = (((((state.m_logic.m_fst.m_operations[2].m_rhs) >> 0) & 1u) != 0) == ((((v218) >> 0) & 1u) != 0));
                        bool v396;
                        if (v395)
                        {
                            v396 = true;
                        }
                        else
                        {
                            v396 = false;
                        }

                        const bool v397 = !v396;
                        bool v422;
                        if (v397)
                        {
                            v422 = true;
                        }
                        else
                        {
                            const bool v398 = (((((state.m_logic.m_fst.m_operations[2].m_rhs) >> 1) & 1u) != 0) == ((((v218) >> 1) & 1u) != 0));
                            bool v399;
                            if (v398)
                            {
                                v399 = true;
                            }
                            else
                            {
                                v399 = false;
                            }

                            const bool v400 = !v399;
                            bool v421;
                            if (v400)
                            {
                                v421 = true;
                            }
                            else
                            {
                                const bool v401 = (((((state.m_logic.m_fst.m_operations[2].m_rhs) >> 2) & 1u) != 0) == ((((v218) >> 2) & 1u) != 0));
                                bool v402;
                                if (v401)
                                {
                                    v402 = true;
                                }
                                else
                                {
                                    v402 = false;
                                }

                                const bool v403 = !v402;
                                bool v420;
                                if (v403)
                                {
                                    v420 = true;
                                }
                                else
                                {
                                    const bool v404 = (((((state.m_logic.m_fst.m_operations[2].m_rhs) >> 3) & 1u) != 0) == ((((v218) >> 3) & 1u) != 0));
                                    bool v405;
                                    if (v404)
                                    {
                                        v405 = true;
                                    }
                                    else
                                    {
                                        v405 = false;
                                    }

                                    const bool v406 = !v405;
                                    bool v419;
                                    if (v406)
                                    {
                                        v419 = true;
                                    }
                                    else
                                    {
                                        const bool v407 = (((((state.m_logic.m_fst.m_operations[2].m_rhs) >> 4) & 1u) != 0) == ((((v218) >> 4) & 1u) != 0));
                                        bool v408;
                                        if (v407)
                                        {
                                            v408 = true;
                                        }
                                        else
                                        {
                                            v408 = false;
                                        }

                                        const bool v409 = !v408;
                                        bool v418;
                                        if (v409)
                                        {
                                            v418 = true;
                                        }
                                        else
                                        {
                                            const bool v410 = (((((state.m_logic.m_fst.m_operations[2].m_rhs) >> 5) & 1u) != 0) == ((((v218) >> 5) & 1u) != 0));
                                            bool v411;
                                            if (v410)
                                            {
                                                v411 = true;
                                            }
                                            else
                                            {
                                                v411 = false;
                                            }

                                            const bool v412 = !v411;
                                            bool v417;
                                            if (v412)
                                            {
                                                v417 = true;
                                            }
                                            else
                                            {
                                                const bool v413 = (((((state.m_logic.m_fst.m_operations[2].m_rhs) >> 6) & 1u) != 0) == ((((v218) >> 6) & 1u) != 0));
                                                bool v414;
                                                if (v413)
                                                {
                                                    v414 = true;
                                                }
                                                else
                                                {
                                                    v414 = false;
                                                }

                                                const bool v415 = !v414;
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

                                            v418 = v417;
                                        }

                                        v419 = v418;
                                    }

                                    v420 = v419;
                                }

                                v421 = v420;
                            }

                            v422 = v421;
                        }

                        v423 = v422;
                    }

                    bool v598;
                    if (v423)
                    {
                        v598 = true;
                    }
                    else
                    {
                        const bool v424 = (state.m_logic.m_fst.m_operations[3].m_target == v227);
                        bool v425;
                        if (v424)
                        {
                            v425 = true;
                        }
                        else
                        {
                            v425 = false;
                        }

                        const bool v426 = !v425;
                        bool v451;
                        if (v426)
                        {
                            v451 = true;
                        }
                        else
                        {
                            const bool v427 = (state.m_logic.m_fst.m_operations[3].m_inputs[0] == v220);
                            bool v428;
                            if (v427)
                            {
                                v428 = true;
                            }
                            else
                            {
                                v428 = false;
                            }

                            const bool v429 = !v428;
                            bool v450;
                            if (v429)
                            {
                                v450 = true;
                            }
                            else
                            {
                                const bool v430 = (state.m_logic.m_fst.m_operations[3].m_inputs[1] == v221);
                                bool v431;
                                if (v430)
                                {
                                    v431 = true;
                                }
                                else
                                {
                                    v431 = false;
                                }

                                const bool v432 = !v431;
                                bool v449;
                                if (v432)
                                {
                                    v449 = true;
                                }
                                else
                                {
                                    const bool v433 = (state.m_logic.m_fst.m_operations[3].m_inputs[2] == v222);
                                    bool v434;
                                    if (v433)
                                    {
                                        v434 = true;
                                    }
                                    else
                                    {
                                        v434 = false;
                                    }

                                    const bool v435 = !v434;
                                    bool v448;
                                    if (v435)
                                    {
                                        v448 = true;
                                    }
                                    else
                                    {
                                        const bool v436 = (state.m_logic.m_fst.m_operations[3].m_inputs[3] == v223);
                                        bool v437;
                                        if (v436)
                                        {
                                            v437 = true;
                                        }
                                        else
                                        {
                                            v437 = false;
                                        }

                                        const bool v438 = !v437;
                                        bool v447;
                                        if (v438)
                                        {
                                            v447 = true;
                                        }
                                        else
                                        {
                                            const bool v439 = (state.m_logic.m_fst.m_operations[3].m_inputs[4] == v224);
                                            bool v440;
                                            if (v439)
                                            {
                                                v440 = true;
                                            }
                                            else
                                            {
                                                v440 = false;
                                            }

                                            const bool v441 = !v440;
                                            bool v446;
                                            if (v441)
                                            {
                                                v446 = true;
                                            }
                                            else
                                            {
                                                const bool v442 = (state.m_logic.m_fst.m_operations[3].m_inputs[5] == v225);
                                                bool v443;
                                                if (v442)
                                                {
                                                    v443 = true;
                                                }
                                                else
                                                {
                                                    v443 = false;
                                                }

                                                const bool v444 = !v443;
                                                bool v445;
                                                if (v444)
                                                {
                                                    v445 = true;
                                                }
                                                else
                                                {
                                                    v445 = false;
                                                }

                                                v446 = v445;
                                            }

                                            v447 = v446;
                                        }

                                        v448 = v447;
                                    }

                                    v449 = v448;
                                }

                                v450 = v449;
                            }

                            v451 = v450;
                        }

                        bool v480;
                        if (v451)
                        {
                            v480 = true;
                        }
                        else
                        {
                            const bool v452 = (((((state.m_logic.m_fst.m_operations[3].m_rhs) >> 0) & 1u) != 0) == ((((v226) >> 0) & 1u) != 0));
                            bool v453;
                            if (v452)
                            {
                                v453 = true;
                            }
                            else
                            {
                                v453 = false;
                            }

                            const bool v454 = !v453;
                            bool v479;
                            if (v454)
                            {
                                v479 = true;
                            }
                            else
                            {
                                const bool v455 = (((((state.m_logic.m_fst.m_operations[3].m_rhs) >> 1) & 1u) != 0) == ((((v226) >> 1) & 1u) != 0));
                                bool v456;
                                if (v455)
                                {
                                    v456 = true;
                                }
                                else
                                {
                                    v456 = false;
                                }

                                const bool v457 = !v456;
                                bool v478;
                                if (v457)
                                {
                                    v478 = true;
                                }
                                else
                                {
                                    const bool v458 = (((((state.m_logic.m_fst.m_operations[3].m_rhs) >> 2) & 1u) != 0) == ((((v226) >> 2) & 1u) != 0));
                                    bool v459;
                                    if (v458)
                                    {
                                        v459 = true;
                                    }
                                    else
                                    {
                                        v459 = false;
                                    }

                                    const bool v460 = !v459;
                                    bool v477;
                                    if (v460)
                                    {
                                        v477 = true;
                                    }
                                    else
                                    {
                                        const bool v461 = (((((state.m_logic.m_fst.m_operations[3].m_rhs) >> 3) & 1u) != 0) == ((((v226) >> 3) & 1u) != 0));
                                        bool v462;
                                        if (v461)
                                        {
                                            v462 = true;
                                        }
                                        else
                                        {
                                            v462 = false;
                                        }

                                        const bool v463 = !v462;
                                        bool v476;
                                        if (v463)
                                        {
                                            v476 = true;
                                        }
                                        else
                                        {
                                            const bool v464 = (((((state.m_logic.m_fst.m_operations[3].m_rhs) >> 4) & 1u) != 0) == ((((v226) >> 4) & 1u) != 0));
                                            bool v465;
                                            if (v464)
                                            {
                                                v465 = true;
                                            }
                                            else
                                            {
                                                v465 = false;
                                            }

                                            const bool v466 = !v465;
                                            bool v475;
                                            if (v466)
                                            {
                                                v475 = true;
                                            }
                                            else
                                            {
                                                const bool v467 = (((((state.m_logic.m_fst.m_operations[3].m_rhs) >> 5) & 1u) != 0) == ((((v226) >> 5) & 1u) != 0));
                                                bool v468;
                                                if (v467)
                                                {
                                                    v468 = true;
                                                }
                                                else
                                                {
                                                    v468 = false;
                                                }

                                                const bool v469 = !v468;
                                                bool v474;
                                                if (v469)
                                                {
                                                    v474 = true;
                                                }
                                                else
                                                {
                                                    const bool v470 = (((((state.m_logic.m_fst.m_operations[3].m_rhs) >> 6) & 1u) != 0) == ((((v226) >> 6) & 1u) != 0));
                                                    bool v471;
                                                    if (v470)
                                                    {
                                                        v471 = true;
                                                    }
                                                    else
                                                    {
                                                        v471 = false;
                                                    }

                                                    const bool v472 = !v471;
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

                                                v475 = v474;
                                            }

                                            v476 = v475;
                                        }

                                        v477 = v476;
                                    }

                                    v478 = v477;
                                }

                                v479 = v478;
                            }

                            v480 = v479;
                        }

                        bool v597;
                        if (v480)
                        {
                            v597 = true;
                        }
                        else
                        {
                            const bool v481 = (state.m_logic.m_fst.m_operations[4].m_target == v235);
                            bool v482;
                            if (v481)
                            {
                                v482 = true;
                            }
                            else
                            {
                                v482 = false;
                            }

                            const bool v483 = !v482;
                            bool v508;
                            if (v483)
                            {
                                v508 = true;
                            }
                            else
                            {
                                const bool v484 = (state.m_logic.m_fst.m_operations[4].m_inputs[0] == v228);
                                bool v485;
                                if (v484)
                                {
                                    v485 = true;
                                }
                                else
                                {
                                    v485 = false;
                                }

                                const bool v486 = !v485;
                                bool v507;
                                if (v486)
                                {
                                    v507 = true;
                                }
                                else
                                {
                                    const bool v487 = (state.m_logic.m_fst.m_operations[4].m_inputs[1] == v229);
                                    bool v488;
                                    if (v487)
                                    {
                                        v488 = true;
                                    }
                                    else
                                    {
                                        v488 = false;
                                    }

                                    const bool v489 = !v488;
                                    bool v506;
                                    if (v489)
                                    {
                                        v506 = true;
                                    }
                                    else
                                    {
                                        const bool v490 = (state.m_logic.m_fst.m_operations[4].m_inputs[2] == v230);
                                        bool v491;
                                        if (v490)
                                        {
                                            v491 = true;
                                        }
                                        else
                                        {
                                            v491 = false;
                                        }

                                        const bool v492 = !v491;
                                        bool v505;
                                        if (v492)
                                        {
                                            v505 = true;
                                        }
                                        else
                                        {
                                            const bool v493 = (state.m_logic.m_fst.m_operations[4].m_inputs[3] == v231);
                                            bool v494;
                                            if (v493)
                                            {
                                                v494 = true;
                                            }
                                            else
                                            {
                                                v494 = false;
                                            }

                                            const bool v495 = !v494;
                                            bool v504;
                                            if (v495)
                                            {
                                                v504 = true;
                                            }
                                            else
                                            {
                                                const bool v496 = (state.m_logic.m_fst.m_operations[4].m_inputs[4] == v232);
                                                bool v497;
                                                if (v496)
                                                {
                                                    v497 = true;
                                                }
                                                else
                                                {
                                                    v497 = false;
                                                }

                                                const bool v498 = !v497;
                                                bool v503;
                                                if (v498)
                                                {
                                                    v503 = true;
                                                }
                                                else
                                                {
                                                    const bool v499 = (state.m_logic.m_fst.m_operations[4].m_inputs[5] == v233);
                                                    bool v500;
                                                    if (v499)
                                                    {
                                                        v500 = true;
                                                    }
                                                    else
                                                    {
                                                        v500 = false;
                                                    }

                                                    const bool v501 = !v500;
                                                    bool v502;
                                                    if (v501)
                                                    {
                                                        v502 = true;
                                                    }
                                                    else
                                                    {
                                                        v502 = false;
                                                    }

                                                    v503 = v502;
                                                }

                                                v504 = v503;
                                            }

                                            v505 = v504;
                                        }

                                        v506 = v505;
                                    }

                                    v507 = v506;
                                }

                                v508 = v507;
                            }

                            bool v537;
                            if (v508)
                            {
                                v537 = true;
                            }
                            else
                            {
                                const bool v509 = (((((state.m_logic.m_fst.m_operations[4].m_rhs) >> 0) & 1u) != 0) == ((((v234) >> 0) & 1u) != 0));
                                bool v510;
                                if (v509)
                                {
                                    v510 = true;
                                }
                                else
                                {
                                    v510 = false;
                                }

                                const bool v511 = !v510;
                                bool v536;
                                if (v511)
                                {
                                    v536 = true;
                                }
                                else
                                {
                                    const bool v512 = (((((state.m_logic.m_fst.m_operations[4].m_rhs) >> 1) & 1u) != 0) == ((((v234) >> 1) & 1u) != 0));
                                    bool v513;
                                    if (v512)
                                    {
                                        v513 = true;
                                    }
                                    else
                                    {
                                        v513 = false;
                                    }

                                    const bool v514 = !v513;
                                    bool v535;
                                    if (v514)
                                    {
                                        v535 = true;
                                    }
                                    else
                                    {
                                        const bool v515 = (((((state.m_logic.m_fst.m_operations[4].m_rhs) >> 2) & 1u) != 0) == ((((v234) >> 2) & 1u) != 0));
                                        bool v516;
                                        if (v515)
                                        {
                                            v516 = true;
                                        }
                                        else
                                        {
                                            v516 = false;
                                        }

                                        const bool v517 = !v516;
                                        bool v534;
                                        if (v517)
                                        {
                                            v534 = true;
                                        }
                                        else
                                        {
                                            const bool v518 = (((((state.m_logic.m_fst.m_operations[4].m_rhs) >> 3) & 1u) != 0) == ((((v234) >> 3) & 1u) != 0));
                                            bool v519;
                                            if (v518)
                                            {
                                                v519 = true;
                                            }
                                            else
                                            {
                                                v519 = false;
                                            }

                                            const bool v520 = !v519;
                                            bool v533;
                                            if (v520)
                                            {
                                                v533 = true;
                                            }
                                            else
                                            {
                                                const bool v521 = (((((state.m_logic.m_fst.m_operations[4].m_rhs) >> 4) & 1u) != 0) == ((((v234) >> 4) & 1u) != 0));
                                                bool v522;
                                                if (v521)
                                                {
                                                    v522 = true;
                                                }
                                                else
                                                {
                                                    v522 = false;
                                                }

                                                const bool v523 = !v522;
                                                bool v532;
                                                if (v523)
                                                {
                                                    v532 = true;
                                                }
                                                else
                                                {
                                                    const bool v524 = (((((state.m_logic.m_fst.m_operations[4].m_rhs) >> 5) & 1u) != 0) == ((((v234) >> 5) & 1u) != 0));
                                                    bool v525;
                                                    if (v524)
                                                    {
                                                        v525 = true;
                                                    }
                                                    else
                                                    {
                                                        v525 = false;
                                                    }

                                                    const bool v526 = !v525;
                                                    bool v531;
                                                    if (v526)
                                                    {
                                                        v531 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v527 = (((((state.m_logic.m_fst.m_operations[4].m_rhs) >> 6) & 1u) != 0) == ((((v234) >> 6) & 1u) != 0));
                                                        bool v528;
                                                        if (v527)
                                                        {
                                                            v528 = true;
                                                        }
                                                        else
                                                        {
                                                            v528 = false;
                                                        }

                                                        const bool v529 = !v528;
                                                        bool v530;
                                                        if (v529)
                                                        {
                                                            v530 = true;
                                                        }
                                                        else
                                                        {
                                                            v530 = false;
                                                        }

                                                        v531 = v530;
                                                    }

                                                    v532 = v531;
                                                }

                                                v533 = v532;
                                            }

                                            v534 = v533;
                                        }

                                        v535 = v534;
                                    }

                                    v536 = v535;
                                }

                                v537 = v536;
                            }

                            bool v596;
                            if (v537)
                            {
                                v596 = true;
                            }
                            else
                            {
                                const bool v538 = (state.m_logic.m_fst.m_operations[5].m_target == v243);
                                bool v539;
                                if (v538)
                                {
                                    v539 = true;
                                }
                                else
                                {
                                    v539 = false;
                                }

                                const bool v540 = !v539;
                                bool v565;
                                if (v540)
                                {
                                    v565 = true;
                                }
                                else
                                {
                                    const bool v541 = (state.m_logic.m_fst.m_operations[5].m_inputs[0] == v236);
                                    bool v542;
                                    if (v541)
                                    {
                                        v542 = true;
                                    }
                                    else
                                    {
                                        v542 = false;
                                    }

                                    const bool v543 = !v542;
                                    bool v564;
                                    if (v543)
                                    {
                                        v564 = true;
                                    }
                                    else
                                    {
                                        const bool v544 = (state.m_logic.m_fst.m_operations[5].m_inputs[1] == v237);
                                        bool v545;
                                        if (v544)
                                        {
                                            v545 = true;
                                        }
                                        else
                                        {
                                            v545 = false;
                                        }

                                        const bool v546 = !v545;
                                        bool v563;
                                        if (v546)
                                        {
                                            v563 = true;
                                        }
                                        else
                                        {
                                            const bool v547 = (state.m_logic.m_fst.m_operations[5].m_inputs[2] == v238);
                                            bool v548;
                                            if (v547)
                                            {
                                                v548 = true;
                                            }
                                            else
                                            {
                                                v548 = false;
                                            }

                                            const bool v549 = !v548;
                                            bool v562;
                                            if (v549)
                                            {
                                                v562 = true;
                                            }
                                            else
                                            {
                                                const bool v550 = (state.m_logic.m_fst.m_operations[5].m_inputs[3] == v239);
                                                bool v551;
                                                if (v550)
                                                {
                                                    v551 = true;
                                                }
                                                else
                                                {
                                                    v551 = false;
                                                }

                                                const bool v552 = !v551;
                                                bool v561;
                                                if (v552)
                                                {
                                                    v561 = true;
                                                }
                                                else
                                                {
                                                    const bool v553 = (state.m_logic.m_fst.m_operations[5].m_inputs[4] == v240);
                                                    bool v554;
                                                    if (v553)
                                                    {
                                                        v554 = true;
                                                    }
                                                    else
                                                    {
                                                        v554 = false;
                                                    }

                                                    const bool v555 = !v554;
                                                    bool v560;
                                                    if (v555)
                                                    {
                                                        v560 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v556 = (state.m_logic.m_fst.m_operations[5].m_inputs[5] == v241);
                                                        bool v557;
                                                        if (v556)
                                                        {
                                                            v557 = true;
                                                        }
                                                        else
                                                        {
                                                            v557 = false;
                                                        }

                                                        const bool v558 = !v557;
                                                        bool v559;
                                                        if (v558)
                                                        {
                                                            v559 = true;
                                                        }
                                                        else
                                                        {
                                                            v559 = false;
                                                        }

                                                        v560 = v559;
                                                    }

                                                    v561 = v560;
                                                }

                                                v562 = v561;
                                            }

                                            v563 = v562;
                                        }

                                        v564 = v563;
                                    }

                                    v565 = v564;
                                }

                                bool v594;
                                if (v565)
                                {
                                    v594 = true;
                                }
                                else
                                {
                                    const bool v566 = (((((state.m_logic.m_fst.m_operations[5].m_rhs) >> 0) & 1u) != 0) == ((((v242) >> 0) & 1u) != 0));
                                    bool v567;
                                    if (v566)
                                    {
                                        v567 = true;
                                    }
                                    else
                                    {
                                        v567 = false;
                                    }

                                    const bool v568 = !v567;
                                    bool v593;
                                    if (v568)
                                    {
                                        v593 = true;
                                    }
                                    else
                                    {
                                        const bool v569 = (((((state.m_logic.m_fst.m_operations[5].m_rhs) >> 1) & 1u) != 0) == ((((v242) >> 1) & 1u) != 0));
                                        bool v570;
                                        if (v569)
                                        {
                                            v570 = true;
                                        }
                                        else
                                        {
                                            v570 = false;
                                        }

                                        const bool v571 = !v570;
                                        bool v592;
                                        if (v571)
                                        {
                                            v592 = true;
                                        }
                                        else
                                        {
                                            const bool v572 = (((((state.m_logic.m_fst.m_operations[5].m_rhs) >> 2) & 1u) != 0) == ((((v242) >> 2) & 1u) != 0));
                                            bool v573;
                                            if (v572)
                                            {
                                                v573 = true;
                                            }
                                            else
                                            {
                                                v573 = false;
                                            }

                                            const bool v574 = !v573;
                                            bool v591;
                                            if (v574)
                                            {
                                                v591 = true;
                                            }
                                            else
                                            {
                                                const bool v575 = (((((state.m_logic.m_fst.m_operations[5].m_rhs) >> 3) & 1u) != 0) == ((((v242) >> 3) & 1u) != 0));
                                                bool v576;
                                                if (v575)
                                                {
                                                    v576 = true;
                                                }
                                                else
                                                {
                                                    v576 = false;
                                                }

                                                const bool v577 = !v576;
                                                bool v590;
                                                if (v577)
                                                {
                                                    v590 = true;
                                                }
                                                else
                                                {
                                                    const bool v578 = (((((state.m_logic.m_fst.m_operations[5].m_rhs) >> 4) & 1u) != 0) == ((((v242) >> 4) & 1u) != 0));
                                                    bool v579;
                                                    if (v578)
                                                    {
                                                        v579 = true;
                                                    }
                                                    else
                                                    {
                                                        v579 = false;
                                                    }

                                                    const bool v580 = !v579;
                                                    bool v589;
                                                    if (v580)
                                                    {
                                                        v589 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v581 = (((((state.m_logic.m_fst.m_operations[5].m_rhs) >> 5) & 1u) != 0) == ((((v242) >> 5) & 1u) != 0));
                                                        bool v582;
                                                        if (v581)
                                                        {
                                                            v582 = true;
                                                        }
                                                        else
                                                        {
                                                            v582 = false;
                                                        }

                                                        const bool v583 = !v582;
                                                        bool v588;
                                                        if (v583)
                                                        {
                                                            v588 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v584 = (((((state.m_logic.m_fst.m_operations[5].m_rhs) >> 6) & 1u) != 0) == ((((v242) >> 6) & 1u) != 0));
                                                            bool v585;
                                                            if (v584)
                                                            {
                                                                v585 = true;
                                                            }
                                                            else
                                                            {
                                                                v585 = false;
                                                            }

                                                            const bool v586 = !v585;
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

                                                        v589 = v588;
                                                    }

                                                    v590 = v589;
                                                }

                                                v591 = v590;
                                            }

                                            v592 = v591;
                                        }

                                        v593 = v592;
                                    }

                                    v594 = v593;
                                }

                                bool v595;
                                if (v594)
                                {
                                    v595 = true;
                                }
                                else
                                {
                                    v595 = false;
                                }

                                v596 = v595;
                            }

                            v597 = v596;
                        }

                        v598 = v597;
                    }

                    v599 = v598;
                }

                v600 = v599;
            }

            const bool v601 = (state.m_logic.m_fst.m_intervals[0] == input.m_settings.m_matrix.m_intervals[0]);
            bool v602;
            if (v601)
            {
                v602 = true;
            }
            else
            {
                v602 = false;
            }

            const bool v603 = !v602;
            bool v612;
            if (v603)
            {
                v612 = true;
            }
            else
            {
                const bool v604 = (state.m_logic.m_fst.m_intervals[1] == input.m_settings.m_matrix.m_intervals[1]);
                bool v605;
                if (v604)
                {
                    v605 = true;
                }
                else
                {
                    v605 = false;
                }

                const bool v606 = !v605;
                bool v611;
                if (v606)
                {
                    v611 = true;
                }
                else
                {
                    const bool v607 = (state.m_logic.m_fst.m_intervals[2] == input.m_settings.m_matrix.m_intervals[2]);
                    bool v608;
                    if (v607)
                    {
                        v608 = true;
                    }
                    else
                    {
                        v608 = false;
                    }

                    const bool v609 = !v608;
                    bool v610;
                    if (v609)
                    {
                        v610 = true;
                    }
                    else
                    {
                        v610 = false;
                    }

                    v611 = v610;
                }

                v612 = v611;
            }

            bool v613;
            if (v600)
            {
                v613 = true;
            }
            else
            {
                v613 = v612;
            }

            const unsigned v614 = input.m_settings.m_matrix.m_intervals[0];
            const unsigned v615 = input.m_settings.m_matrix.m_intervals[1];
            const unsigned v616 = input.m_settings.m_matrix.m_intervals[2];
            const unsigned v617 = input.m_settings.m_matrix.m_intervals[0];
            const unsigned v618 = input.m_settings.m_matrix.m_intervals[1];
            const unsigned v619 = input.m_settings.m_matrix.m_intervals[2];
            const size_t v620 = (static_cast<size_t>(0) / static_cast<size_t>(3));
            std::array<std::tuple<unsigned char, unsigned, unsigned>, 3> v621;
            std::get<0>(v621[0]) = v244;
            std::get<1>(v621[0]) = v245;
            std::get<2>(v621[0]) = v246;
            std::get<0>(v621[1]) = v247;
            std::get<1>(v621[1]) = v248;
            std::get<2>(v621[1]) = v249;
            std::get<0>(v621[2]) = v250;
            std::get<1>(v621[2]) = v251;
            std::get<2>(v621[2]) = v252;
            const size_t v622 = (static_cast<size_t>(1) / static_cast<size_t>(3));
            std::array<std::tuple<unsigned char, unsigned, unsigned>, 3> v623;
            std::get<0>(v623[0]) = v244;
            std::get<1>(v623[0]) = v245;
            std::get<2>(v623[0]) = v246;
            std::get<0>(v623[1]) = v247;
            std::get<1>(v623[1]) = v248;
            std::get<2>(v623[1]) = v249;
            std::get<0>(v623[2]) = v250;
            std::get<1>(v623[2]) = v251;
            std::get<2>(v623[2]) = v252;
            const size_t v624 = (static_cast<size_t>(2) / static_cast<size_t>(3));
            std::array<std::tuple<unsigned char, unsigned, unsigned>, 3> v625;
            std::get<0>(v625[0]) = v244;
            std::get<1>(v625[0]) = v245;
            std::get<2>(v625[0]) = v246;
            std::get<0>(v625[1]) = v247;
            std::get<1>(v625[1]) = v248;
            std::get<2>(v625[1]) = v249;
            std::get<0>(v625[2]) = v250;
            std::get<1>(v625[2]) = v251;
            std::get<2>(v625[2]) = v252;
            const size_t v626 = (static_cast<size_t>(3) / static_cast<size_t>(3));
            std::array<std::tuple<unsigned char, unsigned, unsigned>, 3> v627;
            std::get<0>(v627[0]) = v244;
            std::get<1>(v627[0]) = v245;
            std::get<2>(v627[0]) = v246;
            std::get<0>(v627[1]) = v247;
            std::get<1>(v627[1]) = v248;
            std::get<2>(v627[1]) = v249;
            std::get<0>(v627[2]) = v250;
            std::get<1>(v627[2]) = v251;
            std::get<2>(v627[2]) = v252;
            const size_t v628 = (static_cast<size_t>(4) / static_cast<size_t>(3));
            std::array<std::tuple<unsigned char, unsigned, unsigned>, 3> v629;
            std::get<0>(v629[0]) = v244;
            std::get<1>(v629[0]) = v245;
            std::get<2>(v629[0]) = v246;
            std::get<0>(v629[1]) = v247;
            std::get<1>(v629[1]) = v248;
            std::get<2>(v629[1]) = v249;
            std::get<0>(v629[2]) = v250;
            std::get<1>(v629[2]) = v251;
            std::get<2>(v629[2]) = v252;
            const size_t v630 = (static_cast<size_t>(5) / static_cast<size_t>(3));
            std::array<std::tuple<unsigned char, unsigned, unsigned>, 3> v631;
            std::get<0>(v631[0]) = v244;
            std::get<1>(v631[0]) = v245;
            std::get<2>(v631[0]) = v246;
            std::get<0>(v631[1]) = v247;
            std::get<1>(v631[1]) = v248;
            std::get<2>(v631[1]) = v249;
            std::get<0>(v631[2]) = v250;
            std::get<1>(v631[2]) = v251;
            std::get<2>(v631[2]) = v252;
            const size_t v632 = (static_cast<size_t>(6) / static_cast<size_t>(3));
            std::array<std::tuple<unsigned char, unsigned, unsigned>, 3> v633;
            std::get<0>(v633[0]) = v244;
            std::get<1>(v633[0]) = v245;
            std::get<2>(v633[0]) = v246;
            std::get<0>(v633[1]) = v247;
            std::get<1>(v633[1]) = v248;
            std::get<2>(v633[1]) = v249;
            std::get<0>(v633[2]) = v250;
            std::get<1>(v633[2]) = v251;
            std::get<2>(v633[2]) = v252;
            const size_t v634 = (static_cast<size_t>(7) / static_cast<size_t>(3));
            std::array<std::tuple<unsigned char, unsigned, unsigned>, 3> v635;
            std::get<0>(v635[0]) = v244;
            std::get<1>(v635[0]) = v245;
            std::get<2>(v635[0]) = v246;
            std::get<0>(v635[1]) = v247;
            std::get<1>(v635[1]) = v248;
            std::get<2>(v635[1]) = v249;
            std::get<0>(v635[2]) = v250;
            std::get<1>(v635[2]) = v251;
            std::get<2>(v635[2]) = v252;
            const size_t v636 = (static_cast<size_t>(8) / static_cast<size_t>(3));
            std::array<std::tuple<unsigned char, unsigned, unsigned>, 3> v637;
            std::get<0>(v637[0]) = v244;
            std::get<1>(v637[0]) = v245;
            std::get<2>(v637[0]) = v246;
            std::get<0>(v637[1]) = v247;
            std::get<1>(v637[1]) = v248;
            std::get<2>(v637[1]) = v249;
            std::get<0>(v637[2]) = v250;
            std::get<1>(v637[2]) = v251;
            std::get<2>(v637[2]) = v252;
            const unsigned char v638 = std::get<0>(v621[v620]);
            const unsigned v639 = std::get<1>(v621[v620]);
            const unsigned v640 = std::get<2>(v621[v620]);
            const unsigned char v641 = std::get<0>(v623[v622]);
            const unsigned v642 = std::get<1>(v623[v622]);
            const unsigned v643 = std::get<2>(v623[v622]);
            const unsigned char v644 = std::get<0>(v625[v624]);
            const unsigned v645 = std::get<1>(v625[v624]);
            const unsigned v646 = std::get<2>(v625[v624]);
            const unsigned char v647 = std::get<0>(v627[v626]);
            const unsigned v648 = std::get<1>(v627[v626]);
            const unsigned v649 = std::get<2>(v627[v626]);
            const unsigned char v650 = std::get<0>(v629[v628]);
            const unsigned v651 = std::get<1>(v629[v628]);
            const unsigned v652 = std::get<2>(v629[v628]);
            const unsigned char v653 = std::get<0>(v631[v630]);
            const unsigned v654 = std::get<1>(v631[v630]);
            const unsigned v655 = std::get<2>(v631[v630]);
            const unsigned char v656 = std::get<0>(v633[v632]);
            const unsigned v657 = std::get<1>(v633[v632]);
            const unsigned v658 = std::get<2>(v633[v632]);
            const unsigned char v659 = std::get<0>(v635[v634]);
            const unsigned v660 = std::get<1>(v635[v634]);
            const unsigned v661 = std::get<2>(v635[v634]);
            const unsigned char v662 = std::get<0>(v637[v636]);
            const unsigned v663 = std::get<1>(v637[v636]);
            const unsigned v664 = std::get<2>(v637[v636]);
            state.m_logic.m_snd.m_chooser[0].m_lens = v638;
            state.m_logic.m_snd.m_chooser[0].m_baseStrategy = v639;
            state.m_logic.m_snd.m_chooser[0].m_strategy = v640;
            state.m_logic.m_snd.m_chooser[1].m_lens = v641;
            state.m_logic.m_snd.m_chooser[1].m_baseStrategy = v642;
            state.m_logic.m_snd.m_chooser[1].m_strategy = v643;
            state.m_logic.m_snd.m_chooser[2].m_lens = v644;
            state.m_logic.m_snd.m_chooser[2].m_baseStrategy = v645;
            state.m_logic.m_snd.m_chooser[2].m_strategy = v646;
            state.m_logic.m_snd.m_chooser[3].m_lens = v647;
            state.m_logic.m_snd.m_chooser[3].m_baseStrategy = v648;
            state.m_logic.m_snd.m_chooser[3].m_strategy = v649;
            state.m_logic.m_snd.m_chooser[4].m_lens = v650;
            state.m_logic.m_snd.m_chooser[4].m_baseStrategy = v651;
            state.m_logic.m_snd.m_chooser[4].m_strategy = v652;
            state.m_logic.m_snd.m_chooser[5].m_lens = v653;
            state.m_logic.m_snd.m_chooser[5].m_baseStrategy = v654;
            state.m_logic.m_snd.m_chooser[5].m_strategy = v655;
            state.m_logic.m_snd.m_chooser[6].m_lens = v656;
            state.m_logic.m_snd.m_chooser[6].m_baseStrategy = v657;
            state.m_logic.m_snd.m_chooser[6].m_strategy = v658;
            state.m_logic.m_snd.m_chooser[7].m_lens = v659;
            state.m_logic.m_snd.m_chooser[7].m_baseStrategy = v660;
            state.m_logic.m_snd.m_chooser[7].m_strategy = v661;
            state.m_logic.m_snd.m_chooser[8].m_lens = v662;
            state.m_logic.m_snd.m_chooser[8].m_baseStrategy = v663;
            state.m_logic.m_snd.m_chooser[8].m_strategy = v664;
            state.m_logic.m_fst.m_operations[0].m_inputs[0] = v196;
            state.m_logic.m_fst.m_operations[0].m_inputs[1] = v197;
            state.m_logic.m_fst.m_operations[0].m_inputs[2] = v198;
            state.m_logic.m_fst.m_operations[0].m_inputs[3] = v199;
            state.m_logic.m_fst.m_operations[0].m_inputs[4] = v200;
            state.m_logic.m_fst.m_operations[0].m_inputs[5] = v201;
            state.m_logic.m_fst.m_operations[0].m_rhs = v202;
            state.m_logic.m_fst.m_operations[0].m_target = v203;
            state.m_logic.m_fst.m_operations[1].m_inputs[0] = v204;
            state.m_logic.m_fst.m_operations[1].m_inputs[1] = v205;
            state.m_logic.m_fst.m_operations[1].m_inputs[2] = v206;
            state.m_logic.m_fst.m_operations[1].m_inputs[3] = v207;
            state.m_logic.m_fst.m_operations[1].m_inputs[4] = v208;
            state.m_logic.m_fst.m_operations[1].m_inputs[5] = v209;
            state.m_logic.m_fst.m_operations[1].m_rhs = v210;
            state.m_logic.m_fst.m_operations[1].m_target = v211;
            state.m_logic.m_fst.m_operations[2].m_inputs[0] = v212;
            state.m_logic.m_fst.m_operations[2].m_inputs[1] = v213;
            state.m_logic.m_fst.m_operations[2].m_inputs[2] = v214;
            state.m_logic.m_fst.m_operations[2].m_inputs[3] = v215;
            state.m_logic.m_fst.m_operations[2].m_inputs[4] = v216;
            state.m_logic.m_fst.m_operations[2].m_inputs[5] = v217;
            state.m_logic.m_fst.m_operations[2].m_rhs = v218;
            state.m_logic.m_fst.m_operations[2].m_target = v219;
            state.m_logic.m_fst.m_operations[3].m_inputs[0] = v220;
            state.m_logic.m_fst.m_operations[3].m_inputs[1] = v221;
            state.m_logic.m_fst.m_operations[3].m_inputs[2] = v222;
            state.m_logic.m_fst.m_operations[3].m_inputs[3] = v223;
            state.m_logic.m_fst.m_operations[3].m_inputs[4] = v224;
            state.m_logic.m_fst.m_operations[3].m_inputs[5] = v225;
            state.m_logic.m_fst.m_operations[3].m_rhs = v226;
            state.m_logic.m_fst.m_operations[3].m_target = v227;
            state.m_logic.m_fst.m_operations[4].m_inputs[0] = v228;
            state.m_logic.m_fst.m_operations[4].m_inputs[1] = v229;
            state.m_logic.m_fst.m_operations[4].m_inputs[2] = v230;
            state.m_logic.m_fst.m_operations[4].m_inputs[3] = v231;
            state.m_logic.m_fst.m_operations[4].m_inputs[4] = v232;
            state.m_logic.m_fst.m_operations[4].m_inputs[5] = v233;
            state.m_logic.m_fst.m_operations[4].m_rhs = v234;
            state.m_logic.m_fst.m_operations[4].m_target = v235;
            state.m_logic.m_fst.m_operations[5].m_inputs[0] = v236;
            state.m_logic.m_fst.m_operations[5].m_inputs[1] = v237;
            state.m_logic.m_fst.m_operations[5].m_inputs[2] = v238;
            state.m_logic.m_fst.m_operations[5].m_inputs[3] = v239;
            state.m_logic.m_fst.m_operations[5].m_inputs[4] = v240;
            state.m_logic.m_fst.m_operations[5].m_inputs[5] = v241;
            state.m_logic.m_fst.m_operations[5].m_rhs = v242;
            state.m_logic.m_fst.m_operations[5].m_target = v243;
            state.m_logic.m_fst.m_intervals[0] = v617;
            state.m_logic.m_fst.m_intervals[1] = v618;
            state.m_logic.m_fst.m_intervals[2] = v619;
            state.m_logic.m_fst.m_laneChooser[0].m_lens = v244;
            state.m_logic.m_fst.m_laneChooser[0].m_baseStrategy = v245;
            state.m_logic.m_fst.m_laneChooser[0].m_strategy = v246;
            state.m_logic.m_fst.m_laneChooser[1].m_lens = v247;
            state.m_logic.m_fst.m_laneChooser[1].m_baseStrategy = v248;
            state.m_logic.m_fst.m_laneChooser[1].m_strategy = v249;
            state.m_logic.m_fst.m_laneChooser[2].m_lens = v250;
            state.m_logic.m_fst.m_laneChooser[2].m_baseStrategy = v251;
            state.m_logic.m_fst.m_laneChooser[2].m_strategy = v252;
            const bool v665 = (v613 == true);
            if (v665)
            {
                for (std::size_t v666 = 0; v666 < 64; ++v666)
                {
                    std::array<std::tuple<bool, std::tuple<size_t, bool>>, 6> v667;
                    for (std::size_t v668 = 0; v668 < 6; ++v668)
                    {
                        std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v669;
                        std::get<0>(v669[0])[0] = v196;
                        std::get<0>(v669[0])[1] = v197;
                        std::get<0>(v669[0])[2] = v198;
                        std::get<0>(v669[0])[3] = v199;
                        std::get<0>(v669[0])[4] = v200;
                        std::get<0>(v669[0])[5] = v201;
                        std::get<1>(v669[0]) = v202;
                        std::get<2>(v669[0]) = v203;
                        std::get<0>(v669[1])[0] = v204;
                        std::get<0>(v669[1])[1] = v205;
                        std::get<0>(v669[1])[2] = v206;
                        std::get<0>(v669[1])[3] = v207;
                        std::get<0>(v669[1])[4] = v208;
                        std::get<0>(v669[1])[5] = v209;
                        std::get<1>(v669[1]) = v210;
                        std::get<2>(v669[1]) = v211;
                        std::get<0>(v669[2])[0] = v212;
                        std::get<0>(v669[2])[1] = v213;
                        std::get<0>(v669[2])[2] = v214;
                        std::get<0>(v669[2])[3] = v215;
                        std::get<0>(v669[2])[4] = v216;
                        std::get<0>(v669[2])[5] = v217;
                        std::get<1>(v669[2]) = v218;
                        std::get<2>(v669[2]) = v219;
                        std::get<0>(v669[3])[0] = v220;
                        std::get<0>(v669[3])[1] = v221;
                        std::get<0>(v669[3])[2] = v222;
                        std::get<0>(v669[3])[3] = v223;
                        std::get<0>(v669[3])[4] = v224;
                        std::get<0>(v669[3])[5] = v225;
                        std::get<1>(v669[3]) = v226;
                        std::get<2>(v669[3]) = v227;
                        std::get<0>(v669[4])[0] = v228;
                        std::get<0>(v669[4])[1] = v229;
                        std::get<0>(v669[4])[2] = v230;
                        std::get<0>(v669[4])[3] = v231;
                        std::get<0>(v669[4])[4] = v232;
                        std::get<0>(v669[4])[5] = v233;
                        std::get<1>(v669[4]) = v234;
                        std::get<2>(v669[4]) = v235;
                        std::get<0>(v669[5])[0] = v236;
                        std::get<0>(v669[5])[1] = v237;
                        std::get<0>(v669[5])[2] = v238;
                        std::get<0>(v669[5])[3] = v239;
                        std::get<0>(v669[5])[4] = v240;
                        std::get<0>(v669[5])[5] = v241;
                        std::get<1>(v669[5]) = v242;
                        std::get<2>(v669[5]) = v243;
                        const bool v670 = (std::get<0>(v669[v668])[0] == 1u);
                        bool v671;
                        if (v670)
                        {
                            v671 = true;
                        }
                        else
                        {
                            v671 = false;
                        }

                        const bool v672 = !v671;
                        bool v698;
                        if (v672)
                        {
                            v698 = true;
                        }
                        else
                        {
                            std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v673;
                            std::get<0>(v673[0])[0] = v196;
                            std::get<0>(v673[0])[1] = v197;
                            std::get<0>(v673[0])[2] = v198;
                            std::get<0>(v673[0])[3] = v199;
                            std::get<0>(v673[0])[4] = v200;
                            std::get<0>(v673[0])[5] = v201;
                            std::get<1>(v673[0]) = v202;
                            std::get<2>(v673[0]) = v203;
                            std::get<0>(v673[1])[0] = v204;
                            std::get<0>(v673[1])[1] = v205;
                            std::get<0>(v673[1])[2] = v206;
                            std::get<0>(v673[1])[3] = v207;
                            std::get<0>(v673[1])[4] = v208;
                            std::get<0>(v673[1])[5] = v209;
                            std::get<1>(v673[1]) = v210;
                            std::get<2>(v673[1]) = v211;
                            std::get<0>(v673[2])[0] = v212;
                            std::get<0>(v673[2])[1] = v213;
                            std::get<0>(v673[2])[2] = v214;
                            std::get<0>(v673[2])[3] = v215;
                            std::get<0>(v673[2])[4] = v216;
                            std::get<0>(v673[2])[5] = v217;
                            std::get<1>(v673[2]) = v218;
                            std::get<2>(v673[2]) = v219;
                            std::get<0>(v673[3])[0] = v220;
                            std::get<0>(v673[3])[1] = v221;
                            std::get<0>(v673[3])[2] = v222;
                            std::get<0>(v673[3])[3] = v223;
                            std::get<0>(v673[3])[4] = v224;
                            std::get<0>(v673[3])[5] = v225;
                            std::get<1>(v673[3]) = v226;
                            std::get<2>(v673[3]) = v227;
                            std::get<0>(v673[4])[0] = v228;
                            std::get<0>(v673[4])[1] = v229;
                            std::get<0>(v673[4])[2] = v230;
                            std::get<0>(v673[4])[3] = v231;
                            std::get<0>(v673[4])[4] = v232;
                            std::get<0>(v673[4])[5] = v233;
                            std::get<1>(v673[4]) = v234;
                            std::get<2>(v673[4]) = v235;
                            std::get<0>(v673[5])[0] = v236;
                            std::get<0>(v673[5])[1] = v237;
                            std::get<0>(v673[5])[2] = v238;
                            std::get<0>(v673[5])[3] = v239;
                            std::get<0>(v673[5])[4] = v240;
                            std::get<0>(v673[5])[5] = v241;
                            std::get<1>(v673[5]) = v242;
                            std::get<2>(v673[5]) = v243;
                            const bool v674 = (std::get<0>(v673[v668])[1] == 1u);
                            bool v675;
                            if (v674)
                            {
                                v675 = true;
                            }
                            else
                            {
                                v675 = false;
                            }

                            const bool v676 = !v675;
                            bool v697;
                            if (v676)
                            {
                                v697 = true;
                            }
                            else
                            {
                                std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v677;
                                std::get<0>(v677[0])[0] = v196;
                                std::get<0>(v677[0])[1] = v197;
                                std::get<0>(v677[0])[2] = v198;
                                std::get<0>(v677[0])[3] = v199;
                                std::get<0>(v677[0])[4] = v200;
                                std::get<0>(v677[0])[5] = v201;
                                std::get<1>(v677[0]) = v202;
                                std::get<2>(v677[0]) = v203;
                                std::get<0>(v677[1])[0] = v204;
                                std::get<0>(v677[1])[1] = v205;
                                std::get<0>(v677[1])[2] = v206;
                                std::get<0>(v677[1])[3] = v207;
                                std::get<0>(v677[1])[4] = v208;
                                std::get<0>(v677[1])[5] = v209;
                                std::get<1>(v677[1]) = v210;
                                std::get<2>(v677[1]) = v211;
                                std::get<0>(v677[2])[0] = v212;
                                std::get<0>(v677[2])[1] = v213;
                                std::get<0>(v677[2])[2] = v214;
                                std::get<0>(v677[2])[3] = v215;
                                std::get<0>(v677[2])[4] = v216;
                                std::get<0>(v677[2])[5] = v217;
                                std::get<1>(v677[2]) = v218;
                                std::get<2>(v677[2]) = v219;
                                std::get<0>(v677[3])[0] = v220;
                                std::get<0>(v677[3])[1] = v221;
                                std::get<0>(v677[3])[2] = v222;
                                std::get<0>(v677[3])[3] = v223;
                                std::get<0>(v677[3])[4] = v224;
                                std::get<0>(v677[3])[5] = v225;
                                std::get<1>(v677[3]) = v226;
                                std::get<2>(v677[3]) = v227;
                                std::get<0>(v677[4])[0] = v228;
                                std::get<0>(v677[4])[1] = v229;
                                std::get<0>(v677[4])[2] = v230;
                                std::get<0>(v677[4])[3] = v231;
                                std::get<0>(v677[4])[4] = v232;
                                std::get<0>(v677[4])[5] = v233;
                                std::get<1>(v677[4]) = v234;
                                std::get<2>(v677[4]) = v235;
                                std::get<0>(v677[5])[0] = v236;
                                std::get<0>(v677[5])[1] = v237;
                                std::get<0>(v677[5])[2] = v238;
                                std::get<0>(v677[5])[3] = v239;
                                std::get<0>(v677[5])[4] = v240;
                                std::get<0>(v677[5])[5] = v241;
                                std::get<1>(v677[5]) = v242;
                                std::get<2>(v677[5]) = v243;
                                const bool v678 = (std::get<0>(v677[v668])[2] == 1u);
                                bool v679;
                                if (v678)
                                {
                                    v679 = true;
                                }
                                else
                                {
                                    v679 = false;
                                }

                                const bool v680 = !v679;
                                bool v696;
                                if (v680)
                                {
                                    v696 = true;
                                }
                                else
                                {
                                    std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v681;
                                    std::get<0>(v681[0])[0] = v196;
                                    std::get<0>(v681[0])[1] = v197;
                                    std::get<0>(v681[0])[2] = v198;
                                    std::get<0>(v681[0])[3] = v199;
                                    std::get<0>(v681[0])[4] = v200;
                                    std::get<0>(v681[0])[5] = v201;
                                    std::get<1>(v681[0]) = v202;
                                    std::get<2>(v681[0]) = v203;
                                    std::get<0>(v681[1])[0] = v204;
                                    std::get<0>(v681[1])[1] = v205;
                                    std::get<0>(v681[1])[2] = v206;
                                    std::get<0>(v681[1])[3] = v207;
                                    std::get<0>(v681[1])[4] = v208;
                                    std::get<0>(v681[1])[5] = v209;
                                    std::get<1>(v681[1]) = v210;
                                    std::get<2>(v681[1]) = v211;
                                    std::get<0>(v681[2])[0] = v212;
                                    std::get<0>(v681[2])[1] = v213;
                                    std::get<0>(v681[2])[2] = v214;
                                    std::get<0>(v681[2])[3] = v215;
                                    std::get<0>(v681[2])[4] = v216;
                                    std::get<0>(v681[2])[5] = v217;
                                    std::get<1>(v681[2]) = v218;
                                    std::get<2>(v681[2]) = v219;
                                    std::get<0>(v681[3])[0] = v220;
                                    std::get<0>(v681[3])[1] = v221;
                                    std::get<0>(v681[3])[2] = v222;
                                    std::get<0>(v681[3])[3] = v223;
                                    std::get<0>(v681[3])[4] = v224;
                                    std::get<0>(v681[3])[5] = v225;
                                    std::get<1>(v681[3]) = v226;
                                    std::get<2>(v681[3]) = v227;
                                    std::get<0>(v681[4])[0] = v228;
                                    std::get<0>(v681[4])[1] = v229;
                                    std::get<0>(v681[4])[2] = v230;
                                    std::get<0>(v681[4])[3] = v231;
                                    std::get<0>(v681[4])[4] = v232;
                                    std::get<0>(v681[4])[5] = v233;
                                    std::get<1>(v681[4]) = v234;
                                    std::get<2>(v681[4]) = v235;
                                    std::get<0>(v681[5])[0] = v236;
                                    std::get<0>(v681[5])[1] = v237;
                                    std::get<0>(v681[5])[2] = v238;
                                    std::get<0>(v681[5])[3] = v239;
                                    std::get<0>(v681[5])[4] = v240;
                                    std::get<0>(v681[5])[5] = v241;
                                    std::get<1>(v681[5]) = v242;
                                    std::get<2>(v681[5]) = v243;
                                    const bool v682 = (std::get<0>(v681[v668])[3] == 1u);
                                    bool v683;
                                    if (v682)
                                    {
                                        v683 = true;
                                    }
                                    else
                                    {
                                        v683 = false;
                                    }

                                    const bool v684 = !v683;
                                    bool v695;
                                    if (v684)
                                    {
                                        v695 = true;
                                    }
                                    else
                                    {
                                        std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v685;
                                        std::get<0>(v685[0])[0] = v196;
                                        std::get<0>(v685[0])[1] = v197;
                                        std::get<0>(v685[0])[2] = v198;
                                        std::get<0>(v685[0])[3] = v199;
                                        std::get<0>(v685[0])[4] = v200;
                                        std::get<0>(v685[0])[5] = v201;
                                        std::get<1>(v685[0]) = v202;
                                        std::get<2>(v685[0]) = v203;
                                        std::get<0>(v685[1])[0] = v204;
                                        std::get<0>(v685[1])[1] = v205;
                                        std::get<0>(v685[1])[2] = v206;
                                        std::get<0>(v685[1])[3] = v207;
                                        std::get<0>(v685[1])[4] = v208;
                                        std::get<0>(v685[1])[5] = v209;
                                        std::get<1>(v685[1]) = v210;
                                        std::get<2>(v685[1]) = v211;
                                        std::get<0>(v685[2])[0] = v212;
                                        std::get<0>(v685[2])[1] = v213;
                                        std::get<0>(v685[2])[2] = v214;
                                        std::get<0>(v685[2])[3] = v215;
                                        std::get<0>(v685[2])[4] = v216;
                                        std::get<0>(v685[2])[5] = v217;
                                        std::get<1>(v685[2]) = v218;
                                        std::get<2>(v685[2]) = v219;
                                        std::get<0>(v685[3])[0] = v220;
                                        std::get<0>(v685[3])[1] = v221;
                                        std::get<0>(v685[3])[2] = v222;
                                        std::get<0>(v685[3])[3] = v223;
                                        std::get<0>(v685[3])[4] = v224;
                                        std::get<0>(v685[3])[5] = v225;
                                        std::get<1>(v685[3]) = v226;
                                        std::get<2>(v685[3]) = v227;
                                        std::get<0>(v685[4])[0] = v228;
                                        std::get<0>(v685[4])[1] = v229;
                                        std::get<0>(v685[4])[2] = v230;
                                        std::get<0>(v685[4])[3] = v231;
                                        std::get<0>(v685[4])[4] = v232;
                                        std::get<0>(v685[4])[5] = v233;
                                        std::get<1>(v685[4]) = v234;
                                        std::get<2>(v685[4]) = v235;
                                        std::get<0>(v685[5])[0] = v236;
                                        std::get<0>(v685[5])[1] = v237;
                                        std::get<0>(v685[5])[2] = v238;
                                        std::get<0>(v685[5])[3] = v239;
                                        std::get<0>(v685[5])[4] = v240;
                                        std::get<0>(v685[5])[5] = v241;
                                        std::get<1>(v685[5]) = v242;
                                        std::get<2>(v685[5]) = v243;
                                        const bool v686 = (std::get<0>(v685[v668])[4] == 1u);
                                        bool v687;
                                        if (v686)
                                        {
                                            v687 = true;
                                        }
                                        else
                                        {
                                            v687 = false;
                                        }

                                        const bool v688 = !v687;
                                        bool v694;
                                        if (v688)
                                        {
                                            v694 = true;
                                        }
                                        else
                                        {
                                            std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v689;
                                            std::get<0>(v689[0])[0] = v196;
                                            std::get<0>(v689[0])[1] = v197;
                                            std::get<0>(v689[0])[2] = v198;
                                            std::get<0>(v689[0])[3] = v199;
                                            std::get<0>(v689[0])[4] = v200;
                                            std::get<0>(v689[0])[5] = v201;
                                            std::get<1>(v689[0]) = v202;
                                            std::get<2>(v689[0]) = v203;
                                            std::get<0>(v689[1])[0] = v204;
                                            std::get<0>(v689[1])[1] = v205;
                                            std::get<0>(v689[1])[2] = v206;
                                            std::get<0>(v689[1])[3] = v207;
                                            std::get<0>(v689[1])[4] = v208;
                                            std::get<0>(v689[1])[5] = v209;
                                            std::get<1>(v689[1]) = v210;
                                            std::get<2>(v689[1]) = v211;
                                            std::get<0>(v689[2])[0] = v212;
                                            std::get<0>(v689[2])[1] = v213;
                                            std::get<0>(v689[2])[2] = v214;
                                            std::get<0>(v689[2])[3] = v215;
                                            std::get<0>(v689[2])[4] = v216;
                                            std::get<0>(v689[2])[5] = v217;
                                            std::get<1>(v689[2]) = v218;
                                            std::get<2>(v689[2]) = v219;
                                            std::get<0>(v689[3])[0] = v220;
                                            std::get<0>(v689[3])[1] = v221;
                                            std::get<0>(v689[3])[2] = v222;
                                            std::get<0>(v689[3])[3] = v223;
                                            std::get<0>(v689[3])[4] = v224;
                                            std::get<0>(v689[3])[5] = v225;
                                            std::get<1>(v689[3]) = v226;
                                            std::get<2>(v689[3]) = v227;
                                            std::get<0>(v689[4])[0] = v228;
                                            std::get<0>(v689[4])[1] = v229;
                                            std::get<0>(v689[4])[2] = v230;
                                            std::get<0>(v689[4])[3] = v231;
                                            std::get<0>(v689[4])[4] = v232;
                                            std::get<0>(v689[4])[5] = v233;
                                            std::get<1>(v689[4]) = v234;
                                            std::get<2>(v689[4]) = v235;
                                            std::get<0>(v689[5])[0] = v236;
                                            std::get<0>(v689[5])[1] = v237;
                                            std::get<0>(v689[5])[2] = v238;
                                            std::get<0>(v689[5])[3] = v239;
                                            std::get<0>(v689[5])[4] = v240;
                                            std::get<0>(v689[5])[5] = v241;
                                            std::get<1>(v689[5]) = v242;
                                            std::get<2>(v689[5]) = v243;
                                            const bool v690 = (std::get<0>(v689[v668])[5] == 1u);
                                            bool v691;
                                            if (v690)
                                            {
                                                v691 = true;
                                            }
                                            else
                                            {
                                                v691 = false;
                                            }

                                            const bool v692 = !v691;
                                            bool v693;
                                            if (v692)
                                            {
                                                v693 = true;
                                            }
                                            else
                                            {
                                                v693 = false;
                                            }

                                            v694 = v693;
                                        }

                                        v695 = v694;
                                    }

                                    v696 = v695;
                                }

                                v697 = v696;
                            }

                            v698 = v697;
                        }

                        const bool v699 = (v698 == true);
                        bool v718;
                        size_t v719;
                        bool v720;
                        if (v699)
                        {
                            std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v700;
                            std::get<0>(v700[0])[0] = v196;
                            std::get<0>(v700[0])[1] = v197;
                            std::get<0>(v700[0])[2] = v198;
                            std::get<0>(v700[0])[3] = v199;
                            std::get<0>(v700[0])[4] = v200;
                            std::get<0>(v700[0])[5] = v201;
                            std::get<1>(v700[0]) = v202;
                            std::get<2>(v700[0]) = v203;
                            std::get<0>(v700[1])[0] = v204;
                            std::get<0>(v700[1])[1] = v205;
                            std::get<0>(v700[1])[2] = v206;
                            std::get<0>(v700[1])[3] = v207;
                            std::get<0>(v700[1])[4] = v208;
                            std::get<0>(v700[1])[5] = v209;
                            std::get<1>(v700[1]) = v210;
                            std::get<2>(v700[1]) = v211;
                            std::get<0>(v700[2])[0] = v212;
                            std::get<0>(v700[2])[1] = v213;
                            std::get<0>(v700[2])[2] = v214;
                            std::get<0>(v700[2])[3] = v215;
                            std::get<0>(v700[2])[4] = v216;
                            std::get<0>(v700[2])[5] = v217;
                            std::get<1>(v700[2]) = v218;
                            std::get<2>(v700[2]) = v219;
                            std::get<0>(v700[3])[0] = v220;
                            std::get<0>(v700[3])[1] = v221;
                            std::get<0>(v700[3])[2] = v222;
                            std::get<0>(v700[3])[3] = v223;
                            std::get<0>(v700[3])[4] = v224;
                            std::get<0>(v700[3])[5] = v225;
                            std::get<1>(v700[3]) = v226;
                            std::get<2>(v700[3]) = v227;
                            std::get<0>(v700[4])[0] = v228;
                            std::get<0>(v700[4])[1] = v229;
                            std::get<0>(v700[4])[2] = v230;
                            std::get<0>(v700[4])[3] = v231;
                            std::get<0>(v700[4])[4] = v232;
                            std::get<0>(v700[4])[5] = v233;
                            std::get<1>(v700[4]) = v234;
                            std::get<2>(v700[4]) = v235;
                            std::get<0>(v700[5])[0] = v236;
                            std::get<0>(v700[5])[1] = v237;
                            std::get<0>(v700[5])[2] = v238;
                            std::get<0>(v700[5])[3] = v239;
                            std::get<0>(v700[5])[4] = v240;
                            std::get<0>(v700[5])[5] = v241;
                            std::get<1>(v700[5]) = v242;
                            std::get<2>(v700[5]) = v243;
                            std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v701;
                            std::get<0>(v701[0])[0] = v196;
                            std::get<0>(v701[0])[1] = v197;
                            std::get<0>(v701[0])[2] = v198;
                            std::get<0>(v701[0])[3] = v199;
                            std::get<0>(v701[0])[4] = v200;
                            std::get<0>(v701[0])[5] = v201;
                            std::get<1>(v701[0]) = v202;
                            std::get<2>(v701[0]) = v203;
                            std::get<0>(v701[1])[0] = v204;
                            std::get<0>(v701[1])[1] = v205;
                            std::get<0>(v701[1])[2] = v206;
                            std::get<0>(v701[1])[3] = v207;
                            std::get<0>(v701[1])[4] = v208;
                            std::get<0>(v701[1])[5] = v209;
                            std::get<1>(v701[1]) = v210;
                            std::get<2>(v701[1]) = v211;
                            std::get<0>(v701[2])[0] = v212;
                            std::get<0>(v701[2])[1] = v213;
                            std::get<0>(v701[2])[2] = v214;
                            std::get<0>(v701[2])[3] = v215;
                            std::get<0>(v701[2])[4] = v216;
                            std::get<0>(v701[2])[5] = v217;
                            std::get<1>(v701[2]) = v218;
                            std::get<2>(v701[2]) = v219;
                            std::get<0>(v701[3])[0] = v220;
                            std::get<0>(v701[3])[1] = v221;
                            std::get<0>(v701[3])[2] = v222;
                            std::get<0>(v701[3])[3] = v223;
                            std::get<0>(v701[3])[4] = v224;
                            std::get<0>(v701[3])[5] = v225;
                            std::get<1>(v701[3]) = v226;
                            std::get<2>(v701[3]) = v227;
                            std::get<0>(v701[4])[0] = v228;
                            std::get<0>(v701[4])[1] = v229;
                            std::get<0>(v701[4])[2] = v230;
                            std::get<0>(v701[4])[3] = v231;
                            std::get<0>(v701[4])[4] = v232;
                            std::get<0>(v701[4])[5] = v233;
                            std::get<1>(v701[4]) = v234;
                            std::get<2>(v701[4]) = v235;
                            std::get<0>(v701[5])[0] = v236;
                            std::get<0>(v701[5])[1] = v237;
                            std::get<0>(v701[5])[2] = v238;
                            std::get<0>(v701[5])[3] = v239;
                            std::get<0>(v701[5])[4] = v240;
                            std::get<0>(v701[5])[5] = v241;
                            std::get<1>(v701[5]) = v242;
                            std::get<2>(v701[5]) = v243;
                            [[maybe_unused]] unsigned char loop_v702;
                            loop_v702 = static_cast<unsigned char>(0ULL);
                            for (std::size_t v703 = 0; v703 < 6; ++v703)
                            {
                                std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v704;
                                std::get<0>(v704[0])[0] = v196;
                                std::get<0>(v704[0])[1] = v197;
                                std::get<0>(v704[0])[2] = v198;
                                std::get<0>(v704[0])[3] = v199;
                                std::get<0>(v704[0])[4] = v200;
                                std::get<0>(v704[0])[5] = v201;
                                std::get<1>(v704[0]) = v202;
                                std::get<2>(v704[0]) = v203;
                                std::get<0>(v704[1])[0] = v204;
                                std::get<0>(v704[1])[1] = v205;
                                std::get<0>(v704[1])[2] = v206;
                                std::get<0>(v704[1])[3] = v207;
                                std::get<0>(v704[1])[4] = v208;
                                std::get<0>(v704[1])[5] = v209;
                                std::get<1>(v704[1]) = v210;
                                std::get<2>(v704[1]) = v211;
                                std::get<0>(v704[2])[0] = v212;
                                std::get<0>(v704[2])[1] = v213;
                                std::get<0>(v704[2])[2] = v214;
                                std::get<0>(v704[2])[3] = v215;
                                std::get<0>(v704[2])[4] = v216;
                                std::get<0>(v704[2])[5] = v217;
                                std::get<1>(v704[2]) = v218;
                                std::get<2>(v704[2]) = v219;
                                std::get<0>(v704[3])[0] = v220;
                                std::get<0>(v704[3])[1] = v221;
                                std::get<0>(v704[3])[2] = v222;
                                std::get<0>(v704[3])[3] = v223;
                                std::get<0>(v704[3])[4] = v224;
                                std::get<0>(v704[3])[5] = v225;
                                std::get<1>(v704[3]) = v226;
                                std::get<2>(v704[3]) = v227;
                                std::get<0>(v704[4])[0] = v228;
                                std::get<0>(v704[4])[1] = v229;
                                std::get<0>(v704[4])[2] = v230;
                                std::get<0>(v704[4])[3] = v231;
                                std::get<0>(v704[4])[4] = v232;
                                std::get<0>(v704[4])[5] = v233;
                                std::get<1>(v704[4]) = v234;
                                std::get<2>(v704[4]) = v235;
                                std::get<0>(v704[5])[0] = v236;
                                std::get<0>(v704[5])[1] = v237;
                                std::get<0>(v704[5])[2] = v238;
                                std::get<0>(v704[5])[3] = v239;
                                std::get<0>(v704[5])[4] = v240;
                                std::get<0>(v704[5])[5] = v241;
                                std::get<1>(v704[5]) = v242;
                                std::get<2>(v704[5]) = v243;
                                bool v711;
                                if (std::get<0>(v704[v668])[v703] == 0u)
                                {
                                    const unsigned char v705 = static_cast<unsigned char>(v666);
                                    const bool v706 = (((static_cast<unsigned long long>(v705) >> v703) & 1u) != 0);
                                    const bool v707 = !v706;
                                    v711 = v707;
                                }
                                else
                                {
                                    bool v710;
                                    if (std::get<0>(v704[v668])[v703] == 1u)
                                    {
                                        v710 = false;
                                    }
                                    else
                                    {
                                        const unsigned char v708 = static_cast<unsigned char>(v666);
                                        const bool v709 = (((static_cast<unsigned long long>(v708) >> v703) & 1u) != 0);
                                        v710 = v709;
                                    }

                                    v711 = v710;
                                }

                                const bool v712 = (v711 == true);
                                unsigned char v716;
                                if (v712)
                                {
                                    const size_t v713 = static_cast<size_t>(loop_v702);
                                    const size_t v714 = (static_cast<size_t>(v713) + static_cast<size_t>(1));
                                    const unsigned char v715 = static_cast<unsigned char>((static_cast<unsigned long long>(v714)) & 127ULL);
                                    v716 = v715;
                                }
                                else
                                {
                                    v716 = loop_v702;
                                }

                                loop_v702 = v716;
                            }

                            const size_t v717 = static_cast<size_t>(loop_v702);
                            v718 = true;
                            v719 = std::get<2>(v700[v668]);
                            v720 = ((((std::get<1>(v701[v668])) >> v717) & 1u) != 0);
                        }
                        else
                        {
                            v718 = false;
                            v719 = size_t{};
                            v720 = bool{};
                        }

                        std::get<0>(v667[v668]) = v718;
                        std::get<0>(std::get<1>(v667[v668])) = v719;
                        std::get<1>(std::get<1>(v667[v668])) = v720;
                    }

                    std::array<std::uint8_t, 3> v721;
                    for (std::size_t v722 = 0; v722 < 3; ++v722)
                    {
                        [[maybe_unused]] unsigned char loop_v723;
                        loop_v723 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v724 = 0; v724 < 6; ++v724)
                        {
                            bool v728;
                            if (std::get<0>(v667[v724]))
                            {
                                const bool v725 = (std::get<0>(std::get<1>(v667[v724])) == v722);
                                bool v726;
                                if (v725)
                                {
                                    v726 = true;
                                }
                                else
                                {
                                    v726 = false;
                                }

                                bool v727;
                                if (v726)
                                {
                                    v727 = std::get<1>(std::get<1>(v667[v724]));
                                }
                                else
                                {
                                    v727 = false;
                                }

                                v728 = v727;
                            }
                            else
                            {
                                v728 = false;
                            }

                            const bool v729 = (v728 == true);
                            unsigned char v733;
                            if (v729)
                            {
                                const size_t v730 = static_cast<size_t>(loop_v723);
                                const size_t v731 = (static_cast<size_t>(v730) + static_cast<size_t>(1));
                                const unsigned char v732 = static_cast<unsigned char>((static_cast<unsigned long long>(v731)) & 127ULL);
                                v733 = v732;
                            }
                            else
                            {
                                v733 = loop_v723;
                            }

                            loop_v723 = v733;
                        }

                        const size_t v734 = static_cast<size_t>(loop_v723);
                        const std::uint8_t v735 = static_cast<std::uint8_t>(v734);
                        v721[v722] = v735;
                    }

                    std::array<std::uint8_t, 3> v736;
                    for (std::size_t v737 = 0; v737 < 3; ++v737)
                    {
                        [[maybe_unused]] unsigned char loop_v738;
                        loop_v738 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v739 = 0; v739 < 6; ++v739)
                        {
                            bool v742;
                            if (std::get<0>(v667[v739]))
                            {
                                const bool v740 = (std::get<0>(std::get<1>(v667[v739])) == v737);
                                bool v741;
                                if (v740)
                                {
                                    v741 = true;
                                }
                                else
                                {
                                    v741 = false;
                                }

                                v742 = v741;
                            }
                            else
                            {
                                v742 = false;
                            }

                            const bool v743 = (v742 == true);
                            unsigned char v747;
                            if (v743)
                            {
                                const size_t v744 = static_cast<size_t>(loop_v738);
                                const size_t v745 = (static_cast<size_t>(v744) + static_cast<size_t>(1));
                                const unsigned char v746 = static_cast<unsigned char>((static_cast<unsigned long long>(v745)) & 127ULL);
                                v747 = v746;
                            }
                            else
                            {
                                v747 = loop_v738;
                            }

                            loop_v738 = v747;
                        }

                        const size_t v748 = static_cast<size_t>(loop_v738);
                        const std::uint8_t v749 = static_cast<std::uint8_t>(v748);
                        v736[v737] = v749;
                    }

                    unsigned v753;
                    if (std::get<0>(v667[0]))
                    {
                        const bool v750 = (std::get<1>(std::get<1>(v667[0])) == true);
                        unsigned v752;
                        if (v750)
                        {
                            std::array<unsigned, 3> v751;
                            v751[0] = v614;
                            v751[1] = v615;
                            v751[2] = v616;
                            v752 = v751[std::get<0>(std::get<1>(v667[0]))];
                        }
                        else
                        {
                            v752 = 0u;
                        }

                        v753 = v752;
                    }
                    else
                    {
                        v753 = 0u;
                    }

                    size_t v785;
                    size_t v786;
                    if (v753 == 0u)
                    {
                        v785 = 1;
                        v786 = 1;
                    }
                    else
                    {
                        size_t v781;
                        size_t v782;
                        if (v753 == 1u)
                        {
                            v781 = 1;
                            v782 = 1;
                        }
                        else
                        {
                            size_t v778;
                            size_t v779;
                            if (v753 == 2u)
                            {
                                v778 = 3;
                                v779 = 2;
                            }
                            else
                            {
                                size_t v775;
                                size_t v776;
                                if (v753 == 3u)
                                {
                                    v775 = 5;
                                    v776 = 4;
                                }
                                else
                                {
                                    size_t v772;
                                    size_t v773;
                                    if (v753 == 4u)
                                    {
                                        v772 = 4;
                                        v773 = 3;
                                    }
                                    else
                                    {
                                        size_t v769;
                                        size_t v770;
                                        if (v753 == 5u)
                                        {
                                            v769 = 6;
                                            v770 = 5;
                                        }
                                        else
                                        {
                                            size_t v766;
                                            size_t v767;
                                            if (v753 == 6u)
                                            {
                                                v766 = 9;
                                                v767 = 8;
                                            }
                                            else
                                            {
                                                size_t v763;
                                                size_t v764;
                                                if (v753 == 7u)
                                                {
                                                    v763 = 16;
                                                    v764 = 15;
                                                }
                                                else
                                                {
                                                    size_t v760;
                                                    size_t v761;
                                                    if (v753 == 8u)
                                                    {
                                                        v760 = 7;
                                                        v761 = 4;
                                                    }
                                                    else
                                                    {
                                                        size_t v757;
                                                        size_t v758;
                                                        if (v753 == 9u)
                                                        {
                                                            v757 = 11;
                                                            v758 = 8;
                                                        }
                                                        else
                                                        {
                                                            size_t v754;
                                                            size_t v755;
                                                            if (v753 == 10u)
                                                            {
                                                                v754 = 13;
                                                                v755 = 8;
                                                            }
                                                            else
                                                            {
                                                                v754 = 31;
                                                                v755 = 16;
                                                            }

                                                            v757 = v754;
                                                            v758 = v755;
                                                        }

                                                        v760 = v757;
                                                        v761 = v758;
                                                    }

                                                    v763 = v760;
                                                    v764 = v761;
                                                }

                                                v766 = v763;
                                                v767 = v764;
                                            }

                                            v769 = v766;
                                            v770 = v767;
                                        }

                                        v772 = v769;
                                        v773 = v770;
                                    }

                                    v775 = v772;
                                    v776 = v773;
                                }

                                v778 = v775;
                                v779 = v776;
                            }

                            v781 = v778;
                            v782 = v779;
                        }

                        v785 = v781;
                        v786 = v782;
                    }

                    unsigned v792;
                    if (std::get<0>(v667[1]))
                    {
                        const bool v789 = (std::get<1>(std::get<1>(v667[1])) == true);
                        unsigned v791;
                        if (v789)
                        {
                            std::array<unsigned, 3> v790;
                            v790[0] = v614;
                            v790[1] = v615;
                            v790[2] = v616;
                            v791 = v790[std::get<0>(std::get<1>(v667[1]))];
                        }
                        else
                        {
                            v791 = 0u;
                        }

                        v792 = v791;
                    }
                    else
                    {
                        v792 = 0u;
                    }

                    size_t v824;
                    size_t v825;
                    if (v792 == 0u)
                    {
                        v824 = 1;
                        v825 = 1;
                    }
                    else
                    {
                        size_t v820;
                        size_t v821;
                        if (v792 == 1u)
                        {
                            v820 = 1;
                            v821 = 1;
                        }
                        else
                        {
                            size_t v817;
                            size_t v818;
                            if (v792 == 2u)
                            {
                                v817 = 3;
                                v818 = 2;
                            }
                            else
                            {
                                size_t v814;
                                size_t v815;
                                if (v792 == 3u)
                                {
                                    v814 = 5;
                                    v815 = 4;
                                }
                                else
                                {
                                    size_t v811;
                                    size_t v812;
                                    if (v792 == 4u)
                                    {
                                        v811 = 4;
                                        v812 = 3;
                                    }
                                    else
                                    {
                                        size_t v808;
                                        size_t v809;
                                        if (v792 == 5u)
                                        {
                                            v808 = 6;
                                            v809 = 5;
                                        }
                                        else
                                        {
                                            size_t v805;
                                            size_t v806;
                                            if (v792 == 6u)
                                            {
                                                v805 = 9;
                                                v806 = 8;
                                            }
                                            else
                                            {
                                                size_t v802;
                                                size_t v803;
                                                if (v792 == 7u)
                                                {
                                                    v802 = 16;
                                                    v803 = 15;
                                                }
                                                else
                                                {
                                                    size_t v799;
                                                    size_t v800;
                                                    if (v792 == 8u)
                                                    {
                                                        v799 = 7;
                                                        v800 = 4;
                                                    }
                                                    else
                                                    {
                                                        size_t v796;
                                                        size_t v797;
                                                        if (v792 == 9u)
                                                        {
                                                            v796 = 11;
                                                            v797 = 8;
                                                        }
                                                        else
                                                        {
                                                            size_t v793;
                                                            size_t v794;
                                                            if (v792 == 10u)
                                                            {
                                                                v793 = 13;
                                                                v794 = 8;
                                                            }
                                                            else
                                                            {
                                                                v793 = 31;
                                                                v794 = 16;
                                                            }

                                                            v796 = v793;
                                                            v797 = v794;
                                                        }

                                                        v799 = v796;
                                                        v800 = v797;
                                                    }

                                                    v802 = v799;
                                                    v803 = v800;
                                                }

                                                v805 = v802;
                                                v806 = v803;
                                            }

                                            v808 = v805;
                                            v809 = v806;
                                        }

                                        v811 = v808;
                                        v812 = v809;
                                    }

                                    v814 = v811;
                                    v815 = v812;
                                }

                                v817 = v814;
                                v818 = v815;
                            }

                            v820 = v817;
                            v821 = v818;
                        }

                        v824 = v820;
                        v825 = v821;
                    }

                    const size_t v828 = (static_cast<size_t>(v785) * static_cast<size_t>(v824));
                    const size_t v829 = (static_cast<size_t>(v786) * static_cast<size_t>(v825));
                    const size_t v830 = (static_cast<size_t>(v829) + static_cast<size_t>(v829));
                    unsigned v834;
                    if (std::get<0>(v667[0]))
                    {
                        const bool v831 = (std::get<1>(std::get<1>(v667[0])) == true);
                        unsigned v833;
                        if (v831)
                        {
                            std::array<unsigned, 3> v832;
                            v832[0] = v614;
                            v832[1] = v615;
                            v832[2] = v616;
                            v833 = v832[std::get<0>(std::get<1>(v667[0]))];
                        }
                        else
                        {
                            v833 = 0u;
                        }

                        v834 = v833;
                    }
                    else
                    {
                        v834 = 0u;
                    }

                    size_t v868;
                    if (v834 == 0u)
                    {
                        v868 = 0;
                    }
                    else
                    {
                        size_t v864;
                        if (v834 == 1u)
                        {
                            v864 = 1;
                        }
                        else
                        {
                            if (v834 == 2u)
                            {
                            }
                            else
                            {
                                if (v834 == 3u)
                                {
                                }
                                else
                                {
                                    if (v834 == 4u)
                                    {
                                    }
                                    else
                                    {
                                        if (v834 == 5u)
                                        {
                                        }
                                        else
                                        {
                                            if (v834 == 6u)
                                            {
                                            }
                                            else
                                            {
                                                if (v834 == 7u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v834 == 8u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v834 == 9u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                            if (v834 == 10u)
                                                            {
                                                            }
                                                            else
                                                            {
                                                            }

                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                            v864 = 0;
                        }

                        v868 = v864;
                    }

                    unsigned v873;
                    if (std::get<0>(v667[1]))
                    {
                        const bool v870 = (std::get<1>(std::get<1>(v667[1])) == true);
                        unsigned v872;
                        if (v870)
                        {
                            std::array<unsigned, 3> v871;
                            v871[0] = v614;
                            v871[1] = v615;
                            v871[2] = v616;
                            v872 = v871[std::get<0>(std::get<1>(v667[1]))];
                        }
                        else
                        {
                            v872 = 0u;
                        }

                        v873 = v872;
                    }
                    else
                    {
                        v873 = 0u;
                    }

                    size_t v907;
                    if (v873 == 0u)
                    {
                        v907 = 0;
                    }
                    else
                    {
                        size_t v903;
                        if (v873 == 1u)
                        {
                            v903 = 1;
                        }
                        else
                        {
                            if (v873 == 2u)
                            {
                            }
                            else
                            {
                                if (v873 == 3u)
                                {
                                }
                                else
                                {
                                    if (v873 == 4u)
                                    {
                                    }
                                    else
                                    {
                                        if (v873 == 5u)
                                        {
                                        }
                                        else
                                        {
                                            if (v873 == 6u)
                                            {
                                            }
                                            else
                                            {
                                                if (v873 == 7u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v873 == 8u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v873 == 9u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                            if (v873 == 10u)
                                                            {
                                                            }
                                                            else
                                                            {
                                                            }

                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                            v903 = 0;
                        }

                        v907 = v903;
                    }

                    const size_t v909 = (static_cast<size_t>(v868) + static_cast<size_t>(v907));
                    unsigned v913;
                    if (std::get<0>(v667[0]))
                    {
                        const bool v910 = (std::get<1>(std::get<1>(v667[0])) == true);
                        unsigned v912;
                        if (v910)
                        {
                            std::array<unsigned, 3> v911;
                            v911[0] = v614;
                            v911[1] = v615;
                            v911[2] = v616;
                            v912 = v911[std::get<0>(std::get<1>(v667[0]))];
                        }
                        else
                        {
                            v912 = 0u;
                        }

                        v913 = v912;
                    }
                    else
                    {
                        v913 = 0u;
                    }

                    double v948;
                    if (v913 == 0u)
                    {
                        v948 = 0.0;
                    }
                    else
                    {
                        double v944;
                        if (v913 == 1u)
                        {
                            v944 = 0.0;
                        }
                        else
                        {
                            double v940;
                            if (v913 == 2u)
                            {
                                v940 = 0x12b803473f7ad1p-53;
                            }
                            else
                            {
                                double v937;
                                if (v913 == 3u)
                                {
                                    v937 = 0x149a784bcd1b8bp-54;
                                }
                                else
                                {
                                    double v934;
                                    if (v913 == 4u)
                                    {
                                        v934 = 0x1a8ff971810a5ep-54;
                                    }
                                    else
                                    {
                                        double v931;
                                        if (v913 == 5u)
                                        {
                                            v931 = 0x10d58e42b1da17p-54;
                                        }
                                        else
                                        {
                                            double v928;
                                            if (v913 == 6u)
                                            {
                                                v928 = 0x15c01a39fbd688p-55;
                                            }
                                            else
                                            {
                                                double v925;
                                                if (v913 == 7u)
                                                {
                                                    v925 = 0x17d60496cfbb4cp-56;
                                                }
                                                else
                                                {
                                                    double v922;
                                                    if (v913 == 8u)
                                                    {
                                                        v922 = 0x19d5d9fd5010b3p-53;
                                                    }
                                                    else
                                                    {
                                                        double v919;
                                                        if (v913 == 9u)
                                                        {
                                                            v919 = 0x1d6753e032ea0fp-54;
                                                        }
                                                        else
                                                        {
                                                            double v916;
                                                            if (v913 == 10u)
                                                            {
                                                                v916 = 0x166a008e4788ccp-53;
                                                            }
                                                            else
                                                            {
                                                                v916 = 0x1e88c6b3626a73p-53;
                                                            }

                                                            v919 = v916;
                                                        }

                                                        v922 = v919;
                                                    }

                                                    v925 = v922;
                                                }

                                                v928 = v925;
                                            }

                                            v931 = v928;
                                        }

                                        v934 = v931;
                                    }

                                    v937 = v934;
                                }

                                v940 = v937;
                            }

                            v944 = v940;
                        }

                        v948 = v944;
                    }

                    unsigned v952;
                    if (std::get<0>(v667[1]))
                    {
                        const bool v949 = (std::get<1>(std::get<1>(v667[1])) == true);
                        unsigned v951;
                        if (v949)
                        {
                            std::array<unsigned, 3> v950;
                            v950[0] = v614;
                            v950[1] = v615;
                            v950[2] = v616;
                            v951 = v950[std::get<0>(std::get<1>(v667[1]))];
                        }
                        else
                        {
                            v951 = 0u;
                        }

                        v952 = v951;
                    }
                    else
                    {
                        v952 = 0u;
                    }

                    double v987;
                    if (v952 == 0u)
                    {
                        v987 = 0.0;
                    }
                    else
                    {
                        double v983;
                        if (v952 == 1u)
                        {
                            v983 = 0.0;
                        }
                        else
                        {
                            double v979;
                            if (v952 == 2u)
                            {
                                v979 = 0x12b803473f7ad1p-53;
                            }
                            else
                            {
                                double v976;
                                if (v952 == 3u)
                                {
                                    v976 = 0x149a784bcd1b8bp-54;
                                }
                                else
                                {
                                    double v973;
                                    if (v952 == 4u)
                                    {
                                        v973 = 0x1a8ff971810a5ep-54;
                                    }
                                    else
                                    {
                                        double v970;
                                        if (v952 == 5u)
                                        {
                                            v970 = 0x10d58e42b1da17p-54;
                                        }
                                        else
                                        {
                                            double v967;
                                            if (v952 == 6u)
                                            {
                                                v967 = 0x15c01a39fbd688p-55;
                                            }
                                            else
                                            {
                                                double v964;
                                                if (v952 == 7u)
                                                {
                                                    v964 = 0x17d60496cfbb4cp-56;
                                                }
                                                else
                                                {
                                                    double v961;
                                                    if (v952 == 8u)
                                                    {
                                                        v961 = 0x19d5d9fd5010b3p-53;
                                                    }
                                                    else
                                                    {
                                                        double v958;
                                                        if (v952 == 9u)
                                                        {
                                                            v958 = 0x1d6753e032ea0fp-54;
                                                        }
                                                        else
                                                        {
                                                            double v955;
                                                            if (v952 == 10u)
                                                            {
                                                                v955 = 0x166a008e4788ccp-53;
                                                            }
                                                            else
                                                            {
                                                                v955 = 0x1e88c6b3626a73p-53;
                                                            }

                                                            v958 = v955;
                                                        }

                                                        v961 = v958;
                                                    }

                                                    v964 = v961;
                                                }

                                                v967 = v964;
                                            }

                                            v970 = v967;
                                        }

                                        v973 = v970;
                                    }

                                    v976 = v973;
                                }

                                v979 = v976;
                            }

                            v983 = v979;
                        }

                        v987 = v983;
                    }

                    const double v988 = (v948 + v987);
                    const bool v989 = (v830 <= v828);
                    size_t v996;
                    size_t v997;
                    double v998;
                    if (v989)
                    {
                        const size_t v990 = (static_cast<size_t>(v909) + static_cast<size_t>(1));
                        const bool v991 = (v828 == v830);
                        bool v992;
                        if (v991)
                        {
                            v992 = true;
                        }
                        else
                        {
                            v992 = false;
                        }

                        const bool v993 = (v992 == true);
                        double v995;
                        if (v993)
                        {
                            v995 = 0.0;
                        }
                        else
                        {
                            const double v994 = (v988 - 1.0);
                            v995 = v994;
                        }

                        v996 = v830;
                        v997 = v990;
                        v998 = v995;
                    }
                    else
                    {
                        v996 = v829;
                        v997 = v909;
                        v998 = v988;
                    }

                    unsigned v1002;
                    if (std::get<0>(v667[2]))
                    {
                        const bool v999 = (std::get<1>(std::get<1>(v667[2])) == true);
                        unsigned v1001;
                        if (v999)
                        {
                            std::array<unsigned, 3> v1000;
                            v1000[0] = v614;
                            v1000[1] = v615;
                            v1000[2] = v616;
                            v1001 = v1000[std::get<0>(std::get<1>(v667[2]))];
                        }
                        else
                        {
                            v1001 = 0u;
                        }

                        v1002 = v1001;
                    }
                    else
                    {
                        v1002 = 0u;
                    }

                    size_t v1034;
                    size_t v1035;
                    if (v1002 == 0u)
                    {
                        v1034 = 1;
                        v1035 = 1;
                    }
                    else
                    {
                        size_t v1030;
                        size_t v1031;
                        if (v1002 == 1u)
                        {
                            v1030 = 1;
                            v1031 = 1;
                        }
                        else
                        {
                            size_t v1027;
                            size_t v1028;
                            if (v1002 == 2u)
                            {
                                v1027 = 3;
                                v1028 = 2;
                            }
                            else
                            {
                                size_t v1024;
                                size_t v1025;
                                if (v1002 == 3u)
                                {
                                    v1024 = 5;
                                    v1025 = 4;
                                }
                                else
                                {
                                    size_t v1021;
                                    size_t v1022;
                                    if (v1002 == 4u)
                                    {
                                        v1021 = 4;
                                        v1022 = 3;
                                    }
                                    else
                                    {
                                        size_t v1018;
                                        size_t v1019;
                                        if (v1002 == 5u)
                                        {
                                            v1018 = 6;
                                            v1019 = 5;
                                        }
                                        else
                                        {
                                            size_t v1015;
                                            size_t v1016;
                                            if (v1002 == 6u)
                                            {
                                                v1015 = 9;
                                                v1016 = 8;
                                            }
                                            else
                                            {
                                                size_t v1012;
                                                size_t v1013;
                                                if (v1002 == 7u)
                                                {
                                                    v1012 = 16;
                                                    v1013 = 15;
                                                }
                                                else
                                                {
                                                    size_t v1009;
                                                    size_t v1010;
                                                    if (v1002 == 8u)
                                                    {
                                                        v1009 = 7;
                                                        v1010 = 4;
                                                    }
                                                    else
                                                    {
                                                        size_t v1006;
                                                        size_t v1007;
                                                        if (v1002 == 9u)
                                                        {
                                                            v1006 = 11;
                                                            v1007 = 8;
                                                        }
                                                        else
                                                        {
                                                            size_t v1003;
                                                            size_t v1004;
                                                            if (v1002 == 10u)
                                                            {
                                                                v1003 = 13;
                                                                v1004 = 8;
                                                            }
                                                            else
                                                            {
                                                                v1003 = 31;
                                                                v1004 = 16;
                                                            }

                                                            v1006 = v1003;
                                                            v1007 = v1004;
                                                        }

                                                        v1009 = v1006;
                                                        v1010 = v1007;
                                                    }

                                                    v1012 = v1009;
                                                    v1013 = v1010;
                                                }

                                                v1015 = v1012;
                                                v1016 = v1013;
                                            }

                                            v1018 = v1015;
                                            v1019 = v1016;
                                        }

                                        v1021 = v1018;
                                        v1022 = v1019;
                                    }

                                    v1024 = v1021;
                                    v1025 = v1022;
                                }

                                v1027 = v1024;
                                v1028 = v1025;
                            }

                            v1030 = v1027;
                            v1031 = v1028;
                        }

                        v1034 = v1030;
                        v1035 = v1031;
                    }

                    unsigned v1041;
                    if (std::get<0>(v667[3]))
                    {
                        const bool v1038 = (std::get<1>(std::get<1>(v667[3])) == true);
                        unsigned v1040;
                        if (v1038)
                        {
                            std::array<unsigned, 3> v1039;
                            v1039[0] = v614;
                            v1039[1] = v615;
                            v1039[2] = v616;
                            v1040 = v1039[std::get<0>(std::get<1>(v667[3]))];
                        }
                        else
                        {
                            v1040 = 0u;
                        }

                        v1041 = v1040;
                    }
                    else
                    {
                        v1041 = 0u;
                    }

                    size_t v1073;
                    size_t v1074;
                    if (v1041 == 0u)
                    {
                        v1073 = 1;
                        v1074 = 1;
                    }
                    else
                    {
                        size_t v1069;
                        size_t v1070;
                        if (v1041 == 1u)
                        {
                            v1069 = 1;
                            v1070 = 1;
                        }
                        else
                        {
                            size_t v1066;
                            size_t v1067;
                            if (v1041 == 2u)
                            {
                                v1066 = 3;
                                v1067 = 2;
                            }
                            else
                            {
                                size_t v1063;
                                size_t v1064;
                                if (v1041 == 3u)
                                {
                                    v1063 = 5;
                                    v1064 = 4;
                                }
                                else
                                {
                                    size_t v1060;
                                    size_t v1061;
                                    if (v1041 == 4u)
                                    {
                                        v1060 = 4;
                                        v1061 = 3;
                                    }
                                    else
                                    {
                                        size_t v1057;
                                        size_t v1058;
                                        if (v1041 == 5u)
                                        {
                                            v1057 = 6;
                                            v1058 = 5;
                                        }
                                        else
                                        {
                                            size_t v1054;
                                            size_t v1055;
                                            if (v1041 == 6u)
                                            {
                                                v1054 = 9;
                                                v1055 = 8;
                                            }
                                            else
                                            {
                                                size_t v1051;
                                                size_t v1052;
                                                if (v1041 == 7u)
                                                {
                                                    v1051 = 16;
                                                    v1052 = 15;
                                                }
                                                else
                                                {
                                                    size_t v1048;
                                                    size_t v1049;
                                                    if (v1041 == 8u)
                                                    {
                                                        v1048 = 7;
                                                        v1049 = 4;
                                                    }
                                                    else
                                                    {
                                                        size_t v1045;
                                                        size_t v1046;
                                                        if (v1041 == 9u)
                                                        {
                                                            v1045 = 11;
                                                            v1046 = 8;
                                                        }
                                                        else
                                                        {
                                                            size_t v1042;
                                                            size_t v1043;
                                                            if (v1041 == 10u)
                                                            {
                                                                v1042 = 13;
                                                                v1043 = 8;
                                                            }
                                                            else
                                                            {
                                                                v1042 = 31;
                                                                v1043 = 16;
                                                            }

                                                            v1045 = v1042;
                                                            v1046 = v1043;
                                                        }

                                                        v1048 = v1045;
                                                        v1049 = v1046;
                                                    }

                                                    v1051 = v1048;
                                                    v1052 = v1049;
                                                }

                                                v1054 = v1051;
                                                v1055 = v1052;
                                            }

                                            v1057 = v1054;
                                            v1058 = v1055;
                                        }

                                        v1060 = v1057;
                                        v1061 = v1058;
                                    }

                                    v1063 = v1060;
                                    v1064 = v1061;
                                }

                                v1066 = v1063;
                                v1067 = v1064;
                            }

                            v1069 = v1066;
                            v1070 = v1067;
                        }

                        v1073 = v1069;
                        v1074 = v1070;
                    }

                    const size_t v1077 = (static_cast<size_t>(v1034) * static_cast<size_t>(v1073));
                    const size_t v1078 = (static_cast<size_t>(v1035) * static_cast<size_t>(v1074));
                    const size_t v1079 = (static_cast<size_t>(v1078) + static_cast<size_t>(v1078));
                    unsigned v1083;
                    if (std::get<0>(v667[2]))
                    {
                        const bool v1080 = (std::get<1>(std::get<1>(v667[2])) == true);
                        unsigned v1082;
                        if (v1080)
                        {
                            std::array<unsigned, 3> v1081;
                            v1081[0] = v614;
                            v1081[1] = v615;
                            v1081[2] = v616;
                            v1082 = v1081[std::get<0>(std::get<1>(v667[2]))];
                        }
                        else
                        {
                            v1082 = 0u;
                        }

                        v1083 = v1082;
                    }
                    else
                    {
                        v1083 = 0u;
                    }

                    size_t v1117;
                    if (v1083 == 0u)
                    {
                        v1117 = 0;
                    }
                    else
                    {
                        size_t v1113;
                        if (v1083 == 1u)
                        {
                            v1113 = 1;
                        }
                        else
                        {
                            if (v1083 == 2u)
                            {
                            }
                            else
                            {
                                if (v1083 == 3u)
                                {
                                }
                                else
                                {
                                    if (v1083 == 4u)
                                    {
                                    }
                                    else
                                    {
                                        if (v1083 == 5u)
                                        {
                                        }
                                        else
                                        {
                                            if (v1083 == 6u)
                                            {
                                            }
                                            else
                                            {
                                                if (v1083 == 7u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v1083 == 8u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v1083 == 9u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                            if (v1083 == 10u)
                                                            {
                                                            }
                                                            else
                                                            {
                                                            }

                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                            v1113 = 0;
                        }

                        v1117 = v1113;
                    }

                    unsigned v1122;
                    if (std::get<0>(v667[3]))
                    {
                        const bool v1119 = (std::get<1>(std::get<1>(v667[3])) == true);
                        unsigned v1121;
                        if (v1119)
                        {
                            std::array<unsigned, 3> v1120;
                            v1120[0] = v614;
                            v1120[1] = v615;
                            v1120[2] = v616;
                            v1121 = v1120[std::get<0>(std::get<1>(v667[3]))];
                        }
                        else
                        {
                            v1121 = 0u;
                        }

                        v1122 = v1121;
                    }
                    else
                    {
                        v1122 = 0u;
                    }

                    size_t v1156;
                    if (v1122 == 0u)
                    {
                        v1156 = 0;
                    }
                    else
                    {
                        size_t v1152;
                        if (v1122 == 1u)
                        {
                            v1152 = 1;
                        }
                        else
                        {
                            if (v1122 == 2u)
                            {
                            }
                            else
                            {
                                if (v1122 == 3u)
                                {
                                }
                                else
                                {
                                    if (v1122 == 4u)
                                    {
                                    }
                                    else
                                    {
                                        if (v1122 == 5u)
                                        {
                                        }
                                        else
                                        {
                                            if (v1122 == 6u)
                                            {
                                            }
                                            else
                                            {
                                                if (v1122 == 7u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v1122 == 8u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v1122 == 9u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                            if (v1122 == 10u)
                                                            {
                                                            }
                                                            else
                                                            {
                                                            }

                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                            v1152 = 0;
                        }

                        v1156 = v1152;
                    }

                    const size_t v1158 = (static_cast<size_t>(v1117) + static_cast<size_t>(v1156));
                    unsigned v1162;
                    if (std::get<0>(v667[2]))
                    {
                        const bool v1159 = (std::get<1>(std::get<1>(v667[2])) == true);
                        unsigned v1161;
                        if (v1159)
                        {
                            std::array<unsigned, 3> v1160;
                            v1160[0] = v614;
                            v1160[1] = v615;
                            v1160[2] = v616;
                            v1161 = v1160[std::get<0>(std::get<1>(v667[2]))];
                        }
                        else
                        {
                            v1161 = 0u;
                        }

                        v1162 = v1161;
                    }
                    else
                    {
                        v1162 = 0u;
                    }

                    double v1197;
                    if (v1162 == 0u)
                    {
                        v1197 = 0.0;
                    }
                    else
                    {
                        double v1193;
                        if (v1162 == 1u)
                        {
                            v1193 = 0.0;
                        }
                        else
                        {
                            double v1189;
                            if (v1162 == 2u)
                            {
                                v1189 = 0x12b803473f7ad1p-53;
                            }
                            else
                            {
                                double v1186;
                                if (v1162 == 3u)
                                {
                                    v1186 = 0x149a784bcd1b8bp-54;
                                }
                                else
                                {
                                    double v1183;
                                    if (v1162 == 4u)
                                    {
                                        v1183 = 0x1a8ff971810a5ep-54;
                                    }
                                    else
                                    {
                                        double v1180;
                                        if (v1162 == 5u)
                                        {
                                            v1180 = 0x10d58e42b1da17p-54;
                                        }
                                        else
                                        {
                                            double v1177;
                                            if (v1162 == 6u)
                                            {
                                                v1177 = 0x15c01a39fbd688p-55;
                                            }
                                            else
                                            {
                                                double v1174;
                                                if (v1162 == 7u)
                                                {
                                                    v1174 = 0x17d60496cfbb4cp-56;
                                                }
                                                else
                                                {
                                                    double v1171;
                                                    if (v1162 == 8u)
                                                    {
                                                        v1171 = 0x19d5d9fd5010b3p-53;
                                                    }
                                                    else
                                                    {
                                                        double v1168;
                                                        if (v1162 == 9u)
                                                        {
                                                            v1168 = 0x1d6753e032ea0fp-54;
                                                        }
                                                        else
                                                        {
                                                            double v1165;
                                                            if (v1162 == 10u)
                                                            {
                                                                v1165 = 0x166a008e4788ccp-53;
                                                            }
                                                            else
                                                            {
                                                                v1165 = 0x1e88c6b3626a73p-53;
                                                            }

                                                            v1168 = v1165;
                                                        }

                                                        v1171 = v1168;
                                                    }

                                                    v1174 = v1171;
                                                }

                                                v1177 = v1174;
                                            }

                                            v1180 = v1177;
                                        }

                                        v1183 = v1180;
                                    }

                                    v1186 = v1183;
                                }

                                v1189 = v1186;
                            }

                            v1193 = v1189;
                        }

                        v1197 = v1193;
                    }

                    unsigned v1201;
                    if (std::get<0>(v667[3]))
                    {
                        const bool v1198 = (std::get<1>(std::get<1>(v667[3])) == true);
                        unsigned v1200;
                        if (v1198)
                        {
                            std::array<unsigned, 3> v1199;
                            v1199[0] = v614;
                            v1199[1] = v615;
                            v1199[2] = v616;
                            v1200 = v1199[std::get<0>(std::get<1>(v667[3]))];
                        }
                        else
                        {
                            v1200 = 0u;
                        }

                        v1201 = v1200;
                    }
                    else
                    {
                        v1201 = 0u;
                    }

                    double v1236;
                    if (v1201 == 0u)
                    {
                        v1236 = 0.0;
                    }
                    else
                    {
                        double v1232;
                        if (v1201 == 1u)
                        {
                            v1232 = 0.0;
                        }
                        else
                        {
                            double v1228;
                            if (v1201 == 2u)
                            {
                                v1228 = 0x12b803473f7ad1p-53;
                            }
                            else
                            {
                                double v1225;
                                if (v1201 == 3u)
                                {
                                    v1225 = 0x149a784bcd1b8bp-54;
                                }
                                else
                                {
                                    double v1222;
                                    if (v1201 == 4u)
                                    {
                                        v1222 = 0x1a8ff971810a5ep-54;
                                    }
                                    else
                                    {
                                        double v1219;
                                        if (v1201 == 5u)
                                        {
                                            v1219 = 0x10d58e42b1da17p-54;
                                        }
                                        else
                                        {
                                            double v1216;
                                            if (v1201 == 6u)
                                            {
                                                v1216 = 0x15c01a39fbd688p-55;
                                            }
                                            else
                                            {
                                                double v1213;
                                                if (v1201 == 7u)
                                                {
                                                    v1213 = 0x17d60496cfbb4cp-56;
                                                }
                                                else
                                                {
                                                    double v1210;
                                                    if (v1201 == 8u)
                                                    {
                                                        v1210 = 0x19d5d9fd5010b3p-53;
                                                    }
                                                    else
                                                    {
                                                        double v1207;
                                                        if (v1201 == 9u)
                                                        {
                                                            v1207 = 0x1d6753e032ea0fp-54;
                                                        }
                                                        else
                                                        {
                                                            double v1204;
                                                            if (v1201 == 10u)
                                                            {
                                                                v1204 = 0x166a008e4788ccp-53;
                                                            }
                                                            else
                                                            {
                                                                v1204 = 0x1e88c6b3626a73p-53;
                                                            }

                                                            v1207 = v1204;
                                                        }

                                                        v1210 = v1207;
                                                    }

                                                    v1213 = v1210;
                                                }

                                                v1216 = v1213;
                                            }

                                            v1219 = v1216;
                                        }

                                        v1222 = v1219;
                                    }

                                    v1225 = v1222;
                                }

                                v1228 = v1225;
                            }

                            v1232 = v1228;
                        }

                        v1236 = v1232;
                    }

                    const double v1237 = (v1197 + v1236);
                    const bool v1238 = (v1079 <= v1077);
                    size_t v1245;
                    size_t v1246;
                    double v1247;
                    if (v1238)
                    {
                        const size_t v1239 = (static_cast<size_t>(v1158) + static_cast<size_t>(1));
                        const bool v1240 = (v1077 == v1079);
                        bool v1241;
                        if (v1240)
                        {
                            v1241 = true;
                        }
                        else
                        {
                            v1241 = false;
                        }

                        const bool v1242 = (v1241 == true);
                        double v1244;
                        if (v1242)
                        {
                            v1244 = 0.0;
                        }
                        else
                        {
                            const double v1243 = (v1237 - 1.0);
                            v1244 = v1243;
                        }

                        v1245 = v1079;
                        v1246 = v1239;
                        v1247 = v1244;
                    }
                    else
                    {
                        v1245 = v1078;
                        v1246 = v1158;
                        v1247 = v1237;
                    }

                    unsigned v1251;
                    if (std::get<0>(v667[4]))
                    {
                        const bool v1248 = (std::get<1>(std::get<1>(v667[4])) == true);
                        unsigned v1250;
                        if (v1248)
                        {
                            std::array<unsigned, 3> v1249;
                            v1249[0] = v614;
                            v1249[1] = v615;
                            v1249[2] = v616;
                            v1250 = v1249[std::get<0>(std::get<1>(v667[4]))];
                        }
                        else
                        {
                            v1250 = 0u;
                        }

                        v1251 = v1250;
                    }
                    else
                    {
                        v1251 = 0u;
                    }

                    size_t v1283;
                    size_t v1284;
                    if (v1251 == 0u)
                    {
                        v1283 = 1;
                        v1284 = 1;
                    }
                    else
                    {
                        size_t v1279;
                        size_t v1280;
                        if (v1251 == 1u)
                        {
                            v1279 = 1;
                            v1280 = 1;
                        }
                        else
                        {
                            size_t v1276;
                            size_t v1277;
                            if (v1251 == 2u)
                            {
                                v1276 = 3;
                                v1277 = 2;
                            }
                            else
                            {
                                size_t v1273;
                                size_t v1274;
                                if (v1251 == 3u)
                                {
                                    v1273 = 5;
                                    v1274 = 4;
                                }
                                else
                                {
                                    size_t v1270;
                                    size_t v1271;
                                    if (v1251 == 4u)
                                    {
                                        v1270 = 4;
                                        v1271 = 3;
                                    }
                                    else
                                    {
                                        size_t v1267;
                                        size_t v1268;
                                        if (v1251 == 5u)
                                        {
                                            v1267 = 6;
                                            v1268 = 5;
                                        }
                                        else
                                        {
                                            size_t v1264;
                                            size_t v1265;
                                            if (v1251 == 6u)
                                            {
                                                v1264 = 9;
                                                v1265 = 8;
                                            }
                                            else
                                            {
                                                size_t v1261;
                                                size_t v1262;
                                                if (v1251 == 7u)
                                                {
                                                    v1261 = 16;
                                                    v1262 = 15;
                                                }
                                                else
                                                {
                                                    size_t v1258;
                                                    size_t v1259;
                                                    if (v1251 == 8u)
                                                    {
                                                        v1258 = 7;
                                                        v1259 = 4;
                                                    }
                                                    else
                                                    {
                                                        size_t v1255;
                                                        size_t v1256;
                                                        if (v1251 == 9u)
                                                        {
                                                            v1255 = 11;
                                                            v1256 = 8;
                                                        }
                                                        else
                                                        {
                                                            size_t v1252;
                                                            size_t v1253;
                                                            if (v1251 == 10u)
                                                            {
                                                                v1252 = 13;
                                                                v1253 = 8;
                                                            }
                                                            else
                                                            {
                                                                v1252 = 31;
                                                                v1253 = 16;
                                                            }

                                                            v1255 = v1252;
                                                            v1256 = v1253;
                                                        }

                                                        v1258 = v1255;
                                                        v1259 = v1256;
                                                    }

                                                    v1261 = v1258;
                                                    v1262 = v1259;
                                                }

                                                v1264 = v1261;
                                                v1265 = v1262;
                                            }

                                            v1267 = v1264;
                                            v1268 = v1265;
                                        }

                                        v1270 = v1267;
                                        v1271 = v1268;
                                    }

                                    v1273 = v1270;
                                    v1274 = v1271;
                                }

                                v1276 = v1273;
                                v1277 = v1274;
                            }

                            v1279 = v1276;
                            v1280 = v1277;
                        }

                        v1283 = v1279;
                        v1284 = v1280;
                    }

                    unsigned v1290;
                    if (std::get<0>(v667[5]))
                    {
                        const bool v1287 = (std::get<1>(std::get<1>(v667[5])) == true);
                        unsigned v1289;
                        if (v1287)
                        {
                            std::array<unsigned, 3> v1288;
                            v1288[0] = v614;
                            v1288[1] = v615;
                            v1288[2] = v616;
                            v1289 = v1288[std::get<0>(std::get<1>(v667[5]))];
                        }
                        else
                        {
                            v1289 = 0u;
                        }

                        v1290 = v1289;
                    }
                    else
                    {
                        v1290 = 0u;
                    }

                    size_t v1322;
                    size_t v1323;
                    if (v1290 == 0u)
                    {
                        v1322 = 1;
                        v1323 = 1;
                    }
                    else
                    {
                        size_t v1318;
                        size_t v1319;
                        if (v1290 == 1u)
                        {
                            v1318 = 1;
                            v1319 = 1;
                        }
                        else
                        {
                            size_t v1315;
                            size_t v1316;
                            if (v1290 == 2u)
                            {
                                v1315 = 3;
                                v1316 = 2;
                            }
                            else
                            {
                                size_t v1312;
                                size_t v1313;
                                if (v1290 == 3u)
                                {
                                    v1312 = 5;
                                    v1313 = 4;
                                }
                                else
                                {
                                    size_t v1309;
                                    size_t v1310;
                                    if (v1290 == 4u)
                                    {
                                        v1309 = 4;
                                        v1310 = 3;
                                    }
                                    else
                                    {
                                        size_t v1306;
                                        size_t v1307;
                                        if (v1290 == 5u)
                                        {
                                            v1306 = 6;
                                            v1307 = 5;
                                        }
                                        else
                                        {
                                            size_t v1303;
                                            size_t v1304;
                                            if (v1290 == 6u)
                                            {
                                                v1303 = 9;
                                                v1304 = 8;
                                            }
                                            else
                                            {
                                                size_t v1300;
                                                size_t v1301;
                                                if (v1290 == 7u)
                                                {
                                                    v1300 = 16;
                                                    v1301 = 15;
                                                }
                                                else
                                                {
                                                    size_t v1297;
                                                    size_t v1298;
                                                    if (v1290 == 8u)
                                                    {
                                                        v1297 = 7;
                                                        v1298 = 4;
                                                    }
                                                    else
                                                    {
                                                        size_t v1294;
                                                        size_t v1295;
                                                        if (v1290 == 9u)
                                                        {
                                                            v1294 = 11;
                                                            v1295 = 8;
                                                        }
                                                        else
                                                        {
                                                            size_t v1291;
                                                            size_t v1292;
                                                            if (v1290 == 10u)
                                                            {
                                                                v1291 = 13;
                                                                v1292 = 8;
                                                            }
                                                            else
                                                            {
                                                                v1291 = 31;
                                                                v1292 = 16;
                                                            }

                                                            v1294 = v1291;
                                                            v1295 = v1292;
                                                        }

                                                        v1297 = v1294;
                                                        v1298 = v1295;
                                                    }

                                                    v1300 = v1297;
                                                    v1301 = v1298;
                                                }

                                                v1303 = v1300;
                                                v1304 = v1301;
                                            }

                                            v1306 = v1303;
                                            v1307 = v1304;
                                        }

                                        v1309 = v1306;
                                        v1310 = v1307;
                                    }

                                    v1312 = v1309;
                                    v1313 = v1310;
                                }

                                v1315 = v1312;
                                v1316 = v1313;
                            }

                            v1318 = v1315;
                            v1319 = v1316;
                        }

                        v1322 = v1318;
                        v1323 = v1319;
                    }

                    const size_t v1326 = (static_cast<size_t>(v1283) * static_cast<size_t>(v1322));
                    const size_t v1327 = (static_cast<size_t>(v1284) * static_cast<size_t>(v1323));
                    const size_t v1328 = (static_cast<size_t>(v1327) + static_cast<size_t>(v1327));
                    unsigned v1332;
                    if (std::get<0>(v667[4]))
                    {
                        const bool v1329 = (std::get<1>(std::get<1>(v667[4])) == true);
                        unsigned v1331;
                        if (v1329)
                        {
                            std::array<unsigned, 3> v1330;
                            v1330[0] = v614;
                            v1330[1] = v615;
                            v1330[2] = v616;
                            v1331 = v1330[std::get<0>(std::get<1>(v667[4]))];
                        }
                        else
                        {
                            v1331 = 0u;
                        }

                        v1332 = v1331;
                    }
                    else
                    {
                        v1332 = 0u;
                    }

                    size_t v1366;
                    if (v1332 == 0u)
                    {
                        v1366 = 0;
                    }
                    else
                    {
                        size_t v1362;
                        if (v1332 == 1u)
                        {
                            v1362 = 1;
                        }
                        else
                        {
                            if (v1332 == 2u)
                            {
                            }
                            else
                            {
                                if (v1332 == 3u)
                                {
                                }
                                else
                                {
                                    if (v1332 == 4u)
                                    {
                                    }
                                    else
                                    {
                                        if (v1332 == 5u)
                                        {
                                        }
                                        else
                                        {
                                            if (v1332 == 6u)
                                            {
                                            }
                                            else
                                            {
                                                if (v1332 == 7u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v1332 == 8u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v1332 == 9u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                            if (v1332 == 10u)
                                                            {
                                                            }
                                                            else
                                                            {
                                                            }

                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                            v1362 = 0;
                        }

                        v1366 = v1362;
                    }

                    unsigned v1371;
                    if (std::get<0>(v667[5]))
                    {
                        const bool v1368 = (std::get<1>(std::get<1>(v667[5])) == true);
                        unsigned v1370;
                        if (v1368)
                        {
                            std::array<unsigned, 3> v1369;
                            v1369[0] = v614;
                            v1369[1] = v615;
                            v1369[2] = v616;
                            v1370 = v1369[std::get<0>(std::get<1>(v667[5]))];
                        }
                        else
                        {
                            v1370 = 0u;
                        }

                        v1371 = v1370;
                    }
                    else
                    {
                        v1371 = 0u;
                    }

                    size_t v1405;
                    if (v1371 == 0u)
                    {
                        v1405 = 0;
                    }
                    else
                    {
                        size_t v1401;
                        if (v1371 == 1u)
                        {
                            v1401 = 1;
                        }
                        else
                        {
                            if (v1371 == 2u)
                            {
                            }
                            else
                            {
                                if (v1371 == 3u)
                                {
                                }
                                else
                                {
                                    if (v1371 == 4u)
                                    {
                                    }
                                    else
                                    {
                                        if (v1371 == 5u)
                                        {
                                        }
                                        else
                                        {
                                            if (v1371 == 6u)
                                            {
                                            }
                                            else
                                            {
                                                if (v1371 == 7u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v1371 == 8u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v1371 == 9u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                            if (v1371 == 10u)
                                                            {
                                                            }
                                                            else
                                                            {
                                                            }

                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                            v1401 = 0;
                        }

                        v1405 = v1401;
                    }

                    const size_t v1407 = (static_cast<size_t>(v1366) + static_cast<size_t>(v1405));
                    unsigned v1411;
                    if (std::get<0>(v667[4]))
                    {
                        const bool v1408 = (std::get<1>(std::get<1>(v667[4])) == true);
                        unsigned v1410;
                        if (v1408)
                        {
                            std::array<unsigned, 3> v1409;
                            v1409[0] = v614;
                            v1409[1] = v615;
                            v1409[2] = v616;
                            v1410 = v1409[std::get<0>(std::get<1>(v667[4]))];
                        }
                        else
                        {
                            v1410 = 0u;
                        }

                        v1411 = v1410;
                    }
                    else
                    {
                        v1411 = 0u;
                    }

                    double v1446;
                    if (v1411 == 0u)
                    {
                        v1446 = 0.0;
                    }
                    else
                    {
                        double v1442;
                        if (v1411 == 1u)
                        {
                            v1442 = 0.0;
                        }
                        else
                        {
                            double v1438;
                            if (v1411 == 2u)
                            {
                                v1438 = 0x12b803473f7ad1p-53;
                            }
                            else
                            {
                                double v1435;
                                if (v1411 == 3u)
                                {
                                    v1435 = 0x149a784bcd1b8bp-54;
                                }
                                else
                                {
                                    double v1432;
                                    if (v1411 == 4u)
                                    {
                                        v1432 = 0x1a8ff971810a5ep-54;
                                    }
                                    else
                                    {
                                        double v1429;
                                        if (v1411 == 5u)
                                        {
                                            v1429 = 0x10d58e42b1da17p-54;
                                        }
                                        else
                                        {
                                            double v1426;
                                            if (v1411 == 6u)
                                            {
                                                v1426 = 0x15c01a39fbd688p-55;
                                            }
                                            else
                                            {
                                                double v1423;
                                                if (v1411 == 7u)
                                                {
                                                    v1423 = 0x17d60496cfbb4cp-56;
                                                }
                                                else
                                                {
                                                    double v1420;
                                                    if (v1411 == 8u)
                                                    {
                                                        v1420 = 0x19d5d9fd5010b3p-53;
                                                    }
                                                    else
                                                    {
                                                        double v1417;
                                                        if (v1411 == 9u)
                                                        {
                                                            v1417 = 0x1d6753e032ea0fp-54;
                                                        }
                                                        else
                                                        {
                                                            double v1414;
                                                            if (v1411 == 10u)
                                                            {
                                                                v1414 = 0x166a008e4788ccp-53;
                                                            }
                                                            else
                                                            {
                                                                v1414 = 0x1e88c6b3626a73p-53;
                                                            }

                                                            v1417 = v1414;
                                                        }

                                                        v1420 = v1417;
                                                    }

                                                    v1423 = v1420;
                                                }

                                                v1426 = v1423;
                                            }

                                            v1429 = v1426;
                                        }

                                        v1432 = v1429;
                                    }

                                    v1435 = v1432;
                                }

                                v1438 = v1435;
                            }

                            v1442 = v1438;
                        }

                        v1446 = v1442;
                    }

                    unsigned v1450;
                    if (std::get<0>(v667[5]))
                    {
                        const bool v1447 = (std::get<1>(std::get<1>(v667[5])) == true);
                        unsigned v1449;
                        if (v1447)
                        {
                            std::array<unsigned, 3> v1448;
                            v1448[0] = v614;
                            v1448[1] = v615;
                            v1448[2] = v616;
                            v1449 = v1448[std::get<0>(std::get<1>(v667[5]))];
                        }
                        else
                        {
                            v1449 = 0u;
                        }

                        v1450 = v1449;
                    }
                    else
                    {
                        v1450 = 0u;
                    }

                    double v1485;
                    if (v1450 == 0u)
                    {
                        v1485 = 0.0;
                    }
                    else
                    {
                        double v1481;
                        if (v1450 == 1u)
                        {
                            v1481 = 0.0;
                        }
                        else
                        {
                            double v1477;
                            if (v1450 == 2u)
                            {
                                v1477 = 0x12b803473f7ad1p-53;
                            }
                            else
                            {
                                double v1474;
                                if (v1450 == 3u)
                                {
                                    v1474 = 0x149a784bcd1b8bp-54;
                                }
                                else
                                {
                                    double v1471;
                                    if (v1450 == 4u)
                                    {
                                        v1471 = 0x1a8ff971810a5ep-54;
                                    }
                                    else
                                    {
                                        double v1468;
                                        if (v1450 == 5u)
                                        {
                                            v1468 = 0x10d58e42b1da17p-54;
                                        }
                                        else
                                        {
                                            double v1465;
                                            if (v1450 == 6u)
                                            {
                                                v1465 = 0x15c01a39fbd688p-55;
                                            }
                                            else
                                            {
                                                double v1462;
                                                if (v1450 == 7u)
                                                {
                                                    v1462 = 0x17d60496cfbb4cp-56;
                                                }
                                                else
                                                {
                                                    double v1459;
                                                    if (v1450 == 8u)
                                                    {
                                                        v1459 = 0x19d5d9fd5010b3p-53;
                                                    }
                                                    else
                                                    {
                                                        double v1456;
                                                        if (v1450 == 9u)
                                                        {
                                                            v1456 = 0x1d6753e032ea0fp-54;
                                                        }
                                                        else
                                                        {
                                                            double v1453;
                                                            if (v1450 == 10u)
                                                            {
                                                                v1453 = 0x166a008e4788ccp-53;
                                                            }
                                                            else
                                                            {
                                                                v1453 = 0x1e88c6b3626a73p-53;
                                                            }

                                                            v1456 = v1453;
                                                        }

                                                        v1459 = v1456;
                                                    }

                                                    v1462 = v1459;
                                                }

                                                v1465 = v1462;
                                            }

                                            v1468 = v1465;
                                        }

                                        v1471 = v1468;
                                    }

                                    v1474 = v1471;
                                }

                                v1477 = v1474;
                            }

                            v1481 = v1477;
                        }

                        v1485 = v1481;
                    }

                    const double v1486 = (v1446 + v1485);
                    const bool v1487 = (v1328 <= v1326);
                    size_t v1494;
                    size_t v1495;
                    double v1496;
                    if (v1487)
                    {
                        const size_t v1488 = (static_cast<size_t>(v1407) + static_cast<size_t>(1));
                        const bool v1489 = (v1326 == v1328);
                        bool v1490;
                        if (v1489)
                        {
                            v1490 = true;
                        }
                        else
                        {
                            v1490 = false;
                        }

                        const bool v1491 = (v1490 == true);
                        double v1493;
                        if (v1491)
                        {
                            v1493 = 0.0;
                        }
                        else
                        {
                            const double v1492 = (v1486 - 1.0);
                            v1493 = v1492;
                        }

                        v1494 = v1328;
                        v1495 = v1488;
                        v1496 = v1493;
                    }
                    else
                    {
                        v1494 = v1327;
                        v1495 = v1407;
                        v1496 = v1486;
                    }

                    const size_t v1497 = (static_cast<size_t>(v828) * static_cast<size_t>(v1077));
                    const size_t v1498 = (static_cast<size_t>(v996) * static_cast<size_t>(v1245));
                    const size_t v1499 = (static_cast<size_t>(v1498) + static_cast<size_t>(v1498));
                    const bool v1502 = (v1499 <= v1497);
                    size_t v1509;
                    if (v1502)
                    {
                        const bool v1504 = (v1497 == v1499);
                        bool v1505;
                        if (v1504)
                        {
                            v1505 = true;
                        }
                        else
                        {
                            v1505 = false;
                        }

                        const bool v1506 = (v1505 == true);
                        if (v1506)
                        {
                        }
                        else
                        {
                        }

                        v1509 = v1499;
                    }
                    else
                    {
                        v1509 = v1498;
                    }

                    const size_t v1512 = (static_cast<size_t>(v1497) * static_cast<size_t>(v1326));
                    const size_t v1513 = (static_cast<size_t>(v1509) * static_cast<size_t>(v1494));
                    const size_t v1514 = (static_cast<size_t>(v1513) + static_cast<size_t>(v1513));
                    const size_t v1515 = (static_cast<size_t>(v828) * static_cast<size_t>(v1077));
                    const size_t v1516 = (static_cast<size_t>(v996) * static_cast<size_t>(v1245));
                    const size_t v1517 = (static_cast<size_t>(v1516) + static_cast<size_t>(v1516));
                    const size_t v1518 = (static_cast<size_t>(v997) + static_cast<size_t>(v1246));
                    const bool v1520 = (v1517 <= v1515);
                    size_t v1528;
                    if (v1520)
                    {
                        const size_t v1521 = (static_cast<size_t>(v1518) + static_cast<size_t>(1));
                        const bool v1522 = (v1515 == v1517);
                        bool v1523;
                        if (v1522)
                        {
                            v1523 = true;
                        }
                        else
                        {
                            v1523 = false;
                        }

                        const bool v1524 = (v1523 == true);
                        if (v1524)
                        {
                        }
                        else
                        {
                        }

                        v1528 = v1521;
                    }
                    else
                    {
                        v1528 = v1518;
                    }

                    const size_t v1530 = (static_cast<size_t>(v1528) + static_cast<size_t>(v1495));
                    const size_t v1531 = (static_cast<size_t>(v828) * static_cast<size_t>(v1077));
                    const size_t v1532 = (static_cast<size_t>(v996) * static_cast<size_t>(v1245));
                    const size_t v1533 = (static_cast<size_t>(v1532) + static_cast<size_t>(v1532));
                    const double v1535 = (v998 + v1247);
                    const bool v1536 = (v1533 <= v1531);
                    double v1545;
                    if (v1536)
                    {
                        const bool v1538 = (v1531 == v1533);
                        bool v1539;
                        if (v1538)
                        {
                            v1539 = true;
                        }
                        else
                        {
                            v1539 = false;
                        }

                        const bool v1540 = (v1539 == true);
                        double v1542;
                        if (v1540)
                        {
                            v1542 = 0.0;
                        }
                        else
                        {
                            const double v1541 = (v1535 - 1.0);
                            v1542 = v1541;
                        }

                        v1545 = v1542;
                    }
                    else
                    {
                        v1545 = v1535;
                    }

                    const double v1546 = (v1545 + v1496);
                    const bool v1547 = (v1514 <= v1512);
                    size_t v1554;
                    size_t v1555;
                    double v1556;
                    if (v1547)
                    {
                        const size_t v1548 = (static_cast<size_t>(v1530) + static_cast<size_t>(1));
                        const bool v1549 = (v1512 == v1514);
                        bool v1550;
                        if (v1549)
                        {
                            v1550 = true;
                        }
                        else
                        {
                            v1550 = false;
                        }

                        const bool v1551 = (v1550 == true);
                        double v1553;
                        if (v1551)
                        {
                            v1553 = 0.0;
                        }
                        else
                        {
                            const double v1552 = (v1546 - 1.0);
                            v1553 = v1552;
                        }

                        v1554 = v1514;
                        v1555 = v1548;
                        v1556 = v1553;
                    }
                    else
                    {
                        v1554 = v1513;
                        v1555 = v1530;
                        v1556 = v1546;
                    }

                    std::get<0>(std::get<0>(state.m_logic.m_snd.m_entries[v666]))[0] = v721[0];
                    std::get<0>(std::get<0>(state.m_logic.m_snd.m_entries[v666]))[1] = v721[1];
                    std::get<0>(std::get<0>(state.m_logic.m_snd.m_entries[v666]))[2] = v721[2];
                    std::get<1>(std::get<0>(state.m_logic.m_snd.m_entries[v666]))[0] = v736[0];
                    std::get<1>(std::get<0>(state.m_logic.m_snd.m_entries[v666]))[1] = v736[1];
                    std::get<1>(std::get<0>(state.m_logic.m_snd.m_entries[v666]))[2] = v736[2];
                    std::get<0>(std::get<0>(std::get<1>(state.m_logic.m_snd.m_entries[v666]))) = v1512;
                    std::get<1>(std::get<0>(std::get<1>(state.m_logic.m_snd.m_entries[v666]))) = v1554;
                    std::get<1>(std::get<1>(state.m_logic.m_snd.m_entries[v666])) = v1555;
                    std::get<2>(std::get<1>(state.m_logic.m_snd.m_entries[v666])) = v1556;
                }

                std::array<size_t, 64> v1558;
                for (std::size_t v1559 = 0; v1559 < 64; ++v1559)
                {
                    v1558[v1559] = v1559;
                }

                [[maybe_unused]] std::array<size_t, 64> loop_v1560;
                loop_v1560 = v1558;
                for (std::size_t v1561 = 0; v1561 < 64; ++v1561)
                {
                    [[maybe_unused]] unsigned char loop_v1562;
                    loop_v1562 = static_cast<unsigned char>(0ULL);
                    for (std::size_t v1563 = 0; v1563 < 64; ++v1563)
                    {
                        const size_t v1570 = std::get<0>(std::get<0>(std::get<1>(state.m_logic.m_snd.m_entries[v1563])));
                        const size_t v1571 = std::get<1>(std::get<0>(std::get<1>(state.m_logic.m_snd.m_entries[v1563])));
                        const size_t v1572 = std::get<1>(std::get<1>(state.m_logic.m_snd.m_entries[v1563]));
                        const size_t v1580 = std::get<0>(std::get<0>(std::get<1>(state.m_logic.m_snd.m_entries[v1561])));
                        const size_t v1581 = std::get<1>(std::get<0>(std::get<1>(state.m_logic.m_snd.m_entries[v1561])));
                        const size_t v1582 = std::get<1>(std::get<1>(state.m_logic.m_snd.m_entries[v1561]));
                        const bool v1584 = (v1563 < v1561);
                        bool v1612;
                        if (v1584)
                        {
                            const std::int64_t v1585 = static_cast<std::int64_t>(v1582);
                            const std::int64_t v1586 = static_cast<std::int64_t>(v1572);
                            const bool v1587 = (v1585 == v1586);
                            bool v1588;
                            if (v1587)
                            {
                                v1588 = true;
                            }
                            else
                            {
                                v1588 = false;
                            }

                            bool v1597;
                            if (v1588)
                            {
                                const size_t v1589 = (static_cast<size_t>(v1580) * static_cast<size_t>(v1571));
                                const size_t v1590 = (static_cast<size_t>(v1570) * static_cast<size_t>(v1581));
                                const bool v1591 = (v1589 < v1590);
                                bool v1592;
                                if (v1591)
                                {
                                    v1592 = true;
                                }
                                else
                                {
                                    v1592 = false;
                                }

                                v1597 = v1592;
                            }
                            else
                            {
                                const std::int64_t v1593 = static_cast<std::int64_t>(v1582);
                                const std::int64_t v1594 = static_cast<std::int64_t>(v1572);
                                const bool v1595 = (v1593 < v1594);
                                bool v1596;
                                if (v1595)
                                {
                                    v1596 = true;
                                }
                                else
                                {
                                    v1596 = false;
                                }

                                v1597 = v1596;
                            }

                            const bool v1598 = !v1597;
                            v1612 = v1598;
                        }
                        else
                        {
                            const std::int64_t v1599 = static_cast<std::int64_t>(v1572);
                            const std::int64_t v1600 = static_cast<std::int64_t>(v1582);
                            const bool v1601 = (v1599 == v1600);
                            bool v1602;
                            if (v1601)
                            {
                                v1602 = true;
                            }
                            else
                            {
                                v1602 = false;
                            }

                            bool v1611;
                            if (v1602)
                            {
                                const size_t v1603 = (static_cast<size_t>(v1570) * static_cast<size_t>(v1581));
                                const size_t v1604 = (static_cast<size_t>(v1580) * static_cast<size_t>(v1571));
                                const bool v1605 = (v1603 < v1604);
                                bool v1606;
                                if (v1605)
                                {
                                    v1606 = true;
                                }
                                else
                                {
                                    v1606 = false;
                                }

                                v1611 = v1606;
                            }
                            else
                            {
                                const std::int64_t v1607 = static_cast<std::int64_t>(v1572);
                                const std::int64_t v1608 = static_cast<std::int64_t>(v1582);
                                const bool v1609 = (v1607 < v1608);
                                bool v1610;
                                if (v1609)
                                {
                                    v1610 = true;
                                }
                                else
                                {
                                    v1610 = false;
                                }

                                v1611 = v1610;
                            }

                            v1612 = v1611;
                        }

                        const bool v1613 = (v1612 == true);
                        unsigned char v1617;
                        if (v1613)
                        {
                            const size_t v1614 = static_cast<size_t>(loop_v1562);
                            const size_t v1615 = (static_cast<size_t>(v1614) + static_cast<size_t>(1));
                            const unsigned char v1616 = static_cast<unsigned char>((static_cast<unsigned long long>(v1615)) & 127ULL);
                            v1617 = v1616;
                        }
                        else
                        {
                            v1617 = loop_v1562;
                        }

                        loop_v1562 = v1617;
                    }

                    const size_t v1618 = static_cast<size_t>(loop_v1562);
                    loop_v1560[v1618] = v1561;
                }

                const std::array<size_t, 64> v1619 = loop_v1560;
                state.m_logic.m_snd.m_pitchOrder = v1619;
            }
            else
            {
            }

            const unsigned v1620 = state.m_logic.m_fst.m_operations[0].m_inputs[0];
            const unsigned v1621 = state.m_logic.m_fst.m_operations[0].m_inputs[1];
            const unsigned v1622 = state.m_logic.m_fst.m_operations[0].m_inputs[2];
            const unsigned v1623 = state.m_logic.m_fst.m_operations[0].m_inputs[3];
            const unsigned v1624 = state.m_logic.m_fst.m_operations[0].m_inputs[4];
            const unsigned v1625 = state.m_logic.m_fst.m_operations[0].m_inputs[5];
            const unsigned char v1626 = state.m_logic.m_fst.m_operations[0].m_rhs;
            const size_t v1627 = state.m_logic.m_fst.m_operations[0].m_target;
            const unsigned v1628 = state.m_logic.m_fst.m_operations[1].m_inputs[0];
            const unsigned v1629 = state.m_logic.m_fst.m_operations[1].m_inputs[1];
            const unsigned v1630 = state.m_logic.m_fst.m_operations[1].m_inputs[2];
            const unsigned v1631 = state.m_logic.m_fst.m_operations[1].m_inputs[3];
            const unsigned v1632 = state.m_logic.m_fst.m_operations[1].m_inputs[4];
            const unsigned v1633 = state.m_logic.m_fst.m_operations[1].m_inputs[5];
            const unsigned char v1634 = state.m_logic.m_fst.m_operations[1].m_rhs;
            const size_t v1635 = state.m_logic.m_fst.m_operations[1].m_target;
            const unsigned v1636 = state.m_logic.m_fst.m_operations[2].m_inputs[0];
            const unsigned v1637 = state.m_logic.m_fst.m_operations[2].m_inputs[1];
            const unsigned v1638 = state.m_logic.m_fst.m_operations[2].m_inputs[2];
            const unsigned v1639 = state.m_logic.m_fst.m_operations[2].m_inputs[3];
            const unsigned v1640 = state.m_logic.m_fst.m_operations[2].m_inputs[4];
            const unsigned v1641 = state.m_logic.m_fst.m_operations[2].m_inputs[5];
            const unsigned char v1642 = state.m_logic.m_fst.m_operations[2].m_rhs;
            const size_t v1643 = state.m_logic.m_fst.m_operations[2].m_target;
            const unsigned v1644 = state.m_logic.m_fst.m_operations[3].m_inputs[0];
            const unsigned v1645 = state.m_logic.m_fst.m_operations[3].m_inputs[1];
            const unsigned v1646 = state.m_logic.m_fst.m_operations[3].m_inputs[2];
            const unsigned v1647 = state.m_logic.m_fst.m_operations[3].m_inputs[3];
            const unsigned v1648 = state.m_logic.m_fst.m_operations[3].m_inputs[4];
            const unsigned v1649 = state.m_logic.m_fst.m_operations[3].m_inputs[5];
            const unsigned char v1650 = state.m_logic.m_fst.m_operations[3].m_rhs;
            const size_t v1651 = state.m_logic.m_fst.m_operations[3].m_target;
            const unsigned v1652 = state.m_logic.m_fst.m_operations[4].m_inputs[0];
            const unsigned v1653 = state.m_logic.m_fst.m_operations[4].m_inputs[1];
            const unsigned v1654 = state.m_logic.m_fst.m_operations[4].m_inputs[2];
            const unsigned v1655 = state.m_logic.m_fst.m_operations[4].m_inputs[3];
            const unsigned v1656 = state.m_logic.m_fst.m_operations[4].m_inputs[4];
            const unsigned v1657 = state.m_logic.m_fst.m_operations[4].m_inputs[5];
            const unsigned char v1658 = state.m_logic.m_fst.m_operations[4].m_rhs;
            const size_t v1659 = state.m_logic.m_fst.m_operations[4].m_target;
            const unsigned v1660 = state.m_logic.m_fst.m_operations[5].m_inputs[0];
            const unsigned v1661 = state.m_logic.m_fst.m_operations[5].m_inputs[1];
            const unsigned v1662 = state.m_logic.m_fst.m_operations[5].m_inputs[2];
            const unsigned v1663 = state.m_logic.m_fst.m_operations[5].m_inputs[3];
            const unsigned v1664 = state.m_logic.m_fst.m_operations[5].m_inputs[4];
            const unsigned v1665 = state.m_logic.m_fst.m_operations[5].m_inputs[5];
            const unsigned char v1666 = state.m_logic.m_fst.m_operations[5].m_rhs;
            const size_t v1667 = state.m_logic.m_fst.m_operations[5].m_target;
            std::array<size_t, 3> v1844;
            for (std::size_t v1845 = 0; v1845 < 3; ++v1845)
            {
                [[maybe_unused]] size_t loop_v1846;
                loop_v1846 = input.m_change.m_time.m_period[5];
                for (std::size_t v1847 = 0; v1847 < 6; ++v1847)
                {
                    const size_t v1848 = (static_cast<size_t>(3) * static_cast<size_t>(v1845));
                    const size_t v1849 = (static_cast<size_t>(v1848) + static_cast<size_t>(0));
                    const unsigned char v1850 = state.m_logic.m_snd.m_chooser[v1849].m_lens;
                    const bool v1853 = (((static_cast<unsigned long long>(v1850) >> v1847) & 1u) != 0);
                    bool v1868;
                    if (v1853)
                    {
                        v1868 = true;
                    }
                    else
                    {
                        const size_t v1854 = (static_cast<size_t>(3) * static_cast<size_t>(v1845));
                        const size_t v1855 = (static_cast<size_t>(v1854) + static_cast<size_t>(1));
                        const unsigned char v1856 = state.m_logic.m_snd.m_chooser[v1855].m_lens;
                        const bool v1859 = (((static_cast<unsigned long long>(v1856) >> v1847) & 1u) != 0);
                        bool v1867;
                        if (v1859)
                        {
                            v1867 = true;
                        }
                        else
                        {
                            const size_t v1860 = (static_cast<size_t>(3) * static_cast<size_t>(v1845));
                            const size_t v1861 = (static_cast<size_t>(v1860) + static_cast<size_t>(2));
                            const unsigned char v1862 = state.m_logic.m_snd.m_chooser[v1861].m_lens;
                            const bool v1865 = (((static_cast<unsigned long long>(v1862) >> v1847) & 1u) != 0);
                            bool v1866;
                            if (v1865)
                            {
                                v1866 = true;
                            }
                            else
                            {
                                v1866 = false;
                            }

                            v1867 = v1866;
                        }

                        v1868 = v1867;
                    }

                    bool v1871;
                    if (input.m_settings.m_arp.m_clock[v1845].m_present)
                    {
                        const bool v1869 = (input.m_settings.m_arp.m_clock[v1845].m_value == v1847);
                        bool v1870;
                        if (v1869)
                        {
                            v1870 = true;
                        }
                        else
                        {
                            v1870 = false;
                        }

                        v1871 = v1870;
                    }
                    else
                    {
                        v1871 = false;
                    }

                    bool v1872;
                    if (v1871)
                    {
                        v1872 = true;
                    }
                    else
                    {
                        v1872 = v1868;
                    }

                    const bool v1873 = (v1872 == true);
                    size_t v1875;
                    if (v1873)
                    {
                        const size_t v1874 = std::gcd<size_t, size_t>(loop_v1846, input.m_change.m_time.m_period[v1847]);
                        v1875 = v1874;
                    }
                    else
                    {
                        v1875 = loop_v1846;
                    }

                    loop_v1846 = v1875;
                }

                v1844[v1845] = loop_v1846;
            }

            std::array<std::tuple<bool, std::tuple<std::int64_t, unsigned>>, 3> v1876;
            for (std::size_t v1877 = 0; v1877 < 3; ++v1877)
            {
                const bool v1878 = (input.m_sample.m_clockRunning == true);
                bool v1900;
                std::int64_t v1901;
                unsigned v1902;
                if (v1878)
                {
                    bool v1879;
                    std::int64_t v1880;
                    std::int64_t v1881;
                    if (input.m_change.m_previousTick.m_present)
                    {
                        v1879 = true;
                        v1880 = input.m_change.m_previousTick.m_value;
                        v1881 = input.m_change.m_currentTick;
                    }
                    else
                    {
                        v1879 = false;
                        v1880 = std::int64_t{};
                        v1881 = std::int64_t{};
                    }

                    bool v1897;
                    std::int64_t v1898;
                    unsigned v1899;
                    if (v1879)
                    {
                        const std::int64_t v1882 = static_cast<std::int64_t>(v1844[v1877]);
                        const std::int64_t v1883 = CodegenInteger::FloorDiv(v1880, v1882);
                        const std::int64_t v1884 = CodegenInteger::FloorDiv(v1881, v1882);
                        const bool v1885 = (v1883 < v1884);
                        bool v1894;
                        std::int64_t v1895;
                        unsigned v1896;
                        if (v1885)
                        {
                            const std::int64_t v1886 = (static_cast<std::int64_t>(v1884) * static_cast<std::int64_t>(v1882));
                            v1894 = true;
                            v1895 = v1886;
                            v1896 = 0u;
                        }
                        else
                        {
                            const bool v1887 = (v1884 < v1883);
                            bool v1891;
                            std::int64_t v1892;
                            unsigned v1893;
                            if (v1887)
                            {
                                const std::int64_t v1888 = static_cast<std::int64_t>(1);
                                const std::int64_t v1889 = (static_cast<std::int64_t>(v1884) + static_cast<std::int64_t>(v1888));
                                const std::int64_t v1890 = (static_cast<std::int64_t>(v1889) * static_cast<std::int64_t>(v1882));
                                v1891 = true;
                                v1892 = v1890;
                                v1893 = 1u;
                            }
                            else
                            {
                                v1891 = false;
                                v1892 = std::int64_t{};
                                v1893 = unsigned{};
                            }

                            v1894 = v1891;
                            v1895 = v1892;
                            v1896 = v1893;
                        }

                        v1897 = v1894;
                        v1898 = v1895;
                        v1899 = v1896;
                    }
                    else
                    {
                        v1897 = false;
                        v1898 = std::int64_t{};
                        v1899 = unsigned{};
                    }

                    v1900 = v1897;
                    v1901 = v1898;
                    v1902 = v1899;
                }
                else
                {
                    v1900 = false;
                    v1901 = std::int64_t{};
                    v1902 = unsigned{};
                }

                std::get<0>(v1876[v1877]) = v1900;
                std::get<0>(std::get<1>(v1876[v1877])) = v1901;
                std::get<1>(std::get<1>(v1876[v1877])) = v1902;
            }

            bool v1903;
            std::int64_t v1904;
            std::int64_t v1905;
            if (input.m_change.m_previousTick.m_present)
            {
                v1903 = true;
                v1904 = input.m_change.m_previousTick.m_value;
                v1905 = input.m_change.m_currentTick;
            }
            else
            {
                v1903 = false;
                v1904 = std::int64_t{};
                v1905 = std::int64_t{};
            }

            bool v1908;
            if (v1903)
            {
                const bool v1906 = (v1904 < v1905);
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

            std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>>, 9> v1909;
            for (std::size_t v1910 = 0; v1910 < 9; ++v1910)
            {
                std::get<0>(v1909[v1910]) = false;
                std::get<0>(std::get<0>(std::get<0>(std::get<1>(v1909[v1910]))))[0] = std::uint8_t{};
                std::get<0>(std::get<0>(std::get<0>(std::get<1>(v1909[v1910]))))[1] = std::uint8_t{};
                std::get<0>(std::get<0>(std::get<0>(std::get<1>(v1909[v1910]))))[2] = std::uint8_t{};
                std::get<1>(std::get<0>(std::get<0>(std::get<1>(v1909[v1910]))))[0] = std::uint8_t{};
                std::get<1>(std::get<0>(std::get<0>(std::get<1>(v1909[v1910]))))[1] = std::uint8_t{};
                std::get<1>(std::get<0>(std::get<0>(std::get<1>(v1909[v1910]))))[2] = std::uint8_t{};
                std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v1909[v1910]))))) = size_t{};
                std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v1909[v1910]))))) = size_t{};
                std::get<1>(std::get<1>(std::get<0>(std::get<1>(v1909[v1910])))) = std::int64_t{};
                std::get<2>(std::get<1>(std::get<0>(std::get<1>(v1909[v1910])))) = double{};
                std::get<1>(std::get<1>(v1909[v1910])) = std::int64_t{};
                std::get<2>(std::get<1>(v1909[v1910])) = size_t{};
            }

            std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v1911;
            for (std::size_t v1912 = 0; v1912 < 3; ++v1912)
            {
                std::get<0>(v1911[v1912]) = false;
                std::get<0>(std::get<1>(v1911[v1912])) = std::int64_t{};
                std::get<0>(std::get<1>(std::get<1>(v1911[v1912]))) = static_cast<unsigned short>(0);
                std::get<1>(std::get<1>(std::get<1>(v1911[v1912]))) = bool{};
                std::get<2>(std::get<1>(std::get<1>(v1911[v1912]))) = static_cast<unsigned short>(0);
                std::get<3>(std::get<1>(std::get<1>(v1911[v1912])))[0] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1911[v1912])))[1] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1911[v1912])))[2] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1911[v1912])))[3] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1911[v1912])))[4] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1911[v1912])))[5] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1911[v1912])))[6] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1911[v1912])))[7] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1911[v1912])))[8] = size_t{};
            }

            bool v1913;
            if (input.m_sample.m_transportRunning)
            {
                v1913 = input.m_sample.m_clockRunning;
            }
            else
            {
                v1913 = false;
            }

            const bool v1914 = (v1913 == true);
            std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>>, 9> v3731;
            std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3732;
            if (v1914)
            {
                bool v1915;
                std::int64_t v1916;
                std::int64_t v1917;
                if (input.m_change.m_previousTick.m_present)
                {
                    v1915 = true;
                    v1916 = input.m_change.m_previousTick.m_value;
                    v1917 = input.m_change.m_currentTick;
                }
                else
                {
                    v1915 = false;
                    v1916 = std::int64_t{};
                    v1917 = std::int64_t{};
                }

                std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>>, 9> v3729;
                std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3730;
                if (v1915)
                {
                    const bool v1918 = (v1908 == true);
                    std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>>, 9> v3727;
                    std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3728;
                    if (v1918)
                    {
                        [[maybe_unused]] unsigned char loop_v1919;
                        loop_v1919 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v1920 = 0; v1920 < 6; ++v1920)
                        {
                            const std::int64_t v1921 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v1920]);
                            const std::int64_t v1922 = CodegenInteger::FloorDiv(v1916, v1921);
                            bool v1923;
                            size_t v1924;
                            if (input.m_change.m_time.m_rhythm[v1920].m_reset.m_present)
                            {
                                v1923 = true;
                                v1924 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v1920].m_reset.m_value];
                            }
                            else
                            {
                                v1923 = false;
                                v1924 = size_t{};
                            }

                            size_t v1931;
                            if (v1923)
                            {
                                const size_t v1925 = (static_cast<size_t>(v1924) % static_cast<size_t>(input.m_change.m_time.m_period[v1920]));
                                const bool v1926 = (v1925 == 0);
                                bool v1927;
                                if (v1926)
                                {
                                    v1927 = true;
                                }
                                else
                                {
                                    v1927 = false;
                                }

                                const bool v1928 = (v1927 == true);
                                size_t v1930;
                                if (v1928)
                                {
                                    const size_t v1929 = (static_cast<size_t>(v1924) / static_cast<size_t>(input.m_change.m_time.m_period[v1920]));
                                    v1930 = v1929;
                                }
                                else
                                {
                                    v1930 = 0;
                                }

                                v1931 = v1930;
                            }
                            else
                            {
                                v1931 = 0;
                            }

                            const bool v1932 = (0 < v1931);
                            std::int64_t v1935;
                            if (v1932)
                            {
                                const std::int64_t v1933 = static_cast<std::int64_t>(v1931);
                                const std::int64_t v1934 = CodegenInteger::FloorMod(v1922, v1933);
                                v1935 = v1934;
                            }
                            else
                            {
                                v1935 = v1922;
                            }

                            const std::int64_t v1936 = static_cast<std::int64_t>(input.m_change.m_time.m_rhythm[v1920].m_gates.m_size);
                            const std::int64_t v1937 = CodegenInteger::FloorMod(v1935, v1936);
                            const size_t v1938 = static_cast<size_t>(v1937);
                            const bool v1939 = (((((input.m_change.m_time.m_rhythm[v1920].m_gates.m_gate) >> v1938) & 1u) != 0) == true);
                            unsigned char v1942;
                            if (v1939)
                            {
                                const unsigned char v1940 = static_cast<unsigned char>((v1920 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v1920 : 0ULL) & 63ULL);
                                const unsigned char v1941 = (loop_v1919 | v1940);
                                v1942 = v1941;
                            }
                            else
                            {
                                v1942 = loop_v1919;
                            }

                            loop_v1919 = v1942;
                        }

                        std::array<std::tuple<size_t, size_t>, 3> v1943;
                        for (std::size_t v1944 = 0; v1944 < 3; ++v1944)
                        {
                            bool v1945;
                            size_t v1946;
                            if (input.m_settings.m_arp.m_clock[v1944].m_present)
                            {
                                v1945 = true;
                                v1946 = input.m_settings.m_arp.m_clock[v1944].m_value;
                            }
                            else
                            {
                                v1945 = false;
                                v1946 = size_t{};
                            }

                            size_t v1947;
                            if (v1945)
                            {
                                v1947 = v1946;
                            }
                            else
                            {
                                v1947 = 6;
                            }

                            bool v1948;
                            size_t v1949;
                            if (input.m_settings.m_arp.m_reset[v1944].m_present)
                            {
                                v1948 = true;
                                v1949 = input.m_settings.m_arp.m_reset[v1944].m_value;
                            }
                            else
                            {
                                v1948 = false;
                                v1949 = size_t{};
                            }

                            size_t v1950;
                            if (v1948)
                            {
                                v1950 = v1949;
                            }
                            else
                            {
                                v1950 = 6;
                            }

                            std::get<0>(v1943[v1944]) = v1947;
                            std::get<1>(v1943[v1944]) = v1950;
                        }

                        std::array<size_t, 3> v1951;
                        for (std::size_t v1952 = 0; v1952 < 3; ++v1952)
                        {
                            [[maybe_unused]] size_t loop_v1953;
                            loop_v1953 = v1952;
                            for (std::size_t v1954 = 0; v1954 < 3; ++v1954)
                            {
                                const bool v1955 = (v1954 < loop_v1953);
                                bool v1956;
                                if (v1955)
                                {
                                    v1956 = true;
                                }
                                else
                                {
                                    v1956 = false;
                                }

                                bool v1959;
                                if (v1956)
                                {
                                    const bool v1957 = (std::get<0>(v1943[v1954]) == std::get<0>(v1943[v1952]));
                                    bool v1958;
                                    if (v1957)
                                    {
                                        v1958 = true;
                                    }
                                    else
                                    {
                                        v1958 = false;
                                    }

                                    v1959 = v1958;
                                }
                                else
                                {
                                    v1959 = false;
                                }

                                bool v1962;
                                if (v1959)
                                {
                                    const bool v1960 = (std::get<1>(v1943[v1954]) == std::get<1>(v1943[v1952]));
                                    bool v1961;
                                    if (v1960)
                                    {
                                        v1961 = true;
                                    }
                                    else
                                    {
                                        v1961 = false;
                                    }

                                    v1962 = v1961;
                                }
                                else
                                {
                                    v1962 = false;
                                }

                                const bool v1963 = (v1962 == true);
                                size_t v1964;
                                if (v1963)
                                {
                                    v1964 = v1954;
                                }
                                else
                                {
                                    v1964 = loop_v1953;
                                }

                                loop_v1953 = v1964;
                            }

                            v1951[v1952] = loop_v1953;
                        }

                        std::array<std::tuple<size_t, std::int64_t>, 3> v1965;
                        for (std::size_t v1966 = 0; v1966 < 3; ++v1966)
                        {
                            const bool v1967 = (v1951[v1966] == v1966);
                            bool v1968;
                            if (v1967)
                            {
                                v1968 = true;
                            }
                            else
                            {
                                v1968 = false;
                            }

                            const bool v1969 = (v1968 == true);
                            size_t v1987;
                            std::int64_t v1988;
                            if (v1969)
                            {
                                size_t v1985;
                                std::int64_t v1986;
                                if (input.m_settings.m_arp.m_clock[v1966].m_present)
                                {
                                    const std::int64_t v1970 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v1966].m_value]);
                                    const std::int64_t v1971 = CodegenInteger::FloorDiv(v1916, v1970);
                                    bool v1972;
                                    size_t v1973;
                                    if (input.m_settings.m_arp.m_reset[v1966].m_present)
                                    {
                                        v1972 = true;
                                        v1973 = input.m_change.m_time.m_period[input.m_settings.m_arp.m_reset[v1966].m_value];
                                    }
                                    else
                                    {
                                        v1972 = false;
                                        v1973 = size_t{};
                                    }

                                    size_t v1980;
                                    if (v1972)
                                    {
                                        const size_t v1974 = (static_cast<size_t>(v1973) % static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v1966].m_value]));
                                        const bool v1975 = (v1974 == 0);
                                        bool v1976;
                                        if (v1975)
                                        {
                                            v1976 = true;
                                        }
                                        else
                                        {
                                            v1976 = false;
                                        }

                                        const bool v1977 = (v1976 == true);
                                        size_t v1979;
                                        if (v1977)
                                        {
                                            const size_t v1978 = (static_cast<size_t>(v1973) / static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v1966].m_value]));
                                            v1979 = v1978;
                                        }
                                        else
                                        {
                                            v1979 = 0;
                                        }

                                        v1980 = v1979;
                                    }
                                    else
                                    {
                                        v1980 = 0;
                                    }

                                    const bool v1981 = (0 < v1980);
                                    std::int64_t v1984;
                                    if (v1981)
                                    {
                                        const std::int64_t v1982 = static_cast<std::int64_t>(v1980);
                                        const std::int64_t v1983 = CodegenInteger::FloorMod(v1971, v1982);
                                        v1984 = v1983;
                                    }
                                    else
                                    {
                                        v1984 = v1971;
                                    }

                                    v1985 = v1980;
                                    v1986 = v1984;
                                }
                                else
                                {
                                    v1985 = 0;
                                    v1986 = static_cast<std::int64_t>(0LL);
                                }

                                v1987 = v1985;
                                v1988 = v1986;
                            }
                            else
                            {
                                v1987 = 0;
                                v1988 = static_cast<std::int64_t>(0LL);
                            }

                            std::get<0>(v1965[v1966]) = v1987;
                            std::get<1>(v1965[v1966]) = v1988;
                        }

                        std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v1989;
                        for (std::size_t v1990 = 0; v1990 < 9; ++v1990)
                        {
                            const size_t v1991 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                            const bool v1992 = !input.m_settings.m_arp.m_clock[v1991].m_present;
                            const bool v1993 = (v1992 == true);
                            double v2257;
                            if (v1993)
                            {
                                const bool v1994 = (input.m_settings.m_arp.m_settings[v1990].m_cycle == true);
                                double v2076;
                                if (v1994)
                                {
                                    [[maybe_unused]] unsigned char loop_v1995;
                                    loop_v1995 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v1996 = 0; v1996 < 8; ++v1996)
                                    {
                                        const bool v1997 = (((((input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_gate) >> v1996) & 1u) != 0) == true);
                                        unsigned char v2001;
                                        if (v1997)
                                        {
                                            const size_t v1998 = static_cast<size_t>(loop_v1995);
                                            const size_t v1999 = (static_cast<size_t>(v1998) + static_cast<size_t>(1));
                                            const unsigned char v2000 = static_cast<unsigned char>((static_cast<unsigned long long>(v1999)) & 127ULL);
                                            v2001 = v2000;
                                        }
                                        else
                                        {
                                            v2001 = loop_v1995;
                                        }

                                        loop_v1995 = v2001;
                                    }

                                    const size_t v2002 = static_cast<size_t>(loop_v1995);
                                    const bool v2003 = (input.m_settings.m_arp.m_settings[v1990].m_retro == true);
                                    std::int64_t v2006;
                                    if (v2003)
                                    {
                                        const std::int64_t v2004 = static_cast<std::int64_t>(v2002);
                                        const std::int64_t v2005 = (static_cast<std::int64_t>(v2004) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2006 = v2005;
                                    }
                                    else
                                    {
                                        v2006 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2007 = static_cast<double>(v2006);
                                    const double v2008 = (v2007 * input.m_settings.m_arp.m_settings[v1990].m_interval);
                                    const double v2009 = (input.m_settings.m_arp.m_settings[v1990].m_offset + v2008);
                                    const double v2010 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2011 = (v2010 * input.m_settings.m_arp.m_settings[v1990].m_pageInterval);
                                    const double v2012 = (v2009 + v2011);
                                    [[maybe_unused]] unsigned char loop_v2013;
                                    loop_v2013 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2014 = 0; v2014 < 8; ++v2014)
                                    {
                                        const bool v2015 = (((((input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_gate) >> v2014) & 1u) != 0) == true);
                                        unsigned char v2019;
                                        if (v2015)
                                        {
                                            const size_t v2016 = static_cast<size_t>(loop_v2013);
                                            const size_t v2017 = (static_cast<size_t>(v2016) + static_cast<size_t>(1));
                                            const unsigned char v2018 = static_cast<unsigned char>((static_cast<unsigned long long>(v2017)) & 127ULL);
                                            v2019 = v2018;
                                        }
                                        else
                                        {
                                            v2019 = loop_v2013;
                                        }

                                        loop_v2013 = v2019;
                                    }

                                    const size_t v2020 = static_cast<size_t>(loop_v2013);
                                    const bool v2021 = (input.m_settings.m_arp.m_settings[v1990].m_retro == true);
                                    std::int64_t v2024;
                                    if (v2021)
                                    {
                                        const std::int64_t v2022 = static_cast<std::int64_t>(v2020);
                                        const std::int64_t v2023 = (static_cast<std::int64_t>(v2022) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2024 = v2023;
                                    }
                                    else
                                    {
                                        v2024 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2025 = static_cast<double>(v2024);
                                    const double v2026 = (v2025 * input.m_settings.m_arp.m_settings[v1990].m_interval);
                                    const double v2027 = (input.m_settings.m_arp.m_settings[v1990].m_offset + v2026);
                                    const double v2028 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2029 = (v2028 * input.m_settings.m_arp.m_settings[v1990].m_pageInterval);
                                    const double v2030 = (v2027 + v2029);
                                    const double v2031 = (v2030 / 0x10000000000000p-51);
                                    const double v2032 = std::floor(v2031);
                                    const double v2033 = (0x10000000000000p-51 * v2032);
                                    const double v2034 = (v2012 - v2033);
                                    const bool v2035 = (1.0 < v2034);
                                    double v2037;
                                    if (v2035)
                                    {
                                        const double v2036 = (0x10000000000000p-51 - v2034);
                                        v2037 = v2036;
                                    }
                                    else
                                    {
                                        v2037 = v2034;
                                    }

                                    v2076 = v2037;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v2038;
                                    loop_v2038 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2039 = 0; v2039 < 8; ++v2039)
                                    {
                                        const bool v2040 = (((((input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_gate) >> v2039) & 1u) != 0) == true);
                                        unsigned char v2044;
                                        if (v2040)
                                        {
                                            const size_t v2041 = static_cast<size_t>(loop_v2038);
                                            const size_t v2042 = (static_cast<size_t>(v2041) + static_cast<size_t>(1));
                                            const unsigned char v2043 = static_cast<unsigned char>((static_cast<unsigned long long>(v2042)) & 127ULL);
                                            v2044 = v2043;
                                        }
                                        else
                                        {
                                            v2044 = loop_v2038;
                                        }

                                        loop_v2038 = v2044;
                                    }

                                    const size_t v2045 = static_cast<size_t>(loop_v2038);
                                    const bool v2046 = (input.m_settings.m_arp.m_settings[v1990].m_retro == true);
                                    std::int64_t v2049;
                                    if (v2046)
                                    {
                                        const std::int64_t v2047 = static_cast<std::int64_t>(v2045);
                                        const std::int64_t v2048 = (static_cast<std::int64_t>(v2047) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2049 = v2048;
                                    }
                                    else
                                    {
                                        v2049 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2050 = static_cast<double>(v2049);
                                    const double v2051 = (v2050 * input.m_settings.m_arp.m_settings[v1990].m_interval);
                                    const double v2052 = (input.m_settings.m_arp.m_settings[v1990].m_offset + v2051);
                                    const double v2053 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2054 = (v2053 * input.m_settings.m_arp.m_settings[v1990].m_pageInterval);
                                    const double v2055 = (v2052 + v2054);
                                    [[maybe_unused]] unsigned char loop_v2056;
                                    loop_v2056 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2057 = 0; v2057 < 8; ++v2057)
                                    {
                                        const bool v2058 = (((((input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_gate) >> v2057) & 1u) != 0) == true);
                                        unsigned char v2062;
                                        if (v2058)
                                        {
                                            const size_t v2059 = static_cast<size_t>(loop_v2056);
                                            const size_t v2060 = (static_cast<size_t>(v2059) + static_cast<size_t>(1));
                                            const unsigned char v2061 = static_cast<unsigned char>((static_cast<unsigned long long>(v2060)) & 127ULL);
                                            v2062 = v2061;
                                        }
                                        else
                                        {
                                            v2062 = loop_v2056;
                                        }

                                        loop_v2056 = v2062;
                                    }

                                    const size_t v2063 = static_cast<size_t>(loop_v2056);
                                    const bool v2064 = (input.m_settings.m_arp.m_settings[v1990].m_retro == true);
                                    std::int64_t v2067;
                                    if (v2064)
                                    {
                                        const std::int64_t v2065 = static_cast<std::int64_t>(v2063);
                                        const std::int64_t v2066 = (static_cast<std::int64_t>(v2065) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2067 = v2066;
                                    }
                                    else
                                    {
                                        v2067 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2068 = static_cast<double>(v2067);
                                    const double v2069 = (v2068 * input.m_settings.m_arp.m_settings[v1990].m_interval);
                                    const double v2070 = (input.m_settings.m_arp.m_settings[v1990].m_offset + v2069);
                                    const double v2071 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2072 = (v2071 * input.m_settings.m_arp.m_settings[v1990].m_pageInterval);
                                    const double v2073 = (v2070 + v2072);
                                    const double v2074 = std::floor(v2073);
                                    const double v2075 = (v2055 - v2074);
                                    v2076 = v2075;
                                }

                                const bool v2077 = (input.m_settings.m_arp.m_settings[v1990].m_invert == true);
                                double v2079;
                                if (v2077)
                                {
                                    const double v2078 = (1.0 - v2076);
                                    v2079 = v2078;
                                }
                                else
                                {
                                    v2079 = v2076;
                                }

                                const double v2080 = (input.m_settings.m_arp.m_settings[v1990].m_max - input.m_settings.m_arp.m_settings[v1990].m_min);
                                const double v2081 = (v2079 * v2080);
                                const double v2082 = (input.m_settings.m_arp.m_settings[v1990].m_min + v2081);
                                v2257 = v2082;
                            }
                            else
                            {
                                const std::int64_t v2083 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_size);
                                const size_t v2084 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                                const std::int64_t v2085 = CodegenInteger::FloorMod(std::get<1>(v1965[v1951[v2084]]), v2083);
                                const size_t v2086 = static_cast<size_t>(v2085);
                                const std::int64_t v2087 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_size);
                                const size_t v2088 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                                const std::int64_t v2089 = CodegenInteger::FloorDiv(std::get<1>(v1965[v1951[v2088]]), v2087);
                                [[maybe_unused]] unsigned char loop_v2090;
                                loop_v2090 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v2091 = 0; v2091 < 8; ++v2091)
                                {
                                    const bool v2092 = (v2091 <= v2086);
                                    bool v2093;
                                    if (v2092)
                                    {
                                        v2093 = true;
                                    }
                                    else
                                    {
                                        v2093 = false;
                                    }

                                    bool v2094;
                                    if (v2093)
                                    {
                                        v2094 = ((((input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_gate) >> v2091) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v2094 = false;
                                    }

                                    const bool v2095 = (v2094 == true);
                                    unsigned char v2099;
                                    if (v2095)
                                    {
                                        const size_t v2096 = static_cast<size_t>(loop_v2090);
                                        const size_t v2097 = (static_cast<size_t>(v2096) + static_cast<size_t>(1));
                                        const unsigned char v2098 = static_cast<unsigned char>((static_cast<unsigned long long>(v2097)) & 127ULL);
                                        v2099 = v2098;
                                    }
                                    else
                                    {
                                        v2099 = loop_v2090;
                                    }

                                    loop_v2090 = v2099;
                                }

                                const size_t v2100 = static_cast<size_t>(loop_v2090);
                                const std::int64_t v2101 = static_cast<std::int64_t>(v2100);
                                const std::int64_t v2102 = (static_cast<std::int64_t>(v2101) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const bool v2103 = (((((input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_gate) >> v2086) & 1u) != 0) == true);
                                std::int64_t v2166;
                                std::int64_t v2167;
                                if (v2103)
                                {
                                    v2166 = v2089;
                                    v2167 = v2102;
                                }
                                else
                                {
                                    const size_t v2104 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_size));
                                    const size_t v2105 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                                    const bool v2106 = (std::get<0>(v1965[v1951[v2105]]) == 0);
                                    bool v2107;
                                    if (v2106)
                                    {
                                        v2107 = true;
                                    }
                                    else
                                    {
                                        v2107 = false;
                                    }

                                    const bool v2108 = (v2107 == true);
                                    size_t v2113;
                                    if (v2108)
                                    {
                                        v2113 = input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_size;
                                    }
                                    else
                                    {
                                        const size_t v2109 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                                        const bool v2110 = (v2104 <= std::get<0>(v1965[v1951[v2109]]));
                                        size_t v2112;
                                        if (v2110)
                                        {
                                            v2112 = v2104;
                                        }
                                        else
                                        {
                                            const size_t v2111 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                                            v2112 = std::get<0>(v1965[v1951[v2111]]);
                                        }

                                        v2113 = v2112;
                                    }

                                    struct loop_v2114_Type
                                    {
                                        size_t m_rhythmSlot;
                                        std::int64_t m_motivePosition;
                                        std::int64_t m_noteIndex;
                                    };

                                    [[maybe_unused]] loop_v2114_Type loop_v2114;
                                    loop_v2114.m_rhythmSlot = v2086;
                                    loop_v2114.m_motivePosition = static_cast<std::int64_t>(0LL);
                                    loop_v2114.m_noteIndex = static_cast<std::int64_t>(0LL);
                                    for (std::size_t v2115 = 0; v2115 < 15; ++v2115)
                                    {
                                        const size_t v2116 = (static_cast<size_t>(15) - static_cast<size_t>(v2115));
                                        const bool v2117 = (v2116 < v2113);
                                        size_t v2162;
                                        std::int64_t v2163;
                                        std::int64_t v2164;
                                        if (v2117)
                                        {
                                            const std::int64_t v2118 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_size);
                                            const std::int64_t v2119 = static_cast<std::int64_t>(v2116);
                                            const size_t v2120 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                                            const std::int64_t v2121 = (static_cast<std::int64_t>(std::get<1>(v1965[v1951[v2120]])) - static_cast<std::int64_t>(v2119));
                                            const size_t v2122 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                                            const bool v2123 = (0 < std::get<0>(v1965[v1951[v2122]]));
                                            std::int64_t v2129;
                                            if (v2123)
                                            {
                                                const bool v2124 = (v2121 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v2128;
                                                if (v2124)
                                                {
                                                    const size_t v2125 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                                                    const std::int64_t v2126 = static_cast<std::int64_t>(std::get<0>(v1965[v1951[v2125]]));
                                                    const std::int64_t v2127 = (static_cast<std::int64_t>(v2121) + static_cast<std::int64_t>(v2126));
                                                    v2128 = v2127;
                                                }
                                                else
                                                {
                                                    v2128 = v2121;
                                                }

                                                v2129 = v2128;
                                            }
                                            else
                                            {
                                                v2129 = v2121;
                                            }

                                            const std::int64_t v2130 = CodegenInteger::FloorMod(v2129, v2118);
                                            const size_t v2131 = static_cast<size_t>(v2130);
                                            const std::int64_t v2132 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_size);
                                            const std::int64_t v2133 = static_cast<std::int64_t>(v2116);
                                            const size_t v2134 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                                            const std::int64_t v2135 = (static_cast<std::int64_t>(std::get<1>(v1965[v1951[v2134]])) - static_cast<std::int64_t>(v2133));
                                            const size_t v2136 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                                            const bool v2137 = (0 < std::get<0>(v1965[v1951[v2136]]));
                                            std::int64_t v2143;
                                            if (v2137)
                                            {
                                                const bool v2138 = (v2135 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v2142;
                                                if (v2138)
                                                {
                                                    const size_t v2139 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                                                    const std::int64_t v2140 = static_cast<std::int64_t>(std::get<0>(v1965[v1951[v2139]]));
                                                    const std::int64_t v2141 = (static_cast<std::int64_t>(v2135) + static_cast<std::int64_t>(v2140));
                                                    v2142 = v2141;
                                                }
                                                else
                                                {
                                                    v2142 = v2135;
                                                }

                                                v2143 = v2142;
                                            }
                                            else
                                            {
                                                v2143 = v2135;
                                            }

                                            const std::int64_t v2144 = CodegenInteger::FloorDiv(v2143, v2132);
                                            [[maybe_unused]] unsigned char loop_v2145;
                                            loop_v2145 = static_cast<unsigned char>(0ULL);
                                            for (std::size_t v2146 = 0; v2146 < 8; ++v2146)
                                            {
                                                const bool v2147 = (v2146 <= v2131);
                                                bool v2148;
                                                if (v2147)
                                                {
                                                    v2148 = true;
                                                }
                                                else
                                                {
                                                    v2148 = false;
                                                }

                                                bool v2149;
                                                if (v2148)
                                                {
                                                    v2149 = ((((input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_gate) >> v2146) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v2149 = false;
                                                }

                                                const bool v2150 = (v2149 == true);
                                                unsigned char v2154;
                                                if (v2150)
                                                {
                                                    const size_t v2151 = static_cast<size_t>(loop_v2145);
                                                    const size_t v2152 = (static_cast<size_t>(v2151) + static_cast<size_t>(1));
                                                    const unsigned char v2153 = static_cast<unsigned char>((static_cast<unsigned long long>(v2152)) & 127ULL);
                                                    v2154 = v2153;
                                                }
                                                else
                                                {
                                                    v2154 = loop_v2145;
                                                }

                                                loop_v2145 = v2154;
                                            }

                                            const size_t v2155 = static_cast<size_t>(loop_v2145);
                                            const std::int64_t v2156 = static_cast<std::int64_t>(v2155);
                                            const std::int64_t v2157 = (static_cast<std::int64_t>(v2156) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const bool v2158 = (((((input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_gate) >> v2131) & 1u) != 0) == true);
                                            size_t v2159;
                                            std::int64_t v2160;
                                            std::int64_t v2161;
                                            if (v2158)
                                            {
                                                v2159 = v2131;
                                                v2160 = v2144;
                                                v2161 = v2157;
                                            }
                                            else
                                            {
                                                v2159 = loop_v2114.m_rhythmSlot;
                                                v2160 = loop_v2114.m_motivePosition;
                                                v2161 = loop_v2114.m_noteIndex;
                                            }

                                            v2162 = v2159;
                                            v2163 = v2160;
                                            v2164 = v2161;
                                        }
                                        else
                                        {
                                            v2162 = loop_v2114.m_rhythmSlot;
                                            v2163 = loop_v2114.m_motivePosition;
                                            v2164 = loop_v2114.m_noteIndex;
                                        }

                                        loop_v2114.m_rhythmSlot = v2162;
                                        loop_v2114.m_motivePosition = v2163;
                                        loop_v2114.m_noteIndex = v2164;
                                    }

                                    v2166 = loop_v2114.m_motivePosition;
                                    v2167 = loop_v2114.m_noteIndex;
                                }

                                const bool v2168 = (input.m_settings.m_arp.m_settings[v1990].m_cycle == true);
                                double v2250;
                                if (v2168)
                                {
                                    [[maybe_unused]] unsigned char loop_v2169;
                                    loop_v2169 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2170 = 0; v2170 < 8; ++v2170)
                                    {
                                        const bool v2171 = (((((input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_gate) >> v2170) & 1u) != 0) == true);
                                        unsigned char v2175;
                                        if (v2171)
                                        {
                                            const size_t v2172 = static_cast<size_t>(loop_v2169);
                                            const size_t v2173 = (static_cast<size_t>(v2172) + static_cast<size_t>(1));
                                            const unsigned char v2174 = static_cast<unsigned char>((static_cast<unsigned long long>(v2173)) & 127ULL);
                                            v2175 = v2174;
                                        }
                                        else
                                        {
                                            v2175 = loop_v2169;
                                        }

                                        loop_v2169 = v2175;
                                    }

                                    const size_t v2176 = static_cast<size_t>(loop_v2169);
                                    const bool v2177 = (input.m_settings.m_arp.m_settings[v1990].m_retro == true);
                                    std::int64_t v2180;
                                    if (v2177)
                                    {
                                        const std::int64_t v2178 = static_cast<std::int64_t>(v2176);
                                        const std::int64_t v2179 = (static_cast<std::int64_t>(v2178) - static_cast<std::int64_t>(v2167));
                                        v2180 = v2179;
                                    }
                                    else
                                    {
                                        v2180 = v2167;
                                    }

                                    const double v2181 = static_cast<double>(v2180);
                                    const double v2182 = (v2181 * input.m_settings.m_arp.m_settings[v1990].m_interval);
                                    const double v2183 = (input.m_settings.m_arp.m_settings[v1990].m_offset + v2182);
                                    const double v2184 = static_cast<double>(v2166);
                                    const double v2185 = (v2184 * input.m_settings.m_arp.m_settings[v1990].m_pageInterval);
                                    const double v2186 = (v2183 + v2185);
                                    [[maybe_unused]] unsigned char loop_v2187;
                                    loop_v2187 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2188 = 0; v2188 < 8; ++v2188)
                                    {
                                        const bool v2189 = (((((input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_gate) >> v2188) & 1u) != 0) == true);
                                        unsigned char v2193;
                                        if (v2189)
                                        {
                                            const size_t v2190 = static_cast<size_t>(loop_v2187);
                                            const size_t v2191 = (static_cast<size_t>(v2190) + static_cast<size_t>(1));
                                            const unsigned char v2192 = static_cast<unsigned char>((static_cast<unsigned long long>(v2191)) & 127ULL);
                                            v2193 = v2192;
                                        }
                                        else
                                        {
                                            v2193 = loop_v2187;
                                        }

                                        loop_v2187 = v2193;
                                    }

                                    const size_t v2194 = static_cast<size_t>(loop_v2187);
                                    const bool v2195 = (input.m_settings.m_arp.m_settings[v1990].m_retro == true);
                                    std::int64_t v2198;
                                    if (v2195)
                                    {
                                        const std::int64_t v2196 = static_cast<std::int64_t>(v2194);
                                        const std::int64_t v2197 = (static_cast<std::int64_t>(v2196) - static_cast<std::int64_t>(v2167));
                                        v2198 = v2197;
                                    }
                                    else
                                    {
                                        v2198 = v2167;
                                    }

                                    const double v2199 = static_cast<double>(v2198);
                                    const double v2200 = (v2199 * input.m_settings.m_arp.m_settings[v1990].m_interval);
                                    const double v2201 = (input.m_settings.m_arp.m_settings[v1990].m_offset + v2200);
                                    const double v2202 = static_cast<double>(v2166);
                                    const double v2203 = (v2202 * input.m_settings.m_arp.m_settings[v1990].m_pageInterval);
                                    const double v2204 = (v2201 + v2203);
                                    const double v2205 = (v2204 / 0x10000000000000p-51);
                                    const double v2206 = std::floor(v2205);
                                    const double v2207 = (0x10000000000000p-51 * v2206);
                                    const double v2208 = (v2186 - v2207);
                                    const bool v2209 = (1.0 < v2208);
                                    double v2211;
                                    if (v2209)
                                    {
                                        const double v2210 = (0x10000000000000p-51 - v2208);
                                        v2211 = v2210;
                                    }
                                    else
                                    {
                                        v2211 = v2208;
                                    }

                                    v2250 = v2211;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v2212;
                                    loop_v2212 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2213 = 0; v2213 < 8; ++v2213)
                                    {
                                        const bool v2214 = (((((input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_gate) >> v2213) & 1u) != 0) == true);
                                        unsigned char v2218;
                                        if (v2214)
                                        {
                                            const size_t v2215 = static_cast<size_t>(loop_v2212);
                                            const size_t v2216 = (static_cast<size_t>(v2215) + static_cast<size_t>(1));
                                            const unsigned char v2217 = static_cast<unsigned char>((static_cast<unsigned long long>(v2216)) & 127ULL);
                                            v2218 = v2217;
                                        }
                                        else
                                        {
                                            v2218 = loop_v2212;
                                        }

                                        loop_v2212 = v2218;
                                    }

                                    const size_t v2219 = static_cast<size_t>(loop_v2212);
                                    const bool v2220 = (input.m_settings.m_arp.m_settings[v1990].m_retro == true);
                                    std::int64_t v2223;
                                    if (v2220)
                                    {
                                        const std::int64_t v2221 = static_cast<std::int64_t>(v2219);
                                        const std::int64_t v2222 = (static_cast<std::int64_t>(v2221) - static_cast<std::int64_t>(v2167));
                                        v2223 = v2222;
                                    }
                                    else
                                    {
                                        v2223 = v2167;
                                    }

                                    const double v2224 = static_cast<double>(v2223);
                                    const double v2225 = (v2224 * input.m_settings.m_arp.m_settings[v1990].m_interval);
                                    const double v2226 = (input.m_settings.m_arp.m_settings[v1990].m_offset + v2225);
                                    const double v2227 = static_cast<double>(v2166);
                                    const double v2228 = (v2227 * input.m_settings.m_arp.m_settings[v1990].m_pageInterval);
                                    const double v2229 = (v2226 + v2228);
                                    [[maybe_unused]] unsigned char loop_v2230;
                                    loop_v2230 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2231 = 0; v2231 < 8; ++v2231)
                                    {
                                        const bool v2232 = (((((input.m_settings.m_arp.m_settings[v1990].m_rhythm.m_gate) >> v2231) & 1u) != 0) == true);
                                        unsigned char v2236;
                                        if (v2232)
                                        {
                                            const size_t v2233 = static_cast<size_t>(loop_v2230);
                                            const size_t v2234 = (static_cast<size_t>(v2233) + static_cast<size_t>(1));
                                            const unsigned char v2235 = static_cast<unsigned char>((static_cast<unsigned long long>(v2234)) & 127ULL);
                                            v2236 = v2235;
                                        }
                                        else
                                        {
                                            v2236 = loop_v2230;
                                        }

                                        loop_v2230 = v2236;
                                    }

                                    const size_t v2237 = static_cast<size_t>(loop_v2230);
                                    const bool v2238 = (input.m_settings.m_arp.m_settings[v1990].m_retro == true);
                                    std::int64_t v2241;
                                    if (v2238)
                                    {
                                        const std::int64_t v2239 = static_cast<std::int64_t>(v2237);
                                        const std::int64_t v2240 = (static_cast<std::int64_t>(v2239) - static_cast<std::int64_t>(v2167));
                                        v2241 = v2240;
                                    }
                                    else
                                    {
                                        v2241 = v2167;
                                    }

                                    const double v2242 = static_cast<double>(v2241);
                                    const double v2243 = (v2242 * input.m_settings.m_arp.m_settings[v1990].m_interval);
                                    const double v2244 = (input.m_settings.m_arp.m_settings[v1990].m_offset + v2243);
                                    const double v2245 = static_cast<double>(v2166);
                                    const double v2246 = (v2245 * input.m_settings.m_arp.m_settings[v1990].m_pageInterval);
                                    const double v2247 = (v2244 + v2246);
                                    const double v2248 = std::floor(v2247);
                                    const double v2249 = (v2229 - v2248);
                                    v2250 = v2249;
                                }

                                const bool v2251 = (input.m_settings.m_arp.m_settings[v1990].m_invert == true);
                                double v2253;
                                if (v2251)
                                {
                                    const double v2252 = (1.0 - v2250);
                                    v2253 = v2252;
                                }
                                else
                                {
                                    v2253 = v2250;
                                }

                                const double v2254 = (input.m_settings.m_arp.m_settings[v1990].m_max - input.m_settings.m_arp.m_settings[v1990].m_min);
                                const double v2255 = (v2253 * v2254);
                                const double v2256 = (input.m_settings.m_arp.m_settings[v1990].m_min + v2255);
                                v2257 = v2256;
                            }

                            const size_t v2258 = (static_cast<size_t>(v1990) / static_cast<size_t>(3));
                            [[maybe_unused]] const auto v2259 = SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd, v1990, loop_v1919, v2257);
                            std::get<0>(std::get<0>(v1989[v1990])) = v1916;
                            std::get<1>(std::get<0>(v1989[v1990])) = loop_v1919;
                            std::get<0>(std::get<2>(std::get<0>(v1989[v1990]))) = std::get<0>(v1965[v1951[v2258]]);
                            std::get<1>(std::get<2>(std::get<0>(v1989[v1990]))) = std::get<1>(v1965[v1951[v2258]]);
                            std::get<1>(v1989[v1990]) = v2257;
                            std::get<0>(std::get<0>(std::get<2>(v1989[v1990])))[0] = v2259.m_selectedSection.m_high[0];
                            std::get<0>(std::get<0>(std::get<2>(v1989[v1990])))[1] = v2259.m_selectedSection.m_high[1];
                            std::get<0>(std::get<0>(std::get<2>(v1989[v1990])))[2] = v2259.m_selectedSection.m_high[2];
                            std::get<1>(std::get<0>(std::get<2>(v1989[v1990])))[0] = v2259.m_selectedSection.m_total[0];
                            std::get<1>(std::get<0>(std::get<2>(v1989[v1990])))[1] = v2259.m_selectedSection.m_total[1];
                            std::get<1>(std::get<0>(std::get<2>(v1989[v1990])))[2] = v2259.m_selectedSection.m_total[2];
                            std::get<0>(std::get<0>(std::get<1>(std::get<2>(v1989[v1990])))) = v2259.m_value.m_fraction.m_numerator;
                            std::get<1>(std::get<0>(std::get<1>(std::get<2>(v1989[v1990])))) = v2259.m_value.m_fraction.m_denominator;
                            std::get<1>(std::get<1>(std::get<2>(v1989[v1990]))) = v2259.m_value.m_octave;
                            std::get<2>(std::get<1>(std::get<2>(v1989[v1990]))) = v2259.m_value.m_fractionOctaves;
                        }

                        [[maybe_unused]] unsigned char loop_v2260;
                        loop_v2260 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v2261 = 0; v2261 < 6; ++v2261)
                        {
                            const std::int64_t v2262 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v2261]);
                            const std::int64_t v2263 = CodegenInteger::FloorDiv(v1917, v2262);
                            bool v2264;
                            size_t v2265;
                            if (input.m_change.m_time.m_rhythm[v2261].m_reset.m_present)
                            {
                                v2264 = true;
                                v2265 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v2261].m_reset.m_value];
                            }
                            else
                            {
                                v2264 = false;
                                v2265 = size_t{};
                            }

                            size_t v2272;
                            if (v2264)
                            {
                                const size_t v2266 = (static_cast<size_t>(v2265) % static_cast<size_t>(input.m_change.m_time.m_period[v2261]));
                                const bool v2267 = (v2266 == 0);
                                bool v2268;
                                if (v2267)
                                {
                                    v2268 = true;
                                }
                                else
                                {
                                    v2268 = false;
                                }

                                const bool v2269 = (v2268 == true);
                                size_t v2271;
                                if (v2269)
                                {
                                    const size_t v2270 = (static_cast<size_t>(v2265) / static_cast<size_t>(input.m_change.m_time.m_period[v2261]));
                                    v2271 = v2270;
                                }
                                else
                                {
                                    v2271 = 0;
                                }

                                v2272 = v2271;
                            }
                            else
                            {
                                v2272 = 0;
                            }

                            const bool v2273 = (0 < v2272);
                            std::int64_t v2276;
                            if (v2273)
                            {
                                const std::int64_t v2274 = static_cast<std::int64_t>(v2272);
                                const std::int64_t v2275 = CodegenInteger::FloorMod(v2263, v2274);
                                v2276 = v2275;
                            }
                            else
                            {
                                v2276 = v2263;
                            }

                            const std::int64_t v2277 = static_cast<std::int64_t>(input.m_change.m_time.m_rhythm[v2261].m_gates.m_size);
                            const std::int64_t v2278 = CodegenInteger::FloorMod(v2276, v2277);
                            const size_t v2279 = static_cast<size_t>(v2278);
                            const bool v2280 = (((((input.m_change.m_time.m_rhythm[v2261].m_gates.m_gate) >> v2279) & 1u) != 0) == true);
                            unsigned char v2283;
                            if (v2280)
                            {
                                const unsigned char v2281 = static_cast<unsigned char>((v2261 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v2261 : 0ULL) & 63ULL);
                                const unsigned char v2282 = (loop_v2260 | v2281);
                                v2283 = v2282;
                            }
                            else
                            {
                                v2283 = loop_v2260;
                            }

                            loop_v2260 = v2283;
                        }

                        std::array<std::tuple<size_t, size_t>, 3> v2284;
                        for (std::size_t v2285 = 0; v2285 < 3; ++v2285)
                        {
                            bool v2286;
                            size_t v2287;
                            if (input.m_settings.m_arp.m_clock[v2285].m_present)
                            {
                                v2286 = true;
                                v2287 = input.m_settings.m_arp.m_clock[v2285].m_value;
                            }
                            else
                            {
                                v2286 = false;
                                v2287 = size_t{};
                            }

                            size_t v2288;
                            if (v2286)
                            {
                                v2288 = v2287;
                            }
                            else
                            {
                                v2288 = 6;
                            }

                            bool v2289;
                            size_t v2290;
                            if (input.m_settings.m_arp.m_reset[v2285].m_present)
                            {
                                v2289 = true;
                                v2290 = input.m_settings.m_arp.m_reset[v2285].m_value;
                            }
                            else
                            {
                                v2289 = false;
                                v2290 = size_t{};
                            }

                            size_t v2291;
                            if (v2289)
                            {
                                v2291 = v2290;
                            }
                            else
                            {
                                v2291 = 6;
                            }

                            std::get<0>(v2284[v2285]) = v2288;
                            std::get<1>(v2284[v2285]) = v2291;
                        }

                        std::array<size_t, 3> v2292;
                        for (std::size_t v2293 = 0; v2293 < 3; ++v2293)
                        {
                            [[maybe_unused]] size_t loop_v2294;
                            loop_v2294 = v2293;
                            for (std::size_t v2295 = 0; v2295 < 3; ++v2295)
                            {
                                const bool v2296 = (v2295 < loop_v2294);
                                bool v2297;
                                if (v2296)
                                {
                                    v2297 = true;
                                }
                                else
                                {
                                    v2297 = false;
                                }

                                bool v2300;
                                if (v2297)
                                {
                                    const bool v2298 = (std::get<0>(v2284[v2295]) == std::get<0>(v2284[v2293]));
                                    bool v2299;
                                    if (v2298)
                                    {
                                        v2299 = true;
                                    }
                                    else
                                    {
                                        v2299 = false;
                                    }

                                    v2300 = v2299;
                                }
                                else
                                {
                                    v2300 = false;
                                }

                                bool v2303;
                                if (v2300)
                                {
                                    const bool v2301 = (std::get<1>(v2284[v2295]) == std::get<1>(v2284[v2293]));
                                    bool v2302;
                                    if (v2301)
                                    {
                                        v2302 = true;
                                    }
                                    else
                                    {
                                        v2302 = false;
                                    }

                                    v2303 = v2302;
                                }
                                else
                                {
                                    v2303 = false;
                                }

                                const bool v2304 = (v2303 == true);
                                size_t v2305;
                                if (v2304)
                                {
                                    v2305 = v2295;
                                }
                                else
                                {
                                    v2305 = loop_v2294;
                                }

                                loop_v2294 = v2305;
                            }

                            v2292[v2293] = loop_v2294;
                        }

                        std::array<std::tuple<size_t, std::int64_t>, 3> v2306;
                        for (std::size_t v2307 = 0; v2307 < 3; ++v2307)
                        {
                            const bool v2308 = (v2292[v2307] == v2307);
                            bool v2309;
                            if (v2308)
                            {
                                v2309 = true;
                            }
                            else
                            {
                                v2309 = false;
                            }

                            const bool v2310 = (v2309 == true);
                            size_t v2328;
                            std::int64_t v2329;
                            if (v2310)
                            {
                                size_t v2326;
                                std::int64_t v2327;
                                if (input.m_settings.m_arp.m_clock[v2307].m_present)
                                {
                                    const std::int64_t v2311 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2307].m_value]);
                                    const std::int64_t v2312 = CodegenInteger::FloorDiv(v1917, v2311);
                                    bool v2313;
                                    size_t v2314;
                                    if (input.m_settings.m_arp.m_reset[v2307].m_present)
                                    {
                                        v2313 = true;
                                        v2314 = input.m_change.m_time.m_period[input.m_settings.m_arp.m_reset[v2307].m_value];
                                    }
                                    else
                                    {
                                        v2313 = false;
                                        v2314 = size_t{};
                                    }

                                    size_t v2321;
                                    if (v2313)
                                    {
                                        const size_t v2315 = (static_cast<size_t>(v2314) % static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2307].m_value]));
                                        const bool v2316 = (v2315 == 0);
                                        bool v2317;
                                        if (v2316)
                                        {
                                            v2317 = true;
                                        }
                                        else
                                        {
                                            v2317 = false;
                                        }

                                        const bool v2318 = (v2317 == true);
                                        size_t v2320;
                                        if (v2318)
                                        {
                                            const size_t v2319 = (static_cast<size_t>(v2314) / static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2307].m_value]));
                                            v2320 = v2319;
                                        }
                                        else
                                        {
                                            v2320 = 0;
                                        }

                                        v2321 = v2320;
                                    }
                                    else
                                    {
                                        v2321 = 0;
                                    }

                                    const bool v2322 = (0 < v2321);
                                    std::int64_t v2325;
                                    if (v2322)
                                    {
                                        const std::int64_t v2323 = static_cast<std::int64_t>(v2321);
                                        const std::int64_t v2324 = CodegenInteger::FloorMod(v2312, v2323);
                                        v2325 = v2324;
                                    }
                                    else
                                    {
                                        v2325 = v2312;
                                    }

                                    v2326 = v2321;
                                    v2327 = v2325;
                                }
                                else
                                {
                                    v2326 = 0;
                                    v2327 = static_cast<std::int64_t>(0LL);
                                }

                                v2328 = v2326;
                                v2329 = v2327;
                            }
                            else
                            {
                                v2328 = 0;
                                v2329 = static_cast<std::int64_t>(0LL);
                            }

                            std::get<0>(v2306[v2307]) = v2328;
                            std::get<1>(v2306[v2307]) = v2329;
                        }

                        std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v2330;
                        for (std::size_t v2331 = 0; v2331 < 9; ++v2331)
                        {
                            const size_t v2332 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                            const bool v2333 = !input.m_settings.m_arp.m_clock[v2332].m_present;
                            const bool v2334 = (v2333 == true);
                            double v2598;
                            if (v2334)
                            {
                                const bool v2335 = (input.m_settings.m_arp.m_settings[v2331].m_cycle == true);
                                double v2417;
                                if (v2335)
                                {
                                    [[maybe_unused]] unsigned char loop_v2336;
                                    loop_v2336 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2337 = 0; v2337 < 8; ++v2337)
                                    {
                                        const bool v2338 = (((((input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_gate) >> v2337) & 1u) != 0) == true);
                                        unsigned char v2342;
                                        if (v2338)
                                        {
                                            const size_t v2339 = static_cast<size_t>(loop_v2336);
                                            const size_t v2340 = (static_cast<size_t>(v2339) + static_cast<size_t>(1));
                                            const unsigned char v2341 = static_cast<unsigned char>((static_cast<unsigned long long>(v2340)) & 127ULL);
                                            v2342 = v2341;
                                        }
                                        else
                                        {
                                            v2342 = loop_v2336;
                                        }

                                        loop_v2336 = v2342;
                                    }

                                    const size_t v2343 = static_cast<size_t>(loop_v2336);
                                    const bool v2344 = (input.m_settings.m_arp.m_settings[v2331].m_retro == true);
                                    std::int64_t v2347;
                                    if (v2344)
                                    {
                                        const std::int64_t v2345 = static_cast<std::int64_t>(v2343);
                                        const std::int64_t v2346 = (static_cast<std::int64_t>(v2345) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2347 = v2346;
                                    }
                                    else
                                    {
                                        v2347 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2348 = static_cast<double>(v2347);
                                    const double v2349 = (v2348 * input.m_settings.m_arp.m_settings[v2331].m_interval);
                                    const double v2350 = (input.m_settings.m_arp.m_settings[v2331].m_offset + v2349);
                                    const double v2351 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2352 = (v2351 * input.m_settings.m_arp.m_settings[v2331].m_pageInterval);
                                    const double v2353 = (v2350 + v2352);
                                    [[maybe_unused]] unsigned char loop_v2354;
                                    loop_v2354 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2355 = 0; v2355 < 8; ++v2355)
                                    {
                                        const bool v2356 = (((((input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_gate) >> v2355) & 1u) != 0) == true);
                                        unsigned char v2360;
                                        if (v2356)
                                        {
                                            const size_t v2357 = static_cast<size_t>(loop_v2354);
                                            const size_t v2358 = (static_cast<size_t>(v2357) + static_cast<size_t>(1));
                                            const unsigned char v2359 = static_cast<unsigned char>((static_cast<unsigned long long>(v2358)) & 127ULL);
                                            v2360 = v2359;
                                        }
                                        else
                                        {
                                            v2360 = loop_v2354;
                                        }

                                        loop_v2354 = v2360;
                                    }

                                    const size_t v2361 = static_cast<size_t>(loop_v2354);
                                    const bool v2362 = (input.m_settings.m_arp.m_settings[v2331].m_retro == true);
                                    std::int64_t v2365;
                                    if (v2362)
                                    {
                                        const std::int64_t v2363 = static_cast<std::int64_t>(v2361);
                                        const std::int64_t v2364 = (static_cast<std::int64_t>(v2363) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2365 = v2364;
                                    }
                                    else
                                    {
                                        v2365 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2366 = static_cast<double>(v2365);
                                    const double v2367 = (v2366 * input.m_settings.m_arp.m_settings[v2331].m_interval);
                                    const double v2368 = (input.m_settings.m_arp.m_settings[v2331].m_offset + v2367);
                                    const double v2369 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2370 = (v2369 * input.m_settings.m_arp.m_settings[v2331].m_pageInterval);
                                    const double v2371 = (v2368 + v2370);
                                    const double v2372 = (v2371 / 0x10000000000000p-51);
                                    const double v2373 = std::floor(v2372);
                                    const double v2374 = (0x10000000000000p-51 * v2373);
                                    const double v2375 = (v2353 - v2374);
                                    const bool v2376 = (1.0 < v2375);
                                    double v2378;
                                    if (v2376)
                                    {
                                        const double v2377 = (0x10000000000000p-51 - v2375);
                                        v2378 = v2377;
                                    }
                                    else
                                    {
                                        v2378 = v2375;
                                    }

                                    v2417 = v2378;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v2379;
                                    loop_v2379 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2380 = 0; v2380 < 8; ++v2380)
                                    {
                                        const bool v2381 = (((((input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_gate) >> v2380) & 1u) != 0) == true);
                                        unsigned char v2385;
                                        if (v2381)
                                        {
                                            const size_t v2382 = static_cast<size_t>(loop_v2379);
                                            const size_t v2383 = (static_cast<size_t>(v2382) + static_cast<size_t>(1));
                                            const unsigned char v2384 = static_cast<unsigned char>((static_cast<unsigned long long>(v2383)) & 127ULL);
                                            v2385 = v2384;
                                        }
                                        else
                                        {
                                            v2385 = loop_v2379;
                                        }

                                        loop_v2379 = v2385;
                                    }

                                    const size_t v2386 = static_cast<size_t>(loop_v2379);
                                    const bool v2387 = (input.m_settings.m_arp.m_settings[v2331].m_retro == true);
                                    std::int64_t v2390;
                                    if (v2387)
                                    {
                                        const std::int64_t v2388 = static_cast<std::int64_t>(v2386);
                                        const std::int64_t v2389 = (static_cast<std::int64_t>(v2388) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2390 = v2389;
                                    }
                                    else
                                    {
                                        v2390 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2391 = static_cast<double>(v2390);
                                    const double v2392 = (v2391 * input.m_settings.m_arp.m_settings[v2331].m_interval);
                                    const double v2393 = (input.m_settings.m_arp.m_settings[v2331].m_offset + v2392);
                                    const double v2394 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2395 = (v2394 * input.m_settings.m_arp.m_settings[v2331].m_pageInterval);
                                    const double v2396 = (v2393 + v2395);
                                    [[maybe_unused]] unsigned char loop_v2397;
                                    loop_v2397 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2398 = 0; v2398 < 8; ++v2398)
                                    {
                                        const bool v2399 = (((((input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_gate) >> v2398) & 1u) != 0) == true);
                                        unsigned char v2403;
                                        if (v2399)
                                        {
                                            const size_t v2400 = static_cast<size_t>(loop_v2397);
                                            const size_t v2401 = (static_cast<size_t>(v2400) + static_cast<size_t>(1));
                                            const unsigned char v2402 = static_cast<unsigned char>((static_cast<unsigned long long>(v2401)) & 127ULL);
                                            v2403 = v2402;
                                        }
                                        else
                                        {
                                            v2403 = loop_v2397;
                                        }

                                        loop_v2397 = v2403;
                                    }

                                    const size_t v2404 = static_cast<size_t>(loop_v2397);
                                    const bool v2405 = (input.m_settings.m_arp.m_settings[v2331].m_retro == true);
                                    std::int64_t v2408;
                                    if (v2405)
                                    {
                                        const std::int64_t v2406 = static_cast<std::int64_t>(v2404);
                                        const std::int64_t v2407 = (static_cast<std::int64_t>(v2406) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2408 = v2407;
                                    }
                                    else
                                    {
                                        v2408 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2409 = static_cast<double>(v2408);
                                    const double v2410 = (v2409 * input.m_settings.m_arp.m_settings[v2331].m_interval);
                                    const double v2411 = (input.m_settings.m_arp.m_settings[v2331].m_offset + v2410);
                                    const double v2412 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2413 = (v2412 * input.m_settings.m_arp.m_settings[v2331].m_pageInterval);
                                    const double v2414 = (v2411 + v2413);
                                    const double v2415 = std::floor(v2414);
                                    const double v2416 = (v2396 - v2415);
                                    v2417 = v2416;
                                }

                                const bool v2418 = (input.m_settings.m_arp.m_settings[v2331].m_invert == true);
                                double v2420;
                                if (v2418)
                                {
                                    const double v2419 = (1.0 - v2417);
                                    v2420 = v2419;
                                }
                                else
                                {
                                    v2420 = v2417;
                                }

                                const double v2421 = (input.m_settings.m_arp.m_settings[v2331].m_max - input.m_settings.m_arp.m_settings[v2331].m_min);
                                const double v2422 = (v2420 * v2421);
                                const double v2423 = (input.m_settings.m_arp.m_settings[v2331].m_min + v2422);
                                v2598 = v2423;
                            }
                            else
                            {
                                const std::int64_t v2424 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_size);
                                const size_t v2425 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                                const std::int64_t v2426 = CodegenInteger::FloorMod(std::get<1>(v2306[v2292[v2425]]), v2424);
                                const size_t v2427 = static_cast<size_t>(v2426);
                                const std::int64_t v2428 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_size);
                                const size_t v2429 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                                const std::int64_t v2430 = CodegenInteger::FloorDiv(std::get<1>(v2306[v2292[v2429]]), v2428);
                                [[maybe_unused]] unsigned char loop_v2431;
                                loop_v2431 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v2432 = 0; v2432 < 8; ++v2432)
                                {
                                    const bool v2433 = (v2432 <= v2427);
                                    bool v2434;
                                    if (v2433)
                                    {
                                        v2434 = true;
                                    }
                                    else
                                    {
                                        v2434 = false;
                                    }

                                    bool v2435;
                                    if (v2434)
                                    {
                                        v2435 = ((((input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_gate) >> v2432) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v2435 = false;
                                    }

                                    const bool v2436 = (v2435 == true);
                                    unsigned char v2440;
                                    if (v2436)
                                    {
                                        const size_t v2437 = static_cast<size_t>(loop_v2431);
                                        const size_t v2438 = (static_cast<size_t>(v2437) + static_cast<size_t>(1));
                                        const unsigned char v2439 = static_cast<unsigned char>((static_cast<unsigned long long>(v2438)) & 127ULL);
                                        v2440 = v2439;
                                    }
                                    else
                                    {
                                        v2440 = loop_v2431;
                                    }

                                    loop_v2431 = v2440;
                                }

                                const size_t v2441 = static_cast<size_t>(loop_v2431);
                                const std::int64_t v2442 = static_cast<std::int64_t>(v2441);
                                const std::int64_t v2443 = (static_cast<std::int64_t>(v2442) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const bool v2444 = (((((input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_gate) >> v2427) & 1u) != 0) == true);
                                std::int64_t v2507;
                                std::int64_t v2508;
                                if (v2444)
                                {
                                    v2507 = v2430;
                                    v2508 = v2443;
                                }
                                else
                                {
                                    const size_t v2445 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_size));
                                    const size_t v2446 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                                    const bool v2447 = (std::get<0>(v2306[v2292[v2446]]) == 0);
                                    bool v2448;
                                    if (v2447)
                                    {
                                        v2448 = true;
                                    }
                                    else
                                    {
                                        v2448 = false;
                                    }

                                    const bool v2449 = (v2448 == true);
                                    size_t v2454;
                                    if (v2449)
                                    {
                                        v2454 = input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_size;
                                    }
                                    else
                                    {
                                        const size_t v2450 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                                        const bool v2451 = (v2445 <= std::get<0>(v2306[v2292[v2450]]));
                                        size_t v2453;
                                        if (v2451)
                                        {
                                            v2453 = v2445;
                                        }
                                        else
                                        {
                                            const size_t v2452 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                                            v2453 = std::get<0>(v2306[v2292[v2452]]);
                                        }

                                        v2454 = v2453;
                                    }

                                    struct loop_v2455_Type
                                    {
                                        size_t m_rhythmSlot;
                                        std::int64_t m_motivePosition;
                                        std::int64_t m_noteIndex;
                                    };

                                    [[maybe_unused]] loop_v2455_Type loop_v2455;
                                    loop_v2455.m_rhythmSlot = v2427;
                                    loop_v2455.m_motivePosition = static_cast<std::int64_t>(0LL);
                                    loop_v2455.m_noteIndex = static_cast<std::int64_t>(0LL);
                                    for (std::size_t v2456 = 0; v2456 < 15; ++v2456)
                                    {
                                        const size_t v2457 = (static_cast<size_t>(15) - static_cast<size_t>(v2456));
                                        const bool v2458 = (v2457 < v2454);
                                        size_t v2503;
                                        std::int64_t v2504;
                                        std::int64_t v2505;
                                        if (v2458)
                                        {
                                            const std::int64_t v2459 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_size);
                                            const std::int64_t v2460 = static_cast<std::int64_t>(v2457);
                                            const size_t v2461 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                                            const std::int64_t v2462 = (static_cast<std::int64_t>(std::get<1>(v2306[v2292[v2461]])) - static_cast<std::int64_t>(v2460));
                                            const size_t v2463 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                                            const bool v2464 = (0 < std::get<0>(v2306[v2292[v2463]]));
                                            std::int64_t v2470;
                                            if (v2464)
                                            {
                                                const bool v2465 = (v2462 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v2469;
                                                if (v2465)
                                                {
                                                    const size_t v2466 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                                                    const std::int64_t v2467 = static_cast<std::int64_t>(std::get<0>(v2306[v2292[v2466]]));
                                                    const std::int64_t v2468 = (static_cast<std::int64_t>(v2462) + static_cast<std::int64_t>(v2467));
                                                    v2469 = v2468;
                                                }
                                                else
                                                {
                                                    v2469 = v2462;
                                                }

                                                v2470 = v2469;
                                            }
                                            else
                                            {
                                                v2470 = v2462;
                                            }

                                            const std::int64_t v2471 = CodegenInteger::FloorMod(v2470, v2459);
                                            const size_t v2472 = static_cast<size_t>(v2471);
                                            const std::int64_t v2473 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_size);
                                            const std::int64_t v2474 = static_cast<std::int64_t>(v2457);
                                            const size_t v2475 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                                            const std::int64_t v2476 = (static_cast<std::int64_t>(std::get<1>(v2306[v2292[v2475]])) - static_cast<std::int64_t>(v2474));
                                            const size_t v2477 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                                            const bool v2478 = (0 < std::get<0>(v2306[v2292[v2477]]));
                                            std::int64_t v2484;
                                            if (v2478)
                                            {
                                                const bool v2479 = (v2476 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v2483;
                                                if (v2479)
                                                {
                                                    const size_t v2480 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                                                    const std::int64_t v2481 = static_cast<std::int64_t>(std::get<0>(v2306[v2292[v2480]]));
                                                    const std::int64_t v2482 = (static_cast<std::int64_t>(v2476) + static_cast<std::int64_t>(v2481));
                                                    v2483 = v2482;
                                                }
                                                else
                                                {
                                                    v2483 = v2476;
                                                }

                                                v2484 = v2483;
                                            }
                                            else
                                            {
                                                v2484 = v2476;
                                            }

                                            const std::int64_t v2485 = CodegenInteger::FloorDiv(v2484, v2473);
                                            [[maybe_unused]] unsigned char loop_v2486;
                                            loop_v2486 = static_cast<unsigned char>(0ULL);
                                            for (std::size_t v2487 = 0; v2487 < 8; ++v2487)
                                            {
                                                const bool v2488 = (v2487 <= v2472);
                                                bool v2489;
                                                if (v2488)
                                                {
                                                    v2489 = true;
                                                }
                                                else
                                                {
                                                    v2489 = false;
                                                }

                                                bool v2490;
                                                if (v2489)
                                                {
                                                    v2490 = ((((input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_gate) >> v2487) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v2490 = false;
                                                }

                                                const bool v2491 = (v2490 == true);
                                                unsigned char v2495;
                                                if (v2491)
                                                {
                                                    const size_t v2492 = static_cast<size_t>(loop_v2486);
                                                    const size_t v2493 = (static_cast<size_t>(v2492) + static_cast<size_t>(1));
                                                    const unsigned char v2494 = static_cast<unsigned char>((static_cast<unsigned long long>(v2493)) & 127ULL);
                                                    v2495 = v2494;
                                                }
                                                else
                                                {
                                                    v2495 = loop_v2486;
                                                }

                                                loop_v2486 = v2495;
                                            }

                                            const size_t v2496 = static_cast<size_t>(loop_v2486);
                                            const std::int64_t v2497 = static_cast<std::int64_t>(v2496);
                                            const std::int64_t v2498 = (static_cast<std::int64_t>(v2497) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const bool v2499 = (((((input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_gate) >> v2472) & 1u) != 0) == true);
                                            size_t v2500;
                                            std::int64_t v2501;
                                            std::int64_t v2502;
                                            if (v2499)
                                            {
                                                v2500 = v2472;
                                                v2501 = v2485;
                                                v2502 = v2498;
                                            }
                                            else
                                            {
                                                v2500 = loop_v2455.m_rhythmSlot;
                                                v2501 = loop_v2455.m_motivePosition;
                                                v2502 = loop_v2455.m_noteIndex;
                                            }

                                            v2503 = v2500;
                                            v2504 = v2501;
                                            v2505 = v2502;
                                        }
                                        else
                                        {
                                            v2503 = loop_v2455.m_rhythmSlot;
                                            v2504 = loop_v2455.m_motivePosition;
                                            v2505 = loop_v2455.m_noteIndex;
                                        }

                                        loop_v2455.m_rhythmSlot = v2503;
                                        loop_v2455.m_motivePosition = v2504;
                                        loop_v2455.m_noteIndex = v2505;
                                    }

                                    v2507 = loop_v2455.m_motivePosition;
                                    v2508 = loop_v2455.m_noteIndex;
                                }

                                const bool v2509 = (input.m_settings.m_arp.m_settings[v2331].m_cycle == true);
                                double v2591;
                                if (v2509)
                                {
                                    [[maybe_unused]] unsigned char loop_v2510;
                                    loop_v2510 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2511 = 0; v2511 < 8; ++v2511)
                                    {
                                        const bool v2512 = (((((input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_gate) >> v2511) & 1u) != 0) == true);
                                        unsigned char v2516;
                                        if (v2512)
                                        {
                                            const size_t v2513 = static_cast<size_t>(loop_v2510);
                                            const size_t v2514 = (static_cast<size_t>(v2513) + static_cast<size_t>(1));
                                            const unsigned char v2515 = static_cast<unsigned char>((static_cast<unsigned long long>(v2514)) & 127ULL);
                                            v2516 = v2515;
                                        }
                                        else
                                        {
                                            v2516 = loop_v2510;
                                        }

                                        loop_v2510 = v2516;
                                    }

                                    const size_t v2517 = static_cast<size_t>(loop_v2510);
                                    const bool v2518 = (input.m_settings.m_arp.m_settings[v2331].m_retro == true);
                                    std::int64_t v2521;
                                    if (v2518)
                                    {
                                        const std::int64_t v2519 = static_cast<std::int64_t>(v2517);
                                        const std::int64_t v2520 = (static_cast<std::int64_t>(v2519) - static_cast<std::int64_t>(v2508));
                                        v2521 = v2520;
                                    }
                                    else
                                    {
                                        v2521 = v2508;
                                    }

                                    const double v2522 = static_cast<double>(v2521);
                                    const double v2523 = (v2522 * input.m_settings.m_arp.m_settings[v2331].m_interval);
                                    const double v2524 = (input.m_settings.m_arp.m_settings[v2331].m_offset + v2523);
                                    const double v2525 = static_cast<double>(v2507);
                                    const double v2526 = (v2525 * input.m_settings.m_arp.m_settings[v2331].m_pageInterval);
                                    const double v2527 = (v2524 + v2526);
                                    [[maybe_unused]] unsigned char loop_v2528;
                                    loop_v2528 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2529 = 0; v2529 < 8; ++v2529)
                                    {
                                        const bool v2530 = (((((input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_gate) >> v2529) & 1u) != 0) == true);
                                        unsigned char v2534;
                                        if (v2530)
                                        {
                                            const size_t v2531 = static_cast<size_t>(loop_v2528);
                                            const size_t v2532 = (static_cast<size_t>(v2531) + static_cast<size_t>(1));
                                            const unsigned char v2533 = static_cast<unsigned char>((static_cast<unsigned long long>(v2532)) & 127ULL);
                                            v2534 = v2533;
                                        }
                                        else
                                        {
                                            v2534 = loop_v2528;
                                        }

                                        loop_v2528 = v2534;
                                    }

                                    const size_t v2535 = static_cast<size_t>(loop_v2528);
                                    const bool v2536 = (input.m_settings.m_arp.m_settings[v2331].m_retro == true);
                                    std::int64_t v2539;
                                    if (v2536)
                                    {
                                        const std::int64_t v2537 = static_cast<std::int64_t>(v2535);
                                        const std::int64_t v2538 = (static_cast<std::int64_t>(v2537) - static_cast<std::int64_t>(v2508));
                                        v2539 = v2538;
                                    }
                                    else
                                    {
                                        v2539 = v2508;
                                    }

                                    const double v2540 = static_cast<double>(v2539);
                                    const double v2541 = (v2540 * input.m_settings.m_arp.m_settings[v2331].m_interval);
                                    const double v2542 = (input.m_settings.m_arp.m_settings[v2331].m_offset + v2541);
                                    const double v2543 = static_cast<double>(v2507);
                                    const double v2544 = (v2543 * input.m_settings.m_arp.m_settings[v2331].m_pageInterval);
                                    const double v2545 = (v2542 + v2544);
                                    const double v2546 = (v2545 / 0x10000000000000p-51);
                                    const double v2547 = std::floor(v2546);
                                    const double v2548 = (0x10000000000000p-51 * v2547);
                                    const double v2549 = (v2527 - v2548);
                                    const bool v2550 = (1.0 < v2549);
                                    double v2552;
                                    if (v2550)
                                    {
                                        const double v2551 = (0x10000000000000p-51 - v2549);
                                        v2552 = v2551;
                                    }
                                    else
                                    {
                                        v2552 = v2549;
                                    }

                                    v2591 = v2552;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v2553;
                                    loop_v2553 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2554 = 0; v2554 < 8; ++v2554)
                                    {
                                        const bool v2555 = (((((input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_gate) >> v2554) & 1u) != 0) == true);
                                        unsigned char v2559;
                                        if (v2555)
                                        {
                                            const size_t v2556 = static_cast<size_t>(loop_v2553);
                                            const size_t v2557 = (static_cast<size_t>(v2556) + static_cast<size_t>(1));
                                            const unsigned char v2558 = static_cast<unsigned char>((static_cast<unsigned long long>(v2557)) & 127ULL);
                                            v2559 = v2558;
                                        }
                                        else
                                        {
                                            v2559 = loop_v2553;
                                        }

                                        loop_v2553 = v2559;
                                    }

                                    const size_t v2560 = static_cast<size_t>(loop_v2553);
                                    const bool v2561 = (input.m_settings.m_arp.m_settings[v2331].m_retro == true);
                                    std::int64_t v2564;
                                    if (v2561)
                                    {
                                        const std::int64_t v2562 = static_cast<std::int64_t>(v2560);
                                        const std::int64_t v2563 = (static_cast<std::int64_t>(v2562) - static_cast<std::int64_t>(v2508));
                                        v2564 = v2563;
                                    }
                                    else
                                    {
                                        v2564 = v2508;
                                    }

                                    const double v2565 = static_cast<double>(v2564);
                                    const double v2566 = (v2565 * input.m_settings.m_arp.m_settings[v2331].m_interval);
                                    const double v2567 = (input.m_settings.m_arp.m_settings[v2331].m_offset + v2566);
                                    const double v2568 = static_cast<double>(v2507);
                                    const double v2569 = (v2568 * input.m_settings.m_arp.m_settings[v2331].m_pageInterval);
                                    const double v2570 = (v2567 + v2569);
                                    [[maybe_unused]] unsigned char loop_v2571;
                                    loop_v2571 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2572 = 0; v2572 < 8; ++v2572)
                                    {
                                        const bool v2573 = (((((input.m_settings.m_arp.m_settings[v2331].m_rhythm.m_gate) >> v2572) & 1u) != 0) == true);
                                        unsigned char v2577;
                                        if (v2573)
                                        {
                                            const size_t v2574 = static_cast<size_t>(loop_v2571);
                                            const size_t v2575 = (static_cast<size_t>(v2574) + static_cast<size_t>(1));
                                            const unsigned char v2576 = static_cast<unsigned char>((static_cast<unsigned long long>(v2575)) & 127ULL);
                                            v2577 = v2576;
                                        }
                                        else
                                        {
                                            v2577 = loop_v2571;
                                        }

                                        loop_v2571 = v2577;
                                    }

                                    const size_t v2578 = static_cast<size_t>(loop_v2571);
                                    const bool v2579 = (input.m_settings.m_arp.m_settings[v2331].m_retro == true);
                                    std::int64_t v2582;
                                    if (v2579)
                                    {
                                        const std::int64_t v2580 = static_cast<std::int64_t>(v2578);
                                        const std::int64_t v2581 = (static_cast<std::int64_t>(v2580) - static_cast<std::int64_t>(v2508));
                                        v2582 = v2581;
                                    }
                                    else
                                    {
                                        v2582 = v2508;
                                    }

                                    const double v2583 = static_cast<double>(v2582);
                                    const double v2584 = (v2583 * input.m_settings.m_arp.m_settings[v2331].m_interval);
                                    const double v2585 = (input.m_settings.m_arp.m_settings[v2331].m_offset + v2584);
                                    const double v2586 = static_cast<double>(v2507);
                                    const double v2587 = (v2586 * input.m_settings.m_arp.m_settings[v2331].m_pageInterval);
                                    const double v2588 = (v2585 + v2587);
                                    const double v2589 = std::floor(v2588);
                                    const double v2590 = (v2570 - v2589);
                                    v2591 = v2590;
                                }

                                const bool v2592 = (input.m_settings.m_arp.m_settings[v2331].m_invert == true);
                                double v2594;
                                if (v2592)
                                {
                                    const double v2593 = (1.0 - v2591);
                                    v2594 = v2593;
                                }
                                else
                                {
                                    v2594 = v2591;
                                }

                                const double v2595 = (input.m_settings.m_arp.m_settings[v2331].m_max - input.m_settings.m_arp.m_settings[v2331].m_min);
                                const double v2596 = (v2594 * v2595);
                                const double v2597 = (input.m_settings.m_arp.m_settings[v2331].m_min + v2596);
                                v2598 = v2597;
                            }

                            const size_t v2599 = (static_cast<size_t>(v2331) / static_cast<size_t>(3));
                            [[maybe_unused]] const auto v2600 = SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd, v2331, loop_v2260, v2598);
                            std::get<0>(std::get<0>(v2330[v2331])) = v1917;
                            std::get<1>(std::get<0>(v2330[v2331])) = loop_v2260;
                            std::get<0>(std::get<2>(std::get<0>(v2330[v2331]))) = std::get<0>(v2306[v2292[v2599]]);
                            std::get<1>(std::get<2>(std::get<0>(v2330[v2331]))) = std::get<1>(v2306[v2292[v2599]]);
                            std::get<1>(v2330[v2331]) = v2598;
                            std::get<0>(std::get<0>(std::get<2>(v2330[v2331])))[0] = v2600.m_selectedSection.m_high[0];
                            std::get<0>(std::get<0>(std::get<2>(v2330[v2331])))[1] = v2600.m_selectedSection.m_high[1];
                            std::get<0>(std::get<0>(std::get<2>(v2330[v2331])))[2] = v2600.m_selectedSection.m_high[2];
                            std::get<1>(std::get<0>(std::get<2>(v2330[v2331])))[0] = v2600.m_selectedSection.m_total[0];
                            std::get<1>(std::get<0>(std::get<2>(v2330[v2331])))[1] = v2600.m_selectedSection.m_total[1];
                            std::get<1>(std::get<0>(std::get<2>(v2330[v2331])))[2] = v2600.m_selectedSection.m_total[2];
                            std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2330[v2331])))) = v2600.m_value.m_fraction.m_numerator;
                            std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2330[v2331])))) = v2600.m_value.m_fraction.m_denominator;
                            std::get<1>(std::get<1>(std::get<2>(v2330[v2331]))) = v2600.m_value.m_octave;
                            std::get<2>(std::get<1>(std::get<2>(v2330[v2331]))) = v2600.m_value.m_fractionOctaves;
                        }

                        std::array<std::tuple<bool, bool>, 9> v2601;
                        for (std::size_t v2602 = 0; v2602 < 9; ++v2602)
                        {
                            const unsigned char v2603 = state.m_logic.m_snd.m_chooser[v2602].m_lens;
                            const bool v2606 = (((static_cast<unsigned long long>(v2603) >> 0) & 1u) != 0);
                            bool v2615;
                            if (v2606)
                            {
                                bool v2614;
                                if (input.m_change.m_previousTick.m_present)
                                {
                                    const std::int64_t v2607 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                                    const std::int64_t v2608 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2607);
                                    const std::int64_t v2609 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                                    const std::int64_t v2610 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2609);
                                    const bool v2611 = (v2608 == v2610);
                                    bool v2612;
                                    if (v2611)
                                    {
                                        v2612 = true;
                                    }
                                    else
                                    {
                                        v2612 = false;
                                    }

                                    const bool v2613 = !v2612;
                                    v2614 = v2613;
                                }
                                else
                                {
                                    v2614 = false;
                                }

                                v2615 = v2614;
                            }
                            else
                            {
                                v2615 = false;
                            }

                            bool v2671;
                            if (v2615)
                            {
                                v2671 = true;
                            }
                            else
                            {
                                const bool v2616 = (((static_cast<unsigned long long>(v2603) >> 1) & 1u) != 0);
                                bool v2625;
                                if (v2616)
                                {
                                    bool v2624;
                                    if (input.m_change.m_previousTick.m_present)
                                    {
                                        const std::int64_t v2617 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                                        const std::int64_t v2618 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2617);
                                        const std::int64_t v2619 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                                        const std::int64_t v2620 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2619);
                                        const bool v2621 = (v2618 == v2620);
                                        bool v2622;
                                        if (v2621)
                                        {
                                            v2622 = true;
                                        }
                                        else
                                        {
                                            v2622 = false;
                                        }

                                        const bool v2623 = !v2622;
                                        v2624 = v2623;
                                    }
                                    else
                                    {
                                        v2624 = false;
                                    }

                                    v2625 = v2624;
                                }
                                else
                                {
                                    v2625 = false;
                                }

                                bool v2670;
                                if (v2625)
                                {
                                    v2670 = true;
                                }
                                else
                                {
                                    const bool v2626 = (((static_cast<unsigned long long>(v2603) >> 2) & 1u) != 0);
                                    bool v2635;
                                    if (v2626)
                                    {
                                        bool v2634;
                                        if (input.m_change.m_previousTick.m_present)
                                        {
                                            const std::int64_t v2627 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                            const std::int64_t v2628 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2627);
                                            const std::int64_t v2629 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                            const std::int64_t v2630 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2629);
                                            const bool v2631 = (v2628 == v2630);
                                            bool v2632;
                                            if (v2631)
                                            {
                                                v2632 = true;
                                            }
                                            else
                                            {
                                                v2632 = false;
                                            }

                                            const bool v2633 = !v2632;
                                            v2634 = v2633;
                                        }
                                        else
                                        {
                                            v2634 = false;
                                        }

                                        v2635 = v2634;
                                    }
                                    else
                                    {
                                        v2635 = false;
                                    }

                                    bool v2669;
                                    if (v2635)
                                    {
                                        v2669 = true;
                                    }
                                    else
                                    {
                                        const bool v2636 = (((static_cast<unsigned long long>(v2603) >> 3) & 1u) != 0);
                                        bool v2645;
                                        if (v2636)
                                        {
                                            bool v2644;
                                            if (input.m_change.m_previousTick.m_present)
                                            {
                                                const std::int64_t v2637 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                                const std::int64_t v2638 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2637);
                                                const std::int64_t v2639 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                                const std::int64_t v2640 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2639);
                                                const bool v2641 = (v2638 == v2640);
                                                bool v2642;
                                                if (v2641)
                                                {
                                                    v2642 = true;
                                                }
                                                else
                                                {
                                                    v2642 = false;
                                                }

                                                const bool v2643 = !v2642;
                                                v2644 = v2643;
                                            }
                                            else
                                            {
                                                v2644 = false;
                                            }

                                            v2645 = v2644;
                                        }
                                        else
                                        {
                                            v2645 = false;
                                        }

                                        bool v2668;
                                        if (v2645)
                                        {
                                            v2668 = true;
                                        }
                                        else
                                        {
                                            const bool v2646 = (((static_cast<unsigned long long>(v2603) >> 4) & 1u) != 0);
                                            bool v2655;
                                            if (v2646)
                                            {
                                                bool v2654;
                                                if (input.m_change.m_previousTick.m_present)
                                                {
                                                    const std::int64_t v2647 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                                    const std::int64_t v2648 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2647);
                                                    const std::int64_t v2649 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                                    const std::int64_t v2650 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2649);
                                                    const bool v2651 = (v2648 == v2650);
                                                    bool v2652;
                                                    if (v2651)
                                                    {
                                                        v2652 = true;
                                                    }
                                                    else
                                                    {
                                                        v2652 = false;
                                                    }

                                                    const bool v2653 = !v2652;
                                                    v2654 = v2653;
                                                }
                                                else
                                                {
                                                    v2654 = false;
                                                }

                                                v2655 = v2654;
                                            }
                                            else
                                            {
                                                v2655 = false;
                                            }

                                            bool v2667;
                                            if (v2655)
                                            {
                                                v2667 = true;
                                            }
                                            else
                                            {
                                                const bool v2656 = (((static_cast<unsigned long long>(v2603) >> 5) & 1u) != 0);
                                                bool v2665;
                                                if (v2656)
                                                {
                                                    bool v2664;
                                                    if (input.m_change.m_previousTick.m_present)
                                                    {
                                                        const std::int64_t v2657 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                                        const std::int64_t v2658 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2657);
                                                        const std::int64_t v2659 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                                        const std::int64_t v2660 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2659);
                                                        const bool v2661 = (v2658 == v2660);
                                                        bool v2662;
                                                        if (v2661)
                                                        {
                                                            v2662 = true;
                                                        }
                                                        else
                                                        {
                                                            v2662 = false;
                                                        }

                                                        const bool v2663 = !v2662;
                                                        v2664 = v2663;
                                                    }
                                                    else
                                                    {
                                                        v2664 = false;
                                                    }

                                                    v2665 = v2664;
                                                }
                                                else
                                                {
                                                    v2665 = false;
                                                }

                                                bool v2666;
                                                if (v2665)
                                                {
                                                    v2666 = true;
                                                }
                                                else
                                                {
                                                    v2666 = false;
                                                }

                                                v2667 = v2666;
                                            }

                                            v2668 = v2667;
                                        }

                                        v2669 = v2668;
                                    }

                                    v2670 = v2669;
                                }

                                v2671 = v2670;
                            }

                            const size_t v2672 = (static_cast<size_t>(v2602) / static_cast<size_t>(3));
                            bool v2681;
                            if (input.m_settings.m_arp.m_clock[v2672].m_present)
                            {
                                bool v2680;
                                if (input.m_change.m_previousTick.m_present)
                                {
                                    const std::int64_t v2673 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2672].m_value]);
                                    const std::int64_t v2674 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2673);
                                    const std::int64_t v2675 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2672].m_value]);
                                    const std::int64_t v2676 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2675);
                                    const bool v2677 = (v2674 == v2676);
                                    bool v2678;
                                    if (v2677)
                                    {
                                        v2678 = true;
                                    }
                                    else
                                    {
                                        v2678 = false;
                                    }

                                    const bool v2679 = !v2678;
                                    v2680 = v2679;
                                }
                                else
                                {
                                    v2680 = false;
                                }

                                v2681 = v2680;
                            }
                            else
                            {
                                v2681 = false;
                            }

                            bool v2682;
                            if (v2671)
                            {
                                v2682 = true;
                            }
                            else
                            {
                                v2682 = v2681;
                            }

                            bool v2691;
                            if (v2682)
                            {
                                const bool v2683 = (std::get<1>(std::get<1>(std::get<2>(v1989[v2602]))) == std::get<1>(std::get<1>(std::get<2>(v2330[v2602]))));
                                bool v2684;
                                if (v2683)
                                {
                                    v2684 = true;
                                }
                                else
                                {
                                    v2684 = false;
                                }

                                bool v2689;
                                if (v2684)
                                {
                                    const size_t v2685 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(v1989[v2602]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2330[v2602]))))));
                                    const size_t v2686 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2330[v2602]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(v1989[v2602]))))));
                                    const bool v2687 = (v2685 == v2686);
                                    bool v2688;
                                    if (v2687)
                                    {
                                        v2688 = true;
                                    }
                                    else
                                    {
                                        v2688 = false;
                                    }

                                    v2689 = v2688;
                                }
                                else
                                {
                                    v2689 = false;
                                }

                                const bool v2690 = !v2689;
                                v2691 = v2690;
                            }
                            else
                            {
                                v2691 = false;
                            }

                            bool v2695;
                            if (v2681)
                            {
                                const std::int64_t v2692 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2602].m_rhythm.m_size);
                                const std::int64_t v2693 = CodegenInteger::FloorMod(std::get<1>(std::get<2>(std::get<0>(v2330[v2602]))), v2692);
                                const size_t v2694 = static_cast<size_t>(v2693);
                                v2695 = ((((input.m_settings.m_arp.m_settings[v2602].m_rhythm.m_gate) >> v2694) & 1u) != 0);
                            }
                            else
                            {
                                v2695 = false;
                            }

                            std::get<0>(v2601[v2602]) = v2691;
                            std::get<1>(v2601[v2602]) = v2695;
                        }

                        std::array<bool, 9> v2696;
                        for (std::size_t v2697 = 0; v2697 < 9; ++v2697)
                        {
                            v2696[v2697] = false;
                        }

                        [[maybe_unused]] std::array<bool, 9> loop_v2698;
                        loop_v2698 = v2696;
                        for (std::size_t v2699 = 0; v2699 < 9; ++v2699)
                        {
                            const size_t v2700 = (static_cast<size_t>(v2699) / static_cast<size_t>(3));
                            const size_t v2701 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                            const bool v2702 = (0 < v2699);
                            bool v2703;
                            if (v2702)
                            {
                                v2703 = true;
                            }
                            else
                            {
                                v2703 = false;
                            }

                            bool v2709;
                            if (v2703)
                            {
                                const bool v2704 = (v2701 == v2700);
                                bool v2705;
                                if (v2704)
                                {
                                    v2705 = true;
                                }
                                else
                                {
                                    v2705 = false;
                                }

                                const bool v2706 = !v2705;
                                bool v2708;
                                if (v2706)
                                {
                                    v2708 = true;
                                }
                                else
                                {
                                    const bool v2707 = !input.m_settings.m_routing.m_unisonMaster[v2700].m_present;
                                    v2708 = v2707;
                                }

                                v2709 = v2708;
                            }
                            else
                            {
                                v2709 = false;
                            }

                            bool v2710;
                            if (v2709)
                            {
                                v2710 = ((((input.m_settings.m_routing.m_interrupts[v2700]) >> v2701) & 1u) != 0);
                            }
                            else
                            {
                                v2710 = false;
                            }

                            bool v2711;
                            if (v2710)
                            {
                                v2711 = loop_v2698[0];
                            }
                            else
                            {
                                v2711 = false;
                            }

                            bool v2713;
                            if (v2711)
                            {
                                const bool v2712 = !((((input.m_settings.m_routing.m_muted) >> 0) & 1u) != 0);
                                v2713 = v2712;
                            }
                            else
                            {
                                v2713 = false;
                            }

                            bool v2826;
                            if (v2713)
                            {
                                v2826 = true;
                            }
                            else
                            {
                                const size_t v2714 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                                const bool v2715 = (1 < v2699);
                                bool v2716;
                                if (v2715)
                                {
                                    v2716 = true;
                                }
                                else
                                {
                                    v2716 = false;
                                }

                                bool v2722;
                                if (v2716)
                                {
                                    const bool v2717 = (v2714 == v2700);
                                    bool v2718;
                                    if (v2717)
                                    {
                                        v2718 = true;
                                    }
                                    else
                                    {
                                        v2718 = false;
                                    }

                                    const bool v2719 = !v2718;
                                    bool v2721;
                                    if (v2719)
                                    {
                                        v2721 = true;
                                    }
                                    else
                                    {
                                        const bool v2720 = !input.m_settings.m_routing.m_unisonMaster[v2700].m_present;
                                        v2721 = v2720;
                                    }

                                    v2722 = v2721;
                                }
                                else
                                {
                                    v2722 = false;
                                }

                                bool v2723;
                                if (v2722)
                                {
                                    v2723 = ((((input.m_settings.m_routing.m_interrupts[v2700]) >> v2714) & 1u) != 0);
                                }
                                else
                                {
                                    v2723 = false;
                                }

                                bool v2724;
                                if (v2723)
                                {
                                    v2724 = loop_v2698[1];
                                }
                                else
                                {
                                    v2724 = false;
                                }

                                bool v2726;
                                if (v2724)
                                {
                                    const bool v2725 = !((((input.m_settings.m_routing.m_muted) >> 1) & 1u) != 0);
                                    v2726 = v2725;
                                }
                                else
                                {
                                    v2726 = false;
                                }

                                bool v2825;
                                if (v2726)
                                {
                                    v2825 = true;
                                }
                                else
                                {
                                    const size_t v2727 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                                    const bool v2728 = (2 < v2699);
                                    bool v2729;
                                    if (v2728)
                                    {
                                        v2729 = true;
                                    }
                                    else
                                    {
                                        v2729 = false;
                                    }

                                    bool v2735;
                                    if (v2729)
                                    {
                                        const bool v2730 = (v2727 == v2700);
                                        bool v2731;
                                        if (v2730)
                                        {
                                            v2731 = true;
                                        }
                                        else
                                        {
                                            v2731 = false;
                                        }

                                        const bool v2732 = !v2731;
                                        bool v2734;
                                        if (v2732)
                                        {
                                            v2734 = true;
                                        }
                                        else
                                        {
                                            const bool v2733 = !input.m_settings.m_routing.m_unisonMaster[v2700].m_present;
                                            v2734 = v2733;
                                        }

                                        v2735 = v2734;
                                    }
                                    else
                                    {
                                        v2735 = false;
                                    }

                                    bool v2736;
                                    if (v2735)
                                    {
                                        v2736 = ((((input.m_settings.m_routing.m_interrupts[v2700]) >> v2727) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v2736 = false;
                                    }

                                    bool v2737;
                                    if (v2736)
                                    {
                                        v2737 = loop_v2698[2];
                                    }
                                    else
                                    {
                                        v2737 = false;
                                    }

                                    bool v2739;
                                    if (v2737)
                                    {
                                        const bool v2738 = !((((input.m_settings.m_routing.m_muted) >> 2) & 1u) != 0);
                                        v2739 = v2738;
                                    }
                                    else
                                    {
                                        v2739 = false;
                                    }

                                    bool v2824;
                                    if (v2739)
                                    {
                                        v2824 = true;
                                    }
                                    else
                                    {
                                        const size_t v2740 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                                        const bool v2741 = (3 < v2699);
                                        bool v2742;
                                        if (v2741)
                                        {
                                            v2742 = true;
                                        }
                                        else
                                        {
                                            v2742 = false;
                                        }

                                        bool v2748;
                                        if (v2742)
                                        {
                                            const bool v2743 = (v2740 == v2700);
                                            bool v2744;
                                            if (v2743)
                                            {
                                                v2744 = true;
                                            }
                                            else
                                            {
                                                v2744 = false;
                                            }

                                            const bool v2745 = !v2744;
                                            bool v2747;
                                            if (v2745)
                                            {
                                                v2747 = true;
                                            }
                                            else
                                            {
                                                const bool v2746 = !input.m_settings.m_routing.m_unisonMaster[v2700].m_present;
                                                v2747 = v2746;
                                            }

                                            v2748 = v2747;
                                        }
                                        else
                                        {
                                            v2748 = false;
                                        }

                                        bool v2749;
                                        if (v2748)
                                        {
                                            v2749 = ((((input.m_settings.m_routing.m_interrupts[v2700]) >> v2740) & 1u) != 0);
                                        }
                                        else
                                        {
                                            v2749 = false;
                                        }

                                        bool v2750;
                                        if (v2749)
                                        {
                                            v2750 = loop_v2698[3];
                                        }
                                        else
                                        {
                                            v2750 = false;
                                        }

                                        bool v2752;
                                        if (v2750)
                                        {
                                            const bool v2751 = !((((input.m_settings.m_routing.m_muted) >> 3) & 1u) != 0);
                                            v2752 = v2751;
                                        }
                                        else
                                        {
                                            v2752 = false;
                                        }

                                        bool v2823;
                                        if (v2752)
                                        {
                                            v2823 = true;
                                        }
                                        else
                                        {
                                            const size_t v2753 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                                            const bool v2754 = (4 < v2699);
                                            bool v2755;
                                            if (v2754)
                                            {
                                                v2755 = true;
                                            }
                                            else
                                            {
                                                v2755 = false;
                                            }

                                            bool v2761;
                                            if (v2755)
                                            {
                                                const bool v2756 = (v2753 == v2700);
                                                bool v2757;
                                                if (v2756)
                                                {
                                                    v2757 = true;
                                                }
                                                else
                                                {
                                                    v2757 = false;
                                                }

                                                const bool v2758 = !v2757;
                                                bool v2760;
                                                if (v2758)
                                                {
                                                    v2760 = true;
                                                }
                                                else
                                                {
                                                    const bool v2759 = !input.m_settings.m_routing.m_unisonMaster[v2700].m_present;
                                                    v2760 = v2759;
                                                }

                                                v2761 = v2760;
                                            }
                                            else
                                            {
                                                v2761 = false;
                                            }

                                            bool v2762;
                                            if (v2761)
                                            {
                                                v2762 = ((((input.m_settings.m_routing.m_interrupts[v2700]) >> v2753) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v2762 = false;
                                            }

                                            bool v2763;
                                            if (v2762)
                                            {
                                                v2763 = loop_v2698[4];
                                            }
                                            else
                                            {
                                                v2763 = false;
                                            }

                                            bool v2765;
                                            if (v2763)
                                            {
                                                const bool v2764 = !((((input.m_settings.m_routing.m_muted) >> 4) & 1u) != 0);
                                                v2765 = v2764;
                                            }
                                            else
                                            {
                                                v2765 = false;
                                            }

                                            bool v2822;
                                            if (v2765)
                                            {
                                                v2822 = true;
                                            }
                                            else
                                            {
                                                const size_t v2766 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                                                const bool v2767 = (5 < v2699);
                                                bool v2768;
                                                if (v2767)
                                                {
                                                    v2768 = true;
                                                }
                                                else
                                                {
                                                    v2768 = false;
                                                }

                                                bool v2774;
                                                if (v2768)
                                                {
                                                    const bool v2769 = (v2766 == v2700);
                                                    bool v2770;
                                                    if (v2769)
                                                    {
                                                        v2770 = true;
                                                    }
                                                    else
                                                    {
                                                        v2770 = false;
                                                    }

                                                    const bool v2771 = !v2770;
                                                    bool v2773;
                                                    if (v2771)
                                                    {
                                                        v2773 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v2772 = !input.m_settings.m_routing.m_unisonMaster[v2700].m_present;
                                                        v2773 = v2772;
                                                    }

                                                    v2774 = v2773;
                                                }
                                                else
                                                {
                                                    v2774 = false;
                                                }

                                                bool v2775;
                                                if (v2774)
                                                {
                                                    v2775 = ((((input.m_settings.m_routing.m_interrupts[v2700]) >> v2766) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v2775 = false;
                                                }

                                                bool v2776;
                                                if (v2775)
                                                {
                                                    v2776 = loop_v2698[5];
                                                }
                                                else
                                                {
                                                    v2776 = false;
                                                }

                                                bool v2778;
                                                if (v2776)
                                                {
                                                    const bool v2777 = !((((input.m_settings.m_routing.m_muted) >> 5) & 1u) != 0);
                                                    v2778 = v2777;
                                                }
                                                else
                                                {
                                                    v2778 = false;
                                                }

                                                bool v2821;
                                                if (v2778)
                                                {
                                                    v2821 = true;
                                                }
                                                else
                                                {
                                                    const size_t v2779 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                                                    const bool v2780 = (6 < v2699);
                                                    bool v2781;
                                                    if (v2780)
                                                    {
                                                        v2781 = true;
                                                    }
                                                    else
                                                    {
                                                        v2781 = false;
                                                    }

                                                    bool v2787;
                                                    if (v2781)
                                                    {
                                                        const bool v2782 = (v2779 == v2700);
                                                        bool v2783;
                                                        if (v2782)
                                                        {
                                                            v2783 = true;
                                                        }
                                                        else
                                                        {
                                                            v2783 = false;
                                                        }

                                                        const bool v2784 = !v2783;
                                                        bool v2786;
                                                        if (v2784)
                                                        {
                                                            v2786 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v2785 = !input.m_settings.m_routing.m_unisonMaster[v2700].m_present;
                                                            v2786 = v2785;
                                                        }

                                                        v2787 = v2786;
                                                    }
                                                    else
                                                    {
                                                        v2787 = false;
                                                    }

                                                    bool v2788;
                                                    if (v2787)
                                                    {
                                                        v2788 = ((((input.m_settings.m_routing.m_interrupts[v2700]) >> v2779) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v2788 = false;
                                                    }

                                                    bool v2789;
                                                    if (v2788)
                                                    {
                                                        v2789 = loop_v2698[6];
                                                    }
                                                    else
                                                    {
                                                        v2789 = false;
                                                    }

                                                    bool v2791;
                                                    if (v2789)
                                                    {
                                                        const bool v2790 = !((((input.m_settings.m_routing.m_muted) >> 6) & 1u) != 0);
                                                        v2791 = v2790;
                                                    }
                                                    else
                                                    {
                                                        v2791 = false;
                                                    }

                                                    bool v2820;
                                                    if (v2791)
                                                    {
                                                        v2820 = true;
                                                    }
                                                    else
                                                    {
                                                        const size_t v2792 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                                                        const bool v2793 = (7 < v2699);
                                                        bool v2794;
                                                        if (v2793)
                                                        {
                                                            v2794 = true;
                                                        }
                                                        else
                                                        {
                                                            v2794 = false;
                                                        }

                                                        bool v2800;
                                                        if (v2794)
                                                        {
                                                            const bool v2795 = (v2792 == v2700);
                                                            bool v2796;
                                                            if (v2795)
                                                            {
                                                                v2796 = true;
                                                            }
                                                            else
                                                            {
                                                                v2796 = false;
                                                            }

                                                            const bool v2797 = !v2796;
                                                            bool v2799;
                                                            if (v2797)
                                                            {
                                                                v2799 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v2798 = !input.m_settings.m_routing.m_unisonMaster[v2700].m_present;
                                                                v2799 = v2798;
                                                            }

                                                            v2800 = v2799;
                                                        }
                                                        else
                                                        {
                                                            v2800 = false;
                                                        }

                                                        bool v2801;
                                                        if (v2800)
                                                        {
                                                            v2801 = ((((input.m_settings.m_routing.m_interrupts[v2700]) >> v2792) & 1u) != 0);
                                                        }
                                                        else
                                                        {
                                                            v2801 = false;
                                                        }

                                                        bool v2802;
                                                        if (v2801)
                                                        {
                                                            v2802 = loop_v2698[7];
                                                        }
                                                        else
                                                        {
                                                            v2802 = false;
                                                        }

                                                        bool v2804;
                                                        if (v2802)
                                                        {
                                                            const bool v2803 = !((((input.m_settings.m_routing.m_muted) >> 7) & 1u) != 0);
                                                            v2804 = v2803;
                                                        }
                                                        else
                                                        {
                                                            v2804 = false;
                                                        }

                                                        bool v2819;
                                                        if (v2804)
                                                        {
                                                            v2819 = true;
                                                        }
                                                        else
                                                        {
                                                            const size_t v2805 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                                                            const bool v2806 = (8 < v2699);
                                                            bool v2807;
                                                            if (v2806)
                                                            {
                                                                v2807 = true;
                                                            }
                                                            else
                                                            {
                                                                v2807 = false;
                                                            }

                                                            bool v2813;
                                                            if (v2807)
                                                            {
                                                                const bool v2808 = (v2805 == v2700);
                                                                bool v2809;
                                                                if (v2808)
                                                                {
                                                                    v2809 = true;
                                                                }
                                                                else
                                                                {
                                                                    v2809 = false;
                                                                }

                                                                const bool v2810 = !v2809;
                                                                bool v2812;
                                                                if (v2810)
                                                                {
                                                                    v2812 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v2811 = !input.m_settings.m_routing.m_unisonMaster[v2700].m_present;
                                                                    v2812 = v2811;
                                                                }

                                                                v2813 = v2812;
                                                            }
                                                            else
                                                            {
                                                                v2813 = false;
                                                            }

                                                            bool v2814;
                                                            if (v2813)
                                                            {
                                                                v2814 = ((((input.m_settings.m_routing.m_interrupts[v2700]) >> v2805) & 1u) != 0);
                                                            }
                                                            else
                                                            {
                                                                v2814 = false;
                                                            }

                                                            bool v2815;
                                                            if (v2814)
                                                            {
                                                                v2815 = loop_v2698[8];
                                                            }
                                                            else
                                                            {
                                                                v2815 = false;
                                                            }

                                                            bool v2817;
                                                            if (v2815)
                                                            {
                                                                const bool v2816 = !((((input.m_settings.m_routing.m_muted) >> 8) & 1u) != 0);
                                                                v2817 = v2816;
                                                            }
                                                            else
                                                            {
                                                                v2817 = false;
                                                            }

                                                            bool v2818;
                                                            if (v2817)
                                                            {
                                                                v2818 = true;
                                                            }
                                                            else
                                                            {
                                                                v2818 = false;
                                                            }

                                                            v2819 = v2818;
                                                        }

                                                        v2820 = v2819;
                                                    }

                                                    v2821 = v2820;
                                                }

                                                v2822 = v2821;
                                            }

                                            v2823 = v2822;
                                        }

                                        v2824 = v2823;
                                    }

                                    v2825 = v2824;
                                }

                                v2826 = v2825;
                            }

                            const size_t v2827 = (static_cast<size_t>(v2699) / static_cast<size_t>(3));
                            const size_t v2828 = (static_cast<size_t>(v2699) / static_cast<size_t>(3));
                            bool v2831;
                            size_t v2832;
                            if (input.m_settings.m_routing.m_unisonMaster[v2828].m_present)
                            {
                                const size_t v2829 = (static_cast<size_t>(3) * static_cast<size_t>(v2828));
                                const size_t v2830 = (static_cast<size_t>(v2829) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2828].m_value));
                                v2831 = true;
                                v2832 = v2830;
                            }
                            else
                            {
                                v2831 = false;
                                v2832 = size_t{};
                            }

                            size_t v2833;
                            if (v2831)
                            {
                                v2833 = v2832;
                            }
                            else
                            {
                                v2833 = v2699;
                            }

                            bool v2834;
                            if (((((input.m_settings.m_routing.m_onPitchChange) >> v2827) & 1u) != 0))
                            {
                                v2834 = std::get<0>(v2601[v2833]);
                            }
                            else
                            {
                                v2834 = false;
                            }

                            bool v2836;
                            if (v2834)
                            {
                                v2836 = true;
                            }
                            else
                            {
                                bool v2835;
                                if (((((input.m_settings.m_routing.m_onSubTrigger) >> v2827) & 1u) != 0))
                                {
                                    v2835 = std::get<1>(v2601[v2833]);
                                }
                                else
                                {
                                    v2835 = false;
                                }

                                v2836 = v2835;
                            }

                            bool v2838;
                            if (v2836)
                            {
                                const bool v2837 = !v2826;
                                v2838 = v2837;
                            }
                            else
                            {
                                v2838 = false;
                            }

                            loop_v2698[v2699] = v2838;
                        }

                        unsigned short v2839{};
                        for (std::size_t v2840 = 0; v2840 < 9; ++v2840)
                        {
                            v2839 |= static_cast<unsigned short>(static_cast<unsigned long long>(loop_v2698[v2840]) << v2840);
                        }

                        const size_t v2841 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                        bool v2844;
                        size_t v2845;
                        if (input.m_settings.m_routing.m_unisonMaster[v2841].m_present)
                        {
                            const size_t v2842 = (static_cast<size_t>(3) * static_cast<size_t>(v2841));
                            const size_t v2843 = (static_cast<size_t>(v2842) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2841].m_value));
                            v2844 = true;
                            v2845 = v2843;
                        }
                        else
                        {
                            v2844 = false;
                            v2845 = size_t{};
                        }

                        size_t v2846;
                        if (v2844)
                        {
                            v2846 = v2845;
                        }
                        else
                        {
                            v2846 = 0;
                        }

                        const size_t v2847 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                        bool v2850;
                        size_t v2851;
                        if (input.m_settings.m_routing.m_unisonMaster[v2847].m_present)
                        {
                            const size_t v2848 = (static_cast<size_t>(3) * static_cast<size_t>(v2847));
                            const size_t v2849 = (static_cast<size_t>(v2848) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2847].m_value));
                            v2850 = true;
                            v2851 = v2849;
                        }
                        else
                        {
                            v2850 = false;
                            v2851 = size_t{};
                        }

                        size_t v2852;
                        if (v2850)
                        {
                            v2852 = v2851;
                        }
                        else
                        {
                            v2852 = 1;
                        }

                        const size_t v2853 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                        bool v2856;
                        size_t v2857;
                        if (input.m_settings.m_routing.m_unisonMaster[v2853].m_present)
                        {
                            const size_t v2854 = (static_cast<size_t>(3) * static_cast<size_t>(v2853));
                            const size_t v2855 = (static_cast<size_t>(v2854) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2853].m_value));
                            v2856 = true;
                            v2857 = v2855;
                        }
                        else
                        {
                            v2856 = false;
                            v2857 = size_t{};
                        }

                        size_t v2858;
                        if (v2856)
                        {
                            v2858 = v2857;
                        }
                        else
                        {
                            v2858 = 2;
                        }

                        const size_t v2859 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                        bool v2862;
                        size_t v2863;
                        if (input.m_settings.m_routing.m_unisonMaster[v2859].m_present)
                        {
                            const size_t v2860 = (static_cast<size_t>(3) * static_cast<size_t>(v2859));
                            const size_t v2861 = (static_cast<size_t>(v2860) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2859].m_value));
                            v2862 = true;
                            v2863 = v2861;
                        }
                        else
                        {
                            v2862 = false;
                            v2863 = size_t{};
                        }

                        size_t v2864;
                        if (v2862)
                        {
                            v2864 = v2863;
                        }
                        else
                        {
                            v2864 = 3;
                        }

                        const size_t v2865 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                        bool v2868;
                        size_t v2869;
                        if (input.m_settings.m_routing.m_unisonMaster[v2865].m_present)
                        {
                            const size_t v2866 = (static_cast<size_t>(3) * static_cast<size_t>(v2865));
                            const size_t v2867 = (static_cast<size_t>(v2866) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2865].m_value));
                            v2868 = true;
                            v2869 = v2867;
                        }
                        else
                        {
                            v2868 = false;
                            v2869 = size_t{};
                        }

                        size_t v2870;
                        if (v2868)
                        {
                            v2870 = v2869;
                        }
                        else
                        {
                            v2870 = 4;
                        }

                        const size_t v2871 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                        bool v2874;
                        size_t v2875;
                        if (input.m_settings.m_routing.m_unisonMaster[v2871].m_present)
                        {
                            const size_t v2872 = (static_cast<size_t>(3) * static_cast<size_t>(v2871));
                            const size_t v2873 = (static_cast<size_t>(v2872) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2871].m_value));
                            v2874 = true;
                            v2875 = v2873;
                        }
                        else
                        {
                            v2874 = false;
                            v2875 = size_t{};
                        }

                        size_t v2876;
                        if (v2874)
                        {
                            v2876 = v2875;
                        }
                        else
                        {
                            v2876 = 5;
                        }

                        const size_t v2877 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                        bool v2880;
                        size_t v2881;
                        if (input.m_settings.m_routing.m_unisonMaster[v2877].m_present)
                        {
                            const size_t v2878 = (static_cast<size_t>(3) * static_cast<size_t>(v2877));
                            const size_t v2879 = (static_cast<size_t>(v2878) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2877].m_value));
                            v2880 = true;
                            v2881 = v2879;
                        }
                        else
                        {
                            v2880 = false;
                            v2881 = size_t{};
                        }

                        size_t v2882;
                        if (v2880)
                        {
                            v2882 = v2881;
                        }
                        else
                        {
                            v2882 = 6;
                        }

                        const size_t v2883 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                        bool v2886;
                        size_t v2887;
                        if (input.m_settings.m_routing.m_unisonMaster[v2883].m_present)
                        {
                            const size_t v2884 = (static_cast<size_t>(3) * static_cast<size_t>(v2883));
                            const size_t v2885 = (static_cast<size_t>(v2884) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2883].m_value));
                            v2886 = true;
                            v2887 = v2885;
                        }
                        else
                        {
                            v2886 = false;
                            v2887 = size_t{};
                        }

                        size_t v2888;
                        if (v2886)
                        {
                            v2888 = v2887;
                        }
                        else
                        {
                            v2888 = 7;
                        }

                        const size_t v2889 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                        bool v2892;
                        size_t v2893;
                        if (input.m_settings.m_routing.m_unisonMaster[v2889].m_present)
                        {
                            const size_t v2890 = (static_cast<size_t>(3) * static_cast<size_t>(v2889));
                            const size_t v2891 = (static_cast<size_t>(v2890) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2889].m_value));
                            v2892 = true;
                            v2893 = v2891;
                        }
                        else
                        {
                            v2892 = false;
                            v2893 = size_t{};
                        }

                        size_t v2894;
                        if (v2892)
                        {
                            v2894 = v2893;
                        }
                        else
                        {
                            v2894 = 8;
                        }

                        std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>>, 9> v2895;
                        for (std::size_t v2896 = 0; v2896 < 9; ++v2896)
                        {
                            bool v2897;
                            if (((((v2839) >> v2896) & 1u) != 0))
                            {
                                v2897 = true;
                            }
                            else
                            {
                                v2897 = false;
                            }

                            bool v2899;
                            if (v2897)
                            {
                                const bool v2898 = !((((input.m_settings.m_routing.m_muted) >> v2896) & 1u) != 0);
                                v2899 = v2898;
                            }
                            else
                            {
                                v2899 = false;
                            }

                            bool v2901;
                            if (v2899)
                            {
                                const size_t v2900 = (static_cast<size_t>(v2896) / static_cast<size_t>(3));
                                v2901 = std::get<0>(v1876[v2900]);
                            }
                            else
                            {
                                v2901 = false;
                            }

                            const bool v2902 = (v2901 == true);
                            bool v2904;
                            std::uint8_t v2905;
                            std::uint8_t v2906;
                            std::uint8_t v2907;
                            std::uint8_t v2908;
                            std::uint8_t v2909;
                            std::uint8_t v2910;
                            size_t v2911;
                            size_t v2912;
                            std::int64_t v2913;
                            double v2914;
                            std::int64_t v2915;
                            size_t v2916;
                            if (v2902)
                            {
                                std::array<size_t, 9> v2903;
                                v2903[0] = v2846;
                                v2903[1] = v2852;
                                v2903[2] = v2858;
                                v2903[3] = v2864;
                                v2903[4] = v2870;
                                v2903[5] = v2876;
                                v2903[6] = v2882;
                                v2903[7] = v2888;
                                v2903[8] = v2894;
                                v2904 = true;
                                v2905 = std::get<0>(std::get<0>(std::get<2>(v2330[v2903[v2896]])))[0];
                                v2906 = std::get<0>(std::get<0>(std::get<2>(v2330[v2903[v2896]])))[1];
                                v2907 = std::get<0>(std::get<0>(std::get<2>(v2330[v2903[v2896]])))[2];
                                v2908 = std::get<1>(std::get<0>(std::get<2>(v2330[v2903[v2896]])))[0];
                                v2909 = std::get<1>(std::get<0>(std::get<2>(v2330[v2903[v2896]])))[1];
                                v2910 = std::get<1>(std::get<0>(std::get<2>(v2330[v2903[v2896]])))[2];
                                v2911 = std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2330[v2903[v2896]]))));
                                v2912 = std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2330[v2903[v2896]]))));
                                v2913 = std::get<1>(std::get<1>(std::get<2>(v2330[v2903[v2896]])));
                                v2914 = std::get<2>(std::get<1>(std::get<2>(v2330[v2903[v2896]])));
                                v2915 = input.m_settings.m_octaveOffset[v2896];
                                v2916 = v2903[v2896];
                            }
                            else
                            {
                                v2904 = false;
                                v2905 = std::uint8_t{};
                                v2906 = std::uint8_t{};
                                v2907 = std::uint8_t{};
                                v2908 = std::uint8_t{};
                                v2909 = std::uint8_t{};
                                v2910 = std::uint8_t{};
                                v2911 = size_t{};
                                v2912 = size_t{};
                                v2913 = std::int64_t{};
                                v2914 = double{};
                                v2915 = std::int64_t{};
                                v2916 = size_t{};
                            }

                            std::get<0>(v2895[v2896]) = v2904;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v2895[v2896]))))[0] = v2905;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v2895[v2896]))))[1] = v2906;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v2895[v2896]))))[2] = v2907;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v2895[v2896]))))[0] = v2908;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v2895[v2896]))))[1] = v2909;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v2895[v2896]))))[2] = v2910;
                            std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v2895[v2896]))))) = v2911;
                            std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v2895[v2896]))))) = v2912;
                            std::get<1>(std::get<1>(std::get<0>(std::get<1>(v2895[v2896])))) = v2913;
                            std::get<2>(std::get<1>(std::get<0>(std::get<1>(v2895[v2896])))) = v2914;
                            std::get<1>(std::get<1>(v2895[v2896])) = v2915;
                            std::get<2>(std::get<1>(v2895[v2896])) = v2916;
                        }

                        v3727 = v2895;
                        v3728 = v1911;
                    }
                    else
                    {
                        std::array<std::tuple<bool, std::int64_t>, 6> v2917;
                        for (std::size_t v2918 = 0; v2918 < 6; ++v2918)
                        {
                            const size_t v2919 = (static_cast<size_t>(v2918) % static_cast<size_t>(3));
                            bool v2930;
                            std::int64_t v2931;
                            if (std::get<0>(v1876[v2919]))
                            {
                                const bool v2920 = (v2918 < 3);
                                bool v2928;
                                std::int64_t v2929;
                                if (v2920)
                                {
                                    v2928 = true;
                                    v2929 = std::get<0>(std::get<1>(v1876[v2919]));
                                }
                                else
                                {
                                    const bool v2921 = (std::get<1>(std::get<1>(v1876[v2919])) == 1u);
                                    bool v2922;
                                    if (v2921)
                                    {
                                        v2922 = true;
                                    }
                                    else
                                    {
                                        v2922 = false;
                                    }

                                    const bool v2923 = (v2922 == true);
                                    bool v2926;
                                    std::int64_t v2927;
                                    if (v2923)
                                    {
                                        const std::int64_t v2924 = static_cast<std::int64_t>(v1844[v2919]);
                                        const std::int64_t v2925 = (static_cast<std::int64_t>(std::get<0>(std::get<1>(v1876[v2919]))) - static_cast<std::int64_t>(v2924));
                                        v2926 = true;
                                        v2927 = v2925;
                                    }
                                    else
                                    {
                                        v2926 = false;
                                        v2927 = std::int64_t{};
                                    }

                                    v2928 = v2926;
                                    v2929 = v2927;
                                }

                                v2930 = v2928;
                                v2931 = v2929;
                            }
                            else
                            {
                                v2930 = false;
                                v2931 = std::int64_t{};
                            }

                            std::get<0>(v2917[v2918]) = v2930;
                            std::get<1>(v2917[v2918]) = v2931;
                        }

                        std::array<std::tuple<bool, std::int64_t>, 12> v2932;
                        for (std::size_t v2933 = 0; v2933 < 12; ++v2933)
                        {
                            const size_t v2934 = (static_cast<size_t>(v2933) / static_cast<size_t>(2));
                            bool v2942;
                            std::int64_t v2943;
                            if (std::get<0>(v2917[v2934]))
                            {
                                const size_t v2935 = (static_cast<size_t>(v2933) % static_cast<size_t>(2));
                                const bool v2936 = (v2935 == 0);
                                bool v2937;
                                if (v2936)
                                {
                                    v2937 = true;
                                }
                                else
                                {
                                    v2937 = false;
                                }

                                const bool v2938 = (v2937 == true);
                                std::int64_t v2941;
                                if (v2938)
                                {
                                    const std::int64_t v2939 = static_cast<std::int64_t>(1);
                                    const std::int64_t v2940 = (static_cast<std::int64_t>(std::get<1>(v2917[v2934])) - static_cast<std::int64_t>(v2939));
                                    v2941 = v2940;
                                }
                                else
                                {
                                    v2941 = std::get<1>(v2917[v2934]);
                                }

                                v2942 = true;
                                v2943 = v2941;
                            }
                            else
                            {
                                v2942 = false;
                                v2943 = std::int64_t{};
                            }

                            std::get<0>(v2932[v2933]) = v2942;
                            std::get<1>(v2932[v2933]) = v2943;
                        }

                        std::array<size_t, 12> v2944;
                        for (std::size_t v2945 = 0; v2945 < 12; ++v2945)
                        {
                            size_t v2956;
                            if (std::get<0>(v2932[v2945]))
                            {
                                [[maybe_unused]] size_t loop_v2946;
                                loop_v2946 = v2945;
                                for (std::size_t v2947 = 0; v2947 < 12; ++v2947)
                                {
                                    const bool v2948 = (v2947 < loop_v2946);
                                    bool v2949;
                                    if (v2948)
                                    {
                                        v2949 = true;
                                    }
                                    else
                                    {
                                        v2949 = false;
                                    }

                                    bool v2953;
                                    if (v2949)
                                    {
                                        bool v2952;
                                        if (std::get<0>(v2932[v2947]))
                                        {
                                            const bool v2950 = (std::get<1>(v2932[v2947]) == std::get<1>(v2932[v2945]));
                                            bool v2951;
                                            if (v2950)
                                            {
                                                v2951 = true;
                                            }
                                            else
                                            {
                                                v2951 = false;
                                            }

                                            v2952 = v2951;
                                        }
                                        else
                                        {
                                            v2952 = false;
                                        }

                                        v2953 = v2952;
                                    }
                                    else
                                    {
                                        v2953 = false;
                                    }

                                    const bool v2954 = (v2953 == true);
                                    size_t v2955;
                                    if (v2954)
                                    {
                                        v2955 = v2947;
                                    }
                                    else
                                    {
                                        v2955 = loop_v2946;
                                    }

                                    loop_v2946 = v2955;
                                }

                                v2956 = loop_v2946;
                            }
                            else
                            {
                                v2956 = v2945;
                            }

                            v2944[v2945] = v2956;
                        }

                        std::array<std::tuple<bool, std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9>>, 12> v2957;
                        for (std::size_t v2958 = 0; v2958 < 12; ++v2958)
                        {
                            const bool v2959 = (v2944[v2958] == v2958);
                            bool v2960;
                            if (v2959)
                            {
                                v2960 = true;
                            }
                            else
                            {
                                v2960 = false;
                            }

                            const bool v2961 = (v2960 == true);
                            bool v3305;
                            std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v3306;
                            if (v2961)
                            {
                                bool v3303;
                                std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v3304;
                                if (std::get<0>(v2932[v2958]))
                                {
                                    [[maybe_unused]] unsigned char loop_v2962;
                                    loop_v2962 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2963 = 0; v2963 < 6; ++v2963)
                                    {
                                        const std::int64_t v2964 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v2963]);
                                        const std::int64_t v2965 = CodegenInteger::FloorDiv(std::get<1>(v2932[v2958]), v2964);
                                        bool v2966;
                                        size_t v2967;
                                        if (input.m_change.m_time.m_rhythm[v2963].m_reset.m_present)
                                        {
                                            v2966 = true;
                                            v2967 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v2963].m_reset.m_value];
                                        }
                                        else
                                        {
                                            v2966 = false;
                                            v2967 = size_t{};
                                        }

                                        size_t v2974;
                                        if (v2966)
                                        {
                                            const size_t v2968 = (static_cast<size_t>(v2967) % static_cast<size_t>(input.m_change.m_time.m_period[v2963]));
                                            const bool v2969 = (v2968 == 0);
                                            bool v2970;
                                            if (v2969)
                                            {
                                                v2970 = true;
                                            }
                                            else
                                            {
                                                v2970 = false;
                                            }

                                            const bool v2971 = (v2970 == true);
                                            size_t v2973;
                                            if (v2971)
                                            {
                                                const size_t v2972 = (static_cast<size_t>(v2967) / static_cast<size_t>(input.m_change.m_time.m_period[v2963]));
                                                v2973 = v2972;
                                            }
                                            else
                                            {
                                                v2973 = 0;
                                            }

                                            v2974 = v2973;
                                        }
                                        else
                                        {
                                            v2974 = 0;
                                        }

                                        const bool v2975 = (0 < v2974);
                                        std::int64_t v2978;
                                        if (v2975)
                                        {
                                            const std::int64_t v2976 = static_cast<std::int64_t>(v2974);
                                            const std::int64_t v2977 = CodegenInteger::FloorMod(v2965, v2976);
                                            v2978 = v2977;
                                        }
                                        else
                                        {
                                            v2978 = v2965;
                                        }

                                        const std::int64_t v2979 = static_cast<std::int64_t>(input.m_change.m_time.m_rhythm[v2963].m_gates.m_size);
                                        const std::int64_t v2980 = CodegenInteger::FloorMod(v2978, v2979);
                                        const size_t v2981 = static_cast<size_t>(v2980);
                                        const bool v2982 = (((((input.m_change.m_time.m_rhythm[v2963].m_gates.m_gate) >> v2981) & 1u) != 0) == true);
                                        unsigned char v2985;
                                        if (v2982)
                                        {
                                            const unsigned char v2983 = static_cast<unsigned char>((v2963 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v2963 : 0ULL) & 63ULL);
                                            const unsigned char v2984 = (loop_v2962 | v2983);
                                            v2985 = v2984;
                                        }
                                        else
                                        {
                                            v2985 = loop_v2962;
                                        }

                                        loop_v2962 = v2985;
                                    }

                                    std::array<std::tuple<size_t, size_t>, 3> v2986;
                                    for (std::size_t v2987 = 0; v2987 < 3; ++v2987)
                                    {
                                        bool v2988;
                                        size_t v2989;
                                        if (input.m_settings.m_arp.m_clock[v2987].m_present)
                                        {
                                            v2988 = true;
                                            v2989 = input.m_settings.m_arp.m_clock[v2987].m_value;
                                        }
                                        else
                                        {
                                            v2988 = false;
                                            v2989 = size_t{};
                                        }

                                        size_t v2990;
                                        if (v2988)
                                        {
                                            v2990 = v2989;
                                        }
                                        else
                                        {
                                            v2990 = 6;
                                        }

                                        bool v2991;
                                        size_t v2992;
                                        if (input.m_settings.m_arp.m_reset[v2987].m_present)
                                        {
                                            v2991 = true;
                                            v2992 = input.m_settings.m_arp.m_reset[v2987].m_value;
                                        }
                                        else
                                        {
                                            v2991 = false;
                                            v2992 = size_t{};
                                        }

                                        size_t v2993;
                                        if (v2991)
                                        {
                                            v2993 = v2992;
                                        }
                                        else
                                        {
                                            v2993 = 6;
                                        }

                                        std::get<0>(v2986[v2987]) = v2990;
                                        std::get<1>(v2986[v2987]) = v2993;
                                    }

                                    std::array<size_t, 3> v2994;
                                    for (std::size_t v2995 = 0; v2995 < 3; ++v2995)
                                    {
                                        [[maybe_unused]] size_t loop_v2996;
                                        loop_v2996 = v2995;
                                        for (std::size_t v2997 = 0; v2997 < 3; ++v2997)
                                        {
                                            const bool v2998 = (v2997 < loop_v2996);
                                            bool v2999;
                                            if (v2998)
                                            {
                                                v2999 = true;
                                            }
                                            else
                                            {
                                                v2999 = false;
                                            }

                                            bool v3002;
                                            if (v2999)
                                            {
                                                const bool v3000 = (std::get<0>(v2986[v2997]) == std::get<0>(v2986[v2995]));
                                                bool v3001;
                                                if (v3000)
                                                {
                                                    v3001 = true;
                                                }
                                                else
                                                {
                                                    v3001 = false;
                                                }

                                                v3002 = v3001;
                                            }
                                            else
                                            {
                                                v3002 = false;
                                            }

                                            bool v3005;
                                            if (v3002)
                                            {
                                                const bool v3003 = (std::get<1>(v2986[v2997]) == std::get<1>(v2986[v2995]));
                                                bool v3004;
                                                if (v3003)
                                                {
                                                    v3004 = true;
                                                }
                                                else
                                                {
                                                    v3004 = false;
                                                }

                                                v3005 = v3004;
                                            }
                                            else
                                            {
                                                v3005 = false;
                                            }

                                            const bool v3006 = (v3005 == true);
                                            size_t v3007;
                                            if (v3006)
                                            {
                                                v3007 = v2997;
                                            }
                                            else
                                            {
                                                v3007 = loop_v2996;
                                            }

                                            loop_v2996 = v3007;
                                        }

                                        v2994[v2995] = loop_v2996;
                                    }

                                    std::array<std::tuple<size_t, std::int64_t>, 3> v3008;
                                    for (std::size_t v3009 = 0; v3009 < 3; ++v3009)
                                    {
                                        const bool v3010 = (v2994[v3009] == v3009);
                                        bool v3011;
                                        if (v3010)
                                        {
                                            v3011 = true;
                                        }
                                        else
                                        {
                                            v3011 = false;
                                        }

                                        const bool v3012 = (v3011 == true);
                                        size_t v3030;
                                        std::int64_t v3031;
                                        if (v3012)
                                        {
                                            size_t v3028;
                                            std::int64_t v3029;
                                            if (input.m_settings.m_arp.m_clock[v3009].m_present)
                                            {
                                                const std::int64_t v3013 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v3009].m_value]);
                                                const std::int64_t v3014 = CodegenInteger::FloorDiv(std::get<1>(v2932[v2958]), v3013);
                                                bool v3015;
                                                size_t v3016;
                                                if (input.m_settings.m_arp.m_reset[v3009].m_present)
                                                {
                                                    v3015 = true;
                                                    v3016 = input.m_change.m_time.m_period[input.m_settings.m_arp.m_reset[v3009].m_value];
                                                }
                                                else
                                                {
                                                    v3015 = false;
                                                    v3016 = size_t{};
                                                }

                                                size_t v3023;
                                                if (v3015)
                                                {
                                                    const size_t v3017 = (static_cast<size_t>(v3016) % static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v3009].m_value]));
                                                    const bool v3018 = (v3017 == 0);
                                                    bool v3019;
                                                    if (v3018)
                                                    {
                                                        v3019 = true;
                                                    }
                                                    else
                                                    {
                                                        v3019 = false;
                                                    }

                                                    const bool v3020 = (v3019 == true);
                                                    size_t v3022;
                                                    if (v3020)
                                                    {
                                                        const size_t v3021 = (static_cast<size_t>(v3016) / static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v3009].m_value]));
                                                        v3022 = v3021;
                                                    }
                                                    else
                                                    {
                                                        v3022 = 0;
                                                    }

                                                    v3023 = v3022;
                                                }
                                                else
                                                {
                                                    v3023 = 0;
                                                }

                                                const bool v3024 = (0 < v3023);
                                                std::int64_t v3027;
                                                if (v3024)
                                                {
                                                    const std::int64_t v3025 = static_cast<std::int64_t>(v3023);
                                                    const std::int64_t v3026 = CodegenInteger::FloorMod(v3014, v3025);
                                                    v3027 = v3026;
                                                }
                                                else
                                                {
                                                    v3027 = v3014;
                                                }

                                                v3028 = v3023;
                                                v3029 = v3027;
                                            }
                                            else
                                            {
                                                v3028 = 0;
                                                v3029 = static_cast<std::int64_t>(0LL);
                                            }

                                            v3030 = v3028;
                                            v3031 = v3029;
                                        }
                                        else
                                        {
                                            v3030 = 0;
                                            v3031 = static_cast<std::int64_t>(0LL);
                                        }

                                        std::get<0>(v3008[v3009]) = v3030;
                                        std::get<1>(v3008[v3009]) = v3031;
                                    }

                                    std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v3032;
                                    for (std::size_t v3033 = 0; v3033 < 9; ++v3033)
                                    {
                                        const size_t v3034 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                        const bool v3035 = !input.m_settings.m_arp.m_clock[v3034].m_present;
                                        const bool v3036 = (v3035 == true);
                                        double v3300;
                                        if (v3036)
                                        {
                                            const bool v3037 = (input.m_settings.m_arp.m_settings[v3033].m_cycle == true);
                                            double v3119;
                                            if (v3037)
                                            {
                                                [[maybe_unused]] unsigned char loop_v3038;
                                                loop_v3038 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3039 = 0; v3039 < 8; ++v3039)
                                                {
                                                    const bool v3040 = (((((input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_gate) >> v3039) & 1u) != 0) == true);
                                                    unsigned char v3044;
                                                    if (v3040)
                                                    {
                                                        const size_t v3041 = static_cast<size_t>(loop_v3038);
                                                        const size_t v3042 = (static_cast<size_t>(v3041) + static_cast<size_t>(1));
                                                        const unsigned char v3043 = static_cast<unsigned char>((static_cast<unsigned long long>(v3042)) & 127ULL);
                                                        v3044 = v3043;
                                                    }
                                                    else
                                                    {
                                                        v3044 = loop_v3038;
                                                    }

                                                    loop_v3038 = v3044;
                                                }

                                                const size_t v3045 = static_cast<size_t>(loop_v3038);
                                                const bool v3046 = (input.m_settings.m_arp.m_settings[v3033].m_retro == true);
                                                std::int64_t v3049;
                                                if (v3046)
                                                {
                                                    const std::int64_t v3047 = static_cast<std::int64_t>(v3045);
                                                    const std::int64_t v3048 = (static_cast<std::int64_t>(v3047) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                                    v3049 = v3048;
                                                }
                                                else
                                                {
                                                    v3049 = static_cast<std::int64_t>(0LL);
                                                }

                                                const double v3050 = static_cast<double>(v3049);
                                                const double v3051 = (v3050 * input.m_settings.m_arp.m_settings[v3033].m_interval);
                                                const double v3052 = (input.m_settings.m_arp.m_settings[v3033].m_offset + v3051);
                                                const double v3053 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                                const double v3054 = (v3053 * input.m_settings.m_arp.m_settings[v3033].m_pageInterval);
                                                const double v3055 = (v3052 + v3054);
                                                [[maybe_unused]] unsigned char loop_v3056;
                                                loop_v3056 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3057 = 0; v3057 < 8; ++v3057)
                                                {
                                                    const bool v3058 = (((((input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_gate) >> v3057) & 1u) != 0) == true);
                                                    unsigned char v3062;
                                                    if (v3058)
                                                    {
                                                        const size_t v3059 = static_cast<size_t>(loop_v3056);
                                                        const size_t v3060 = (static_cast<size_t>(v3059) + static_cast<size_t>(1));
                                                        const unsigned char v3061 = static_cast<unsigned char>((static_cast<unsigned long long>(v3060)) & 127ULL);
                                                        v3062 = v3061;
                                                    }
                                                    else
                                                    {
                                                        v3062 = loop_v3056;
                                                    }

                                                    loop_v3056 = v3062;
                                                }

                                                const size_t v3063 = static_cast<size_t>(loop_v3056);
                                                const bool v3064 = (input.m_settings.m_arp.m_settings[v3033].m_retro == true);
                                                std::int64_t v3067;
                                                if (v3064)
                                                {
                                                    const std::int64_t v3065 = static_cast<std::int64_t>(v3063);
                                                    const std::int64_t v3066 = (static_cast<std::int64_t>(v3065) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                                    v3067 = v3066;
                                                }
                                                else
                                                {
                                                    v3067 = static_cast<std::int64_t>(0LL);
                                                }

                                                const double v3068 = static_cast<double>(v3067);
                                                const double v3069 = (v3068 * input.m_settings.m_arp.m_settings[v3033].m_interval);
                                                const double v3070 = (input.m_settings.m_arp.m_settings[v3033].m_offset + v3069);
                                                const double v3071 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                                const double v3072 = (v3071 * input.m_settings.m_arp.m_settings[v3033].m_pageInterval);
                                                const double v3073 = (v3070 + v3072);
                                                const double v3074 = (v3073 / 0x10000000000000p-51);
                                                const double v3075 = std::floor(v3074);
                                                const double v3076 = (0x10000000000000p-51 * v3075);
                                                const double v3077 = (v3055 - v3076);
                                                const bool v3078 = (1.0 < v3077);
                                                double v3080;
                                                if (v3078)
                                                {
                                                    const double v3079 = (0x10000000000000p-51 - v3077);
                                                    v3080 = v3079;
                                                }
                                                else
                                                {
                                                    v3080 = v3077;
                                                }

                                                v3119 = v3080;
                                            }
                                            else
                                            {
                                                [[maybe_unused]] unsigned char loop_v3081;
                                                loop_v3081 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3082 = 0; v3082 < 8; ++v3082)
                                                {
                                                    const bool v3083 = (((((input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_gate) >> v3082) & 1u) != 0) == true);
                                                    unsigned char v3087;
                                                    if (v3083)
                                                    {
                                                        const size_t v3084 = static_cast<size_t>(loop_v3081);
                                                        const size_t v3085 = (static_cast<size_t>(v3084) + static_cast<size_t>(1));
                                                        const unsigned char v3086 = static_cast<unsigned char>((static_cast<unsigned long long>(v3085)) & 127ULL);
                                                        v3087 = v3086;
                                                    }
                                                    else
                                                    {
                                                        v3087 = loop_v3081;
                                                    }

                                                    loop_v3081 = v3087;
                                                }

                                                const size_t v3088 = static_cast<size_t>(loop_v3081);
                                                const bool v3089 = (input.m_settings.m_arp.m_settings[v3033].m_retro == true);
                                                std::int64_t v3092;
                                                if (v3089)
                                                {
                                                    const std::int64_t v3090 = static_cast<std::int64_t>(v3088);
                                                    const std::int64_t v3091 = (static_cast<std::int64_t>(v3090) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                                    v3092 = v3091;
                                                }
                                                else
                                                {
                                                    v3092 = static_cast<std::int64_t>(0LL);
                                                }

                                                const double v3093 = static_cast<double>(v3092);
                                                const double v3094 = (v3093 * input.m_settings.m_arp.m_settings[v3033].m_interval);
                                                const double v3095 = (input.m_settings.m_arp.m_settings[v3033].m_offset + v3094);
                                                const double v3096 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                                const double v3097 = (v3096 * input.m_settings.m_arp.m_settings[v3033].m_pageInterval);
                                                const double v3098 = (v3095 + v3097);
                                                [[maybe_unused]] unsigned char loop_v3099;
                                                loop_v3099 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3100 = 0; v3100 < 8; ++v3100)
                                                {
                                                    const bool v3101 = (((((input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_gate) >> v3100) & 1u) != 0) == true);
                                                    unsigned char v3105;
                                                    if (v3101)
                                                    {
                                                        const size_t v3102 = static_cast<size_t>(loop_v3099);
                                                        const size_t v3103 = (static_cast<size_t>(v3102) + static_cast<size_t>(1));
                                                        const unsigned char v3104 = static_cast<unsigned char>((static_cast<unsigned long long>(v3103)) & 127ULL);
                                                        v3105 = v3104;
                                                    }
                                                    else
                                                    {
                                                        v3105 = loop_v3099;
                                                    }

                                                    loop_v3099 = v3105;
                                                }

                                                const size_t v3106 = static_cast<size_t>(loop_v3099);
                                                const bool v3107 = (input.m_settings.m_arp.m_settings[v3033].m_retro == true);
                                                std::int64_t v3110;
                                                if (v3107)
                                                {
                                                    const std::int64_t v3108 = static_cast<std::int64_t>(v3106);
                                                    const std::int64_t v3109 = (static_cast<std::int64_t>(v3108) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                                    v3110 = v3109;
                                                }
                                                else
                                                {
                                                    v3110 = static_cast<std::int64_t>(0LL);
                                                }

                                                const double v3111 = static_cast<double>(v3110);
                                                const double v3112 = (v3111 * input.m_settings.m_arp.m_settings[v3033].m_interval);
                                                const double v3113 = (input.m_settings.m_arp.m_settings[v3033].m_offset + v3112);
                                                const double v3114 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                                const double v3115 = (v3114 * input.m_settings.m_arp.m_settings[v3033].m_pageInterval);
                                                const double v3116 = (v3113 + v3115);
                                                const double v3117 = std::floor(v3116);
                                                const double v3118 = (v3098 - v3117);
                                                v3119 = v3118;
                                            }

                                            const bool v3120 = (input.m_settings.m_arp.m_settings[v3033].m_invert == true);
                                            double v3122;
                                            if (v3120)
                                            {
                                                const double v3121 = (1.0 - v3119);
                                                v3122 = v3121;
                                            }
                                            else
                                            {
                                                v3122 = v3119;
                                            }

                                            const double v3123 = (input.m_settings.m_arp.m_settings[v3033].m_max - input.m_settings.m_arp.m_settings[v3033].m_min);
                                            const double v3124 = (v3122 * v3123);
                                            const double v3125 = (input.m_settings.m_arp.m_settings[v3033].m_min + v3124);
                                            v3300 = v3125;
                                        }
                                        else
                                        {
                                            const std::int64_t v3126 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_size);
                                            const size_t v3127 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                            const std::int64_t v3128 = CodegenInteger::FloorMod(std::get<1>(v3008[v2994[v3127]]), v3126);
                                            const size_t v3129 = static_cast<size_t>(v3128);
                                            const std::int64_t v3130 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_size);
                                            const size_t v3131 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                            const std::int64_t v3132 = CodegenInteger::FloorDiv(std::get<1>(v3008[v2994[v3131]]), v3130);
                                            [[maybe_unused]] unsigned char loop_v3133;
                                            loop_v3133 = static_cast<unsigned char>(0ULL);
                                            for (std::size_t v3134 = 0; v3134 < 8; ++v3134)
                                            {
                                                const bool v3135 = (v3134 <= v3129);
                                                bool v3136;
                                                if (v3135)
                                                {
                                                    v3136 = true;
                                                }
                                                else
                                                {
                                                    v3136 = false;
                                                }

                                                bool v3137;
                                                if (v3136)
                                                {
                                                    v3137 = ((((input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_gate) >> v3134) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v3137 = false;
                                                }

                                                const bool v3138 = (v3137 == true);
                                                unsigned char v3142;
                                                if (v3138)
                                                {
                                                    const size_t v3139 = static_cast<size_t>(loop_v3133);
                                                    const size_t v3140 = (static_cast<size_t>(v3139) + static_cast<size_t>(1));
                                                    const unsigned char v3141 = static_cast<unsigned char>((static_cast<unsigned long long>(v3140)) & 127ULL);
                                                    v3142 = v3141;
                                                }
                                                else
                                                {
                                                    v3142 = loop_v3133;
                                                }

                                                loop_v3133 = v3142;
                                            }

                                            const size_t v3143 = static_cast<size_t>(loop_v3133);
                                            const std::int64_t v3144 = static_cast<std::int64_t>(v3143);
                                            const std::int64_t v3145 = (static_cast<std::int64_t>(v3144) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const bool v3146 = (((((input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_gate) >> v3129) & 1u) != 0) == true);
                                            std::int64_t v3209;
                                            std::int64_t v3210;
                                            if (v3146)
                                            {
                                                v3209 = v3132;
                                                v3210 = v3145;
                                            }
                                            else
                                            {
                                                const size_t v3147 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_size));
                                                const size_t v3148 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                                const bool v3149 = (std::get<0>(v3008[v2994[v3148]]) == 0);
                                                bool v3150;
                                                if (v3149)
                                                {
                                                    v3150 = true;
                                                }
                                                else
                                                {
                                                    v3150 = false;
                                                }

                                                const bool v3151 = (v3150 == true);
                                                size_t v3156;
                                                if (v3151)
                                                {
                                                    v3156 = input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_size;
                                                }
                                                else
                                                {
                                                    const size_t v3152 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                                    const bool v3153 = (v3147 <= std::get<0>(v3008[v2994[v3152]]));
                                                    size_t v3155;
                                                    if (v3153)
                                                    {
                                                        v3155 = v3147;
                                                    }
                                                    else
                                                    {
                                                        const size_t v3154 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                                        v3155 = std::get<0>(v3008[v2994[v3154]]);
                                                    }

                                                    v3156 = v3155;
                                                }

                                                struct loop_v3157_Type
                                                {
                                                    size_t m_rhythmSlot;
                                                    std::int64_t m_motivePosition;
                                                    std::int64_t m_noteIndex;
                                                };

                                                [[maybe_unused]] loop_v3157_Type loop_v3157;
                                                loop_v3157.m_rhythmSlot = v3129;
                                                loop_v3157.m_motivePosition = static_cast<std::int64_t>(0LL);
                                                loop_v3157.m_noteIndex = static_cast<std::int64_t>(0LL);
                                                for (std::size_t v3158 = 0; v3158 < 15; ++v3158)
                                                {
                                                    const size_t v3159 = (static_cast<size_t>(15) - static_cast<size_t>(v3158));
                                                    const bool v3160 = (v3159 < v3156);
                                                    size_t v3205;
                                                    std::int64_t v3206;
                                                    std::int64_t v3207;
                                                    if (v3160)
                                                    {
                                                        const std::int64_t v3161 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_size);
                                                        const std::int64_t v3162 = static_cast<std::int64_t>(v3159);
                                                        const size_t v3163 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                                        const std::int64_t v3164 = (static_cast<std::int64_t>(std::get<1>(v3008[v2994[v3163]])) - static_cast<std::int64_t>(v3162));
                                                        const size_t v3165 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                                        const bool v3166 = (0 < std::get<0>(v3008[v2994[v3165]]));
                                                        std::int64_t v3172;
                                                        if (v3166)
                                                        {
                                                            const bool v3167 = (v3164 < static_cast<std::int64_t>(0LL));
                                                            std::int64_t v3171;
                                                            if (v3167)
                                                            {
                                                                const size_t v3168 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                                                const std::int64_t v3169 = static_cast<std::int64_t>(std::get<0>(v3008[v2994[v3168]]));
                                                                const std::int64_t v3170 = (static_cast<std::int64_t>(v3164) + static_cast<std::int64_t>(v3169));
                                                                v3171 = v3170;
                                                            }
                                                            else
                                                            {
                                                                v3171 = v3164;
                                                            }

                                                            v3172 = v3171;
                                                        }
                                                        else
                                                        {
                                                            v3172 = v3164;
                                                        }

                                                        const std::int64_t v3173 = CodegenInteger::FloorMod(v3172, v3161);
                                                        const size_t v3174 = static_cast<size_t>(v3173);
                                                        const std::int64_t v3175 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_size);
                                                        const std::int64_t v3176 = static_cast<std::int64_t>(v3159);
                                                        const size_t v3177 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                                        const std::int64_t v3178 = (static_cast<std::int64_t>(std::get<1>(v3008[v2994[v3177]])) - static_cast<std::int64_t>(v3176));
                                                        const size_t v3179 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                                        const bool v3180 = (0 < std::get<0>(v3008[v2994[v3179]]));
                                                        std::int64_t v3186;
                                                        if (v3180)
                                                        {
                                                            const bool v3181 = (v3178 < static_cast<std::int64_t>(0LL));
                                                            std::int64_t v3185;
                                                            if (v3181)
                                                            {
                                                                const size_t v3182 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                                                const std::int64_t v3183 = static_cast<std::int64_t>(std::get<0>(v3008[v2994[v3182]]));
                                                                const std::int64_t v3184 = (static_cast<std::int64_t>(v3178) + static_cast<std::int64_t>(v3183));
                                                                v3185 = v3184;
                                                            }
                                                            else
                                                            {
                                                                v3185 = v3178;
                                                            }

                                                            v3186 = v3185;
                                                        }
                                                        else
                                                        {
                                                            v3186 = v3178;
                                                        }

                                                        const std::int64_t v3187 = CodegenInteger::FloorDiv(v3186, v3175);
                                                        [[maybe_unused]] unsigned char loop_v3188;
                                                        loop_v3188 = static_cast<unsigned char>(0ULL);
                                                        for (std::size_t v3189 = 0; v3189 < 8; ++v3189)
                                                        {
                                                            const bool v3190 = (v3189 <= v3174);
                                                            bool v3191;
                                                            if (v3190)
                                                            {
                                                                v3191 = true;
                                                            }
                                                            else
                                                            {
                                                                v3191 = false;
                                                            }

                                                            bool v3192;
                                                            if (v3191)
                                                            {
                                                                v3192 = ((((input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_gate) >> v3189) & 1u) != 0);
                                                            }
                                                            else
                                                            {
                                                                v3192 = false;
                                                            }

                                                            const bool v3193 = (v3192 == true);
                                                            unsigned char v3197;
                                                            if (v3193)
                                                            {
                                                                const size_t v3194 = static_cast<size_t>(loop_v3188);
                                                                const size_t v3195 = (static_cast<size_t>(v3194) + static_cast<size_t>(1));
                                                                const unsigned char v3196 = static_cast<unsigned char>((static_cast<unsigned long long>(v3195)) & 127ULL);
                                                                v3197 = v3196;
                                                            }
                                                            else
                                                            {
                                                                v3197 = loop_v3188;
                                                            }

                                                            loop_v3188 = v3197;
                                                        }

                                                        const size_t v3198 = static_cast<size_t>(loop_v3188);
                                                        const std::int64_t v3199 = static_cast<std::int64_t>(v3198);
                                                        const std::int64_t v3200 = (static_cast<std::int64_t>(v3199) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                                        const bool v3201 = (((((input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_gate) >> v3174) & 1u) != 0) == true);
                                                        size_t v3202;
                                                        std::int64_t v3203;
                                                        std::int64_t v3204;
                                                        if (v3201)
                                                        {
                                                            v3202 = v3174;
                                                            v3203 = v3187;
                                                            v3204 = v3200;
                                                        }
                                                        else
                                                        {
                                                            v3202 = loop_v3157.m_rhythmSlot;
                                                            v3203 = loop_v3157.m_motivePosition;
                                                            v3204 = loop_v3157.m_noteIndex;
                                                        }

                                                        v3205 = v3202;
                                                        v3206 = v3203;
                                                        v3207 = v3204;
                                                    }
                                                    else
                                                    {
                                                        v3205 = loop_v3157.m_rhythmSlot;
                                                        v3206 = loop_v3157.m_motivePosition;
                                                        v3207 = loop_v3157.m_noteIndex;
                                                    }

                                                    loop_v3157.m_rhythmSlot = v3205;
                                                    loop_v3157.m_motivePosition = v3206;
                                                    loop_v3157.m_noteIndex = v3207;
                                                }

                                                v3209 = loop_v3157.m_motivePosition;
                                                v3210 = loop_v3157.m_noteIndex;
                                            }

                                            const bool v3211 = (input.m_settings.m_arp.m_settings[v3033].m_cycle == true);
                                            double v3293;
                                            if (v3211)
                                            {
                                                [[maybe_unused]] unsigned char loop_v3212;
                                                loop_v3212 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3213 = 0; v3213 < 8; ++v3213)
                                                {
                                                    const bool v3214 = (((((input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_gate) >> v3213) & 1u) != 0) == true);
                                                    unsigned char v3218;
                                                    if (v3214)
                                                    {
                                                        const size_t v3215 = static_cast<size_t>(loop_v3212);
                                                        const size_t v3216 = (static_cast<size_t>(v3215) + static_cast<size_t>(1));
                                                        const unsigned char v3217 = static_cast<unsigned char>((static_cast<unsigned long long>(v3216)) & 127ULL);
                                                        v3218 = v3217;
                                                    }
                                                    else
                                                    {
                                                        v3218 = loop_v3212;
                                                    }

                                                    loop_v3212 = v3218;
                                                }

                                                const size_t v3219 = static_cast<size_t>(loop_v3212);
                                                const bool v3220 = (input.m_settings.m_arp.m_settings[v3033].m_retro == true);
                                                std::int64_t v3223;
                                                if (v3220)
                                                {
                                                    const std::int64_t v3221 = static_cast<std::int64_t>(v3219);
                                                    const std::int64_t v3222 = (static_cast<std::int64_t>(v3221) - static_cast<std::int64_t>(v3210));
                                                    v3223 = v3222;
                                                }
                                                else
                                                {
                                                    v3223 = v3210;
                                                }

                                                const double v3224 = static_cast<double>(v3223);
                                                const double v3225 = (v3224 * input.m_settings.m_arp.m_settings[v3033].m_interval);
                                                const double v3226 = (input.m_settings.m_arp.m_settings[v3033].m_offset + v3225);
                                                const double v3227 = static_cast<double>(v3209);
                                                const double v3228 = (v3227 * input.m_settings.m_arp.m_settings[v3033].m_pageInterval);
                                                const double v3229 = (v3226 + v3228);
                                                [[maybe_unused]] unsigned char loop_v3230;
                                                loop_v3230 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3231 = 0; v3231 < 8; ++v3231)
                                                {
                                                    const bool v3232 = (((((input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_gate) >> v3231) & 1u) != 0) == true);
                                                    unsigned char v3236;
                                                    if (v3232)
                                                    {
                                                        const size_t v3233 = static_cast<size_t>(loop_v3230);
                                                        const size_t v3234 = (static_cast<size_t>(v3233) + static_cast<size_t>(1));
                                                        const unsigned char v3235 = static_cast<unsigned char>((static_cast<unsigned long long>(v3234)) & 127ULL);
                                                        v3236 = v3235;
                                                    }
                                                    else
                                                    {
                                                        v3236 = loop_v3230;
                                                    }

                                                    loop_v3230 = v3236;
                                                }

                                                const size_t v3237 = static_cast<size_t>(loop_v3230);
                                                const bool v3238 = (input.m_settings.m_arp.m_settings[v3033].m_retro == true);
                                                std::int64_t v3241;
                                                if (v3238)
                                                {
                                                    const std::int64_t v3239 = static_cast<std::int64_t>(v3237);
                                                    const std::int64_t v3240 = (static_cast<std::int64_t>(v3239) - static_cast<std::int64_t>(v3210));
                                                    v3241 = v3240;
                                                }
                                                else
                                                {
                                                    v3241 = v3210;
                                                }

                                                const double v3242 = static_cast<double>(v3241);
                                                const double v3243 = (v3242 * input.m_settings.m_arp.m_settings[v3033].m_interval);
                                                const double v3244 = (input.m_settings.m_arp.m_settings[v3033].m_offset + v3243);
                                                const double v3245 = static_cast<double>(v3209);
                                                const double v3246 = (v3245 * input.m_settings.m_arp.m_settings[v3033].m_pageInterval);
                                                const double v3247 = (v3244 + v3246);
                                                const double v3248 = (v3247 / 0x10000000000000p-51);
                                                const double v3249 = std::floor(v3248);
                                                const double v3250 = (0x10000000000000p-51 * v3249);
                                                const double v3251 = (v3229 - v3250);
                                                const bool v3252 = (1.0 < v3251);
                                                double v3254;
                                                if (v3252)
                                                {
                                                    const double v3253 = (0x10000000000000p-51 - v3251);
                                                    v3254 = v3253;
                                                }
                                                else
                                                {
                                                    v3254 = v3251;
                                                }

                                                v3293 = v3254;
                                            }
                                            else
                                            {
                                                [[maybe_unused]] unsigned char loop_v3255;
                                                loop_v3255 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3256 = 0; v3256 < 8; ++v3256)
                                                {
                                                    const bool v3257 = (((((input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_gate) >> v3256) & 1u) != 0) == true);
                                                    unsigned char v3261;
                                                    if (v3257)
                                                    {
                                                        const size_t v3258 = static_cast<size_t>(loop_v3255);
                                                        const size_t v3259 = (static_cast<size_t>(v3258) + static_cast<size_t>(1));
                                                        const unsigned char v3260 = static_cast<unsigned char>((static_cast<unsigned long long>(v3259)) & 127ULL);
                                                        v3261 = v3260;
                                                    }
                                                    else
                                                    {
                                                        v3261 = loop_v3255;
                                                    }

                                                    loop_v3255 = v3261;
                                                }

                                                const size_t v3262 = static_cast<size_t>(loop_v3255);
                                                const bool v3263 = (input.m_settings.m_arp.m_settings[v3033].m_retro == true);
                                                std::int64_t v3266;
                                                if (v3263)
                                                {
                                                    const std::int64_t v3264 = static_cast<std::int64_t>(v3262);
                                                    const std::int64_t v3265 = (static_cast<std::int64_t>(v3264) - static_cast<std::int64_t>(v3210));
                                                    v3266 = v3265;
                                                }
                                                else
                                                {
                                                    v3266 = v3210;
                                                }

                                                const double v3267 = static_cast<double>(v3266);
                                                const double v3268 = (v3267 * input.m_settings.m_arp.m_settings[v3033].m_interval);
                                                const double v3269 = (input.m_settings.m_arp.m_settings[v3033].m_offset + v3268);
                                                const double v3270 = static_cast<double>(v3209);
                                                const double v3271 = (v3270 * input.m_settings.m_arp.m_settings[v3033].m_pageInterval);
                                                const double v3272 = (v3269 + v3271);
                                                [[maybe_unused]] unsigned char loop_v3273;
                                                loop_v3273 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3274 = 0; v3274 < 8; ++v3274)
                                                {
                                                    const bool v3275 = (((((input.m_settings.m_arp.m_settings[v3033].m_rhythm.m_gate) >> v3274) & 1u) != 0) == true);
                                                    unsigned char v3279;
                                                    if (v3275)
                                                    {
                                                        const size_t v3276 = static_cast<size_t>(loop_v3273);
                                                        const size_t v3277 = (static_cast<size_t>(v3276) + static_cast<size_t>(1));
                                                        const unsigned char v3278 = static_cast<unsigned char>((static_cast<unsigned long long>(v3277)) & 127ULL);
                                                        v3279 = v3278;
                                                    }
                                                    else
                                                    {
                                                        v3279 = loop_v3273;
                                                    }

                                                    loop_v3273 = v3279;
                                                }

                                                const size_t v3280 = static_cast<size_t>(loop_v3273);
                                                const bool v3281 = (input.m_settings.m_arp.m_settings[v3033].m_retro == true);
                                                std::int64_t v3284;
                                                if (v3281)
                                                {
                                                    const std::int64_t v3282 = static_cast<std::int64_t>(v3280);
                                                    const std::int64_t v3283 = (static_cast<std::int64_t>(v3282) - static_cast<std::int64_t>(v3210));
                                                    v3284 = v3283;
                                                }
                                                else
                                                {
                                                    v3284 = v3210;
                                                }

                                                const double v3285 = static_cast<double>(v3284);
                                                const double v3286 = (v3285 * input.m_settings.m_arp.m_settings[v3033].m_interval);
                                                const double v3287 = (input.m_settings.m_arp.m_settings[v3033].m_offset + v3286);
                                                const double v3288 = static_cast<double>(v3209);
                                                const double v3289 = (v3288 * input.m_settings.m_arp.m_settings[v3033].m_pageInterval);
                                                const double v3290 = (v3287 + v3289);
                                                const double v3291 = std::floor(v3290);
                                                const double v3292 = (v3272 - v3291);
                                                v3293 = v3292;
                                            }

                                            const bool v3294 = (input.m_settings.m_arp.m_settings[v3033].m_invert == true);
                                            double v3296;
                                            if (v3294)
                                            {
                                                const double v3295 = (1.0 - v3293);
                                                v3296 = v3295;
                                            }
                                            else
                                            {
                                                v3296 = v3293;
                                            }

                                            const double v3297 = (input.m_settings.m_arp.m_settings[v3033].m_max - input.m_settings.m_arp.m_settings[v3033].m_min);
                                            const double v3298 = (v3296 * v3297);
                                            const double v3299 = (input.m_settings.m_arp.m_settings[v3033].m_min + v3298);
                                            v3300 = v3299;
                                        }

                                        const size_t v3301 = (static_cast<size_t>(v3033) / static_cast<size_t>(3));
                                        [[maybe_unused]] const auto v3302 = SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd, v3033, loop_v2962, v3300);
                                        std::get<0>(std::get<0>(v3032[v3033])) = std::get<1>(v2932[v2958]);
                                        std::get<1>(std::get<0>(v3032[v3033])) = loop_v2962;
                                        std::get<0>(std::get<2>(std::get<0>(v3032[v3033]))) = std::get<0>(v3008[v2994[v3301]]);
                                        std::get<1>(std::get<2>(std::get<0>(v3032[v3033]))) = std::get<1>(v3008[v2994[v3301]]);
                                        std::get<1>(v3032[v3033]) = v3300;
                                        std::get<0>(std::get<0>(std::get<2>(v3032[v3033])))[0] = v3302.m_selectedSection.m_high[0];
                                        std::get<0>(std::get<0>(std::get<2>(v3032[v3033])))[1] = v3302.m_selectedSection.m_high[1];
                                        std::get<0>(std::get<0>(std::get<2>(v3032[v3033])))[2] = v3302.m_selectedSection.m_high[2];
                                        std::get<1>(std::get<0>(std::get<2>(v3032[v3033])))[0] = v3302.m_selectedSection.m_total[0];
                                        std::get<1>(std::get<0>(std::get<2>(v3032[v3033])))[1] = v3302.m_selectedSection.m_total[1];
                                        std::get<1>(std::get<0>(std::get<2>(v3032[v3033])))[2] = v3302.m_selectedSection.m_total[2];
                                        std::get<0>(std::get<0>(std::get<1>(std::get<2>(v3032[v3033])))) = v3302.m_value.m_fraction.m_numerator;
                                        std::get<1>(std::get<0>(std::get<1>(std::get<2>(v3032[v3033])))) = v3302.m_value.m_fraction.m_denominator;
                                        std::get<1>(std::get<1>(std::get<2>(v3032[v3033]))) = v3302.m_value.m_octave;
                                        std::get<2>(std::get<1>(std::get<2>(v3032[v3033]))) = v3302.m_value.m_fractionOctaves;
                                    }

                                    v3303 = true;
                                    v3304 = v3032;
                                }
                                else
                                {
                                    v3303 = false;
                                    v3304 = std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9>{};
                                }

                                v3305 = v3303;
                                v3306 = v3304;
                            }
                            else
                            {
                                v3305 = false;
                                v3306 = std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9>{};
                            }

                            std::get<0>(v2957[v2958]) = v3305;
                            std::get<1>(v2957[v2958]) = v3306;
                        }

                        std::array<size_t, 6> v3307;
                        for (std::size_t v3308 = 0; v3308 < 6; ++v3308)
                        {
                            size_t v3319;
                            if (std::get<0>(v2917[v3308]))
                            {
                                [[maybe_unused]] size_t loop_v3309;
                                loop_v3309 = v3308;
                                for (std::size_t v3310 = 0; v3310 < 6; ++v3310)
                                {
                                    const bool v3311 = (v3310 < loop_v3309);
                                    bool v3312;
                                    if (v3311)
                                    {
                                        v3312 = true;
                                    }
                                    else
                                    {
                                        v3312 = false;
                                    }

                                    bool v3316;
                                    if (v3312)
                                    {
                                        bool v3315;
                                        if (std::get<0>(v2917[v3310]))
                                        {
                                            const bool v3313 = (std::get<1>(v2917[v3310]) == std::get<1>(v2917[v3308]));
                                            bool v3314;
                                            if (v3313)
                                            {
                                                v3314 = true;
                                            }
                                            else
                                            {
                                                v3314 = false;
                                            }

                                            v3315 = v3314;
                                        }
                                        else
                                        {
                                            v3315 = false;
                                        }

                                        v3316 = v3315;
                                    }
                                    else
                                    {
                                        v3316 = false;
                                    }

                                    const bool v3317 = (v3316 == true);
                                    size_t v3318;
                                    if (v3317)
                                    {
                                        v3318 = v3310;
                                    }
                                    else
                                    {
                                        v3318 = loop_v3309;
                                    }

                                    loop_v3309 = v3318;
                                }

                                v3319 = loop_v3309;
                            }
                            else
                            {
                                v3319 = v3308;
                            }

                            v3307[v3308] = v3319;
                        }

                        std::array<std::tuple<bool, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>, 6> v3320;
                        for (std::size_t v3321 = 0; v3321 < 6; ++v3321)
                        {
                            const bool v3322 = (v3307[v3321] == v3321);
                            bool v3323;
                            if (v3322)
                            {
                                v3323 = true;
                            }
                            else
                            {
                                v3323 = false;
                            }

                            const bool v3324 = (v3323 == true);
                            bool v3634;
                            unsigned short v3635;
                            bool v3636;
                            unsigned short v3637;
                            size_t v3638;
                            size_t v3639;
                            size_t v3640;
                            size_t v3641;
                            size_t v3642;
                            size_t v3643;
                            size_t v3644;
                            size_t v3645;
                            size_t v3646;
                            if (v3324)
                            {
                                bool v3621;
                                unsigned short v3622;
                                bool v3623;
                                unsigned short v3624;
                                size_t v3625;
                                size_t v3626;
                                size_t v3627;
                                size_t v3628;
                                size_t v3629;
                                size_t v3630;
                                size_t v3631;
                                size_t v3632;
                                size_t v3633;
                                if (std::get<0>(v2917[v3321]))
                                {
                                    const size_t v3325 = (static_cast<size_t>(2) * static_cast<size_t>(v3321));
                                    const size_t v3326 = (static_cast<size_t>(v3325) + static_cast<size_t>(0));
                                    bool v3608;
                                    unsigned short v3609;
                                    bool v3610;
                                    unsigned short v3611;
                                    size_t v3612;
                                    size_t v3613;
                                    size_t v3614;
                                    size_t v3615;
                                    size_t v3616;
                                    size_t v3617;
                                    size_t v3618;
                                    size_t v3619;
                                    size_t v3620;
                                    if (std::get<0>(v2957[v2944[v3326]]))
                                    {
                                        const size_t v3327 = (static_cast<size_t>(2) * static_cast<size_t>(v3321));
                                        const size_t v3328 = (static_cast<size_t>(v3327) + static_cast<size_t>(1));
                                        bool v3595;
                                        unsigned short v3596;
                                        bool v3597;
                                        unsigned short v3598;
                                        size_t v3599;
                                        size_t v3600;
                                        size_t v3601;
                                        size_t v3602;
                                        size_t v3603;
                                        size_t v3604;
                                        size_t v3605;
                                        size_t v3606;
                                        size_t v3607;
                                        if (std::get<0>(v2957[v2944[v3328]]))
                                        {
                                            std::array<std::tuple<bool, bool>, 9> v3329;
                                            for (std::size_t v3330 = 0; v3330 < 9; ++v3330)
                                            {
                                                const unsigned char v3331 = state.m_logic.m_snd.m_chooser[v3330].m_lens;
                                                const bool v3334 = (((static_cast<unsigned long long>(v3331) >> 0) & 1u) != 0);
                                                bool v3339;
                                                if (v3334)
                                                {
                                                    const std::int64_t v3335 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                                                    const std::int64_t v3336 = CodegenInteger::FloorMod(std::get<1>(v2917[v3321]), v3335);
                                                    const bool v3337 = (v3336 == static_cast<std::int64_t>(0LL));
                                                    bool v3338;
                                                    if (v3337)
                                                    {
                                                        v3338 = true;
                                                    }
                                                    else
                                                    {
                                                        v3338 = false;
                                                    }

                                                    v3339 = v3338;
                                                }
                                                else
                                                {
                                                    v3339 = false;
                                                }

                                                bool v3375;
                                                if (v3339)
                                                {
                                                    v3375 = true;
                                                }
                                                else
                                                {
                                                    const bool v3340 = (((static_cast<unsigned long long>(v3331) >> 1) & 1u) != 0);
                                                    bool v3345;
                                                    if (v3340)
                                                    {
                                                        const std::int64_t v3341 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                                                        const std::int64_t v3342 = CodegenInteger::FloorMod(std::get<1>(v2917[v3321]), v3341);
                                                        const bool v3343 = (v3342 == static_cast<std::int64_t>(0LL));
                                                        bool v3344;
                                                        if (v3343)
                                                        {
                                                            v3344 = true;
                                                        }
                                                        else
                                                        {
                                                            v3344 = false;
                                                        }

                                                        v3345 = v3344;
                                                    }
                                                    else
                                                    {
                                                        v3345 = false;
                                                    }

                                                    bool v3374;
                                                    if (v3345)
                                                    {
                                                        v3374 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v3346 = (((static_cast<unsigned long long>(v3331) >> 2) & 1u) != 0);
                                                        bool v3351;
                                                        if (v3346)
                                                        {
                                                            const std::int64_t v3347 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                                            const std::int64_t v3348 = CodegenInteger::FloorMod(std::get<1>(v2917[v3321]), v3347);
                                                            const bool v3349 = (v3348 == static_cast<std::int64_t>(0LL));
                                                            bool v3350;
                                                            if (v3349)
                                                            {
                                                                v3350 = true;
                                                            }
                                                            else
                                                            {
                                                                v3350 = false;
                                                            }

                                                            v3351 = v3350;
                                                        }
                                                        else
                                                        {
                                                            v3351 = false;
                                                        }

                                                        bool v3373;
                                                        if (v3351)
                                                        {
                                                            v3373 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v3352 = (((static_cast<unsigned long long>(v3331) >> 3) & 1u) != 0);
                                                            bool v3357;
                                                            if (v3352)
                                                            {
                                                                const std::int64_t v3353 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                                                const std::int64_t v3354 = CodegenInteger::FloorMod(std::get<1>(v2917[v3321]), v3353);
                                                                const bool v3355 = (v3354 == static_cast<std::int64_t>(0LL));
                                                                bool v3356;
                                                                if (v3355)
                                                                {
                                                                    v3356 = true;
                                                                }
                                                                else
                                                                {
                                                                    v3356 = false;
                                                                }

                                                                v3357 = v3356;
                                                            }
                                                            else
                                                            {
                                                                v3357 = false;
                                                            }

                                                            bool v3372;
                                                            if (v3357)
                                                            {
                                                                v3372 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v3358 = (((static_cast<unsigned long long>(v3331) >> 4) & 1u) != 0);
                                                                bool v3363;
                                                                if (v3358)
                                                                {
                                                                    const std::int64_t v3359 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                                                    const std::int64_t v3360 = CodegenInteger::FloorMod(std::get<1>(v2917[v3321]), v3359);
                                                                    const bool v3361 = (v3360 == static_cast<std::int64_t>(0LL));
                                                                    bool v3362;
                                                                    if (v3361)
                                                                    {
                                                                        v3362 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3362 = false;
                                                                    }

                                                                    v3363 = v3362;
                                                                }
                                                                else
                                                                {
                                                                    v3363 = false;
                                                                }

                                                                bool v3371;
                                                                if (v3363)
                                                                {
                                                                    v3371 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v3364 = (((static_cast<unsigned long long>(v3331) >> 5) & 1u) != 0);
                                                                    bool v3369;
                                                                    if (v3364)
                                                                    {
                                                                        const std::int64_t v3365 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                                                        const std::int64_t v3366 = CodegenInteger::FloorMod(std::get<1>(v2917[v3321]), v3365);
                                                                        const bool v3367 = (v3366 == static_cast<std::int64_t>(0LL));
                                                                        bool v3368;
                                                                        if (v3367)
                                                                        {
                                                                            v3368 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3368 = false;
                                                                        }

                                                                        v3369 = v3368;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3369 = false;
                                                                    }

                                                                    bool v3370;
                                                                    if (v3369)
                                                                    {
                                                                        v3370 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3370 = false;
                                                                    }

                                                                    v3371 = v3370;
                                                                }

                                                                v3372 = v3371;
                                                            }

                                                            v3373 = v3372;
                                                        }

                                                        v3374 = v3373;
                                                    }

                                                    v3375 = v3374;
                                                }

                                                const size_t v3376 = (static_cast<size_t>(v3330) / static_cast<size_t>(3));
                                                bool v3381;
                                                if (input.m_settings.m_arp.m_clock[v3376].m_present)
                                                {
                                                    const std::int64_t v3377 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v3376].m_value]);
                                                    const std::int64_t v3378 = CodegenInteger::FloorMod(std::get<1>(v2917[v3321]), v3377);
                                                    const bool v3379 = (v3378 == static_cast<std::int64_t>(0LL));
                                                    bool v3380;
                                                    if (v3379)
                                                    {
                                                        v3380 = true;
                                                    }
                                                    else
                                                    {
                                                        v3380 = false;
                                                    }

                                                    v3381 = v3380;
                                                }
                                                else
                                                {
                                                    v3381 = false;
                                                }

                                                bool v3382;
                                                if (v3375)
                                                {
                                                    v3382 = true;
                                                }
                                                else
                                                {
                                                    v3382 = v3381;
                                                }

                                                bool v3391;
                                                if (v3382)
                                                {
                                                    const bool v3383 = (std::get<1>(std::get<1>(std::get<2>(std::get<1>(v2957[v2944[v3326]])[v3330]))) == std::get<1>(std::get<1>(std::get<2>(std::get<1>(v2957[v2944[v3328]])[v3330]))));
                                                    bool v3384;
                                                    if (v3383)
                                                    {
                                                        v3384 = true;
                                                    }
                                                    else
                                                    {
                                                        v3384 = false;
                                                    }

                                                    bool v3389;
                                                    if (v3384)
                                                    {
                                                        const size_t v3385 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2957[v2944[v3326]])[v3330]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2957[v2944[v3328]])[v3330]))))));
                                                        const size_t v3386 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2957[v2944[v3328]])[v3330]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2957[v2944[v3326]])[v3330]))))));
                                                        const bool v3387 = (v3385 == v3386);
                                                        bool v3388;
                                                        if (v3387)
                                                        {
                                                            v3388 = true;
                                                        }
                                                        else
                                                        {
                                                            v3388 = false;
                                                        }

                                                        v3389 = v3388;
                                                    }
                                                    else
                                                    {
                                                        v3389 = false;
                                                    }

                                                    const bool v3390 = !v3389;
                                                    v3391 = v3390;
                                                }
                                                else
                                                {
                                                    v3391 = false;
                                                }

                                                bool v3395;
                                                if (v3381)
                                                {
                                                    const std::int64_t v3392 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3330].m_rhythm.m_size);
                                                    const std::int64_t v3393 = CodegenInteger::FloorMod(std::get<1>(std::get<2>(std::get<0>(std::get<1>(v2957[v2944[v3328]])[v3330]))), v3392);
                                                    const size_t v3394 = static_cast<size_t>(v3393);
                                                    v3395 = ((((input.m_settings.m_arp.m_settings[v3330].m_rhythm.m_gate) >> v3394) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v3395 = false;
                                                }

                                                std::get<0>(v3329[v3330]) = v3391;
                                                std::get<1>(v3329[v3330]) = v3395;
                                            }

                                            std::array<bool, 9> v3396;
                                            for (std::size_t v3397 = 0; v3397 < 9; ++v3397)
                                            {
                                                v3396[v3397] = false;
                                            }

                                            [[maybe_unused]] std::array<bool, 9> loop_v3398;
                                            loop_v3398 = v3396;
                                            for (std::size_t v3399 = 0; v3399 < 9; ++v3399)
                                            {
                                                const size_t v3400 = (static_cast<size_t>(v3399) / static_cast<size_t>(3));
                                                const size_t v3401 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                                                const bool v3402 = (0 < v3399);
                                                bool v3403;
                                                if (v3402)
                                                {
                                                    v3403 = true;
                                                }
                                                else
                                                {
                                                    v3403 = false;
                                                }

                                                bool v3409;
                                                if (v3403)
                                                {
                                                    const bool v3404 = (v3401 == v3400);
                                                    bool v3405;
                                                    if (v3404)
                                                    {
                                                        v3405 = true;
                                                    }
                                                    else
                                                    {
                                                        v3405 = false;
                                                    }

                                                    const bool v3406 = !v3405;
                                                    bool v3408;
                                                    if (v3406)
                                                    {
                                                        v3408 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v3407 = !input.m_settings.m_routing.m_unisonMaster[v3400].m_present;
                                                        v3408 = v3407;
                                                    }

                                                    v3409 = v3408;
                                                }
                                                else
                                                {
                                                    v3409 = false;
                                                }

                                                bool v3410;
                                                if (v3409)
                                                {
                                                    v3410 = ((((input.m_settings.m_routing.m_interrupts[v3400]) >> v3401) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v3410 = false;
                                                }

                                                bool v3411;
                                                if (v3410)
                                                {
                                                    v3411 = loop_v3398[0];
                                                }
                                                else
                                                {
                                                    v3411 = false;
                                                }

                                                bool v3413;
                                                if (v3411)
                                                {
                                                    const bool v3412 = !((((input.m_settings.m_routing.m_muted) >> 0) & 1u) != 0);
                                                    v3413 = v3412;
                                                }
                                                else
                                                {
                                                    v3413 = false;
                                                }

                                                bool v3526;
                                                if (v3413)
                                                {
                                                    v3526 = true;
                                                }
                                                else
                                                {
                                                    const size_t v3414 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                                                    const bool v3415 = (1 < v3399);
                                                    bool v3416;
                                                    if (v3415)
                                                    {
                                                        v3416 = true;
                                                    }
                                                    else
                                                    {
                                                        v3416 = false;
                                                    }

                                                    bool v3422;
                                                    if (v3416)
                                                    {
                                                        const bool v3417 = (v3414 == v3400);
                                                        bool v3418;
                                                        if (v3417)
                                                        {
                                                            v3418 = true;
                                                        }
                                                        else
                                                        {
                                                            v3418 = false;
                                                        }

                                                        const bool v3419 = !v3418;
                                                        bool v3421;
                                                        if (v3419)
                                                        {
                                                            v3421 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v3420 = !input.m_settings.m_routing.m_unisonMaster[v3400].m_present;
                                                            v3421 = v3420;
                                                        }

                                                        v3422 = v3421;
                                                    }
                                                    else
                                                    {
                                                        v3422 = false;
                                                    }

                                                    bool v3423;
                                                    if (v3422)
                                                    {
                                                        v3423 = ((((input.m_settings.m_routing.m_interrupts[v3400]) >> v3414) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v3423 = false;
                                                    }

                                                    bool v3424;
                                                    if (v3423)
                                                    {
                                                        v3424 = loop_v3398[1];
                                                    }
                                                    else
                                                    {
                                                        v3424 = false;
                                                    }

                                                    bool v3426;
                                                    if (v3424)
                                                    {
                                                        const bool v3425 = !((((input.m_settings.m_routing.m_muted) >> 1) & 1u) != 0);
                                                        v3426 = v3425;
                                                    }
                                                    else
                                                    {
                                                        v3426 = false;
                                                    }

                                                    bool v3525;
                                                    if (v3426)
                                                    {
                                                        v3525 = true;
                                                    }
                                                    else
                                                    {
                                                        const size_t v3427 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                                                        const bool v3428 = (2 < v3399);
                                                        bool v3429;
                                                        if (v3428)
                                                        {
                                                            v3429 = true;
                                                        }
                                                        else
                                                        {
                                                            v3429 = false;
                                                        }

                                                        bool v3435;
                                                        if (v3429)
                                                        {
                                                            const bool v3430 = (v3427 == v3400);
                                                            bool v3431;
                                                            if (v3430)
                                                            {
                                                                v3431 = true;
                                                            }
                                                            else
                                                            {
                                                                v3431 = false;
                                                            }

                                                            const bool v3432 = !v3431;
                                                            bool v3434;
                                                            if (v3432)
                                                            {
                                                                v3434 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v3433 = !input.m_settings.m_routing.m_unisonMaster[v3400].m_present;
                                                                v3434 = v3433;
                                                            }

                                                            v3435 = v3434;
                                                        }
                                                        else
                                                        {
                                                            v3435 = false;
                                                        }

                                                        bool v3436;
                                                        if (v3435)
                                                        {
                                                            v3436 = ((((input.m_settings.m_routing.m_interrupts[v3400]) >> v3427) & 1u) != 0);
                                                        }
                                                        else
                                                        {
                                                            v3436 = false;
                                                        }

                                                        bool v3437;
                                                        if (v3436)
                                                        {
                                                            v3437 = loop_v3398[2];
                                                        }
                                                        else
                                                        {
                                                            v3437 = false;
                                                        }

                                                        bool v3439;
                                                        if (v3437)
                                                        {
                                                            const bool v3438 = !((((input.m_settings.m_routing.m_muted) >> 2) & 1u) != 0);
                                                            v3439 = v3438;
                                                        }
                                                        else
                                                        {
                                                            v3439 = false;
                                                        }

                                                        bool v3524;
                                                        if (v3439)
                                                        {
                                                            v3524 = true;
                                                        }
                                                        else
                                                        {
                                                            const size_t v3440 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                                                            const bool v3441 = (3 < v3399);
                                                            bool v3442;
                                                            if (v3441)
                                                            {
                                                                v3442 = true;
                                                            }
                                                            else
                                                            {
                                                                v3442 = false;
                                                            }

                                                            bool v3448;
                                                            if (v3442)
                                                            {
                                                                const bool v3443 = (v3440 == v3400);
                                                                bool v3444;
                                                                if (v3443)
                                                                {
                                                                    v3444 = true;
                                                                }
                                                                else
                                                                {
                                                                    v3444 = false;
                                                                }

                                                                const bool v3445 = !v3444;
                                                                bool v3447;
                                                                if (v3445)
                                                                {
                                                                    v3447 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v3446 = !input.m_settings.m_routing.m_unisonMaster[v3400].m_present;
                                                                    v3447 = v3446;
                                                                }

                                                                v3448 = v3447;
                                                            }
                                                            else
                                                            {
                                                                v3448 = false;
                                                            }

                                                            bool v3449;
                                                            if (v3448)
                                                            {
                                                                v3449 = ((((input.m_settings.m_routing.m_interrupts[v3400]) >> v3440) & 1u) != 0);
                                                            }
                                                            else
                                                            {
                                                                v3449 = false;
                                                            }

                                                            bool v3450;
                                                            if (v3449)
                                                            {
                                                                v3450 = loop_v3398[3];
                                                            }
                                                            else
                                                            {
                                                                v3450 = false;
                                                            }

                                                            bool v3452;
                                                            if (v3450)
                                                            {
                                                                const bool v3451 = !((((input.m_settings.m_routing.m_muted) >> 3) & 1u) != 0);
                                                                v3452 = v3451;
                                                            }
                                                            else
                                                            {
                                                                v3452 = false;
                                                            }

                                                            bool v3523;
                                                            if (v3452)
                                                            {
                                                                v3523 = true;
                                                            }
                                                            else
                                                            {
                                                                const size_t v3453 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                                                                const bool v3454 = (4 < v3399);
                                                                bool v3455;
                                                                if (v3454)
                                                                {
                                                                    v3455 = true;
                                                                }
                                                                else
                                                                {
                                                                    v3455 = false;
                                                                }

                                                                bool v3461;
                                                                if (v3455)
                                                                {
                                                                    const bool v3456 = (v3453 == v3400);
                                                                    bool v3457;
                                                                    if (v3456)
                                                                    {
                                                                        v3457 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3457 = false;
                                                                    }

                                                                    const bool v3458 = !v3457;
                                                                    bool v3460;
                                                                    if (v3458)
                                                                    {
                                                                        v3460 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        const bool v3459 = !input.m_settings.m_routing.m_unisonMaster[v3400].m_present;
                                                                        v3460 = v3459;
                                                                    }

                                                                    v3461 = v3460;
                                                                }
                                                                else
                                                                {
                                                                    v3461 = false;
                                                                }

                                                                bool v3462;
                                                                if (v3461)
                                                                {
                                                                    v3462 = ((((input.m_settings.m_routing.m_interrupts[v3400]) >> v3453) & 1u) != 0);
                                                                }
                                                                else
                                                                {
                                                                    v3462 = false;
                                                                }

                                                                bool v3463;
                                                                if (v3462)
                                                                {
                                                                    v3463 = loop_v3398[4];
                                                                }
                                                                else
                                                                {
                                                                    v3463 = false;
                                                                }

                                                                bool v3465;
                                                                if (v3463)
                                                                {
                                                                    const bool v3464 = !((((input.m_settings.m_routing.m_muted) >> 4) & 1u) != 0);
                                                                    v3465 = v3464;
                                                                }
                                                                else
                                                                {
                                                                    v3465 = false;
                                                                }

                                                                bool v3522;
                                                                if (v3465)
                                                                {
                                                                    v3522 = true;
                                                                }
                                                                else
                                                                {
                                                                    const size_t v3466 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                                                                    const bool v3467 = (5 < v3399);
                                                                    bool v3468;
                                                                    if (v3467)
                                                                    {
                                                                        v3468 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3468 = false;
                                                                    }

                                                                    bool v3474;
                                                                    if (v3468)
                                                                    {
                                                                        const bool v3469 = (v3466 == v3400);
                                                                        bool v3470;
                                                                        if (v3469)
                                                                        {
                                                                            v3470 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3470 = false;
                                                                        }

                                                                        const bool v3471 = !v3470;
                                                                        bool v3473;
                                                                        if (v3471)
                                                                        {
                                                                            v3473 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            const bool v3472 = !input.m_settings.m_routing.m_unisonMaster[v3400].m_present;
                                                                            v3473 = v3472;
                                                                        }

                                                                        v3474 = v3473;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3474 = false;
                                                                    }

                                                                    bool v3475;
                                                                    if (v3474)
                                                                    {
                                                                        v3475 = ((((input.m_settings.m_routing.m_interrupts[v3400]) >> v3466) & 1u) != 0);
                                                                    }
                                                                    else
                                                                    {
                                                                        v3475 = false;
                                                                    }

                                                                    bool v3476;
                                                                    if (v3475)
                                                                    {
                                                                        v3476 = loop_v3398[5];
                                                                    }
                                                                    else
                                                                    {
                                                                        v3476 = false;
                                                                    }

                                                                    bool v3478;
                                                                    if (v3476)
                                                                    {
                                                                        const bool v3477 = !((((input.m_settings.m_routing.m_muted) >> 5) & 1u) != 0);
                                                                        v3478 = v3477;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3478 = false;
                                                                    }

                                                                    bool v3521;
                                                                    if (v3478)
                                                                    {
                                                                        v3521 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v3479 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                                                                        const bool v3480 = (6 < v3399);
                                                                        bool v3481;
                                                                        if (v3480)
                                                                        {
                                                                            v3481 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3481 = false;
                                                                        }

                                                                        bool v3487;
                                                                        if (v3481)
                                                                        {
                                                                            const bool v3482 = (v3479 == v3400);
                                                                            bool v3483;
                                                                            if (v3482)
                                                                            {
                                                                                v3483 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3483 = false;
                                                                            }

                                                                            const bool v3484 = !v3483;
                                                                            bool v3486;
                                                                            if (v3484)
                                                                            {
                                                                                v3486 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                const bool v3485 = !input.m_settings.m_routing.m_unisonMaster[v3400].m_present;
                                                                                v3486 = v3485;
                                                                            }

                                                                            v3487 = v3486;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3487 = false;
                                                                        }

                                                                        bool v3488;
                                                                        if (v3487)
                                                                        {
                                                                            v3488 = ((((input.m_settings.m_routing.m_interrupts[v3400]) >> v3479) & 1u) != 0);
                                                                        }
                                                                        else
                                                                        {
                                                                            v3488 = false;
                                                                        }

                                                                        bool v3489;
                                                                        if (v3488)
                                                                        {
                                                                            v3489 = loop_v3398[6];
                                                                        }
                                                                        else
                                                                        {
                                                                            v3489 = false;
                                                                        }

                                                                        bool v3491;
                                                                        if (v3489)
                                                                        {
                                                                            const bool v3490 = !((((input.m_settings.m_routing.m_muted) >> 6) & 1u) != 0);
                                                                            v3491 = v3490;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3491 = false;
                                                                        }

                                                                        bool v3520;
                                                                        if (v3491)
                                                                        {
                                                                            v3520 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v3492 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                                                                            const bool v3493 = (7 < v3399);
                                                                            bool v3494;
                                                                            if (v3493)
                                                                            {
                                                                                v3494 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3494 = false;
                                                                            }

                                                                            bool v3500;
                                                                            if (v3494)
                                                                            {
                                                                                const bool v3495 = (v3492 == v3400);
                                                                                bool v3496;
                                                                                if (v3495)
                                                                                {
                                                                                    v3496 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3496 = false;
                                                                                }

                                                                                const bool v3497 = !v3496;
                                                                                bool v3499;
                                                                                if (v3497)
                                                                                {
                                                                                    v3499 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const bool v3498 = !input.m_settings.m_routing.m_unisonMaster[v3400].m_present;
                                                                                    v3499 = v3498;
                                                                                }

                                                                                v3500 = v3499;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3500 = false;
                                                                            }

                                                                            bool v3501;
                                                                            if (v3500)
                                                                            {
                                                                                v3501 = ((((input.m_settings.m_routing.m_interrupts[v3400]) >> v3492) & 1u) != 0);
                                                                            }
                                                                            else
                                                                            {
                                                                                v3501 = false;
                                                                            }

                                                                            bool v3502;
                                                                            if (v3501)
                                                                            {
                                                                                v3502 = loop_v3398[7];
                                                                            }
                                                                            else
                                                                            {
                                                                                v3502 = false;
                                                                            }

                                                                            bool v3504;
                                                                            if (v3502)
                                                                            {
                                                                                const bool v3503 = !((((input.m_settings.m_routing.m_muted) >> 7) & 1u) != 0);
                                                                                v3504 = v3503;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3504 = false;
                                                                            }

                                                                            bool v3519;
                                                                            if (v3504)
                                                                            {
                                                                                v3519 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                const size_t v3505 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                                                                                const bool v3506 = (8 < v3399);
                                                                                bool v3507;
                                                                                if (v3506)
                                                                                {
                                                                                    v3507 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3507 = false;
                                                                                }

                                                                                bool v3513;
                                                                                if (v3507)
                                                                                {
                                                                                    const bool v3508 = (v3505 == v3400);
                                                                                    bool v3509;
                                                                                    if (v3508)
                                                                                    {
                                                                                        v3509 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v3509 = false;
                                                                                    }

                                                                                    const bool v3510 = !v3509;
                                                                                    bool v3512;
                                                                                    if (v3510)
                                                                                    {
                                                                                        v3512 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const bool v3511 = !input.m_settings.m_routing.m_unisonMaster[v3400].m_present;
                                                                                        v3512 = v3511;
                                                                                    }

                                                                                    v3513 = v3512;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3513 = false;
                                                                                }

                                                                                bool v3514;
                                                                                if (v3513)
                                                                                {
                                                                                    v3514 = ((((input.m_settings.m_routing.m_interrupts[v3400]) >> v3505) & 1u) != 0);
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3514 = false;
                                                                                }

                                                                                bool v3515;
                                                                                if (v3514)
                                                                                {
                                                                                    v3515 = loop_v3398[8];
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3515 = false;
                                                                                }

                                                                                bool v3517;
                                                                                if (v3515)
                                                                                {
                                                                                    const bool v3516 = !((((input.m_settings.m_routing.m_muted) >> 8) & 1u) != 0);
                                                                                    v3517 = v3516;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3517 = false;
                                                                                }

                                                                                bool v3518;
                                                                                if (v3517)
                                                                                {
                                                                                    v3518 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3518 = false;
                                                                                }

                                                                                v3519 = v3518;
                                                                            }

                                                                            v3520 = v3519;
                                                                        }

                                                                        v3521 = v3520;
                                                                    }

                                                                    v3522 = v3521;
                                                                }

                                                                v3523 = v3522;
                                                            }

                                                            v3524 = v3523;
                                                        }

                                                        v3525 = v3524;
                                                    }

                                                    v3526 = v3525;
                                                }

                                                const size_t v3527 = (static_cast<size_t>(v3399) / static_cast<size_t>(3));
                                                const size_t v3528 = (static_cast<size_t>(v3399) / static_cast<size_t>(3));
                                                bool v3531;
                                                size_t v3532;
                                                if (input.m_settings.m_routing.m_unisonMaster[v3528].m_present)
                                                {
                                                    const size_t v3529 = (static_cast<size_t>(3) * static_cast<size_t>(v3528));
                                                    const size_t v3530 = (static_cast<size_t>(v3529) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3528].m_value));
                                                    v3531 = true;
                                                    v3532 = v3530;
                                                }
                                                else
                                                {
                                                    v3531 = false;
                                                    v3532 = size_t{};
                                                }

                                                size_t v3533;
                                                if (v3531)
                                                {
                                                    v3533 = v3532;
                                                }
                                                else
                                                {
                                                    v3533 = v3399;
                                                }

                                                bool v3534;
                                                if (((((input.m_settings.m_routing.m_onPitchChange) >> v3527) & 1u) != 0))
                                                {
                                                    v3534 = std::get<0>(v3329[v3533]);
                                                }
                                                else
                                                {
                                                    v3534 = false;
                                                }

                                                bool v3536;
                                                if (v3534)
                                                {
                                                    v3536 = true;
                                                }
                                                else
                                                {
                                                    bool v3535;
                                                    if (((((input.m_settings.m_routing.m_onSubTrigger) >> v3527) & 1u) != 0))
                                                    {
                                                        v3535 = std::get<1>(v3329[v3533]);
                                                    }
                                                    else
                                                    {
                                                        v3535 = false;
                                                    }

                                                    v3536 = v3535;
                                                }

                                                bool v3538;
                                                if (v3536)
                                                {
                                                    const bool v3537 = !v3526;
                                                    v3538 = v3537;
                                                }
                                                else
                                                {
                                                    v3538 = false;
                                                }

                                                loop_v3398[v3399] = v3538;
                                            }

                                            unsigned short v3539{};
                                            for (std::size_t v3540 = 0; v3540 < 9; ++v3540)
                                            {
                                                v3539 |= static_cast<unsigned short>(static_cast<unsigned long long>(loop_v3398[v3540]) << v3540);
                                            }

                                            const size_t v3541 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                                            bool v3544;
                                            size_t v3545;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3541].m_present)
                                            {
                                                const size_t v3542 = (static_cast<size_t>(3) * static_cast<size_t>(v3541));
                                                const size_t v3543 = (static_cast<size_t>(v3542) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3541].m_value));
                                                v3544 = true;
                                                v3545 = v3543;
                                            }
                                            else
                                            {
                                                v3544 = false;
                                                v3545 = size_t{};
                                            }

                                            size_t v3546;
                                            if (v3544)
                                            {
                                                v3546 = v3545;
                                            }
                                            else
                                            {
                                                v3546 = 0;
                                            }

                                            const size_t v3547 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                                            bool v3550;
                                            size_t v3551;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3547].m_present)
                                            {
                                                const size_t v3548 = (static_cast<size_t>(3) * static_cast<size_t>(v3547));
                                                const size_t v3549 = (static_cast<size_t>(v3548) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3547].m_value));
                                                v3550 = true;
                                                v3551 = v3549;
                                            }
                                            else
                                            {
                                                v3550 = false;
                                                v3551 = size_t{};
                                            }

                                            size_t v3552;
                                            if (v3550)
                                            {
                                                v3552 = v3551;
                                            }
                                            else
                                            {
                                                v3552 = 1;
                                            }

                                            const size_t v3553 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                                            bool v3556;
                                            size_t v3557;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3553].m_present)
                                            {
                                                const size_t v3554 = (static_cast<size_t>(3) * static_cast<size_t>(v3553));
                                                const size_t v3555 = (static_cast<size_t>(v3554) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3553].m_value));
                                                v3556 = true;
                                                v3557 = v3555;
                                            }
                                            else
                                            {
                                                v3556 = false;
                                                v3557 = size_t{};
                                            }

                                            size_t v3558;
                                            if (v3556)
                                            {
                                                v3558 = v3557;
                                            }
                                            else
                                            {
                                                v3558 = 2;
                                            }

                                            const size_t v3559 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                                            bool v3562;
                                            size_t v3563;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3559].m_present)
                                            {
                                                const size_t v3560 = (static_cast<size_t>(3) * static_cast<size_t>(v3559));
                                                const size_t v3561 = (static_cast<size_t>(v3560) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3559].m_value));
                                                v3562 = true;
                                                v3563 = v3561;
                                            }
                                            else
                                            {
                                                v3562 = false;
                                                v3563 = size_t{};
                                            }

                                            size_t v3564;
                                            if (v3562)
                                            {
                                                v3564 = v3563;
                                            }
                                            else
                                            {
                                                v3564 = 3;
                                            }

                                            const size_t v3565 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                                            bool v3568;
                                            size_t v3569;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3565].m_present)
                                            {
                                                const size_t v3566 = (static_cast<size_t>(3) * static_cast<size_t>(v3565));
                                                const size_t v3567 = (static_cast<size_t>(v3566) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3565].m_value));
                                                v3568 = true;
                                                v3569 = v3567;
                                            }
                                            else
                                            {
                                                v3568 = false;
                                                v3569 = size_t{};
                                            }

                                            size_t v3570;
                                            if (v3568)
                                            {
                                                v3570 = v3569;
                                            }
                                            else
                                            {
                                                v3570 = 4;
                                            }

                                            const size_t v3571 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                                            bool v3574;
                                            size_t v3575;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3571].m_present)
                                            {
                                                const size_t v3572 = (static_cast<size_t>(3) * static_cast<size_t>(v3571));
                                                const size_t v3573 = (static_cast<size_t>(v3572) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3571].m_value));
                                                v3574 = true;
                                                v3575 = v3573;
                                            }
                                            else
                                            {
                                                v3574 = false;
                                                v3575 = size_t{};
                                            }

                                            size_t v3576;
                                            if (v3574)
                                            {
                                                v3576 = v3575;
                                            }
                                            else
                                            {
                                                v3576 = 5;
                                            }

                                            const size_t v3577 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                                            bool v3580;
                                            size_t v3581;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3577].m_present)
                                            {
                                                const size_t v3578 = (static_cast<size_t>(3) * static_cast<size_t>(v3577));
                                                const size_t v3579 = (static_cast<size_t>(v3578) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3577].m_value));
                                                v3580 = true;
                                                v3581 = v3579;
                                            }
                                            else
                                            {
                                                v3580 = false;
                                                v3581 = size_t{};
                                            }

                                            size_t v3582;
                                            if (v3580)
                                            {
                                                v3582 = v3581;
                                            }
                                            else
                                            {
                                                v3582 = 6;
                                            }

                                            const size_t v3583 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                                            bool v3586;
                                            size_t v3587;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3583].m_present)
                                            {
                                                const size_t v3584 = (static_cast<size_t>(3) * static_cast<size_t>(v3583));
                                                const size_t v3585 = (static_cast<size_t>(v3584) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3583].m_value));
                                                v3586 = true;
                                                v3587 = v3585;
                                            }
                                            else
                                            {
                                                v3586 = false;
                                                v3587 = size_t{};
                                            }

                                            size_t v3588;
                                            if (v3586)
                                            {
                                                v3588 = v3587;
                                            }
                                            else
                                            {
                                                v3588 = 7;
                                            }

                                            const size_t v3589 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                                            bool v3592;
                                            size_t v3593;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3589].m_present)
                                            {
                                                const size_t v3590 = (static_cast<size_t>(3) * static_cast<size_t>(v3589));
                                                const size_t v3591 = (static_cast<size_t>(v3590) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3589].m_value));
                                                v3592 = true;
                                                v3593 = v3591;
                                            }
                                            else
                                            {
                                                v3592 = false;
                                                v3593 = size_t{};
                                            }

                                            size_t v3594;
                                            if (v3592)
                                            {
                                                v3594 = v3593;
                                            }
                                            else
                                            {
                                                v3594 = 8;
                                            }

                                            v3595 = true;
                                            v3596 = v3539;
                                            v3597 = true;
                                            v3598 = input.m_settings.m_routing.m_muted;
                                            v3599 = v3546;
                                            v3600 = v3552;
                                            v3601 = v3558;
                                            v3602 = v3564;
                                            v3603 = v3570;
                                            v3604 = v3576;
                                            v3605 = v3582;
                                            v3606 = v3588;
                                            v3607 = v3594;
                                        }
                                        else
                                        {
                                            v3595 = false;
                                            v3596 = static_cast<unsigned short>(0);
                                            v3597 = bool{};
                                            v3598 = static_cast<unsigned short>(0);
                                            v3599 = size_t{};
                                            v3600 = size_t{};
                                            v3601 = size_t{};
                                            v3602 = size_t{};
                                            v3603 = size_t{};
                                            v3604 = size_t{};
                                            v3605 = size_t{};
                                            v3606 = size_t{};
                                            v3607 = size_t{};
                                        }

                                        v3608 = v3595;
                                        v3609 = v3596;
                                        v3610 = v3597;
                                        v3611 = v3598;
                                        v3612 = v3599;
                                        v3613 = v3600;
                                        v3614 = v3601;
                                        v3615 = v3602;
                                        v3616 = v3603;
                                        v3617 = v3604;
                                        v3618 = v3605;
                                        v3619 = v3606;
                                        v3620 = v3607;
                                    }
                                    else
                                    {
                                        v3608 = false;
                                        v3609 = static_cast<unsigned short>(0);
                                        v3610 = bool{};
                                        v3611 = static_cast<unsigned short>(0);
                                        v3612 = size_t{};
                                        v3613 = size_t{};
                                        v3614 = size_t{};
                                        v3615 = size_t{};
                                        v3616 = size_t{};
                                        v3617 = size_t{};
                                        v3618 = size_t{};
                                        v3619 = size_t{};
                                        v3620 = size_t{};
                                    }

                                    v3621 = v3608;
                                    v3622 = v3609;
                                    v3623 = v3610;
                                    v3624 = v3611;
                                    v3625 = v3612;
                                    v3626 = v3613;
                                    v3627 = v3614;
                                    v3628 = v3615;
                                    v3629 = v3616;
                                    v3630 = v3617;
                                    v3631 = v3618;
                                    v3632 = v3619;
                                    v3633 = v3620;
                                }
                                else
                                {
                                    v3621 = false;
                                    v3622 = static_cast<unsigned short>(0);
                                    v3623 = bool{};
                                    v3624 = static_cast<unsigned short>(0);
                                    v3625 = size_t{};
                                    v3626 = size_t{};
                                    v3627 = size_t{};
                                    v3628 = size_t{};
                                    v3629 = size_t{};
                                    v3630 = size_t{};
                                    v3631 = size_t{};
                                    v3632 = size_t{};
                                    v3633 = size_t{};
                                }

                                v3634 = v3621;
                                v3635 = v3622;
                                v3636 = v3623;
                                v3637 = v3624;
                                v3638 = v3625;
                                v3639 = v3626;
                                v3640 = v3627;
                                v3641 = v3628;
                                v3642 = v3629;
                                v3643 = v3630;
                                v3644 = v3631;
                                v3645 = v3632;
                                v3646 = v3633;
                            }
                            else
                            {
                                v3634 = false;
                                v3635 = static_cast<unsigned short>(0);
                                v3636 = bool{};
                                v3637 = static_cast<unsigned short>(0);
                                v3638 = size_t{};
                                v3639 = size_t{};
                                v3640 = size_t{};
                                v3641 = size_t{};
                                v3642 = size_t{};
                                v3643 = size_t{};
                                v3644 = size_t{};
                                v3645 = size_t{};
                                v3646 = size_t{};
                            }

                            std::get<0>(v3320[v3321]) = v3634;
                            std::get<0>(std::get<1>(v3320[v3321])) = v3635;
                            std::get<1>(std::get<1>(v3320[v3321])) = v3636;
                            std::get<2>(std::get<1>(v3320[v3321])) = v3637;
                            std::get<3>(std::get<1>(v3320[v3321]))[0] = v3638;
                            std::get<3>(std::get<1>(v3320[v3321]))[1] = v3639;
                            std::get<3>(std::get<1>(v3320[v3321]))[2] = v3640;
                            std::get<3>(std::get<1>(v3320[v3321]))[3] = v3641;
                            std::get<3>(std::get<1>(v3320[v3321]))[4] = v3642;
                            std::get<3>(std::get<1>(v3320[v3321]))[5] = v3643;
                            std::get<3>(std::get<1>(v3320[v3321]))[6] = v3644;
                            std::get<3>(std::get<1>(v3320[v3321]))[7] = v3645;
                            std::get<3>(std::get<1>(v3320[v3321]))[8] = v3646;
                        }

                        std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>>, 9> v3647;
                        for (std::size_t v3648 = 0; v3648 < 9; ++v3648)
                        {
                            const size_t v3649 = (static_cast<size_t>(v3648) / static_cast<size_t>(3));
                            const size_t v3650 = (static_cast<size_t>(0) + static_cast<size_t>(v3649));
                            bool v3683;
                            std::uint8_t v3684;
                            std::uint8_t v3685;
                            std::uint8_t v3686;
                            std::uint8_t v3687;
                            std::uint8_t v3688;
                            std::uint8_t v3689;
                            size_t v3690;
                            size_t v3691;
                            std::int64_t v3692;
                            double v3693;
                            std::int64_t v3694;
                            size_t v3695;
                            if (std::get<0>(v3320[v3307[v3650]]))
                            {
                                bool v3651;
                                if (((((std::get<0>(std::get<1>(v3320[v3307[v3650]]))) >> v3648) & 1u) != 0))
                                {
                                    v3651 = std::get<1>(std::get<1>(v3320[v3307[v3650]]));
                                }
                                else
                                {
                                    v3651 = false;
                                }

                                bool v3653;
                                if (v3651)
                                {
                                    const bool v3652 = !((((std::get<2>(std::get<1>(v3320[v3307[v3650]]))) >> v3648) & 1u) != 0);
                                    v3653 = v3652;
                                }
                                else
                                {
                                    v3653 = false;
                                }

                                const bool v3654 = (v3653 == true);
                                bool v3670;
                                std::uint8_t v3671;
                                std::uint8_t v3672;
                                std::uint8_t v3673;
                                std::uint8_t v3674;
                                std::uint8_t v3675;
                                std::uint8_t v3676;
                                size_t v3677;
                                size_t v3678;
                                std::int64_t v3679;
                                double v3680;
                                std::int64_t v3681;
                                size_t v3682;
                                if (v3654)
                                {
                                    const size_t v3655 = (static_cast<size_t>(2) * static_cast<size_t>(v3650));
                                    const size_t v3656 = (static_cast<size_t>(v3655) + static_cast<size_t>(0));
                                    bool v3657;
                                    std::uint8_t v3658;
                                    std::uint8_t v3659;
                                    std::uint8_t v3660;
                                    std::uint8_t v3661;
                                    std::uint8_t v3662;
                                    std::uint8_t v3663;
                                    size_t v3664;
                                    size_t v3665;
                                    std::int64_t v3666;
                                    double v3667;
                                    std::int64_t v3668;
                                    size_t v3669;
                                    if (std::get<0>(v2957[v2944[v3656]]))
                                    {
                                        v3657 = true;
                                        v3658 = std::get<0>(std::get<0>(std::get<2>(std::get<1>(v2957[v2944[v3656]])[std::get<3>(std::get<1>(v3320[v3307[v3650]]))[v3648]])))[0];
                                        v3659 = std::get<0>(std::get<0>(std::get<2>(std::get<1>(v2957[v2944[v3656]])[std::get<3>(std::get<1>(v3320[v3307[v3650]]))[v3648]])))[1];
                                        v3660 = std::get<0>(std::get<0>(std::get<2>(std::get<1>(v2957[v2944[v3656]])[std::get<3>(std::get<1>(v3320[v3307[v3650]]))[v3648]])))[2];
                                        v3661 = std::get<1>(std::get<0>(std::get<2>(std::get<1>(v2957[v2944[v3656]])[std::get<3>(std::get<1>(v3320[v3307[v3650]]))[v3648]])))[0];
                                        v3662 = std::get<1>(std::get<0>(std::get<2>(std::get<1>(v2957[v2944[v3656]])[std::get<3>(std::get<1>(v3320[v3307[v3650]]))[v3648]])))[1];
                                        v3663 = std::get<1>(std::get<0>(std::get<2>(std::get<1>(v2957[v2944[v3656]])[std::get<3>(std::get<1>(v3320[v3307[v3650]]))[v3648]])))[2];
                                        v3664 = std::get<0>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2957[v2944[v3656]])[std::get<3>(std::get<1>(v3320[v3307[v3650]]))[v3648]]))));
                                        v3665 = std::get<1>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2957[v2944[v3656]])[std::get<3>(std::get<1>(v3320[v3307[v3650]]))[v3648]]))));
                                        v3666 = std::get<1>(std::get<1>(std::get<2>(std::get<1>(v2957[v2944[v3656]])[std::get<3>(std::get<1>(v3320[v3307[v3650]]))[v3648]])));
                                        v3667 = std::get<2>(std::get<1>(std::get<2>(std::get<1>(v2957[v2944[v3656]])[std::get<3>(std::get<1>(v3320[v3307[v3650]]))[v3648]])));
                                        v3668 = input.m_settings.m_octaveOffset[v3648];
                                        v3669 = std::get<3>(std::get<1>(v3320[v3307[v3650]]))[v3648];
                                    }
                                    else
                                    {
                                        v3657 = false;
                                        v3658 = std::uint8_t{};
                                        v3659 = std::uint8_t{};
                                        v3660 = std::uint8_t{};
                                        v3661 = std::uint8_t{};
                                        v3662 = std::uint8_t{};
                                        v3663 = std::uint8_t{};
                                        v3664 = size_t{};
                                        v3665 = size_t{};
                                        v3666 = std::int64_t{};
                                        v3667 = double{};
                                        v3668 = std::int64_t{};
                                        v3669 = size_t{};
                                    }

                                    v3670 = v3657;
                                    v3671 = v3658;
                                    v3672 = v3659;
                                    v3673 = v3660;
                                    v3674 = v3661;
                                    v3675 = v3662;
                                    v3676 = v3663;
                                    v3677 = v3664;
                                    v3678 = v3665;
                                    v3679 = v3666;
                                    v3680 = v3667;
                                    v3681 = v3668;
                                    v3682 = v3669;
                                }
                                else
                                {
                                    v3670 = false;
                                    v3671 = std::uint8_t{};
                                    v3672 = std::uint8_t{};
                                    v3673 = std::uint8_t{};
                                    v3674 = std::uint8_t{};
                                    v3675 = std::uint8_t{};
                                    v3676 = std::uint8_t{};
                                    v3677 = size_t{};
                                    v3678 = size_t{};
                                    v3679 = std::int64_t{};
                                    v3680 = double{};
                                    v3681 = std::int64_t{};
                                    v3682 = size_t{};
                                }

                                v3683 = v3670;
                                v3684 = v3671;
                                v3685 = v3672;
                                v3686 = v3673;
                                v3687 = v3674;
                                v3688 = v3675;
                                v3689 = v3676;
                                v3690 = v3677;
                                v3691 = v3678;
                                v3692 = v3679;
                                v3693 = v3680;
                                v3694 = v3681;
                                v3695 = v3682;
                            }
                            else
                            {
                                v3683 = false;
                                v3684 = std::uint8_t{};
                                v3685 = std::uint8_t{};
                                v3686 = std::uint8_t{};
                                v3687 = std::uint8_t{};
                                v3688 = std::uint8_t{};
                                v3689 = std::uint8_t{};
                                v3690 = size_t{};
                                v3691 = size_t{};
                                v3692 = std::int64_t{};
                                v3693 = double{};
                                v3694 = std::int64_t{};
                                v3695 = size_t{};
                            }

                            std::get<0>(v3647[v3648]) = v3683;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3647[v3648]))))[0] = v3684;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3647[v3648]))))[1] = v3685;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3647[v3648]))))[2] = v3686;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3647[v3648]))))[0] = v3687;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3647[v3648]))))[1] = v3688;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3647[v3648]))))[2] = v3689;
                            std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3647[v3648]))))) = v3690;
                            std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3647[v3648]))))) = v3691;
                            std::get<1>(std::get<1>(std::get<0>(std::get<1>(v3647[v3648])))) = v3692;
                            std::get<2>(std::get<1>(std::get<0>(std::get<1>(v3647[v3648])))) = v3693;
                            std::get<1>(std::get<1>(v3647[v3648])) = v3694;
                            std::get<2>(std::get<1>(v3647[v3648])) = v3695;
                        }

                        std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3696;
                        for (std::size_t v3697 = 0; v3697 < 3; ++v3697)
                        {
                            const size_t v3698 = (static_cast<size_t>(3) + static_cast<size_t>(v3697));
                            bool v3713;
                            std::int64_t v3714;
                            unsigned short v3715;
                            bool v3716;
                            unsigned short v3717;
                            size_t v3718;
                            size_t v3719;
                            size_t v3720;
                            size_t v3721;
                            size_t v3722;
                            size_t v3723;
                            size_t v3724;
                            size_t v3725;
                            size_t v3726;
                            if (std::get<0>(v2917[v3698]))
                            {
                                bool v3699;
                                std::int64_t v3700;
                                unsigned short v3701;
                                bool v3702;
                                unsigned short v3703;
                                size_t v3704;
                                size_t v3705;
                                size_t v3706;
                                size_t v3707;
                                size_t v3708;
                                size_t v3709;
                                size_t v3710;
                                size_t v3711;
                                size_t v3712;
                                if (std::get<0>(v3320[v3307[v3698]]))
                                {
                                    v3699 = true;
                                    v3700 = std::get<1>(v2917[v3698]);
                                    v3701 = std::get<0>(std::get<1>(v3320[v3307[v3698]]));
                                    v3702 = std::get<1>(std::get<1>(v3320[v3307[v3698]]));
                                    v3703 = std::get<2>(std::get<1>(v3320[v3307[v3698]]));
                                    v3704 = std::get<3>(std::get<1>(v3320[v3307[v3698]]))[0];
                                    v3705 = std::get<3>(std::get<1>(v3320[v3307[v3698]]))[1];
                                    v3706 = std::get<3>(std::get<1>(v3320[v3307[v3698]]))[2];
                                    v3707 = std::get<3>(std::get<1>(v3320[v3307[v3698]]))[3];
                                    v3708 = std::get<3>(std::get<1>(v3320[v3307[v3698]]))[4];
                                    v3709 = std::get<3>(std::get<1>(v3320[v3307[v3698]]))[5];
                                    v3710 = std::get<3>(std::get<1>(v3320[v3307[v3698]]))[6];
                                    v3711 = std::get<3>(std::get<1>(v3320[v3307[v3698]]))[7];
                                    v3712 = std::get<3>(std::get<1>(v3320[v3307[v3698]]))[8];
                                }
                                else
                                {
                                    v3699 = false;
                                    v3700 = std::int64_t{};
                                    v3701 = static_cast<unsigned short>(0);
                                    v3702 = bool{};
                                    v3703 = static_cast<unsigned short>(0);
                                    v3704 = size_t{};
                                    v3705 = size_t{};
                                    v3706 = size_t{};
                                    v3707 = size_t{};
                                    v3708 = size_t{};
                                    v3709 = size_t{};
                                    v3710 = size_t{};
                                    v3711 = size_t{};
                                    v3712 = size_t{};
                                }

                                v3713 = v3699;
                                v3714 = v3700;
                                v3715 = v3701;
                                v3716 = v3702;
                                v3717 = v3703;
                                v3718 = v3704;
                                v3719 = v3705;
                                v3720 = v3706;
                                v3721 = v3707;
                                v3722 = v3708;
                                v3723 = v3709;
                                v3724 = v3710;
                                v3725 = v3711;
                                v3726 = v3712;
                            }
                            else
                            {
                                v3713 = false;
                                v3714 = std::int64_t{};
                                v3715 = static_cast<unsigned short>(0);
                                v3716 = bool{};
                                v3717 = static_cast<unsigned short>(0);
                                v3718 = size_t{};
                                v3719 = size_t{};
                                v3720 = size_t{};
                                v3721 = size_t{};
                                v3722 = size_t{};
                                v3723 = size_t{};
                                v3724 = size_t{};
                                v3725 = size_t{};
                                v3726 = size_t{};
                            }

                            std::get<0>(v3696[v3697]) = v3713;
                            std::get<0>(std::get<1>(v3696[v3697])) = v3714;
                            std::get<0>(std::get<1>(std::get<1>(v3696[v3697]))) = v3715;
                            std::get<1>(std::get<1>(std::get<1>(v3696[v3697]))) = v3716;
                            std::get<2>(std::get<1>(std::get<1>(v3696[v3697]))) = v3717;
                            std::get<3>(std::get<1>(std::get<1>(v3696[v3697])))[0] = v3718;
                            std::get<3>(std::get<1>(std::get<1>(v3696[v3697])))[1] = v3719;
                            std::get<3>(std::get<1>(std::get<1>(v3696[v3697])))[2] = v3720;
                            std::get<3>(std::get<1>(std::get<1>(v3696[v3697])))[3] = v3721;
                            std::get<3>(std::get<1>(std::get<1>(v3696[v3697])))[4] = v3722;
                            std::get<3>(std::get<1>(std::get<1>(v3696[v3697])))[5] = v3723;
                            std::get<3>(std::get<1>(std::get<1>(v3696[v3697])))[6] = v3724;
                            std::get<3>(std::get<1>(std::get<1>(v3696[v3697])))[7] = v3725;
                            std::get<3>(std::get<1>(std::get<1>(v3696[v3697])))[8] = v3726;
                        }

                        v3727 = v3647;
                        v3728 = v3696;
                    }

                    v3729 = v3727;
                    v3730 = v3728;
                }
                else
                {
                    v3729 = v1909;
                    v3730 = v1911;
                }

                v3731 = v3729;
                v3732 = v3730;
            }
            else
            {
                v3731 = v1909;
                v3732 = v1911;
            }

            std::array<std::tuple<bool, std::tuple<double, double>>, 9> v3733;
            for (std::size_t v3734 = 0; v3734 < 9; ++v3734)
            {
                const size_t v3735 = (static_cast<size_t>(v3734) / static_cast<size_t>(3));
                const bool v3736 = !input.m_sample.m_clockRunning;
                const bool v3737 = (v3736 == true);
                bool v3777;
                double v3778;
                double v3779;
                if (v3737)
                {
                    v3777 = false;
                    v3778 = double{};
                    v3779 = double{};
                }
                else
                {
                    bool v3774;
                    double v3775;
                    double v3776;
                    if (std::get<0>(v3732[v3735]))
                    {
                        bool v3738;
                        if (((((std::get<0>(std::get<1>(std::get<1>(v3732[v3735])))) >> v3734) & 1u) != 0))
                        {
                            v3738 = std::get<1>(std::get<1>(std::get<1>(v3732[v3735])));
                        }
                        else
                        {
                            v3738 = false;
                        }

                        bool v3740;
                        if (v3738)
                        {
                            const bool v3739 = !((((std::get<2>(std::get<1>(std::get<1>(v3732[v3735])))) >> v3734) & 1u) != 0);
                            v3740 = v3739;
                        }
                        else
                        {
                            v3740 = false;
                        }

                        const bool v3741 = (v3740 == true);
                        bool v3751;
                        double v3752;
                        double v3753;
                        if (v3741)
                        {
                            const double v3742 = static_cast<double>(std::get<0>(std::get<1>(v3732[v3735])));
                            const double v3743 = static_cast<double>(input.m_change.m_time.m_period[5]);
                            const double v3744 = (v3742 / v3743);
                            const std::int64_t v3745 = static_cast<std::int64_t>(v1844[v3735]);
                            const double v3746 = static_cast<double>(v3745);
                            const double v3747 = static_cast<double>(input.m_change.m_time.m_period[5]);
                            const double v3748 = (v3746 / v3747);
                            const double v3749 = (v3748 / 0x10000000000000p-51);
                            const double v3750 = (v3744 + v3749);
                            v3751 = true;
                            v3752 = v3744;
                            v3753 = v3750;
                        }
                        else
                        {
                            v3751 = false;
                            v3752 = double{};
                            v3753 = double{};
                        }

                        v3774 = v3751;
                        v3775 = v3752;
                        v3776 = v3753;
                    }
                    else
                    {
                        bool v3754;
                        if (v1908)
                        {
                            v3754 = std::get<0>(v3731[v3734]);
                        }
                        else
                        {
                            v3754 = false;
                        }

                        const bool v3755 = (v3754 == true);
                        bool v3771;
                        double v3772;
                        double v3773;
                        if (v3755)
                        {
                            bool v3765;
                            double v3766;
                            double v3767;
                            if (std::get<0>(v1876[v3735]))
                            {
                                const double v3756 = static_cast<double>(std::get<0>(std::get<1>(v1876[v3735])));
                                const double v3757 = static_cast<double>(input.m_change.m_time.m_period[5]);
                                const double v3758 = (v3756 / v3757);
                                const std::int64_t v3759 = static_cast<std::int64_t>(v1844[v3735]);
                                const double v3760 = static_cast<double>(v3759);
                                const double v3761 = static_cast<double>(input.m_change.m_time.m_period[5]);
                                const double v3762 = (v3760 / v3761);
                                const double v3763 = (v3762 / 0x10000000000000p-51);
                                const double v3764 = (v3758 + v3763);
                                v3765 = true;
                                v3766 = v3758;
                                v3767 = v3764;
                            }
                            else
                            {
                                v3765 = false;
                                v3766 = double{};
                                v3767 = double{};
                            }

                            v3771 = v3765;
                            v3772 = v3766;
                            v3773 = v3767;
                        }
                        else
                        {
                            const bool v3768 = state.m_gateBounds[v3734].m_present;
                            const double v3769 = state.m_gateBounds[v3734].m_value.m_start;
                            const double v3770 = state.m_gateBounds[v3734].m_value.m_endExclusive;
                            v3771 = v3768;
                            v3772 = v3769;
                            v3773 = v3770;
                        }

                        v3774 = v3771;
                        v3775 = v3772;
                        v3776 = v3773;
                    }

                    v3777 = v3774;
                    v3778 = v3775;
                    v3779 = v3776;
                }

                std::get<0>(v3733[v3734]) = v3777;
                std::get<0>(std::get<1>(v3733[v3734])) = v3778;
                std::get<1>(std::get<1>(v3733[v3734])) = v3779;
            }

            std::array<std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>, 9> v3780;
            for (std::size_t v3781 = 0; v3781 < 9; ++v3781)
            {
                std::uint8_t v3794;
                std::uint8_t v3795;
                std::uint8_t v3796;
                std::uint8_t v3797;
                std::uint8_t v3798;
                std::uint8_t v3799;
                size_t v3800;
                size_t v3801;
                std::int64_t v3802;
                double v3803;
                std::int64_t v3804;
                size_t v3805;
                if (std::get<0>(v3731[v3781]))
                {
                    v3794 = std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3731[v3781]))))[0];
                    v3795 = std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3731[v3781]))))[1];
                    v3796 = std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3731[v3781]))))[2];
                    v3797 = std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3731[v3781]))))[0];
                    v3798 = std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3731[v3781]))))[1];
                    v3799 = std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3731[v3781]))))[2];
                    v3800 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3731[v3781])))));
                    v3801 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3731[v3781])))));
                    v3802 = std::get<1>(std::get<1>(std::get<0>(std::get<1>(v3731[v3781]))));
                    v3803 = std::get<2>(std::get<1>(std::get<0>(std::get<1>(v3731[v3781]))));
                    v3804 = std::get<1>(std::get<1>(v3731[v3781]));
                    v3805 = std::get<2>(std::get<1>(v3731[v3781]));
                }
                else
                {
                    const std::uint8_t v3782 = state.m_heldNote[v3781].m_pitch.m_selectedSection.m_high[0];
                    const std::uint8_t v3783 = state.m_heldNote[v3781].m_pitch.m_selectedSection.m_high[1];
                    const std::uint8_t v3784 = state.m_heldNote[v3781].m_pitch.m_selectedSection.m_high[2];
                    const std::uint8_t v3785 = state.m_heldNote[v3781].m_pitch.m_selectedSection.m_total[0];
                    const std::uint8_t v3786 = state.m_heldNote[v3781].m_pitch.m_selectedSection.m_total[1];
                    const std::uint8_t v3787 = state.m_heldNote[v3781].m_pitch.m_selectedSection.m_total[2];
                    const size_t v3788 = state.m_heldNote[v3781].m_pitch.m_value.m_fraction.m_numerator;
                    const size_t v3789 = state.m_heldNote[v3781].m_pitch.m_value.m_fraction.m_denominator;
                    const std::int64_t v3790 = state.m_heldNote[v3781].m_pitch.m_value.m_octave;
                    const double v3791 = state.m_heldNote[v3781].m_pitch.m_value.m_fractionOctaves;
                    const std::int64_t v3792 = state.m_heldNote[v3781].m_octave;
                    const size_t v3793 = state.m_heldNote[v3781].m_sourceVoice;
                    v3794 = v3782;
                    v3795 = v3783;
                    v3796 = v3784;
                    v3797 = v3785;
                    v3798 = v3786;
                    v3799 = v3787;
                    v3800 = v3788;
                    v3801 = v3789;
                    v3802 = v3790;
                    v3803 = v3791;
                    v3804 = v3792;
                    v3805 = v3793;
                }

                std::get<0>(std::get<0>(std::get<0>(v3780[v3781])))[0] = v3794;
                std::get<0>(std::get<0>(std::get<0>(v3780[v3781])))[1] = v3795;
                std::get<0>(std::get<0>(std::get<0>(v3780[v3781])))[2] = v3796;
                std::get<1>(std::get<0>(std::get<0>(v3780[v3781])))[0] = v3797;
                std::get<1>(std::get<0>(std::get<0>(v3780[v3781])))[1] = v3798;
                std::get<1>(std::get<0>(std::get<0>(v3780[v3781])))[2] = v3799;
                std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3780[v3781])))) = v3800;
                std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3780[v3781])))) = v3801;
                std::get<1>(std::get<1>(std::get<0>(v3780[v3781]))) = v3802;
                std::get<2>(std::get<1>(std::get<0>(v3780[v3781]))) = v3803;
                std::get<1>(v3780[v3781]) = v3804;
                std::get<2>(v3780[v3781]) = v3805;
            }

            const std::uint8_t v3806 = std::get<0>(std::get<0>(std::get<0>(v3780[0])))[0];
            const std::uint8_t v3807 = std::get<0>(std::get<0>(std::get<0>(v3780[0])))[1];
            const std::uint8_t v3808 = std::get<0>(std::get<0>(std::get<0>(v3780[0])))[2];
            const std::uint8_t v3809 = std::get<1>(std::get<0>(std::get<0>(v3780[0])))[0];
            const std::uint8_t v3810 = std::get<1>(std::get<0>(std::get<0>(v3780[0])))[1];
            const std::uint8_t v3811 = std::get<1>(std::get<0>(std::get<0>(v3780[0])))[2];
            const size_t v3812 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3780[0]))));
            const size_t v3813 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3780[0]))));
            const std::int64_t v3814 = std::get<1>(std::get<1>(std::get<0>(v3780[0])));
            const double v3815 = std::get<2>(std::get<1>(std::get<0>(v3780[0])));
            const std::int64_t v3816 = std::get<1>(v3780[0]);
            const size_t v3817 = std::get<2>(v3780[0]);
            const std::uint8_t v3818 = std::get<0>(std::get<0>(std::get<0>(v3780[1])))[0];
            const std::uint8_t v3819 = std::get<0>(std::get<0>(std::get<0>(v3780[1])))[1];
            const std::uint8_t v3820 = std::get<0>(std::get<0>(std::get<0>(v3780[1])))[2];
            const std::uint8_t v3821 = std::get<1>(std::get<0>(std::get<0>(v3780[1])))[0];
            const std::uint8_t v3822 = std::get<1>(std::get<0>(std::get<0>(v3780[1])))[1];
            const std::uint8_t v3823 = std::get<1>(std::get<0>(std::get<0>(v3780[1])))[2];
            const size_t v3824 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3780[1]))));
            const size_t v3825 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3780[1]))));
            const std::int64_t v3826 = std::get<1>(std::get<1>(std::get<0>(v3780[1])));
            const double v3827 = std::get<2>(std::get<1>(std::get<0>(v3780[1])));
            const std::int64_t v3828 = std::get<1>(v3780[1]);
            const size_t v3829 = std::get<2>(v3780[1]);
            const std::uint8_t v3830 = std::get<0>(std::get<0>(std::get<0>(v3780[2])))[0];
            const std::uint8_t v3831 = std::get<0>(std::get<0>(std::get<0>(v3780[2])))[1];
            const std::uint8_t v3832 = std::get<0>(std::get<0>(std::get<0>(v3780[2])))[2];
            const std::uint8_t v3833 = std::get<1>(std::get<0>(std::get<0>(v3780[2])))[0];
            const std::uint8_t v3834 = std::get<1>(std::get<0>(std::get<0>(v3780[2])))[1];
            const std::uint8_t v3835 = std::get<1>(std::get<0>(std::get<0>(v3780[2])))[2];
            const size_t v3836 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3780[2]))));
            const size_t v3837 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3780[2]))));
            const std::int64_t v3838 = std::get<1>(std::get<1>(std::get<0>(v3780[2])));
            const double v3839 = std::get<2>(std::get<1>(std::get<0>(v3780[2])));
            const std::int64_t v3840 = std::get<1>(v3780[2]);
            const size_t v3841 = std::get<2>(v3780[2]);
            const std::uint8_t v3842 = std::get<0>(std::get<0>(std::get<0>(v3780[3])))[0];
            const std::uint8_t v3843 = std::get<0>(std::get<0>(std::get<0>(v3780[3])))[1];
            const std::uint8_t v3844 = std::get<0>(std::get<0>(std::get<0>(v3780[3])))[2];
            const std::uint8_t v3845 = std::get<1>(std::get<0>(std::get<0>(v3780[3])))[0];
            const std::uint8_t v3846 = std::get<1>(std::get<0>(std::get<0>(v3780[3])))[1];
            const std::uint8_t v3847 = std::get<1>(std::get<0>(std::get<0>(v3780[3])))[2];
            const size_t v3848 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3780[3]))));
            const size_t v3849 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3780[3]))));
            const std::int64_t v3850 = std::get<1>(std::get<1>(std::get<0>(v3780[3])));
            const double v3851 = std::get<2>(std::get<1>(std::get<0>(v3780[3])));
            const std::int64_t v3852 = std::get<1>(v3780[3]);
            const size_t v3853 = std::get<2>(v3780[3]);
            const std::uint8_t v3854 = std::get<0>(std::get<0>(std::get<0>(v3780[4])))[0];
            const std::uint8_t v3855 = std::get<0>(std::get<0>(std::get<0>(v3780[4])))[1];
            const std::uint8_t v3856 = std::get<0>(std::get<0>(std::get<0>(v3780[4])))[2];
            const std::uint8_t v3857 = std::get<1>(std::get<0>(std::get<0>(v3780[4])))[0];
            const std::uint8_t v3858 = std::get<1>(std::get<0>(std::get<0>(v3780[4])))[1];
            const std::uint8_t v3859 = std::get<1>(std::get<0>(std::get<0>(v3780[4])))[2];
            const size_t v3860 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3780[4]))));
            const size_t v3861 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3780[4]))));
            const std::int64_t v3862 = std::get<1>(std::get<1>(std::get<0>(v3780[4])));
            const double v3863 = std::get<2>(std::get<1>(std::get<0>(v3780[4])));
            const std::int64_t v3864 = std::get<1>(v3780[4]);
            const size_t v3865 = std::get<2>(v3780[4]);
            const std::uint8_t v3866 = std::get<0>(std::get<0>(std::get<0>(v3780[5])))[0];
            const std::uint8_t v3867 = std::get<0>(std::get<0>(std::get<0>(v3780[5])))[1];
            const std::uint8_t v3868 = std::get<0>(std::get<0>(std::get<0>(v3780[5])))[2];
            const std::uint8_t v3869 = std::get<1>(std::get<0>(std::get<0>(v3780[5])))[0];
            const std::uint8_t v3870 = std::get<1>(std::get<0>(std::get<0>(v3780[5])))[1];
            const std::uint8_t v3871 = std::get<1>(std::get<0>(std::get<0>(v3780[5])))[2];
            const size_t v3872 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3780[5]))));
            const size_t v3873 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3780[5]))));
            const std::int64_t v3874 = std::get<1>(std::get<1>(std::get<0>(v3780[5])));
            const double v3875 = std::get<2>(std::get<1>(std::get<0>(v3780[5])));
            const std::int64_t v3876 = std::get<1>(v3780[5]);
            const size_t v3877 = std::get<2>(v3780[5]);
            const std::uint8_t v3878 = std::get<0>(std::get<0>(std::get<0>(v3780[6])))[0];
            const std::uint8_t v3879 = std::get<0>(std::get<0>(std::get<0>(v3780[6])))[1];
            const std::uint8_t v3880 = std::get<0>(std::get<0>(std::get<0>(v3780[6])))[2];
            const std::uint8_t v3881 = std::get<1>(std::get<0>(std::get<0>(v3780[6])))[0];
            const std::uint8_t v3882 = std::get<1>(std::get<0>(std::get<0>(v3780[6])))[1];
            const std::uint8_t v3883 = std::get<1>(std::get<0>(std::get<0>(v3780[6])))[2];
            const size_t v3884 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3780[6]))));
            const size_t v3885 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3780[6]))));
            const std::int64_t v3886 = std::get<1>(std::get<1>(std::get<0>(v3780[6])));
            const double v3887 = std::get<2>(std::get<1>(std::get<0>(v3780[6])));
            const std::int64_t v3888 = std::get<1>(v3780[6]);
            const size_t v3889 = std::get<2>(v3780[6]);
            const std::uint8_t v3890 = std::get<0>(std::get<0>(std::get<0>(v3780[7])))[0];
            const std::uint8_t v3891 = std::get<0>(std::get<0>(std::get<0>(v3780[7])))[1];
            const std::uint8_t v3892 = std::get<0>(std::get<0>(std::get<0>(v3780[7])))[2];
            const std::uint8_t v3893 = std::get<1>(std::get<0>(std::get<0>(v3780[7])))[0];
            const std::uint8_t v3894 = std::get<1>(std::get<0>(std::get<0>(v3780[7])))[1];
            const std::uint8_t v3895 = std::get<1>(std::get<0>(std::get<0>(v3780[7])))[2];
            const size_t v3896 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3780[7]))));
            const size_t v3897 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3780[7]))));
            const std::int64_t v3898 = std::get<1>(std::get<1>(std::get<0>(v3780[7])));
            const double v3899 = std::get<2>(std::get<1>(std::get<0>(v3780[7])));
            const std::int64_t v3900 = std::get<1>(v3780[7]);
            const size_t v3901 = std::get<2>(v3780[7]);
            const std::uint8_t v3902 = std::get<0>(std::get<0>(std::get<0>(v3780[8])))[0];
            const std::uint8_t v3903 = std::get<0>(std::get<0>(std::get<0>(v3780[8])))[1];
            const std::uint8_t v3904 = std::get<0>(std::get<0>(std::get<0>(v3780[8])))[2];
            const std::uint8_t v3905 = std::get<1>(std::get<0>(std::get<0>(v3780[8])))[0];
            const std::uint8_t v3906 = std::get<1>(std::get<0>(std::get<0>(v3780[8])))[1];
            const std::uint8_t v3907 = std::get<1>(std::get<0>(std::get<0>(v3780[8])))[2];
            const size_t v3908 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3780[8]))));
            const size_t v3909 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3780[8]))));
            const std::int64_t v3910 = std::get<1>(std::get<1>(std::get<0>(v3780[8])));
            const double v3911 = std::get<2>(std::get<1>(std::get<0>(v3780[8])));
            const std::int64_t v3912 = std::get<1>(v3780[8]);
            const size_t v3913 = std::get<2>(v3780[8]);
            const bool v3914 = std::get<0>(v3733[0]);
            const double v3915 = std::get<0>(std::get<1>(v3733[0]));
            const double v3916 = std::get<1>(std::get<1>(v3733[0]));
            const bool v3917 = std::get<0>(v3733[1]);
            const double v3918 = std::get<0>(std::get<1>(v3733[1]));
            const double v3919 = std::get<1>(std::get<1>(v3733[1]));
            const bool v3920 = std::get<0>(v3733[2]);
            const double v3921 = std::get<0>(std::get<1>(v3733[2]));
            const double v3922 = std::get<1>(std::get<1>(v3733[2]));
            const bool v3923 = std::get<0>(v3733[3]);
            const double v3924 = std::get<0>(std::get<1>(v3733[3]));
            const double v3925 = std::get<1>(std::get<1>(v3733[3]));
            const bool v3926 = std::get<0>(v3733[4]);
            const double v3927 = std::get<0>(std::get<1>(v3733[4]));
            const double v3928 = std::get<1>(std::get<1>(v3733[4]));
            const bool v3929 = std::get<0>(v3733[5]);
            const double v3930 = std::get<0>(std::get<1>(v3733[5]));
            const double v3931 = std::get<1>(std::get<1>(v3733[5]));
            const bool v3932 = std::get<0>(v3733[6]);
            const double v3933 = std::get<0>(std::get<1>(v3733[6]));
            const double v3934 = std::get<1>(std::get<1>(v3733[6]));
            const bool v3935 = std::get<0>(v3733[7]);
            const double v3936 = std::get<0>(std::get<1>(v3733[7]));
            const double v3937 = std::get<1>(std::get<1>(v3733[7]));
            const bool v3938 = std::get<0>(v3733[8]);
            const double v3939 = std::get<0>(std::get<1>(v3733[8]));
            const double v3940 = std::get<1>(std::get<1>(v3733[8]));
            state.m_heldNote[0].m_pitch.m_selectedSection.m_high[0] = v3806;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_high[1] = v3807;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_high[2] = v3808;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_total[0] = v3809;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_total[1] = v3810;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_total[2] = v3811;
            state.m_heldNote[0].m_pitch.m_value.m_fraction.m_numerator = v3812;
            state.m_heldNote[0].m_pitch.m_value.m_fraction.m_denominator = v3813;
            state.m_heldNote[0].m_pitch.m_value.m_octave = v3814;
            state.m_heldNote[0].m_pitch.m_value.m_fractionOctaves = v3815;
            state.m_heldNote[0].m_octave = v3816;
            state.m_heldNote[0].m_sourceVoice = v3817;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_high[0] = v3818;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_high[1] = v3819;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_high[2] = v3820;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_total[0] = v3821;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_total[1] = v3822;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_total[2] = v3823;
            state.m_heldNote[1].m_pitch.m_value.m_fraction.m_numerator = v3824;
            state.m_heldNote[1].m_pitch.m_value.m_fraction.m_denominator = v3825;
            state.m_heldNote[1].m_pitch.m_value.m_octave = v3826;
            state.m_heldNote[1].m_pitch.m_value.m_fractionOctaves = v3827;
            state.m_heldNote[1].m_octave = v3828;
            state.m_heldNote[1].m_sourceVoice = v3829;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_high[0] = v3830;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_high[1] = v3831;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_high[2] = v3832;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_total[0] = v3833;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_total[1] = v3834;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_total[2] = v3835;
            state.m_heldNote[2].m_pitch.m_value.m_fraction.m_numerator = v3836;
            state.m_heldNote[2].m_pitch.m_value.m_fraction.m_denominator = v3837;
            state.m_heldNote[2].m_pitch.m_value.m_octave = v3838;
            state.m_heldNote[2].m_pitch.m_value.m_fractionOctaves = v3839;
            state.m_heldNote[2].m_octave = v3840;
            state.m_heldNote[2].m_sourceVoice = v3841;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_high[0] = v3842;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_high[1] = v3843;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_high[2] = v3844;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_total[0] = v3845;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_total[1] = v3846;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_total[2] = v3847;
            state.m_heldNote[3].m_pitch.m_value.m_fraction.m_numerator = v3848;
            state.m_heldNote[3].m_pitch.m_value.m_fraction.m_denominator = v3849;
            state.m_heldNote[3].m_pitch.m_value.m_octave = v3850;
            state.m_heldNote[3].m_pitch.m_value.m_fractionOctaves = v3851;
            state.m_heldNote[3].m_octave = v3852;
            state.m_heldNote[3].m_sourceVoice = v3853;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_high[0] = v3854;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_high[1] = v3855;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_high[2] = v3856;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_total[0] = v3857;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_total[1] = v3858;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_total[2] = v3859;
            state.m_heldNote[4].m_pitch.m_value.m_fraction.m_numerator = v3860;
            state.m_heldNote[4].m_pitch.m_value.m_fraction.m_denominator = v3861;
            state.m_heldNote[4].m_pitch.m_value.m_octave = v3862;
            state.m_heldNote[4].m_pitch.m_value.m_fractionOctaves = v3863;
            state.m_heldNote[4].m_octave = v3864;
            state.m_heldNote[4].m_sourceVoice = v3865;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_high[0] = v3866;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_high[1] = v3867;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_high[2] = v3868;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_total[0] = v3869;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_total[1] = v3870;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_total[2] = v3871;
            state.m_heldNote[5].m_pitch.m_value.m_fraction.m_numerator = v3872;
            state.m_heldNote[5].m_pitch.m_value.m_fraction.m_denominator = v3873;
            state.m_heldNote[5].m_pitch.m_value.m_octave = v3874;
            state.m_heldNote[5].m_pitch.m_value.m_fractionOctaves = v3875;
            state.m_heldNote[5].m_octave = v3876;
            state.m_heldNote[5].m_sourceVoice = v3877;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_high[0] = v3878;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_high[1] = v3879;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_high[2] = v3880;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_total[0] = v3881;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_total[1] = v3882;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_total[2] = v3883;
            state.m_heldNote[6].m_pitch.m_value.m_fraction.m_numerator = v3884;
            state.m_heldNote[6].m_pitch.m_value.m_fraction.m_denominator = v3885;
            state.m_heldNote[6].m_pitch.m_value.m_octave = v3886;
            state.m_heldNote[6].m_pitch.m_value.m_fractionOctaves = v3887;
            state.m_heldNote[6].m_octave = v3888;
            state.m_heldNote[6].m_sourceVoice = v3889;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_high[0] = v3890;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_high[1] = v3891;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_high[2] = v3892;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_total[0] = v3893;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_total[1] = v3894;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_total[2] = v3895;
            state.m_heldNote[7].m_pitch.m_value.m_fraction.m_numerator = v3896;
            state.m_heldNote[7].m_pitch.m_value.m_fraction.m_denominator = v3897;
            state.m_heldNote[7].m_pitch.m_value.m_octave = v3898;
            state.m_heldNote[7].m_pitch.m_value.m_fractionOctaves = v3899;
            state.m_heldNote[7].m_octave = v3900;
            state.m_heldNote[7].m_sourceVoice = v3901;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_high[0] = v3902;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_high[1] = v3903;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_high[2] = v3904;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_total[0] = v3905;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_total[1] = v3906;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_total[2] = v3907;
            state.m_heldNote[8].m_pitch.m_value.m_fraction.m_numerator = v3908;
            state.m_heldNote[8].m_pitch.m_value.m_fraction.m_denominator = v3909;
            state.m_heldNote[8].m_pitch.m_value.m_octave = v3910;
            state.m_heldNote[8].m_pitch.m_value.m_fractionOctaves = v3911;
            state.m_heldNote[8].m_octave = v3912;
            state.m_heldNote[8].m_sourceVoice = v3913;
            state.m_gateBounds[0].m_present = v3914;
            state.m_gateBounds[0].m_value.m_start = v3915;
            state.m_gateBounds[0].m_value.m_endExclusive = v3916;
            state.m_gateBounds[1].m_present = v3917;
            state.m_gateBounds[1].m_value.m_start = v3918;
            state.m_gateBounds[1].m_value.m_endExclusive = v3919;
            state.m_gateBounds[2].m_present = v3920;
            state.m_gateBounds[2].m_value.m_start = v3921;
            state.m_gateBounds[2].m_value.m_endExclusive = v3922;
            state.m_gateBounds[3].m_present = v3923;
            state.m_gateBounds[3].m_value.m_start = v3924;
            state.m_gateBounds[3].m_value.m_endExclusive = v3925;
            state.m_gateBounds[4].m_present = v3926;
            state.m_gateBounds[4].m_value.m_start = v3927;
            state.m_gateBounds[4].m_value.m_endExclusive = v3928;
            state.m_gateBounds[5].m_present = v3929;
            state.m_gateBounds[5].m_value.m_start = v3930;
            state.m_gateBounds[5].m_value.m_endExclusive = v3931;
            state.m_gateBounds[6].m_present = v3932;
            state.m_gateBounds[6].m_value.m_start = v3933;
            state.m_gateBounds[6].m_value.m_endExclusive = v3934;
            state.m_gateBounds[7].m_present = v3935;
            state.m_gateBounds[7].m_value.m_start = v3936;
            state.m_gateBounds[7].m_value.m_endExclusive = v3937;
            state.m_gateBounds[8].m_present = v3938;
            state.m_gateBounds[8].m_value.m_start = v3939;
            state.m_gateBounds[8].m_value.m_endExclusive = v3940;
            [[maybe_unused]] unsigned char loop_v3941;
            loop_v3941 = static_cast<unsigned char>(0ULL);
            for (std::size_t v3942 = 0; v3942 < 6; ++v3942)
            {
                const std::int64_t v3943 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v3942]);
                const std::int64_t v3944 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v3943);
                bool v3945;
                size_t v3946;
                if (input.m_change.m_time.m_rhythm[v3942].m_reset.m_present)
                {
                    v3945 = true;
                    v3946 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v3942].m_reset.m_value];
                }
                else
                {
                    v3945 = false;
                    v3946 = size_t{};
                }

                size_t v3953;
                if (v3945)
                {
                    const size_t v3947 = (static_cast<size_t>(v3946) % static_cast<size_t>(input.m_change.m_time.m_period[v3942]));
                    const bool v3948 = (v3947 == 0);
                    bool v3949;
                    if (v3948)
                    {
                        v3949 = true;
                    }
                    else
                    {
                        v3949 = false;
                    }

                    const bool v3950 = (v3949 == true);
                    size_t v3952;
                    if (v3950)
                    {
                        const size_t v3951 = (static_cast<size_t>(v3946) / static_cast<size_t>(input.m_change.m_time.m_period[v3942]));
                        v3952 = v3951;
                    }
                    else
                    {
                        v3952 = 0;
                    }

                    v3953 = v3952;
                }
                else
                {
                    v3953 = 0;
                }

                const bool v3954 = (0 < v3953);
                std::int64_t v3957;
                if (v3954)
                {
                    const std::int64_t v3955 = static_cast<std::int64_t>(v3953);
                    const std::int64_t v3956 = CodegenInteger::FloorMod(v3944, v3955);
                    v3957 = v3956;
                }
                else
                {
                    v3957 = v3944;
                }

                const std::int64_t v3958 = static_cast<std::int64_t>(input.m_change.m_time.m_rhythm[v3942].m_gates.m_size);
                const std::int64_t v3959 = CodegenInteger::FloorMod(v3957, v3958);
                const size_t v3960 = static_cast<size_t>(v3959);
                const bool v3961 = (((((input.m_change.m_time.m_rhythm[v3942].m_gates.m_gate) >> v3960) & 1u) != 0) == true);
                unsigned char v3964;
                if (v3961)
                {
                    const unsigned char v3962 = static_cast<unsigned char>((v3942 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v3942 : 0ULL) & 63ULL);
                    const unsigned char v3963 = (loop_v3941 | v3962);
                    v3964 = v3963;
                }
                else
                {
                    v3964 = loop_v3941;
                }

                loop_v3941 = v3964;
            }

            unsigned char v3965{};
            for (std::size_t v3966 = 0; v3966 < 3; ++v3966)
            {
                bool v3969;
                if (v1908)
                {
                    const size_t v3967 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v3968 = (static_cast<size_t>(v3967) + static_cast<size_t>(v3966));
                    v3969 = std::get<0>(v3731[v3968]);
                }
                else
                {
                    v3969 = false;
                }

                v3965 |= static_cast<unsigned char>(static_cast<unsigned long long>(v3969) << v3966);
            }

            unsigned char v3970{};
            for (std::size_t v3971 = 0; v3971 < 3; ++v3971)
            {
                v3970 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v3971);
            }

            bool v3974;
            if (v1908)
            {
                const size_t v3972 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                const size_t v3973 = (static_cast<size_t>(v3972) + static_cast<size_t>(0));
                v3974 = std::get<0>(v3731[v3973]);
            }
            else
            {
                v3974 = false;
            }

            bool v3983;
            if (v3974)
            {
                v3983 = true;
            }
            else
            {
                bool v3977;
                if (v1908)
                {
                    const size_t v3975 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v3976 = (static_cast<size_t>(v3975) + static_cast<size_t>(1));
                    v3977 = std::get<0>(v3731[v3976]);
                }
                else
                {
                    v3977 = false;
                }

                bool v3982;
                if (v3977)
                {
                    v3982 = true;
                }
                else
                {
                    bool v3980;
                    if (v1908)
                    {
                        const size_t v3978 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                        const size_t v3979 = (static_cast<size_t>(v3978) + static_cast<size_t>(2));
                        v3980 = std::get<0>(v3731[v3979]);
                    }
                    else
                    {
                        v3980 = false;
                    }

                    bool v3981;
                    if (v3980)
                    {
                        v3981 = true;
                    }
                    else
                    {
                        v3981 = false;
                    }

                    v3982 = v3981;
                }

                v3983 = v3982;
            }

            const bool v3984 = (v3983 == true);
            double v3989;
            if (v3984)
            {
                const std::int64_t v3985 = static_cast<std::int64_t>(v1844[0]);
                const double v3986 = static_cast<double>(v3985);
                const double v3987 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v3988 = (v3986 / v3987);
                v3989 = v3988;
            }
            else
            {
                v3989 = 1.0;
            }

            bool v3994;
            double v3995;
            if (std::get<0>(v1876[0]))
            {
                const double v3990 = static_cast<double>(std::get<0>(std::get<1>(v1876[0])));
                const double v3991 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v3992 = (v3990 / v3991);
                const double v3993 = (input.m_sample.m_modulatedPhase - v3992);
                v3994 = true;
                v3995 = v3993;
            }
            else
            {
                v3994 = false;
                v3995 = double{};
            }

            double v3996;
            if (v3994)
            {
                v3996 = v3995;
            }
            else
            {
                v3996 = 0.0;
            }

            unsigned char v3997{};
            for (std::size_t v3998 = 0; v3998 < 3; ++v3998)
            {
                bool v4001;
                if (v1908)
                {
                    const size_t v3999 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4000 = (static_cast<size_t>(v3999) + static_cast<size_t>(v3998));
                    v4001 = std::get<0>(v3731[v4000]);
                }
                else
                {
                    v4001 = false;
                }

                v3997 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4001) << v3998);
            }

            unsigned char v4002{};
            for (std::size_t v4003 = 0; v4003 < 3; ++v4003)
            {
                v4002 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4003);
            }

            bool v4006;
            if (v1908)
            {
                const size_t v4004 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                const size_t v4005 = (static_cast<size_t>(v4004) + static_cast<size_t>(0));
                v4006 = std::get<0>(v3731[v4005]);
            }
            else
            {
                v4006 = false;
            }

            bool v4015;
            if (v4006)
            {
                v4015 = true;
            }
            else
            {
                bool v4009;
                if (v1908)
                {
                    const size_t v4007 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4008 = (static_cast<size_t>(v4007) + static_cast<size_t>(1));
                    v4009 = std::get<0>(v3731[v4008]);
                }
                else
                {
                    v4009 = false;
                }

                bool v4014;
                if (v4009)
                {
                    v4014 = true;
                }
                else
                {
                    bool v4012;
                    if (v1908)
                    {
                        const size_t v4010 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                        const size_t v4011 = (static_cast<size_t>(v4010) + static_cast<size_t>(2));
                        v4012 = std::get<0>(v3731[v4011]);
                    }
                    else
                    {
                        v4012 = false;
                    }

                    bool v4013;
                    if (v4012)
                    {
                        v4013 = true;
                    }
                    else
                    {
                        v4013 = false;
                    }

                    v4014 = v4013;
                }

                v4015 = v4014;
            }

            const bool v4016 = (v4015 == true);
            double v4021;
            if (v4016)
            {
                const std::int64_t v4017 = static_cast<std::int64_t>(v1844[1]);
                const double v4018 = static_cast<double>(v4017);
                const double v4019 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4020 = (v4018 / v4019);
                v4021 = v4020;
            }
            else
            {
                v4021 = 1.0;
            }

            bool v4026;
            double v4027;
            if (std::get<0>(v1876[1]))
            {
                const double v4022 = static_cast<double>(std::get<0>(std::get<1>(v1876[1])));
                const double v4023 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4024 = (v4022 / v4023);
                const double v4025 = (input.m_sample.m_modulatedPhase - v4024);
                v4026 = true;
                v4027 = v4025;
            }
            else
            {
                v4026 = false;
                v4027 = double{};
            }

            double v4028;
            if (v4026)
            {
                v4028 = v4027;
            }
            else
            {
                v4028 = 0.0;
            }

            unsigned char v4029{};
            for (std::size_t v4030 = 0; v4030 < 3; ++v4030)
            {
                bool v4033;
                if (v1908)
                {
                    const size_t v4031 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4032 = (static_cast<size_t>(v4031) + static_cast<size_t>(v4030));
                    v4033 = std::get<0>(v3731[v4032]);
                }
                else
                {
                    v4033 = false;
                }

                v4029 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4033) << v4030);
            }

            unsigned char v4034{};
            for (std::size_t v4035 = 0; v4035 < 3; ++v4035)
            {
                v4034 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4035);
            }

            bool v4038;
            if (v1908)
            {
                const size_t v4036 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                const size_t v4037 = (static_cast<size_t>(v4036) + static_cast<size_t>(0));
                v4038 = std::get<0>(v3731[v4037]);
            }
            else
            {
                v4038 = false;
            }

            bool v4047;
            if (v4038)
            {
                v4047 = true;
            }
            else
            {
                bool v4041;
                if (v1908)
                {
                    const size_t v4039 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4040 = (static_cast<size_t>(v4039) + static_cast<size_t>(1));
                    v4041 = std::get<0>(v3731[v4040]);
                }
                else
                {
                    v4041 = false;
                }

                bool v4046;
                if (v4041)
                {
                    v4046 = true;
                }
                else
                {
                    bool v4044;
                    if (v1908)
                    {
                        const size_t v4042 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                        const size_t v4043 = (static_cast<size_t>(v4042) + static_cast<size_t>(2));
                        v4044 = std::get<0>(v3731[v4043]);
                    }
                    else
                    {
                        v4044 = false;
                    }

                    bool v4045;
                    if (v4044)
                    {
                        v4045 = true;
                    }
                    else
                    {
                        v4045 = false;
                    }

                    v4046 = v4045;
                }

                v4047 = v4046;
            }

            const bool v4048 = (v4047 == true);
            double v4053;
            if (v4048)
            {
                const std::int64_t v4049 = static_cast<std::int64_t>(v1844[2]);
                const double v4050 = static_cast<double>(v4049);
                const double v4051 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4052 = (v4050 / v4051);
                v4053 = v4052;
            }
            else
            {
                v4053 = 1.0;
            }

            bool v4058;
            double v4059;
            if (std::get<0>(v1876[2]))
            {
                const double v4054 = static_cast<double>(std::get<0>(std::get<1>(v1876[2])));
                const double v4055 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4056 = (v4054 / v4055);
                const double v4057 = (input.m_sample.m_modulatedPhase - v4056);
                v4058 = true;
                v4059 = v4057;
            }
            else
            {
                v4058 = false;
                v4059 = double{};
            }

            double v4060;
            if (v4058)
            {
                v4060 = v4059;
            }
            else
            {
                v4060 = 0.0;
            }

            unsigned short v4061{};
            for (std::size_t v4062 = 0; v4062 < 9; ++v4062)
            {
                v4061 |= static_cast<unsigned short>(static_cast<unsigned long long>(std::get<0>(v3731[v4062])) << v4062);
            }

            bool v4063;
            std::int64_t v4064;
            unsigned v4065;
            if (std::get<0>(v1876[0]))
            {
                v4063 = true;
                v4064 = std::get<0>(std::get<1>(v1876[0]));
                v4065 = std::get<1>(std::get<1>(v1876[0]));
            }
            else
            {
                v4063 = false;
                v4064 = std::int64_t{};
                v4065 = unsigned{};
            }

            bool v4066;
            std::int64_t v4067;
            unsigned v4068;
            if (std::get<0>(v1876[1]))
            {
                v4066 = true;
                v4067 = std::get<0>(std::get<1>(v1876[1]));
                v4068 = std::get<1>(std::get<1>(v1876[1]));
            }
            else
            {
                v4066 = false;
                v4067 = std::int64_t{};
                v4068 = unsigned{};
            }

            bool v4069;
            std::int64_t v4070;
            unsigned v4071;
            if (std::get<0>(v1876[2]))
            {
                v4069 = true;
                v4070 = std::get<0>(std::get<1>(v1876[2]));
                v4071 = std::get<1>(std::get<1>(v1876[2]));
            }
            else
            {
                v4069 = false;
                v4070 = std::int64_t{};
                v4071 = unsigned{};
            }

            bool v4081;
            unsigned char v4082;
            if (std::get<0>(v3732[0]))
            {
                unsigned char v4072{};
                for (std::size_t v4073 = 0; v4073 < 3; ++v4073)
                {
                    const size_t v4074 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v4075 = (static_cast<size_t>(v4074) + static_cast<size_t>(v4073));
                    bool v4076;
                    if (((((std::get<0>(std::get<1>(std::get<1>(v3732[0])))) >> v4075) & 1u) != 0))
                    {
                        v4076 = std::get<1>(std::get<1>(std::get<1>(v3732[0])));
                    }
                    else
                    {
                        v4076 = false;
                    }

                    bool v4080;
                    if (v4076)
                    {
                        const size_t v4077 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                        const size_t v4078 = (static_cast<size_t>(v4077) + static_cast<size_t>(v4073));
                        const bool v4079 = !((((std::get<2>(std::get<1>(std::get<1>(v3732[0])))) >> v4078) & 1u) != 0);
                        v4080 = v4079;
                    }
                    else
                    {
                        v4080 = false;
                    }

                    v4072 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4080) << v4073);
                }

                v4081 = true;
                v4082 = v4072;
            }
            else
            {
                v4081 = false;
                v4082 = static_cast<unsigned char>(0);
            }

            bool v4092;
            unsigned char v4093;
            if (std::get<0>(v3732[1]))
            {
                unsigned char v4083{};
                for (std::size_t v4084 = 0; v4084 < 3; ++v4084)
                {
                    const size_t v4085 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4086 = (static_cast<size_t>(v4085) + static_cast<size_t>(v4084));
                    bool v4087;
                    if (((((std::get<0>(std::get<1>(std::get<1>(v3732[1])))) >> v4086) & 1u) != 0))
                    {
                        v4087 = std::get<1>(std::get<1>(std::get<1>(v3732[1])));
                    }
                    else
                    {
                        v4087 = false;
                    }

                    bool v4091;
                    if (v4087)
                    {
                        const size_t v4088 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                        const size_t v4089 = (static_cast<size_t>(v4088) + static_cast<size_t>(v4084));
                        const bool v4090 = !((((std::get<2>(std::get<1>(std::get<1>(v3732[1])))) >> v4089) & 1u) != 0);
                        v4091 = v4090;
                    }
                    else
                    {
                        v4091 = false;
                    }

                    v4083 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4091) << v4084);
                }

                v4092 = true;
                v4093 = v4083;
            }
            else
            {
                v4092 = false;
                v4093 = static_cast<unsigned char>(0);
            }

            bool v4103;
            unsigned char v4104;
            if (std::get<0>(v3732[2]))
            {
                unsigned char v4094{};
                for (std::size_t v4095 = 0; v4095 < 3; ++v4095)
                {
                    const size_t v4096 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4097 = (static_cast<size_t>(v4096) + static_cast<size_t>(v4095));
                    bool v4098;
                    if (((((std::get<0>(std::get<1>(std::get<1>(v3732[2])))) >> v4097) & 1u) != 0))
                    {
                        v4098 = std::get<1>(std::get<1>(std::get<1>(v3732[2])));
                    }
                    else
                    {
                        v4098 = false;
                    }

                    bool v4102;
                    if (v4098)
                    {
                        const size_t v4099 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                        const size_t v4100 = (static_cast<size_t>(v4099) + static_cast<size_t>(v4095));
                        const bool v4101 = !((((std::get<2>(std::get<1>(std::get<1>(v3732[2])))) >> v4100) & 1u) != 0);
                        v4102 = v4101;
                    }
                    else
                    {
                        v4102 = false;
                    }

                    v4094 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4102) << v4095);
                }

                v4103 = true;
                v4104 = v4094;
            }
            else
            {
                v4103 = false;
                v4104 = static_cast<unsigned char>(0);
            }

            unsigned char v4105{};
            for (std::size_t v4106 = 0; v4106 < 6; ++v4106)
            {
                std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4107;
                std::get<0>(v4107[0])[0] = v1620;
                std::get<0>(v4107[0])[1] = v1621;
                std::get<0>(v4107[0])[2] = v1622;
                std::get<0>(v4107[0])[3] = v1623;
                std::get<0>(v4107[0])[4] = v1624;
                std::get<0>(v4107[0])[5] = v1625;
                std::get<1>(v4107[0]) = v1626;
                std::get<2>(v4107[0]) = v1627;
                std::get<0>(v4107[1])[0] = v1628;
                std::get<0>(v4107[1])[1] = v1629;
                std::get<0>(v4107[1])[2] = v1630;
                std::get<0>(v4107[1])[3] = v1631;
                std::get<0>(v4107[1])[4] = v1632;
                std::get<0>(v4107[1])[5] = v1633;
                std::get<1>(v4107[1]) = v1634;
                std::get<2>(v4107[1]) = v1635;
                std::get<0>(v4107[2])[0] = v1636;
                std::get<0>(v4107[2])[1] = v1637;
                std::get<0>(v4107[2])[2] = v1638;
                std::get<0>(v4107[2])[3] = v1639;
                std::get<0>(v4107[2])[4] = v1640;
                std::get<0>(v4107[2])[5] = v1641;
                std::get<1>(v4107[2]) = v1642;
                std::get<2>(v4107[2]) = v1643;
                std::get<0>(v4107[3])[0] = v1644;
                std::get<0>(v4107[3])[1] = v1645;
                std::get<0>(v4107[3])[2] = v1646;
                std::get<0>(v4107[3])[3] = v1647;
                std::get<0>(v4107[3])[4] = v1648;
                std::get<0>(v4107[3])[5] = v1649;
                std::get<1>(v4107[3]) = v1650;
                std::get<2>(v4107[3]) = v1651;
                std::get<0>(v4107[4])[0] = v1652;
                std::get<0>(v4107[4])[1] = v1653;
                std::get<0>(v4107[4])[2] = v1654;
                std::get<0>(v4107[4])[3] = v1655;
                std::get<0>(v4107[4])[4] = v1656;
                std::get<0>(v4107[4])[5] = v1657;
                std::get<1>(v4107[4]) = v1658;
                std::get<2>(v4107[4]) = v1659;
                std::get<0>(v4107[5])[0] = v1660;
                std::get<0>(v4107[5])[1] = v1661;
                std::get<0>(v4107[5])[2] = v1662;
                std::get<0>(v4107[5])[3] = v1663;
                std::get<0>(v4107[5])[4] = v1664;
                std::get<0>(v4107[5])[5] = v1665;
                std::get<1>(v4107[5]) = v1666;
                std::get<2>(v4107[5]) = v1667;
                const bool v4108 = (std::get<0>(v4107[v4106])[0] == 1u);
                bool v4109;
                if (v4108)
                {
                    v4109 = true;
                }
                else
                {
                    v4109 = false;
                }

                const bool v4110 = !v4109;
                bool v4136;
                if (v4110)
                {
                    v4136 = true;
                }
                else
                {
                    std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4111;
                    std::get<0>(v4111[0])[0] = v1620;
                    std::get<0>(v4111[0])[1] = v1621;
                    std::get<0>(v4111[0])[2] = v1622;
                    std::get<0>(v4111[0])[3] = v1623;
                    std::get<0>(v4111[0])[4] = v1624;
                    std::get<0>(v4111[0])[5] = v1625;
                    std::get<1>(v4111[0]) = v1626;
                    std::get<2>(v4111[0]) = v1627;
                    std::get<0>(v4111[1])[0] = v1628;
                    std::get<0>(v4111[1])[1] = v1629;
                    std::get<0>(v4111[1])[2] = v1630;
                    std::get<0>(v4111[1])[3] = v1631;
                    std::get<0>(v4111[1])[4] = v1632;
                    std::get<0>(v4111[1])[5] = v1633;
                    std::get<1>(v4111[1]) = v1634;
                    std::get<2>(v4111[1]) = v1635;
                    std::get<0>(v4111[2])[0] = v1636;
                    std::get<0>(v4111[2])[1] = v1637;
                    std::get<0>(v4111[2])[2] = v1638;
                    std::get<0>(v4111[2])[3] = v1639;
                    std::get<0>(v4111[2])[4] = v1640;
                    std::get<0>(v4111[2])[5] = v1641;
                    std::get<1>(v4111[2]) = v1642;
                    std::get<2>(v4111[2]) = v1643;
                    std::get<0>(v4111[3])[0] = v1644;
                    std::get<0>(v4111[3])[1] = v1645;
                    std::get<0>(v4111[3])[2] = v1646;
                    std::get<0>(v4111[3])[3] = v1647;
                    std::get<0>(v4111[3])[4] = v1648;
                    std::get<0>(v4111[3])[5] = v1649;
                    std::get<1>(v4111[3]) = v1650;
                    std::get<2>(v4111[3]) = v1651;
                    std::get<0>(v4111[4])[0] = v1652;
                    std::get<0>(v4111[4])[1] = v1653;
                    std::get<0>(v4111[4])[2] = v1654;
                    std::get<0>(v4111[4])[3] = v1655;
                    std::get<0>(v4111[4])[4] = v1656;
                    std::get<0>(v4111[4])[5] = v1657;
                    std::get<1>(v4111[4]) = v1658;
                    std::get<2>(v4111[4]) = v1659;
                    std::get<0>(v4111[5])[0] = v1660;
                    std::get<0>(v4111[5])[1] = v1661;
                    std::get<0>(v4111[5])[2] = v1662;
                    std::get<0>(v4111[5])[3] = v1663;
                    std::get<0>(v4111[5])[4] = v1664;
                    std::get<0>(v4111[5])[5] = v1665;
                    std::get<1>(v4111[5]) = v1666;
                    std::get<2>(v4111[5]) = v1667;
                    const bool v4112 = (std::get<0>(v4111[v4106])[1] == 1u);
                    bool v4113;
                    if (v4112)
                    {
                        v4113 = true;
                    }
                    else
                    {
                        v4113 = false;
                    }

                    const bool v4114 = !v4113;
                    bool v4135;
                    if (v4114)
                    {
                        v4135 = true;
                    }
                    else
                    {
                        std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4115;
                        std::get<0>(v4115[0])[0] = v1620;
                        std::get<0>(v4115[0])[1] = v1621;
                        std::get<0>(v4115[0])[2] = v1622;
                        std::get<0>(v4115[0])[3] = v1623;
                        std::get<0>(v4115[0])[4] = v1624;
                        std::get<0>(v4115[0])[5] = v1625;
                        std::get<1>(v4115[0]) = v1626;
                        std::get<2>(v4115[0]) = v1627;
                        std::get<0>(v4115[1])[0] = v1628;
                        std::get<0>(v4115[1])[1] = v1629;
                        std::get<0>(v4115[1])[2] = v1630;
                        std::get<0>(v4115[1])[3] = v1631;
                        std::get<0>(v4115[1])[4] = v1632;
                        std::get<0>(v4115[1])[5] = v1633;
                        std::get<1>(v4115[1]) = v1634;
                        std::get<2>(v4115[1]) = v1635;
                        std::get<0>(v4115[2])[0] = v1636;
                        std::get<0>(v4115[2])[1] = v1637;
                        std::get<0>(v4115[2])[2] = v1638;
                        std::get<0>(v4115[2])[3] = v1639;
                        std::get<0>(v4115[2])[4] = v1640;
                        std::get<0>(v4115[2])[5] = v1641;
                        std::get<1>(v4115[2]) = v1642;
                        std::get<2>(v4115[2]) = v1643;
                        std::get<0>(v4115[3])[0] = v1644;
                        std::get<0>(v4115[3])[1] = v1645;
                        std::get<0>(v4115[3])[2] = v1646;
                        std::get<0>(v4115[3])[3] = v1647;
                        std::get<0>(v4115[3])[4] = v1648;
                        std::get<0>(v4115[3])[5] = v1649;
                        std::get<1>(v4115[3]) = v1650;
                        std::get<2>(v4115[3]) = v1651;
                        std::get<0>(v4115[4])[0] = v1652;
                        std::get<0>(v4115[4])[1] = v1653;
                        std::get<0>(v4115[4])[2] = v1654;
                        std::get<0>(v4115[4])[3] = v1655;
                        std::get<0>(v4115[4])[4] = v1656;
                        std::get<0>(v4115[4])[5] = v1657;
                        std::get<1>(v4115[4]) = v1658;
                        std::get<2>(v4115[4]) = v1659;
                        std::get<0>(v4115[5])[0] = v1660;
                        std::get<0>(v4115[5])[1] = v1661;
                        std::get<0>(v4115[5])[2] = v1662;
                        std::get<0>(v4115[5])[3] = v1663;
                        std::get<0>(v4115[5])[4] = v1664;
                        std::get<0>(v4115[5])[5] = v1665;
                        std::get<1>(v4115[5]) = v1666;
                        std::get<2>(v4115[5]) = v1667;
                        const bool v4116 = (std::get<0>(v4115[v4106])[2] == 1u);
                        bool v4117;
                        if (v4116)
                        {
                            v4117 = true;
                        }
                        else
                        {
                            v4117 = false;
                        }

                        const bool v4118 = !v4117;
                        bool v4134;
                        if (v4118)
                        {
                            v4134 = true;
                        }
                        else
                        {
                            std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4119;
                            std::get<0>(v4119[0])[0] = v1620;
                            std::get<0>(v4119[0])[1] = v1621;
                            std::get<0>(v4119[0])[2] = v1622;
                            std::get<0>(v4119[0])[3] = v1623;
                            std::get<0>(v4119[0])[4] = v1624;
                            std::get<0>(v4119[0])[5] = v1625;
                            std::get<1>(v4119[0]) = v1626;
                            std::get<2>(v4119[0]) = v1627;
                            std::get<0>(v4119[1])[0] = v1628;
                            std::get<0>(v4119[1])[1] = v1629;
                            std::get<0>(v4119[1])[2] = v1630;
                            std::get<0>(v4119[1])[3] = v1631;
                            std::get<0>(v4119[1])[4] = v1632;
                            std::get<0>(v4119[1])[5] = v1633;
                            std::get<1>(v4119[1]) = v1634;
                            std::get<2>(v4119[1]) = v1635;
                            std::get<0>(v4119[2])[0] = v1636;
                            std::get<0>(v4119[2])[1] = v1637;
                            std::get<0>(v4119[2])[2] = v1638;
                            std::get<0>(v4119[2])[3] = v1639;
                            std::get<0>(v4119[2])[4] = v1640;
                            std::get<0>(v4119[2])[5] = v1641;
                            std::get<1>(v4119[2]) = v1642;
                            std::get<2>(v4119[2]) = v1643;
                            std::get<0>(v4119[3])[0] = v1644;
                            std::get<0>(v4119[3])[1] = v1645;
                            std::get<0>(v4119[3])[2] = v1646;
                            std::get<0>(v4119[3])[3] = v1647;
                            std::get<0>(v4119[3])[4] = v1648;
                            std::get<0>(v4119[3])[5] = v1649;
                            std::get<1>(v4119[3]) = v1650;
                            std::get<2>(v4119[3]) = v1651;
                            std::get<0>(v4119[4])[0] = v1652;
                            std::get<0>(v4119[4])[1] = v1653;
                            std::get<0>(v4119[4])[2] = v1654;
                            std::get<0>(v4119[4])[3] = v1655;
                            std::get<0>(v4119[4])[4] = v1656;
                            std::get<0>(v4119[4])[5] = v1657;
                            std::get<1>(v4119[4]) = v1658;
                            std::get<2>(v4119[4]) = v1659;
                            std::get<0>(v4119[5])[0] = v1660;
                            std::get<0>(v4119[5])[1] = v1661;
                            std::get<0>(v4119[5])[2] = v1662;
                            std::get<0>(v4119[5])[3] = v1663;
                            std::get<0>(v4119[5])[4] = v1664;
                            std::get<0>(v4119[5])[5] = v1665;
                            std::get<1>(v4119[5]) = v1666;
                            std::get<2>(v4119[5]) = v1667;
                            const bool v4120 = (std::get<0>(v4119[v4106])[3] == 1u);
                            bool v4121;
                            if (v4120)
                            {
                                v4121 = true;
                            }
                            else
                            {
                                v4121 = false;
                            }

                            const bool v4122 = !v4121;
                            bool v4133;
                            if (v4122)
                            {
                                v4133 = true;
                            }
                            else
                            {
                                std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4123;
                                std::get<0>(v4123[0])[0] = v1620;
                                std::get<0>(v4123[0])[1] = v1621;
                                std::get<0>(v4123[0])[2] = v1622;
                                std::get<0>(v4123[0])[3] = v1623;
                                std::get<0>(v4123[0])[4] = v1624;
                                std::get<0>(v4123[0])[5] = v1625;
                                std::get<1>(v4123[0]) = v1626;
                                std::get<2>(v4123[0]) = v1627;
                                std::get<0>(v4123[1])[0] = v1628;
                                std::get<0>(v4123[1])[1] = v1629;
                                std::get<0>(v4123[1])[2] = v1630;
                                std::get<0>(v4123[1])[3] = v1631;
                                std::get<0>(v4123[1])[4] = v1632;
                                std::get<0>(v4123[1])[5] = v1633;
                                std::get<1>(v4123[1]) = v1634;
                                std::get<2>(v4123[1]) = v1635;
                                std::get<0>(v4123[2])[0] = v1636;
                                std::get<0>(v4123[2])[1] = v1637;
                                std::get<0>(v4123[2])[2] = v1638;
                                std::get<0>(v4123[2])[3] = v1639;
                                std::get<0>(v4123[2])[4] = v1640;
                                std::get<0>(v4123[2])[5] = v1641;
                                std::get<1>(v4123[2]) = v1642;
                                std::get<2>(v4123[2]) = v1643;
                                std::get<0>(v4123[3])[0] = v1644;
                                std::get<0>(v4123[3])[1] = v1645;
                                std::get<0>(v4123[3])[2] = v1646;
                                std::get<0>(v4123[3])[3] = v1647;
                                std::get<0>(v4123[3])[4] = v1648;
                                std::get<0>(v4123[3])[5] = v1649;
                                std::get<1>(v4123[3]) = v1650;
                                std::get<2>(v4123[3]) = v1651;
                                std::get<0>(v4123[4])[0] = v1652;
                                std::get<0>(v4123[4])[1] = v1653;
                                std::get<0>(v4123[4])[2] = v1654;
                                std::get<0>(v4123[4])[3] = v1655;
                                std::get<0>(v4123[4])[4] = v1656;
                                std::get<0>(v4123[4])[5] = v1657;
                                std::get<1>(v4123[4]) = v1658;
                                std::get<2>(v4123[4]) = v1659;
                                std::get<0>(v4123[5])[0] = v1660;
                                std::get<0>(v4123[5])[1] = v1661;
                                std::get<0>(v4123[5])[2] = v1662;
                                std::get<0>(v4123[5])[3] = v1663;
                                std::get<0>(v4123[5])[4] = v1664;
                                std::get<0>(v4123[5])[5] = v1665;
                                std::get<1>(v4123[5]) = v1666;
                                std::get<2>(v4123[5]) = v1667;
                                const bool v4124 = (std::get<0>(v4123[v4106])[4] == 1u);
                                bool v4125;
                                if (v4124)
                                {
                                    v4125 = true;
                                }
                                else
                                {
                                    v4125 = false;
                                }

                                const bool v4126 = !v4125;
                                bool v4132;
                                if (v4126)
                                {
                                    v4132 = true;
                                }
                                else
                                {
                                    std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4127;
                                    std::get<0>(v4127[0])[0] = v1620;
                                    std::get<0>(v4127[0])[1] = v1621;
                                    std::get<0>(v4127[0])[2] = v1622;
                                    std::get<0>(v4127[0])[3] = v1623;
                                    std::get<0>(v4127[0])[4] = v1624;
                                    std::get<0>(v4127[0])[5] = v1625;
                                    std::get<1>(v4127[0]) = v1626;
                                    std::get<2>(v4127[0]) = v1627;
                                    std::get<0>(v4127[1])[0] = v1628;
                                    std::get<0>(v4127[1])[1] = v1629;
                                    std::get<0>(v4127[1])[2] = v1630;
                                    std::get<0>(v4127[1])[3] = v1631;
                                    std::get<0>(v4127[1])[4] = v1632;
                                    std::get<0>(v4127[1])[5] = v1633;
                                    std::get<1>(v4127[1]) = v1634;
                                    std::get<2>(v4127[1]) = v1635;
                                    std::get<0>(v4127[2])[0] = v1636;
                                    std::get<0>(v4127[2])[1] = v1637;
                                    std::get<0>(v4127[2])[2] = v1638;
                                    std::get<0>(v4127[2])[3] = v1639;
                                    std::get<0>(v4127[2])[4] = v1640;
                                    std::get<0>(v4127[2])[5] = v1641;
                                    std::get<1>(v4127[2]) = v1642;
                                    std::get<2>(v4127[2]) = v1643;
                                    std::get<0>(v4127[3])[0] = v1644;
                                    std::get<0>(v4127[3])[1] = v1645;
                                    std::get<0>(v4127[3])[2] = v1646;
                                    std::get<0>(v4127[3])[3] = v1647;
                                    std::get<0>(v4127[3])[4] = v1648;
                                    std::get<0>(v4127[3])[5] = v1649;
                                    std::get<1>(v4127[3]) = v1650;
                                    std::get<2>(v4127[3]) = v1651;
                                    std::get<0>(v4127[4])[0] = v1652;
                                    std::get<0>(v4127[4])[1] = v1653;
                                    std::get<0>(v4127[4])[2] = v1654;
                                    std::get<0>(v4127[4])[3] = v1655;
                                    std::get<0>(v4127[4])[4] = v1656;
                                    std::get<0>(v4127[4])[5] = v1657;
                                    std::get<1>(v4127[4]) = v1658;
                                    std::get<2>(v4127[4]) = v1659;
                                    std::get<0>(v4127[5])[0] = v1660;
                                    std::get<0>(v4127[5])[1] = v1661;
                                    std::get<0>(v4127[5])[2] = v1662;
                                    std::get<0>(v4127[5])[3] = v1663;
                                    std::get<0>(v4127[5])[4] = v1664;
                                    std::get<0>(v4127[5])[5] = v1665;
                                    std::get<1>(v4127[5]) = v1666;
                                    std::get<2>(v4127[5]) = v1667;
                                    const bool v4128 = (std::get<0>(v4127[v4106])[5] == 1u);
                                    bool v4129;
                                    if (v4128)
                                    {
                                        v4129 = true;
                                    }
                                    else
                                    {
                                        v4129 = false;
                                    }

                                    const bool v4130 = !v4129;
                                    bool v4131;
                                    if (v4130)
                                    {
                                        v4131 = true;
                                    }
                                    else
                                    {
                                        v4131 = false;
                                    }

                                    v4132 = v4131;
                                }

                                v4133 = v4132;
                            }

                            v4134 = v4133;
                        }

                        v4135 = v4134;
                    }

                    v4136 = v4135;
                }

                const bool v4137 = (v4136 == true);
                bool v4154;
                bool v4156;
                if (v4137)
                {
                    std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4138;
                    std::get<0>(v4138[0])[0] = v1620;
                    std::get<0>(v4138[0])[1] = v1621;
                    std::get<0>(v4138[0])[2] = v1622;
                    std::get<0>(v4138[0])[3] = v1623;
                    std::get<0>(v4138[0])[4] = v1624;
                    std::get<0>(v4138[0])[5] = v1625;
                    std::get<1>(v4138[0]) = v1626;
                    std::get<2>(v4138[0]) = v1627;
                    std::get<0>(v4138[1])[0] = v1628;
                    std::get<0>(v4138[1])[1] = v1629;
                    std::get<0>(v4138[1])[2] = v1630;
                    std::get<0>(v4138[1])[3] = v1631;
                    std::get<0>(v4138[1])[4] = v1632;
                    std::get<0>(v4138[1])[5] = v1633;
                    std::get<1>(v4138[1]) = v1634;
                    std::get<2>(v4138[1]) = v1635;
                    std::get<0>(v4138[2])[0] = v1636;
                    std::get<0>(v4138[2])[1] = v1637;
                    std::get<0>(v4138[2])[2] = v1638;
                    std::get<0>(v4138[2])[3] = v1639;
                    std::get<0>(v4138[2])[4] = v1640;
                    std::get<0>(v4138[2])[5] = v1641;
                    std::get<1>(v4138[2]) = v1642;
                    std::get<2>(v4138[2]) = v1643;
                    std::get<0>(v4138[3])[0] = v1644;
                    std::get<0>(v4138[3])[1] = v1645;
                    std::get<0>(v4138[3])[2] = v1646;
                    std::get<0>(v4138[3])[3] = v1647;
                    std::get<0>(v4138[3])[4] = v1648;
                    std::get<0>(v4138[3])[5] = v1649;
                    std::get<1>(v4138[3]) = v1650;
                    std::get<2>(v4138[3]) = v1651;
                    std::get<0>(v4138[4])[0] = v1652;
                    std::get<0>(v4138[4])[1] = v1653;
                    std::get<0>(v4138[4])[2] = v1654;
                    std::get<0>(v4138[4])[3] = v1655;
                    std::get<0>(v4138[4])[4] = v1656;
                    std::get<0>(v4138[4])[5] = v1657;
                    std::get<1>(v4138[4]) = v1658;
                    std::get<2>(v4138[4]) = v1659;
                    std::get<0>(v4138[5])[0] = v1660;
                    std::get<0>(v4138[5])[1] = v1661;
                    std::get<0>(v4138[5])[2] = v1662;
                    std::get<0>(v4138[5])[3] = v1663;
                    std::get<0>(v4138[5])[4] = v1664;
                    std::get<0>(v4138[5])[5] = v1665;
                    std::get<1>(v4138[5]) = v1666;
                    std::get<2>(v4138[5]) = v1667;
                    std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4139;
                    std::get<0>(v4139[0])[0] = v1620;
                    std::get<0>(v4139[0])[1] = v1621;
                    std::get<0>(v4139[0])[2] = v1622;
                    std::get<0>(v4139[0])[3] = v1623;
                    std::get<0>(v4139[0])[4] = v1624;
                    std::get<0>(v4139[0])[5] = v1625;
                    std::get<1>(v4139[0]) = v1626;
                    std::get<2>(v4139[0]) = v1627;
                    std::get<0>(v4139[1])[0] = v1628;
                    std::get<0>(v4139[1])[1] = v1629;
                    std::get<0>(v4139[1])[2] = v1630;
                    std::get<0>(v4139[1])[3] = v1631;
                    std::get<0>(v4139[1])[4] = v1632;
                    std::get<0>(v4139[1])[5] = v1633;
                    std::get<1>(v4139[1]) = v1634;
                    std::get<2>(v4139[1]) = v1635;
                    std::get<0>(v4139[2])[0] = v1636;
                    std::get<0>(v4139[2])[1] = v1637;
                    std::get<0>(v4139[2])[2] = v1638;
                    std::get<0>(v4139[2])[3] = v1639;
                    std::get<0>(v4139[2])[4] = v1640;
                    std::get<0>(v4139[2])[5] = v1641;
                    std::get<1>(v4139[2]) = v1642;
                    std::get<2>(v4139[2]) = v1643;
                    std::get<0>(v4139[3])[0] = v1644;
                    std::get<0>(v4139[3])[1] = v1645;
                    std::get<0>(v4139[3])[2] = v1646;
                    std::get<0>(v4139[3])[3] = v1647;
                    std::get<0>(v4139[3])[4] = v1648;
                    std::get<0>(v4139[3])[5] = v1649;
                    std::get<1>(v4139[3]) = v1650;
                    std::get<2>(v4139[3]) = v1651;
                    std::get<0>(v4139[4])[0] = v1652;
                    std::get<0>(v4139[4])[1] = v1653;
                    std::get<0>(v4139[4])[2] = v1654;
                    std::get<0>(v4139[4])[3] = v1655;
                    std::get<0>(v4139[4])[4] = v1656;
                    std::get<0>(v4139[4])[5] = v1657;
                    std::get<1>(v4139[4]) = v1658;
                    std::get<2>(v4139[4]) = v1659;
                    std::get<0>(v4139[5])[0] = v1660;
                    std::get<0>(v4139[5])[1] = v1661;
                    std::get<0>(v4139[5])[2] = v1662;
                    std::get<0>(v4139[5])[3] = v1663;
                    std::get<0>(v4139[5])[4] = v1664;
                    std::get<0>(v4139[5])[5] = v1665;
                    std::get<1>(v4139[5]) = v1666;
                    std::get<2>(v4139[5]) = v1667;
                    [[maybe_unused]] unsigned char loop_v4140;
                    loop_v4140 = static_cast<unsigned char>(0ULL);
                    for (std::size_t v4141 = 0; v4141 < 6; ++v4141)
                    {
                        std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4142;
                        std::get<0>(v4142[0])[0] = v1620;
                        std::get<0>(v4142[0])[1] = v1621;
                        std::get<0>(v4142[0])[2] = v1622;
                        std::get<0>(v4142[0])[3] = v1623;
                        std::get<0>(v4142[0])[4] = v1624;
                        std::get<0>(v4142[0])[5] = v1625;
                        std::get<1>(v4142[0]) = v1626;
                        std::get<2>(v4142[0]) = v1627;
                        std::get<0>(v4142[1])[0] = v1628;
                        std::get<0>(v4142[1])[1] = v1629;
                        std::get<0>(v4142[1])[2] = v1630;
                        std::get<0>(v4142[1])[3] = v1631;
                        std::get<0>(v4142[1])[4] = v1632;
                        std::get<0>(v4142[1])[5] = v1633;
                        std::get<1>(v4142[1]) = v1634;
                        std::get<2>(v4142[1]) = v1635;
                        std::get<0>(v4142[2])[0] = v1636;
                        std::get<0>(v4142[2])[1] = v1637;
                        std::get<0>(v4142[2])[2] = v1638;
                        std::get<0>(v4142[2])[3] = v1639;
                        std::get<0>(v4142[2])[4] = v1640;
                        std::get<0>(v4142[2])[5] = v1641;
                        std::get<1>(v4142[2]) = v1642;
                        std::get<2>(v4142[2]) = v1643;
                        std::get<0>(v4142[3])[0] = v1644;
                        std::get<0>(v4142[3])[1] = v1645;
                        std::get<0>(v4142[3])[2] = v1646;
                        std::get<0>(v4142[3])[3] = v1647;
                        std::get<0>(v4142[3])[4] = v1648;
                        std::get<0>(v4142[3])[5] = v1649;
                        std::get<1>(v4142[3]) = v1650;
                        std::get<2>(v4142[3]) = v1651;
                        std::get<0>(v4142[4])[0] = v1652;
                        std::get<0>(v4142[4])[1] = v1653;
                        std::get<0>(v4142[4])[2] = v1654;
                        std::get<0>(v4142[4])[3] = v1655;
                        std::get<0>(v4142[4])[4] = v1656;
                        std::get<0>(v4142[4])[5] = v1657;
                        std::get<1>(v4142[4]) = v1658;
                        std::get<2>(v4142[4]) = v1659;
                        std::get<0>(v4142[5])[0] = v1660;
                        std::get<0>(v4142[5])[1] = v1661;
                        std::get<0>(v4142[5])[2] = v1662;
                        std::get<0>(v4142[5])[3] = v1663;
                        std::get<0>(v4142[5])[4] = v1664;
                        std::get<0>(v4142[5])[5] = v1665;
                        std::get<1>(v4142[5]) = v1666;
                        std::get<2>(v4142[5]) = v1667;
                        bool v4147;
                        if (std::get<0>(v4142[v4106])[v4141] == 0u)
                        {
                            const bool v4143 = (((static_cast<unsigned long long>(loop_v3941) >> v4141) & 1u) != 0);
                            const bool v4144 = !v4143;
                            v4147 = v4144;
                        }
                        else
                        {
                            bool v4146;
                            if (std::get<0>(v4142[v4106])[v4141] == 1u)
                            {
                                v4146 = false;
                            }
                            else
                            {
                                const bool v4145 = (((static_cast<unsigned long long>(loop_v3941) >> v4141) & 1u) != 0);
                                v4146 = v4145;
                            }

                            v4147 = v4146;
                        }

                        const bool v4148 = (v4147 == true);
                        unsigned char v4152;
                        if (v4148)
                        {
                            const size_t v4149 = static_cast<size_t>(loop_v4140);
                            const size_t v4150 = (static_cast<size_t>(v4149) + static_cast<size_t>(1));
                            const unsigned char v4151 = static_cast<unsigned char>((static_cast<unsigned long long>(v4150)) & 127ULL);
                            v4152 = v4151;
                        }
                        else
                        {
                            v4152 = loop_v4140;
                        }

                        loop_v4140 = v4152;
                    }

                    const size_t v4153 = static_cast<size_t>(loop_v4140);
                    v4154 = true;
                    v4156 = ((((std::get<1>(v4139[v4106])) >> v4153) & 1u) != 0);
                }
                else
                {
                    v4154 = false;
                    v4156 = bool{};
                }

                bool v4157;
                if (v4154)
                {
                    v4157 = v4156;
                }
                else
                {
                    v4157 = false;
                }

                v4105 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4157) << v4106);
            }

            std::array<bool, 9> v4382;
            for (std::size_t v4383 = 0; v4383 < 9; ++v4383)
            {
                bool v4392;
                if (input.m_sample.m_clockRunning)
                {
                    const bool v4384 = state.m_gateBounds[v4383].m_present;
                    const double v4385 = state.m_gateBounds[v4383].m_value.m_start;
                    const double v4386 = state.m_gateBounds[v4383].m_value.m_endExclusive;
                    bool v4391;
                    if (v4384)
                    {
                        const bool v4387 = (v4385 <= input.m_sample.m_modulatedPhase);
                        bool v4390;
                        if (v4387)
                        {
                            const bool v4388 = (input.m_sample.m_modulatedPhase < v4386);
                            bool v4389;
                            if (v4388)
                            {
                                v4389 = true;
                            }
                            else
                            {
                                v4389 = false;
                            }

                            v4390 = v4389;
                        }
                        else
                        {
                            v4390 = false;
                        }

                        v4391 = v4390;
                    }
                    else
                    {
                        v4391 = false;
                    }

                    v4392 = v4391;
                }
                else
                {
                    v4392 = false;
                }

                v4382[v4383] = v4392;
            }

            unsigned short v4393{};
            for (std::size_t v4394 = 0; v4394 < 9; ++v4394)
            {
                v4393 |= static_cast<unsigned short>(static_cast<unsigned long long>(v4382[v4394]) << v4394);
            }

            unsigned char v4395{};
            for (std::size_t v4396 = 0; v4396 < 3; ++v4396)
            {
                bool v4405;
                if (((((v3970) >> v4396) & 1u) != 0))
                {
                    v4405 = true;
                }
                else
                {
                    const size_t v4397 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v4398 = (static_cast<size_t>(v4397) + static_cast<size_t>(v4396));
                    const bool v4399 = !input.m_sample.m_clockRunning;
                    bool v4404;
                    if (v4399)
                    {
                        v4404 = true;
                    }
                    else
                    {
                        const bool v4400 = !v4382[v4398];
                        bool v4403;
                        if (v4400)
                        {
                            const bool v4401 = !input.m_sample.m_transportRunning;
                            bool v4402;
                            if (v4401)
                            {
                                v4402 = true;
                            }
                            else
                            {
                                v4402 = ((((input.m_settings.m_routing.m_muted) >> v4398) & 1u) != 0);
                            }

                            v4403 = v4402;
                        }
                        else
                        {
                            v4403 = false;
                        }

                        v4404 = v4403;
                    }

                    v4405 = v4404;
                }

                v4395 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4405) << v4396);
            }

            unsigned char v4406{};
            for (std::size_t v4407 = 0; v4407 < 3; ++v4407)
            {
                bool v4416;
                if (((((v4002) >> v4407) & 1u) != 0))
                {
                    v4416 = true;
                }
                else
                {
                    const size_t v4408 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4409 = (static_cast<size_t>(v4408) + static_cast<size_t>(v4407));
                    const bool v4410 = !input.m_sample.m_clockRunning;
                    bool v4415;
                    if (v4410)
                    {
                        v4415 = true;
                    }
                    else
                    {
                        const bool v4411 = !v4382[v4409];
                        bool v4414;
                        if (v4411)
                        {
                            const bool v4412 = !input.m_sample.m_transportRunning;
                            bool v4413;
                            if (v4412)
                            {
                                v4413 = true;
                            }
                            else
                            {
                                v4413 = ((((input.m_settings.m_routing.m_muted) >> v4409) & 1u) != 0);
                            }

                            v4414 = v4413;
                        }
                        else
                        {
                            v4414 = false;
                        }

                        v4415 = v4414;
                    }

                    v4416 = v4415;
                }

                v4406 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4416) << v4407);
            }

            unsigned char v4417{};
            for (std::size_t v4418 = 0; v4418 < 3; ++v4418)
            {
                bool v4427;
                if (((((v4034) >> v4418) & 1u) != 0))
                {
                    v4427 = true;
                }
                else
                {
                    const size_t v4419 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4420 = (static_cast<size_t>(v4419) + static_cast<size_t>(v4418));
                    const bool v4421 = !input.m_sample.m_clockRunning;
                    bool v4426;
                    if (v4421)
                    {
                        v4426 = true;
                    }
                    else
                    {
                        const bool v4422 = !v4382[v4420];
                        bool v4425;
                        if (v4422)
                        {
                            const bool v4423 = !input.m_sample.m_transportRunning;
                            bool v4424;
                            if (v4423)
                            {
                                v4424 = true;
                            }
                            else
                            {
                                v4424 = ((((input.m_settings.m_routing.m_muted) >> v4420) & 1u) != 0);
                            }

                            v4425 = v4424;
                        }
                        else
                        {
                            v4425 = false;
                        }

                        v4426 = v4425;
                    }

                    v4427 = v4426;
                }

                v4417 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4427) << v4418);
            }

            v4710 = true;
            v4711 = v3965;
            v4712 = v3970;
            v4713 = v3989;
            v4714 = std::get<0>(v1876[0]);
            v4715 = v3996;
            v4716 = v3997;
            v4717 = v4002;
            v4718 = v4021;
            v4719 = std::get<0>(v1876[1]);
            v4720 = v4028;
            v4721 = v4029;
            v4722 = v4034;
            v4723 = v4053;
            v4724 = std::get<0>(v1876[2]);
            v4725 = v4060;
            v4726 = v4061;
            v4727 = v4063;
            v4728 = v4064;
            v4729 = v4065;
            v4730 = v4066;
            v4731 = v4067;
            v4732 = v4068;
            v4733 = v4069;
            v4734 = v4070;
            v4735 = v4071;
            v4736 = v4081;
            v4737 = v4082;
            v4738 = v4092;
            v4739 = v4093;
            v4740 = v4103;
            v4741 = v4104;
            v4742 = v4105;
            v4743 = input.m_change.m_rebased;
            v4744 = v4393;
            v4745 = v3965;
            v4746 = v4395;
            v4747 = v3989;
            v4748 = std::get<0>(v1876[0]);
            v4749 = v3996;
            v4750 = v3997;
            v4751 = v4406;
            v4752 = v4021;
            v4753 = std::get<0>(v1876[1]);
            v4754 = v4028;
            v4755 = v4029;
            v4756 = v4417;
            v4757 = v4053;
            v4758 = std::get<0>(v1876[2]);
            v4759 = v4060;
        }
        else
        {
            std::array<bool, 9> v4652;
            for (std::size_t v4653 = 0; v4653 < 9; ++v4653)
            {
                bool v4662;
                if (input.m_sample.m_clockRunning)
                {
                    const bool v4654 = state.m_gateBounds[v4653].m_present;
                    const double v4655 = state.m_gateBounds[v4653].m_value.m_start;
                    const double v4656 = state.m_gateBounds[v4653].m_value.m_endExclusive;
                    bool v4661;
                    if (v4654)
                    {
                        const bool v4657 = (v4655 <= input.m_sample.m_modulatedPhase);
                        bool v4660;
                        if (v4657)
                        {
                            const bool v4658 = (input.m_sample.m_modulatedPhase < v4656);
                            bool v4659;
                            if (v4658)
                            {
                                v4659 = true;
                            }
                            else
                            {
                                v4659 = false;
                            }

                            v4660 = v4659;
                        }
                        else
                        {
                            v4660 = false;
                        }

                        v4661 = v4660;
                    }
                    else
                    {
                        v4661 = false;
                    }

                    v4662 = v4661;
                }
                else
                {
                    v4662 = false;
                }

                v4652[v4653] = v4662;
            }

            unsigned short v4663{};
            for (std::size_t v4664 = 0; v4664 < 9; ++v4664)
            {
                v4663 |= static_cast<unsigned short>(static_cast<unsigned long long>(v4652[v4664]) << v4664);
            }

            unsigned char v4665{};
            for (std::size_t v4666 = 0; v4666 < 3; ++v4666)
            {
                v4665 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4666);
            }

            unsigned char v4667{};
            for (std::size_t v4668 = 0; v4668 < 3; ++v4668)
            {
                v4667 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4668);
            }

            unsigned char v4669{};
            for (std::size_t v4670 = 0; v4670 < 3; ++v4670)
            {
                bool v4679;
                if (((((v4667) >> v4670) & 1u) != 0))
                {
                    v4679 = true;
                }
                else
                {
                    const size_t v4671 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v4672 = (static_cast<size_t>(v4671) + static_cast<size_t>(v4670));
                    const bool v4673 = !input.m_sample.m_clockRunning;
                    bool v4678;
                    if (v4673)
                    {
                        v4678 = true;
                    }
                    else
                    {
                        const bool v4674 = !v4652[v4672];
                        bool v4677;
                        if (v4674)
                        {
                            const bool v4675 = !input.m_sample.m_transportRunning;
                            bool v4676;
                            if (v4675)
                            {
                                v4676 = true;
                            }
                            else
                            {
                                v4676 = ((((input.m_settings.m_routing.m_muted) >> v4672) & 1u) != 0);
                            }

                            v4677 = v4676;
                        }
                        else
                        {
                            v4677 = false;
                        }

                        v4678 = v4677;
                    }

                    v4679 = v4678;
                }

                v4669 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4679) << v4670);
            }

            unsigned char v4680{};
            for (std::size_t v4681 = 0; v4681 < 3; ++v4681)
            {
                v4680 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4681);
            }

            unsigned char v4682{};
            for (std::size_t v4683 = 0; v4683 < 3; ++v4683)
            {
                v4682 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4683);
            }

            unsigned char v4684{};
            for (std::size_t v4685 = 0; v4685 < 3; ++v4685)
            {
                bool v4694;
                if (((((v4682) >> v4685) & 1u) != 0))
                {
                    v4694 = true;
                }
                else
                {
                    const size_t v4686 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4687 = (static_cast<size_t>(v4686) + static_cast<size_t>(v4685));
                    const bool v4688 = !input.m_sample.m_clockRunning;
                    bool v4693;
                    if (v4688)
                    {
                        v4693 = true;
                    }
                    else
                    {
                        const bool v4689 = !v4652[v4687];
                        bool v4692;
                        if (v4689)
                        {
                            const bool v4690 = !input.m_sample.m_transportRunning;
                            bool v4691;
                            if (v4690)
                            {
                                v4691 = true;
                            }
                            else
                            {
                                v4691 = ((((input.m_settings.m_routing.m_muted) >> v4687) & 1u) != 0);
                            }

                            v4692 = v4691;
                        }
                        else
                        {
                            v4692 = false;
                        }

                        v4693 = v4692;
                    }

                    v4694 = v4693;
                }

                v4684 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4694) << v4685);
            }

            unsigned char v4695{};
            for (std::size_t v4696 = 0; v4696 < 3; ++v4696)
            {
                v4695 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4696);
            }

            unsigned char v4697{};
            for (std::size_t v4698 = 0; v4698 < 3; ++v4698)
            {
                v4697 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4698);
            }

            unsigned char v4699{};
            for (std::size_t v4700 = 0; v4700 < 3; ++v4700)
            {
                bool v4709;
                if (((((v4697) >> v4700) & 1u) != 0))
                {
                    v4709 = true;
                }
                else
                {
                    const size_t v4701 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4702 = (static_cast<size_t>(v4701) + static_cast<size_t>(v4700));
                    const bool v4703 = !input.m_sample.m_clockRunning;
                    bool v4708;
                    if (v4703)
                    {
                        v4708 = true;
                    }
                    else
                    {
                        const bool v4704 = !v4652[v4702];
                        bool v4707;
                        if (v4704)
                        {
                            const bool v4705 = !input.m_sample.m_transportRunning;
                            bool v4706;
                            if (v4705)
                            {
                                v4706 = true;
                            }
                            else
                            {
                                v4706 = ((((input.m_settings.m_routing.m_muted) >> v4702) & 1u) != 0);
                            }

                            v4707 = v4706;
                        }
                        else
                        {
                            v4707 = false;
                        }

                        v4708 = v4707;
                    }

                    v4709 = v4708;
                }

                v4699 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4709) << v4700);
            }

            v4710 = false;
            v4711 = static_cast<unsigned char>(0);
            v4712 = static_cast<unsigned char>(0);
            v4713 = double{};
            v4714 = bool{};
            v4715 = double{};
            v4716 = static_cast<unsigned char>(0);
            v4717 = static_cast<unsigned char>(0);
            v4718 = double{};
            v4719 = bool{};
            v4720 = double{};
            v4721 = static_cast<unsigned char>(0);
            v4722 = static_cast<unsigned char>(0);
            v4723 = double{};
            v4724 = bool{};
            v4725 = double{};
            v4726 = static_cast<unsigned short>(0);
            v4727 = false;
            v4728 = std::int64_t{};
            v4729 = unsigned{};
            v4730 = false;
            v4731 = std::int64_t{};
            v4732 = unsigned{};
            v4733 = false;
            v4734 = std::int64_t{};
            v4735 = unsigned{};
            v4736 = false;
            v4737 = static_cast<unsigned char>(0);
            v4738 = false;
            v4739 = static_cast<unsigned char>(0);
            v4740 = false;
            v4741 = static_cast<unsigned char>(0);
            v4742 = static_cast<unsigned char>(0);
            v4743 = bool{};
            v4744 = v4663;
            v4745 = v4665;
            v4746 = v4669;
            v4747 = 1.0;
            v4748 = false;
            v4749 = 0.0;
            v4750 = v4680;
            v4751 = v4684;
            v4752 = 1.0;
            v4753 = false;
            v4754 = 0.0;
            v4755 = v4695;
            v4756 = v4699;
            v4757 = 1.0;
            v4758 = false;
            v4759 = 0.0;
        }

        Output output;
        output.m_change.m_present = v4710;
        output.m_change.m_value.m_events[0].m_trigger = v4711;
        output.m_change.m_value.m_events[0].m_release = v4712;
        output.m_change.m_value.m_events[0].m_holdFactor = v4713;
        output.m_change.m_value.m_events[0].m_voiceCellCrossed = v4714;
        output.m_change.m_value.m_events[0].m_subsampleTrigger = v4715;
        output.m_change.m_value.m_events[1].m_trigger = v4716;
        output.m_change.m_value.m_events[1].m_release = v4717;
        output.m_change.m_value.m_events[1].m_holdFactor = v4718;
        output.m_change.m_value.m_events[1].m_voiceCellCrossed = v4719;
        output.m_change.m_value.m_events[1].m_subsampleTrigger = v4720;
        output.m_change.m_value.m_events[2].m_trigger = v4721;
        output.m_change.m_value.m_events[2].m_release = v4722;
        output.m_change.m_value.m_events[2].m_holdFactor = v4723;
        output.m_change.m_value.m_events[2].m_voiceCellCrossed = v4724;
        output.m_change.m_value.m_events[2].m_subsampleTrigger = v4725;
        output.m_change.m_value.m_noteStarted = v4726;
        output.m_change.m_value.m_crossings[0].m_present = v4727;
        output.m_change.m_value.m_crossings[0].m_value.m_tick = v4728;
        output.m_change.m_value.m_crossings[0].m_value.m_direction = v4729;
        output.m_change.m_value.m_crossings[1].m_present = v4730;
        output.m_change.m_value.m_crossings[1].m_value.m_tick = v4731;
        output.m_change.m_value.m_crossings[1].m_value.m_direction = v4732;
        output.m_change.m_value.m_crossings[2].m_present = v4733;
        output.m_change.m_value.m_crossings[2].m_value.m_tick = v4734;
        output.m_change.m_value.m_crossings[2].m_value.m_direction = v4735;
        output.m_change.m_value.m_enteredCellTrigger[0].m_present = v4736;
        output.m_change.m_value.m_enteredCellTrigger[0].m_value = v4737;
        output.m_change.m_value.m_enteredCellTrigger[1].m_present = v4738;
        output.m_change.m_value.m_enteredCellTrigger[1].m_value = v4739;
        output.m_change.m_value.m_enteredCellTrigger[2].m_present = v4740;
        output.m_change.m_value.m_enteredCellTrigger[2].m_value = v4741;
        output.m_change.m_value.m_rowGates = v4742;
        output.m_change.m_value.m_rebased = v4743;
        output.m_controls.m_gate = v4744;
        output.m_controls.m_ahd[0].m_events.m_trigger = v4745;
        output.m_controls.m_ahd[0].m_events.m_release = v4746;
        output.m_controls.m_ahd[0].m_events.m_holdFactor = v4747;
        output.m_controls.m_ahd[0].m_events.m_voiceCellCrossed = v4748;
        output.m_controls.m_ahd[0].m_events.m_subsampleTrigger = v4749;
        output.m_controls.m_ahd[0].m_deltas.m_deltaPhase = input.m_sample.m_deltas.m_deltaPhase;
        output.m_controls.m_ahd[0].m_deltas.m_releaseDelta = input.m_sample.m_deltas.m_releaseDelta;
        output.m_controls.m_ahd[1].m_events.m_trigger = v4750;
        output.m_controls.m_ahd[1].m_events.m_release = v4751;
        output.m_controls.m_ahd[1].m_events.m_holdFactor = v4752;
        output.m_controls.m_ahd[1].m_events.m_voiceCellCrossed = v4753;
        output.m_controls.m_ahd[1].m_events.m_subsampleTrigger = v4754;
        output.m_controls.m_ahd[1].m_deltas.m_deltaPhase = input.m_sample.m_deltas.m_deltaPhase;
        output.m_controls.m_ahd[1].m_deltas.m_releaseDelta = input.m_sample.m_deltas.m_releaseDelta;
        output.m_controls.m_ahd[2].m_events.m_trigger = v4755;
        output.m_controls.m_ahd[2].m_events.m_release = v4756;
        output.m_controls.m_ahd[2].m_events.m_holdFactor = v4757;
        output.m_controls.m_ahd[2].m_events.m_voiceCellCrossed = v4758;
        output.m_controls.m_ahd[2].m_events.m_subsampleTrigger = v4759;
        output.m_controls.m_ahd[2].m_deltas.m_deltaPhase = input.m_sample.m_deltas.m_deltaPhase;
        output.m_controls.m_ahd[2].m_deltas.m_releaseDelta = input.m_sample.m_deltas.m_releaseDelta;
        return output;
    }

};
