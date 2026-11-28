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
        bool v4594;
        unsigned char v4595;
        unsigned char v4596;
        double v4597;
        bool v4598;
        double v4599;
        unsigned char v4600;
        unsigned char v4601;
        double v4602;
        bool v4603;
        double v4604;
        unsigned char v4605;
        unsigned char v4606;
        double v4607;
        bool v4608;
        double v4609;
        unsigned short v4610;
        bool v4611;
        std::int64_t v4612;
        unsigned v4613;
        bool v4614;
        std::int64_t v4615;
        unsigned v4616;
        bool v4617;
        std::int64_t v4618;
        unsigned v4619;
        bool v4620;
        unsigned char v4621;
        bool v4622;
        unsigned char v4623;
        bool v4624;
        unsigned char v4625;
        unsigned char v4626;
        bool v4627;
        unsigned short v4628;
        unsigned char v4629;
        unsigned char v4630;
        double v4631;
        bool v4632;
        double v4633;
        unsigned char v4634;
        unsigned char v4635;
        double v4636;
        bool v4637;
        double v4638;
        unsigned char v4639;
        unsigned char v4640;
        double v4641;
        bool v4642;
        double v4643;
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
            state.m_logic.m_snd.m_chooser[0].m_lens = v244;
            state.m_logic.m_snd.m_chooser[0].m_baseStrategy = v245;
            state.m_logic.m_snd.m_chooser[0].m_strategy = v246;
            state.m_logic.m_snd.m_chooser[1].m_lens = v244;
            state.m_logic.m_snd.m_chooser[1].m_baseStrategy = v245;
            state.m_logic.m_snd.m_chooser[1].m_strategy = v246;
            state.m_logic.m_snd.m_chooser[2].m_lens = v244;
            state.m_logic.m_snd.m_chooser[2].m_baseStrategy = v245;
            state.m_logic.m_snd.m_chooser[2].m_strategy = v246;
            state.m_logic.m_snd.m_chooser[3].m_lens = v247;
            state.m_logic.m_snd.m_chooser[3].m_baseStrategy = v248;
            state.m_logic.m_snd.m_chooser[3].m_strategy = v249;
            state.m_logic.m_snd.m_chooser[4].m_lens = v247;
            state.m_logic.m_snd.m_chooser[4].m_baseStrategy = v248;
            state.m_logic.m_snd.m_chooser[4].m_strategy = v249;
            state.m_logic.m_snd.m_chooser[5].m_lens = v247;
            state.m_logic.m_snd.m_chooser[5].m_baseStrategy = v248;
            state.m_logic.m_snd.m_chooser[5].m_strategy = v249;
            state.m_logic.m_snd.m_chooser[6].m_lens = v250;
            state.m_logic.m_snd.m_chooser[6].m_baseStrategy = v251;
            state.m_logic.m_snd.m_chooser[6].m_strategy = v252;
            state.m_logic.m_snd.m_chooser[7].m_lens = v250;
            state.m_logic.m_snd.m_chooser[7].m_baseStrategy = v251;
            state.m_logic.m_snd.m_chooser[7].m_strategy = v252;
            state.m_logic.m_snd.m_chooser[8].m_lens = v250;
            state.m_logic.m_snd.m_chooser[8].m_baseStrategy = v251;
            state.m_logic.m_snd.m_chooser[8].m_strategy = v252;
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
            const bool v620 = (v613 == true);
            if (v620)
            {
                for (std::size_t v621 = 0; v621 < 64; ++v621)
                {
                    std::array<std::tuple<bool, std::tuple<size_t, bool>>, 6> v622;
                    for (std::size_t v623 = 0; v623 < 6; ++v623)
                    {
                        std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v624;
                        std::get<0>(v624[0])[0] = v196;
                        std::get<0>(v624[0])[1] = v197;
                        std::get<0>(v624[0])[2] = v198;
                        std::get<0>(v624[0])[3] = v199;
                        std::get<0>(v624[0])[4] = v200;
                        std::get<0>(v624[0])[5] = v201;
                        std::get<1>(v624[0]) = v202;
                        std::get<2>(v624[0]) = v203;
                        std::get<0>(v624[1])[0] = v204;
                        std::get<0>(v624[1])[1] = v205;
                        std::get<0>(v624[1])[2] = v206;
                        std::get<0>(v624[1])[3] = v207;
                        std::get<0>(v624[1])[4] = v208;
                        std::get<0>(v624[1])[5] = v209;
                        std::get<1>(v624[1]) = v210;
                        std::get<2>(v624[1]) = v211;
                        std::get<0>(v624[2])[0] = v212;
                        std::get<0>(v624[2])[1] = v213;
                        std::get<0>(v624[2])[2] = v214;
                        std::get<0>(v624[2])[3] = v215;
                        std::get<0>(v624[2])[4] = v216;
                        std::get<0>(v624[2])[5] = v217;
                        std::get<1>(v624[2]) = v218;
                        std::get<2>(v624[2]) = v219;
                        std::get<0>(v624[3])[0] = v220;
                        std::get<0>(v624[3])[1] = v221;
                        std::get<0>(v624[3])[2] = v222;
                        std::get<0>(v624[3])[3] = v223;
                        std::get<0>(v624[3])[4] = v224;
                        std::get<0>(v624[3])[5] = v225;
                        std::get<1>(v624[3]) = v226;
                        std::get<2>(v624[3]) = v227;
                        std::get<0>(v624[4])[0] = v228;
                        std::get<0>(v624[4])[1] = v229;
                        std::get<0>(v624[4])[2] = v230;
                        std::get<0>(v624[4])[3] = v231;
                        std::get<0>(v624[4])[4] = v232;
                        std::get<0>(v624[4])[5] = v233;
                        std::get<1>(v624[4]) = v234;
                        std::get<2>(v624[4]) = v235;
                        std::get<0>(v624[5])[0] = v236;
                        std::get<0>(v624[5])[1] = v237;
                        std::get<0>(v624[5])[2] = v238;
                        std::get<0>(v624[5])[3] = v239;
                        std::get<0>(v624[5])[4] = v240;
                        std::get<0>(v624[5])[5] = v241;
                        std::get<1>(v624[5]) = v242;
                        std::get<2>(v624[5]) = v243;
                        const bool v625 = (std::get<0>(v624[v623])[0] == 1u);
                        bool v626;
                        if (v625)
                        {
                            v626 = true;
                        }
                        else
                        {
                            v626 = false;
                        }

                        const bool v627 = !v626;
                        bool v653;
                        if (v627)
                        {
                            v653 = true;
                        }
                        else
                        {
                            std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v628;
                            std::get<0>(v628[0])[0] = v196;
                            std::get<0>(v628[0])[1] = v197;
                            std::get<0>(v628[0])[2] = v198;
                            std::get<0>(v628[0])[3] = v199;
                            std::get<0>(v628[0])[4] = v200;
                            std::get<0>(v628[0])[5] = v201;
                            std::get<1>(v628[0]) = v202;
                            std::get<2>(v628[0]) = v203;
                            std::get<0>(v628[1])[0] = v204;
                            std::get<0>(v628[1])[1] = v205;
                            std::get<0>(v628[1])[2] = v206;
                            std::get<0>(v628[1])[3] = v207;
                            std::get<0>(v628[1])[4] = v208;
                            std::get<0>(v628[1])[5] = v209;
                            std::get<1>(v628[1]) = v210;
                            std::get<2>(v628[1]) = v211;
                            std::get<0>(v628[2])[0] = v212;
                            std::get<0>(v628[2])[1] = v213;
                            std::get<0>(v628[2])[2] = v214;
                            std::get<0>(v628[2])[3] = v215;
                            std::get<0>(v628[2])[4] = v216;
                            std::get<0>(v628[2])[5] = v217;
                            std::get<1>(v628[2]) = v218;
                            std::get<2>(v628[2]) = v219;
                            std::get<0>(v628[3])[0] = v220;
                            std::get<0>(v628[3])[1] = v221;
                            std::get<0>(v628[3])[2] = v222;
                            std::get<0>(v628[3])[3] = v223;
                            std::get<0>(v628[3])[4] = v224;
                            std::get<0>(v628[3])[5] = v225;
                            std::get<1>(v628[3]) = v226;
                            std::get<2>(v628[3]) = v227;
                            std::get<0>(v628[4])[0] = v228;
                            std::get<0>(v628[4])[1] = v229;
                            std::get<0>(v628[4])[2] = v230;
                            std::get<0>(v628[4])[3] = v231;
                            std::get<0>(v628[4])[4] = v232;
                            std::get<0>(v628[4])[5] = v233;
                            std::get<1>(v628[4]) = v234;
                            std::get<2>(v628[4]) = v235;
                            std::get<0>(v628[5])[0] = v236;
                            std::get<0>(v628[5])[1] = v237;
                            std::get<0>(v628[5])[2] = v238;
                            std::get<0>(v628[5])[3] = v239;
                            std::get<0>(v628[5])[4] = v240;
                            std::get<0>(v628[5])[5] = v241;
                            std::get<1>(v628[5]) = v242;
                            std::get<2>(v628[5]) = v243;
                            const bool v629 = (std::get<0>(v628[v623])[1] == 1u);
                            bool v630;
                            if (v629)
                            {
                                v630 = true;
                            }
                            else
                            {
                                v630 = false;
                            }

                            const bool v631 = !v630;
                            bool v652;
                            if (v631)
                            {
                                v652 = true;
                            }
                            else
                            {
                                std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v632;
                                std::get<0>(v632[0])[0] = v196;
                                std::get<0>(v632[0])[1] = v197;
                                std::get<0>(v632[0])[2] = v198;
                                std::get<0>(v632[0])[3] = v199;
                                std::get<0>(v632[0])[4] = v200;
                                std::get<0>(v632[0])[5] = v201;
                                std::get<1>(v632[0]) = v202;
                                std::get<2>(v632[0]) = v203;
                                std::get<0>(v632[1])[0] = v204;
                                std::get<0>(v632[1])[1] = v205;
                                std::get<0>(v632[1])[2] = v206;
                                std::get<0>(v632[1])[3] = v207;
                                std::get<0>(v632[1])[4] = v208;
                                std::get<0>(v632[1])[5] = v209;
                                std::get<1>(v632[1]) = v210;
                                std::get<2>(v632[1]) = v211;
                                std::get<0>(v632[2])[0] = v212;
                                std::get<0>(v632[2])[1] = v213;
                                std::get<0>(v632[2])[2] = v214;
                                std::get<0>(v632[2])[3] = v215;
                                std::get<0>(v632[2])[4] = v216;
                                std::get<0>(v632[2])[5] = v217;
                                std::get<1>(v632[2]) = v218;
                                std::get<2>(v632[2]) = v219;
                                std::get<0>(v632[3])[0] = v220;
                                std::get<0>(v632[3])[1] = v221;
                                std::get<0>(v632[3])[2] = v222;
                                std::get<0>(v632[3])[3] = v223;
                                std::get<0>(v632[3])[4] = v224;
                                std::get<0>(v632[3])[5] = v225;
                                std::get<1>(v632[3]) = v226;
                                std::get<2>(v632[3]) = v227;
                                std::get<0>(v632[4])[0] = v228;
                                std::get<0>(v632[4])[1] = v229;
                                std::get<0>(v632[4])[2] = v230;
                                std::get<0>(v632[4])[3] = v231;
                                std::get<0>(v632[4])[4] = v232;
                                std::get<0>(v632[4])[5] = v233;
                                std::get<1>(v632[4]) = v234;
                                std::get<2>(v632[4]) = v235;
                                std::get<0>(v632[5])[0] = v236;
                                std::get<0>(v632[5])[1] = v237;
                                std::get<0>(v632[5])[2] = v238;
                                std::get<0>(v632[5])[3] = v239;
                                std::get<0>(v632[5])[4] = v240;
                                std::get<0>(v632[5])[5] = v241;
                                std::get<1>(v632[5]) = v242;
                                std::get<2>(v632[5]) = v243;
                                const bool v633 = (std::get<0>(v632[v623])[2] == 1u);
                                bool v634;
                                if (v633)
                                {
                                    v634 = true;
                                }
                                else
                                {
                                    v634 = false;
                                }

                                const bool v635 = !v634;
                                bool v651;
                                if (v635)
                                {
                                    v651 = true;
                                }
                                else
                                {
                                    std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v636;
                                    std::get<0>(v636[0])[0] = v196;
                                    std::get<0>(v636[0])[1] = v197;
                                    std::get<0>(v636[0])[2] = v198;
                                    std::get<0>(v636[0])[3] = v199;
                                    std::get<0>(v636[0])[4] = v200;
                                    std::get<0>(v636[0])[5] = v201;
                                    std::get<1>(v636[0]) = v202;
                                    std::get<2>(v636[0]) = v203;
                                    std::get<0>(v636[1])[0] = v204;
                                    std::get<0>(v636[1])[1] = v205;
                                    std::get<0>(v636[1])[2] = v206;
                                    std::get<0>(v636[1])[3] = v207;
                                    std::get<0>(v636[1])[4] = v208;
                                    std::get<0>(v636[1])[5] = v209;
                                    std::get<1>(v636[1]) = v210;
                                    std::get<2>(v636[1]) = v211;
                                    std::get<0>(v636[2])[0] = v212;
                                    std::get<0>(v636[2])[1] = v213;
                                    std::get<0>(v636[2])[2] = v214;
                                    std::get<0>(v636[2])[3] = v215;
                                    std::get<0>(v636[2])[4] = v216;
                                    std::get<0>(v636[2])[5] = v217;
                                    std::get<1>(v636[2]) = v218;
                                    std::get<2>(v636[2]) = v219;
                                    std::get<0>(v636[3])[0] = v220;
                                    std::get<0>(v636[3])[1] = v221;
                                    std::get<0>(v636[3])[2] = v222;
                                    std::get<0>(v636[3])[3] = v223;
                                    std::get<0>(v636[3])[4] = v224;
                                    std::get<0>(v636[3])[5] = v225;
                                    std::get<1>(v636[3]) = v226;
                                    std::get<2>(v636[3]) = v227;
                                    std::get<0>(v636[4])[0] = v228;
                                    std::get<0>(v636[4])[1] = v229;
                                    std::get<0>(v636[4])[2] = v230;
                                    std::get<0>(v636[4])[3] = v231;
                                    std::get<0>(v636[4])[4] = v232;
                                    std::get<0>(v636[4])[5] = v233;
                                    std::get<1>(v636[4]) = v234;
                                    std::get<2>(v636[4]) = v235;
                                    std::get<0>(v636[5])[0] = v236;
                                    std::get<0>(v636[5])[1] = v237;
                                    std::get<0>(v636[5])[2] = v238;
                                    std::get<0>(v636[5])[3] = v239;
                                    std::get<0>(v636[5])[4] = v240;
                                    std::get<0>(v636[5])[5] = v241;
                                    std::get<1>(v636[5]) = v242;
                                    std::get<2>(v636[5]) = v243;
                                    const bool v637 = (std::get<0>(v636[v623])[3] == 1u);
                                    bool v638;
                                    if (v637)
                                    {
                                        v638 = true;
                                    }
                                    else
                                    {
                                        v638 = false;
                                    }

                                    const bool v639 = !v638;
                                    bool v650;
                                    if (v639)
                                    {
                                        v650 = true;
                                    }
                                    else
                                    {
                                        std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v640;
                                        std::get<0>(v640[0])[0] = v196;
                                        std::get<0>(v640[0])[1] = v197;
                                        std::get<0>(v640[0])[2] = v198;
                                        std::get<0>(v640[0])[3] = v199;
                                        std::get<0>(v640[0])[4] = v200;
                                        std::get<0>(v640[0])[5] = v201;
                                        std::get<1>(v640[0]) = v202;
                                        std::get<2>(v640[0]) = v203;
                                        std::get<0>(v640[1])[0] = v204;
                                        std::get<0>(v640[1])[1] = v205;
                                        std::get<0>(v640[1])[2] = v206;
                                        std::get<0>(v640[1])[3] = v207;
                                        std::get<0>(v640[1])[4] = v208;
                                        std::get<0>(v640[1])[5] = v209;
                                        std::get<1>(v640[1]) = v210;
                                        std::get<2>(v640[1]) = v211;
                                        std::get<0>(v640[2])[0] = v212;
                                        std::get<0>(v640[2])[1] = v213;
                                        std::get<0>(v640[2])[2] = v214;
                                        std::get<0>(v640[2])[3] = v215;
                                        std::get<0>(v640[2])[4] = v216;
                                        std::get<0>(v640[2])[5] = v217;
                                        std::get<1>(v640[2]) = v218;
                                        std::get<2>(v640[2]) = v219;
                                        std::get<0>(v640[3])[0] = v220;
                                        std::get<0>(v640[3])[1] = v221;
                                        std::get<0>(v640[3])[2] = v222;
                                        std::get<0>(v640[3])[3] = v223;
                                        std::get<0>(v640[3])[4] = v224;
                                        std::get<0>(v640[3])[5] = v225;
                                        std::get<1>(v640[3]) = v226;
                                        std::get<2>(v640[3]) = v227;
                                        std::get<0>(v640[4])[0] = v228;
                                        std::get<0>(v640[4])[1] = v229;
                                        std::get<0>(v640[4])[2] = v230;
                                        std::get<0>(v640[4])[3] = v231;
                                        std::get<0>(v640[4])[4] = v232;
                                        std::get<0>(v640[4])[5] = v233;
                                        std::get<1>(v640[4]) = v234;
                                        std::get<2>(v640[4]) = v235;
                                        std::get<0>(v640[5])[0] = v236;
                                        std::get<0>(v640[5])[1] = v237;
                                        std::get<0>(v640[5])[2] = v238;
                                        std::get<0>(v640[5])[3] = v239;
                                        std::get<0>(v640[5])[4] = v240;
                                        std::get<0>(v640[5])[5] = v241;
                                        std::get<1>(v640[5]) = v242;
                                        std::get<2>(v640[5]) = v243;
                                        const bool v641 = (std::get<0>(v640[v623])[4] == 1u);
                                        bool v642;
                                        if (v641)
                                        {
                                            v642 = true;
                                        }
                                        else
                                        {
                                            v642 = false;
                                        }

                                        const bool v643 = !v642;
                                        bool v649;
                                        if (v643)
                                        {
                                            v649 = true;
                                        }
                                        else
                                        {
                                            std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v644;
                                            std::get<0>(v644[0])[0] = v196;
                                            std::get<0>(v644[0])[1] = v197;
                                            std::get<0>(v644[0])[2] = v198;
                                            std::get<0>(v644[0])[3] = v199;
                                            std::get<0>(v644[0])[4] = v200;
                                            std::get<0>(v644[0])[5] = v201;
                                            std::get<1>(v644[0]) = v202;
                                            std::get<2>(v644[0]) = v203;
                                            std::get<0>(v644[1])[0] = v204;
                                            std::get<0>(v644[1])[1] = v205;
                                            std::get<0>(v644[1])[2] = v206;
                                            std::get<0>(v644[1])[3] = v207;
                                            std::get<0>(v644[1])[4] = v208;
                                            std::get<0>(v644[1])[5] = v209;
                                            std::get<1>(v644[1]) = v210;
                                            std::get<2>(v644[1]) = v211;
                                            std::get<0>(v644[2])[0] = v212;
                                            std::get<0>(v644[2])[1] = v213;
                                            std::get<0>(v644[2])[2] = v214;
                                            std::get<0>(v644[2])[3] = v215;
                                            std::get<0>(v644[2])[4] = v216;
                                            std::get<0>(v644[2])[5] = v217;
                                            std::get<1>(v644[2]) = v218;
                                            std::get<2>(v644[2]) = v219;
                                            std::get<0>(v644[3])[0] = v220;
                                            std::get<0>(v644[3])[1] = v221;
                                            std::get<0>(v644[3])[2] = v222;
                                            std::get<0>(v644[3])[3] = v223;
                                            std::get<0>(v644[3])[4] = v224;
                                            std::get<0>(v644[3])[5] = v225;
                                            std::get<1>(v644[3]) = v226;
                                            std::get<2>(v644[3]) = v227;
                                            std::get<0>(v644[4])[0] = v228;
                                            std::get<0>(v644[4])[1] = v229;
                                            std::get<0>(v644[4])[2] = v230;
                                            std::get<0>(v644[4])[3] = v231;
                                            std::get<0>(v644[4])[4] = v232;
                                            std::get<0>(v644[4])[5] = v233;
                                            std::get<1>(v644[4]) = v234;
                                            std::get<2>(v644[4]) = v235;
                                            std::get<0>(v644[5])[0] = v236;
                                            std::get<0>(v644[5])[1] = v237;
                                            std::get<0>(v644[5])[2] = v238;
                                            std::get<0>(v644[5])[3] = v239;
                                            std::get<0>(v644[5])[4] = v240;
                                            std::get<0>(v644[5])[5] = v241;
                                            std::get<1>(v644[5]) = v242;
                                            std::get<2>(v644[5]) = v243;
                                            const bool v645 = (std::get<0>(v644[v623])[5] == 1u);
                                            bool v646;
                                            if (v645)
                                            {
                                                v646 = true;
                                            }
                                            else
                                            {
                                                v646 = false;
                                            }

                                            const bool v647 = !v646;
                                            bool v648;
                                            if (v647)
                                            {
                                                v648 = true;
                                            }
                                            else
                                            {
                                                v648 = false;
                                            }

                                            v649 = v648;
                                        }

                                        v650 = v649;
                                    }

                                    v651 = v650;
                                }

                                v652 = v651;
                            }

                            v653 = v652;
                        }

                        const bool v654 = (v653 == true);
                        bool v670;
                        size_t v671;
                        bool v672;
                        if (v654)
                        {
                            std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v655;
                            std::get<0>(v655[0])[0] = v196;
                            std::get<0>(v655[0])[1] = v197;
                            std::get<0>(v655[0])[2] = v198;
                            std::get<0>(v655[0])[3] = v199;
                            std::get<0>(v655[0])[4] = v200;
                            std::get<0>(v655[0])[5] = v201;
                            std::get<1>(v655[0]) = v202;
                            std::get<2>(v655[0]) = v203;
                            std::get<0>(v655[1])[0] = v204;
                            std::get<0>(v655[1])[1] = v205;
                            std::get<0>(v655[1])[2] = v206;
                            std::get<0>(v655[1])[3] = v207;
                            std::get<0>(v655[1])[4] = v208;
                            std::get<0>(v655[1])[5] = v209;
                            std::get<1>(v655[1]) = v210;
                            std::get<2>(v655[1]) = v211;
                            std::get<0>(v655[2])[0] = v212;
                            std::get<0>(v655[2])[1] = v213;
                            std::get<0>(v655[2])[2] = v214;
                            std::get<0>(v655[2])[3] = v215;
                            std::get<0>(v655[2])[4] = v216;
                            std::get<0>(v655[2])[5] = v217;
                            std::get<1>(v655[2]) = v218;
                            std::get<2>(v655[2]) = v219;
                            std::get<0>(v655[3])[0] = v220;
                            std::get<0>(v655[3])[1] = v221;
                            std::get<0>(v655[3])[2] = v222;
                            std::get<0>(v655[3])[3] = v223;
                            std::get<0>(v655[3])[4] = v224;
                            std::get<0>(v655[3])[5] = v225;
                            std::get<1>(v655[3]) = v226;
                            std::get<2>(v655[3]) = v227;
                            std::get<0>(v655[4])[0] = v228;
                            std::get<0>(v655[4])[1] = v229;
                            std::get<0>(v655[4])[2] = v230;
                            std::get<0>(v655[4])[3] = v231;
                            std::get<0>(v655[4])[4] = v232;
                            std::get<0>(v655[4])[5] = v233;
                            std::get<1>(v655[4]) = v234;
                            std::get<2>(v655[4]) = v235;
                            std::get<0>(v655[5])[0] = v236;
                            std::get<0>(v655[5])[1] = v237;
                            std::get<0>(v655[5])[2] = v238;
                            std::get<0>(v655[5])[3] = v239;
                            std::get<0>(v655[5])[4] = v240;
                            std::get<0>(v655[5])[5] = v241;
                            std::get<1>(v655[5]) = v242;
                            std::get<2>(v655[5]) = v243;
                            std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v656;
                            std::get<0>(v656[0])[0] = v196;
                            std::get<0>(v656[0])[1] = v197;
                            std::get<0>(v656[0])[2] = v198;
                            std::get<0>(v656[0])[3] = v199;
                            std::get<0>(v656[0])[4] = v200;
                            std::get<0>(v656[0])[5] = v201;
                            std::get<1>(v656[0]) = v202;
                            std::get<2>(v656[0]) = v203;
                            std::get<0>(v656[1])[0] = v204;
                            std::get<0>(v656[1])[1] = v205;
                            std::get<0>(v656[1])[2] = v206;
                            std::get<0>(v656[1])[3] = v207;
                            std::get<0>(v656[1])[4] = v208;
                            std::get<0>(v656[1])[5] = v209;
                            std::get<1>(v656[1]) = v210;
                            std::get<2>(v656[1]) = v211;
                            std::get<0>(v656[2])[0] = v212;
                            std::get<0>(v656[2])[1] = v213;
                            std::get<0>(v656[2])[2] = v214;
                            std::get<0>(v656[2])[3] = v215;
                            std::get<0>(v656[2])[4] = v216;
                            std::get<0>(v656[2])[5] = v217;
                            std::get<1>(v656[2]) = v218;
                            std::get<2>(v656[2]) = v219;
                            std::get<0>(v656[3])[0] = v220;
                            std::get<0>(v656[3])[1] = v221;
                            std::get<0>(v656[3])[2] = v222;
                            std::get<0>(v656[3])[3] = v223;
                            std::get<0>(v656[3])[4] = v224;
                            std::get<0>(v656[3])[5] = v225;
                            std::get<1>(v656[3]) = v226;
                            std::get<2>(v656[3]) = v227;
                            std::get<0>(v656[4])[0] = v228;
                            std::get<0>(v656[4])[1] = v229;
                            std::get<0>(v656[4])[2] = v230;
                            std::get<0>(v656[4])[3] = v231;
                            std::get<0>(v656[4])[4] = v232;
                            std::get<0>(v656[4])[5] = v233;
                            std::get<1>(v656[4]) = v234;
                            std::get<2>(v656[4]) = v235;
                            std::get<0>(v656[5])[0] = v236;
                            std::get<0>(v656[5])[1] = v237;
                            std::get<0>(v656[5])[2] = v238;
                            std::get<0>(v656[5])[3] = v239;
                            std::get<0>(v656[5])[4] = v240;
                            std::get<0>(v656[5])[5] = v241;
                            std::get<1>(v656[5]) = v242;
                            std::get<2>(v656[5]) = v243;
                            [[maybe_unused]] size_t loop_v657;
                            loop_v657 = 0;
                            for (std::size_t v658 = 0; v658 < 6; ++v658)
                            {
                                std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v659;
                                std::get<0>(v659[0])[0] = v196;
                                std::get<0>(v659[0])[1] = v197;
                                std::get<0>(v659[0])[2] = v198;
                                std::get<0>(v659[0])[3] = v199;
                                std::get<0>(v659[0])[4] = v200;
                                std::get<0>(v659[0])[5] = v201;
                                std::get<1>(v659[0]) = v202;
                                std::get<2>(v659[0]) = v203;
                                std::get<0>(v659[1])[0] = v204;
                                std::get<0>(v659[1])[1] = v205;
                                std::get<0>(v659[1])[2] = v206;
                                std::get<0>(v659[1])[3] = v207;
                                std::get<0>(v659[1])[4] = v208;
                                std::get<0>(v659[1])[5] = v209;
                                std::get<1>(v659[1]) = v210;
                                std::get<2>(v659[1]) = v211;
                                std::get<0>(v659[2])[0] = v212;
                                std::get<0>(v659[2])[1] = v213;
                                std::get<0>(v659[2])[2] = v214;
                                std::get<0>(v659[2])[3] = v215;
                                std::get<0>(v659[2])[4] = v216;
                                std::get<0>(v659[2])[5] = v217;
                                std::get<1>(v659[2]) = v218;
                                std::get<2>(v659[2]) = v219;
                                std::get<0>(v659[3])[0] = v220;
                                std::get<0>(v659[3])[1] = v221;
                                std::get<0>(v659[3])[2] = v222;
                                std::get<0>(v659[3])[3] = v223;
                                std::get<0>(v659[3])[4] = v224;
                                std::get<0>(v659[3])[5] = v225;
                                std::get<1>(v659[3]) = v226;
                                std::get<2>(v659[3]) = v227;
                                std::get<0>(v659[4])[0] = v228;
                                std::get<0>(v659[4])[1] = v229;
                                std::get<0>(v659[4])[2] = v230;
                                std::get<0>(v659[4])[3] = v231;
                                std::get<0>(v659[4])[4] = v232;
                                std::get<0>(v659[4])[5] = v233;
                                std::get<1>(v659[4]) = v234;
                                std::get<2>(v659[4]) = v235;
                                std::get<0>(v659[5])[0] = v236;
                                std::get<0>(v659[5])[1] = v237;
                                std::get<0>(v659[5])[2] = v238;
                                std::get<0>(v659[5])[3] = v239;
                                std::get<0>(v659[5])[4] = v240;
                                std::get<0>(v659[5])[5] = v241;
                                std::get<1>(v659[5]) = v242;
                                std::get<2>(v659[5]) = v243;
                                bool v666;
                                if (std::get<0>(v659[v623])[v658] == 0u)
                                {
                                    const unsigned char v660 = static_cast<unsigned char>(v621);
                                    const bool v661 = (((static_cast<unsigned long long>(v660) >> v658) & 1u) != 0);
                                    const bool v662 = !v661;
                                    v666 = v662;
                                }
                                else
                                {
                                    bool v665;
                                    if (std::get<0>(v659[v623])[v658] == 1u)
                                    {
                                        v665 = false;
                                    }
                                    else
                                    {
                                        const unsigned char v663 = static_cast<unsigned char>(v621);
                                        const bool v664 = (((static_cast<unsigned long long>(v663) >> v658) & 1u) != 0);
                                        v665 = v664;
                                    }

                                    v666 = v665;
                                }

                                const bool v667 = (v666 == true);
                                size_t v669;
                                if (v667)
                                {
                                    const size_t v668 = CodegenInteger::Add<size_t>(loop_v657, 1);
                                    v669 = v668;
                                }
                                else
                                {
                                    v669 = loop_v657;
                                }

                                loop_v657 = v669;
                            }

                            v670 = true;
                            v671 = std::get<2>(v655[v623]);
                            v672 = ((((std::get<1>(v656[v623])) >> loop_v657) & 1u) != 0);
                        }
                        else
                        {
                            v670 = false;
                            v671 = size_t{};
                            v672 = bool{};
                        }

                        std::get<0>(v622[v623]) = v670;
                        std::get<0>(std::get<1>(v622[v623])) = v671;
                        std::get<1>(std::get<1>(v622[v623])) = v672;
                    }

                    std::array<std::uint8_t, 3> v673;
                    for (std::size_t v674 = 0; v674 < 3; ++v674)
                    {
                        [[maybe_unused]] size_t loop_v675;
                        loop_v675 = 0;
                        for (std::size_t v676 = 0; v676 < 6; ++v676)
                        {
                            bool v680;
                            if (std::get<0>(v622[v676]))
                            {
                                const bool v677 = (std::get<0>(std::get<1>(v622[v676])) == v674);
                                bool v678;
                                if (v677)
                                {
                                    v678 = true;
                                }
                                else
                                {
                                    v678 = false;
                                }

                                bool v679;
                                if (v678)
                                {
                                    v679 = std::get<1>(std::get<1>(v622[v676]));
                                }
                                else
                                {
                                    v679 = false;
                                }

                                v680 = v679;
                            }
                            else
                            {
                                v680 = false;
                            }

                            const bool v681 = (v680 == true);
                            size_t v683;
                            if (v681)
                            {
                                const size_t v682 = CodegenInteger::Add<size_t>(loop_v675, 1);
                                v683 = v682;
                            }
                            else
                            {
                                v683 = loop_v675;
                            }

                            loop_v675 = v683;
                        }

                        const std::uint8_t v684 = static_cast<std::uint8_t>(loop_v675);
                        v673[v674] = v684;
                    }

                    std::array<std::uint8_t, 3> v685;
                    for (std::size_t v686 = 0; v686 < 3; ++v686)
                    {
                        [[maybe_unused]] size_t loop_v687;
                        loop_v687 = 0;
                        for (std::size_t v688 = 0; v688 < 6; ++v688)
                        {
                            bool v691;
                            if (std::get<0>(v622[v688]))
                            {
                                const bool v689 = (std::get<0>(std::get<1>(v622[v688])) == v686);
                                bool v690;
                                if (v689)
                                {
                                    v690 = true;
                                }
                                else
                                {
                                    v690 = false;
                                }

                                v691 = v690;
                            }
                            else
                            {
                                v691 = false;
                            }

                            const bool v692 = (v691 == true);
                            size_t v694;
                            if (v692)
                            {
                                const size_t v693 = CodegenInteger::Add<size_t>(loop_v687, 1);
                                v694 = v693;
                            }
                            else
                            {
                                v694 = loop_v687;
                            }

                            loop_v687 = v694;
                        }

                        const std::uint8_t v695 = static_cast<std::uint8_t>(loop_v687);
                        v685[v686] = v695;
                    }

                    unsigned v699;
                    if (std::get<0>(v622[0]))
                    {
                        const bool v696 = (std::get<1>(std::get<1>(v622[0])) == true);
                        unsigned v698;
                        if (v696)
                        {
                            std::array<unsigned, 3> v697;
                            v697[0] = v614;
                            v697[1] = v615;
                            v697[2] = v616;
                            v698 = v697[std::get<0>(std::get<1>(v622[0]))];
                        }
                        else
                        {
                            v698 = 0u;
                        }

                        v699 = v698;
                    }
                    else
                    {
                        v699 = 0u;
                    }

                    size_t v731;
                    size_t v732;
                    if (v699 == 0u)
                    {
                        v731 = 1;
                        v732 = 1;
                    }
                    else
                    {
                        size_t v727;
                        size_t v728;
                        if (v699 == 1u)
                        {
                            v727 = 1;
                            v728 = 1;
                        }
                        else
                        {
                            size_t v724;
                            size_t v725;
                            if (v699 == 2u)
                            {
                                v724 = 3;
                                v725 = 2;
                            }
                            else
                            {
                                size_t v721;
                                size_t v722;
                                if (v699 == 3u)
                                {
                                    v721 = 5;
                                    v722 = 4;
                                }
                                else
                                {
                                    size_t v718;
                                    size_t v719;
                                    if (v699 == 4u)
                                    {
                                        v718 = 4;
                                        v719 = 3;
                                    }
                                    else
                                    {
                                        size_t v715;
                                        size_t v716;
                                        if (v699 == 5u)
                                        {
                                            v715 = 6;
                                            v716 = 5;
                                        }
                                        else
                                        {
                                            size_t v712;
                                            size_t v713;
                                            if (v699 == 6u)
                                            {
                                                v712 = 9;
                                                v713 = 8;
                                            }
                                            else
                                            {
                                                size_t v709;
                                                size_t v710;
                                                if (v699 == 7u)
                                                {
                                                    v709 = 16;
                                                    v710 = 15;
                                                }
                                                else
                                                {
                                                    size_t v706;
                                                    size_t v707;
                                                    if (v699 == 8u)
                                                    {
                                                        v706 = 7;
                                                        v707 = 4;
                                                    }
                                                    else
                                                    {
                                                        size_t v703;
                                                        size_t v704;
                                                        if (v699 == 9u)
                                                        {
                                                            v703 = 11;
                                                            v704 = 8;
                                                        }
                                                        else
                                                        {
                                                            size_t v700;
                                                            size_t v701;
                                                            if (v699 == 10u)
                                                            {
                                                                v700 = 13;
                                                                v701 = 8;
                                                            }
                                                            else
                                                            {
                                                                v700 = 31;
                                                                v701 = 16;
                                                            }

                                                            v703 = v700;
                                                            v704 = v701;
                                                        }

                                                        v706 = v703;
                                                        v707 = v704;
                                                    }

                                                    v709 = v706;
                                                    v710 = v707;
                                                }

                                                v712 = v709;
                                                v713 = v710;
                                            }

                                            v715 = v712;
                                            v716 = v713;
                                        }

                                        v718 = v715;
                                        v719 = v716;
                                    }

                                    v721 = v718;
                                    v722 = v719;
                                }

                                v724 = v721;
                                v725 = v722;
                            }

                            v727 = v724;
                            v728 = v725;
                        }

                        v731 = v727;
                        v732 = v728;
                    }

                    unsigned v738;
                    if (std::get<0>(v622[1]))
                    {
                        const bool v735 = (std::get<1>(std::get<1>(v622[1])) == true);
                        unsigned v737;
                        if (v735)
                        {
                            std::array<unsigned, 3> v736;
                            v736[0] = v614;
                            v736[1] = v615;
                            v736[2] = v616;
                            v737 = v736[std::get<0>(std::get<1>(v622[1]))];
                        }
                        else
                        {
                            v737 = 0u;
                        }

                        v738 = v737;
                    }
                    else
                    {
                        v738 = 0u;
                    }

                    size_t v770;
                    size_t v771;
                    if (v738 == 0u)
                    {
                        v770 = 1;
                        v771 = 1;
                    }
                    else
                    {
                        size_t v766;
                        size_t v767;
                        if (v738 == 1u)
                        {
                            v766 = 1;
                            v767 = 1;
                        }
                        else
                        {
                            size_t v763;
                            size_t v764;
                            if (v738 == 2u)
                            {
                                v763 = 3;
                                v764 = 2;
                            }
                            else
                            {
                                size_t v760;
                                size_t v761;
                                if (v738 == 3u)
                                {
                                    v760 = 5;
                                    v761 = 4;
                                }
                                else
                                {
                                    size_t v757;
                                    size_t v758;
                                    if (v738 == 4u)
                                    {
                                        v757 = 4;
                                        v758 = 3;
                                    }
                                    else
                                    {
                                        size_t v754;
                                        size_t v755;
                                        if (v738 == 5u)
                                        {
                                            v754 = 6;
                                            v755 = 5;
                                        }
                                        else
                                        {
                                            size_t v751;
                                            size_t v752;
                                            if (v738 == 6u)
                                            {
                                                v751 = 9;
                                                v752 = 8;
                                            }
                                            else
                                            {
                                                size_t v748;
                                                size_t v749;
                                                if (v738 == 7u)
                                                {
                                                    v748 = 16;
                                                    v749 = 15;
                                                }
                                                else
                                                {
                                                    size_t v745;
                                                    size_t v746;
                                                    if (v738 == 8u)
                                                    {
                                                        v745 = 7;
                                                        v746 = 4;
                                                    }
                                                    else
                                                    {
                                                        size_t v742;
                                                        size_t v743;
                                                        if (v738 == 9u)
                                                        {
                                                            v742 = 11;
                                                            v743 = 8;
                                                        }
                                                        else
                                                        {
                                                            size_t v739;
                                                            size_t v740;
                                                            if (v738 == 10u)
                                                            {
                                                                v739 = 13;
                                                                v740 = 8;
                                                            }
                                                            else
                                                            {
                                                                v739 = 31;
                                                                v740 = 16;
                                                            }

                                                            v742 = v739;
                                                            v743 = v740;
                                                        }

                                                        v745 = v742;
                                                        v746 = v743;
                                                    }

                                                    v748 = v745;
                                                    v749 = v746;
                                                }

                                                v751 = v748;
                                                v752 = v749;
                                            }

                                            v754 = v751;
                                            v755 = v752;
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

                        v770 = v766;
                        v771 = v767;
                    }

                    const size_t v774 = (static_cast<size_t>(v731) * static_cast<size_t>(v770));
                    const size_t v775 = (static_cast<size_t>(v732) * static_cast<size_t>(v771));
                    const size_t v776 = (v775 + v775);
                    unsigned v780;
                    if (std::get<0>(v622[0]))
                    {
                        const bool v777 = (std::get<1>(std::get<1>(v622[0])) == true);
                        unsigned v779;
                        if (v777)
                        {
                            std::array<unsigned, 3> v778;
                            v778[0] = v614;
                            v778[1] = v615;
                            v778[2] = v616;
                            v779 = v778[std::get<0>(std::get<1>(v622[0]))];
                        }
                        else
                        {
                            v779 = 0u;
                        }

                        v780 = v779;
                    }
                    else
                    {
                        v780 = 0u;
                    }

                    size_t v814;
                    if (v780 == 0u)
                    {
                        v814 = 0;
                    }
                    else
                    {
                        size_t v810;
                        if (v780 == 1u)
                        {
                            v810 = 1;
                        }
                        else
                        {
                            if (v780 == 2u)
                            {
                            }
                            else
                            {
                                if (v780 == 3u)
                                {
                                }
                                else
                                {
                                    if (v780 == 4u)
                                    {
                                    }
                                    else
                                    {
                                        if (v780 == 5u)
                                        {
                                        }
                                        else
                                        {
                                            if (v780 == 6u)
                                            {
                                            }
                                            else
                                            {
                                                if (v780 == 7u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v780 == 8u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v780 == 9u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                            if (v780 == 10u)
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

                            v810 = 0;
                        }

                        v814 = v810;
                    }

                    unsigned v819;
                    if (std::get<0>(v622[1]))
                    {
                        const bool v816 = (std::get<1>(std::get<1>(v622[1])) == true);
                        unsigned v818;
                        if (v816)
                        {
                            std::array<unsigned, 3> v817;
                            v817[0] = v614;
                            v817[1] = v615;
                            v817[2] = v616;
                            v818 = v817[std::get<0>(std::get<1>(v622[1]))];
                        }
                        else
                        {
                            v818 = 0u;
                        }

                        v819 = v818;
                    }
                    else
                    {
                        v819 = 0u;
                    }

                    size_t v853;
                    if (v819 == 0u)
                    {
                        v853 = 0;
                    }
                    else
                    {
                        size_t v849;
                        if (v819 == 1u)
                        {
                            v849 = 1;
                        }
                        else
                        {
                            if (v819 == 2u)
                            {
                            }
                            else
                            {
                                if (v819 == 3u)
                                {
                                }
                                else
                                {
                                    if (v819 == 4u)
                                    {
                                    }
                                    else
                                    {
                                        if (v819 == 5u)
                                        {
                                        }
                                        else
                                        {
                                            if (v819 == 6u)
                                            {
                                            }
                                            else
                                            {
                                                if (v819 == 7u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v819 == 8u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v819 == 9u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                            if (v819 == 10u)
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

                            v849 = 0;
                        }

                        v853 = v849;
                    }

                    const size_t v855 = (v814 + v853);
                    unsigned v859;
                    if (std::get<0>(v622[0]))
                    {
                        const bool v856 = (std::get<1>(std::get<1>(v622[0])) == true);
                        unsigned v858;
                        if (v856)
                        {
                            std::array<unsigned, 3> v857;
                            v857[0] = v614;
                            v857[1] = v615;
                            v857[2] = v616;
                            v858 = v857[std::get<0>(std::get<1>(v622[0]))];
                        }
                        else
                        {
                            v858 = 0u;
                        }

                        v859 = v858;
                    }
                    else
                    {
                        v859 = 0u;
                    }

                    double v894;
                    if (v859 == 0u)
                    {
                        v894 = 0.0;
                    }
                    else
                    {
                        double v890;
                        if (v859 == 1u)
                        {
                            v890 = 0.0;
                        }
                        else
                        {
                            double v886;
                            if (v859 == 2u)
                            {
                                v886 = 0x12b803473f7ad1p-53;
                            }
                            else
                            {
                                double v883;
                                if (v859 == 3u)
                                {
                                    v883 = 0x149a784bcd1b8bp-54;
                                }
                                else
                                {
                                    double v880;
                                    if (v859 == 4u)
                                    {
                                        v880 = 0x1a8ff971810a5ep-54;
                                    }
                                    else
                                    {
                                        double v877;
                                        if (v859 == 5u)
                                        {
                                            v877 = 0x10d58e42b1da17p-54;
                                        }
                                        else
                                        {
                                            double v874;
                                            if (v859 == 6u)
                                            {
                                                v874 = 0x15c01a39fbd688p-55;
                                            }
                                            else
                                            {
                                                double v871;
                                                if (v859 == 7u)
                                                {
                                                    v871 = 0x17d60496cfbb4cp-56;
                                                }
                                                else
                                                {
                                                    double v868;
                                                    if (v859 == 8u)
                                                    {
                                                        v868 = 0x19d5d9fd5010b3p-53;
                                                    }
                                                    else
                                                    {
                                                        double v865;
                                                        if (v859 == 9u)
                                                        {
                                                            v865 = 0x1d6753e032ea0fp-54;
                                                        }
                                                        else
                                                        {
                                                            double v862;
                                                            if (v859 == 10u)
                                                            {
                                                                v862 = 0x166a008e4788ccp-53;
                                                            }
                                                            else
                                                            {
                                                                v862 = 0x1e88c6b3626a73p-53;
                                                            }

                                                            v865 = v862;
                                                        }

                                                        v868 = v865;
                                                    }

                                                    v871 = v868;
                                                }

                                                v874 = v871;
                                            }

                                            v877 = v874;
                                        }

                                        v880 = v877;
                                    }

                                    v883 = v880;
                                }

                                v886 = v883;
                            }

                            v890 = v886;
                        }

                        v894 = v890;
                    }

                    unsigned v898;
                    if (std::get<0>(v622[1]))
                    {
                        const bool v895 = (std::get<1>(std::get<1>(v622[1])) == true);
                        unsigned v897;
                        if (v895)
                        {
                            std::array<unsigned, 3> v896;
                            v896[0] = v614;
                            v896[1] = v615;
                            v896[2] = v616;
                            v897 = v896[std::get<0>(std::get<1>(v622[1]))];
                        }
                        else
                        {
                            v897 = 0u;
                        }

                        v898 = v897;
                    }
                    else
                    {
                        v898 = 0u;
                    }

                    double v933;
                    if (v898 == 0u)
                    {
                        v933 = 0.0;
                    }
                    else
                    {
                        double v929;
                        if (v898 == 1u)
                        {
                            v929 = 0.0;
                        }
                        else
                        {
                            double v925;
                            if (v898 == 2u)
                            {
                                v925 = 0x12b803473f7ad1p-53;
                            }
                            else
                            {
                                double v922;
                                if (v898 == 3u)
                                {
                                    v922 = 0x149a784bcd1b8bp-54;
                                }
                                else
                                {
                                    double v919;
                                    if (v898 == 4u)
                                    {
                                        v919 = 0x1a8ff971810a5ep-54;
                                    }
                                    else
                                    {
                                        double v916;
                                        if (v898 == 5u)
                                        {
                                            v916 = 0x10d58e42b1da17p-54;
                                        }
                                        else
                                        {
                                            double v913;
                                            if (v898 == 6u)
                                            {
                                                v913 = 0x15c01a39fbd688p-55;
                                            }
                                            else
                                            {
                                                double v910;
                                                if (v898 == 7u)
                                                {
                                                    v910 = 0x17d60496cfbb4cp-56;
                                                }
                                                else
                                                {
                                                    double v907;
                                                    if (v898 == 8u)
                                                    {
                                                        v907 = 0x19d5d9fd5010b3p-53;
                                                    }
                                                    else
                                                    {
                                                        double v904;
                                                        if (v898 == 9u)
                                                        {
                                                            v904 = 0x1d6753e032ea0fp-54;
                                                        }
                                                        else
                                                        {
                                                            double v901;
                                                            if (v898 == 10u)
                                                            {
                                                                v901 = 0x166a008e4788ccp-53;
                                                            }
                                                            else
                                                            {
                                                                v901 = 0x1e88c6b3626a73p-53;
                                                            }

                                                            v904 = v901;
                                                        }

                                                        v907 = v904;
                                                    }

                                                    v910 = v907;
                                                }

                                                v913 = v910;
                                            }

                                            v916 = v913;
                                        }

                                        v919 = v916;
                                    }

                                    v922 = v919;
                                }

                                v925 = v922;
                            }

                            v929 = v925;
                        }

                        v933 = v929;
                    }

                    const double v934 = (v894 + v933);
                    const bool v935 = (v776 <= v774);
                    size_t v942;
                    size_t v943;
                    double v944;
                    if (v935)
                    {
                        const size_t v936 = (v855 + 1);
                        const bool v937 = (v774 == v776);
                        bool v938;
                        if (v937)
                        {
                            v938 = true;
                        }
                        else
                        {
                            v938 = false;
                        }

                        const bool v939 = (v938 == true);
                        double v941;
                        if (v939)
                        {
                            v941 = 0.0;
                        }
                        else
                        {
                            const double v940 = (v934 - 1.0);
                            v941 = v940;
                        }

                        v942 = v776;
                        v943 = v936;
                        v944 = v941;
                    }
                    else
                    {
                        v942 = v775;
                        v943 = v855;
                        v944 = v934;
                    }

                    unsigned v948;
                    if (std::get<0>(v622[2]))
                    {
                        const bool v945 = (std::get<1>(std::get<1>(v622[2])) == true);
                        unsigned v947;
                        if (v945)
                        {
                            std::array<unsigned, 3> v946;
                            v946[0] = v614;
                            v946[1] = v615;
                            v946[2] = v616;
                            v947 = v946[std::get<0>(std::get<1>(v622[2]))];
                        }
                        else
                        {
                            v947 = 0u;
                        }

                        v948 = v947;
                    }
                    else
                    {
                        v948 = 0u;
                    }

                    size_t v980;
                    size_t v981;
                    if (v948 == 0u)
                    {
                        v980 = 1;
                        v981 = 1;
                    }
                    else
                    {
                        size_t v976;
                        size_t v977;
                        if (v948 == 1u)
                        {
                            v976 = 1;
                            v977 = 1;
                        }
                        else
                        {
                            size_t v973;
                            size_t v974;
                            if (v948 == 2u)
                            {
                                v973 = 3;
                                v974 = 2;
                            }
                            else
                            {
                                size_t v970;
                                size_t v971;
                                if (v948 == 3u)
                                {
                                    v970 = 5;
                                    v971 = 4;
                                }
                                else
                                {
                                    size_t v967;
                                    size_t v968;
                                    if (v948 == 4u)
                                    {
                                        v967 = 4;
                                        v968 = 3;
                                    }
                                    else
                                    {
                                        size_t v964;
                                        size_t v965;
                                        if (v948 == 5u)
                                        {
                                            v964 = 6;
                                            v965 = 5;
                                        }
                                        else
                                        {
                                            size_t v961;
                                            size_t v962;
                                            if (v948 == 6u)
                                            {
                                                v961 = 9;
                                                v962 = 8;
                                            }
                                            else
                                            {
                                                size_t v958;
                                                size_t v959;
                                                if (v948 == 7u)
                                                {
                                                    v958 = 16;
                                                    v959 = 15;
                                                }
                                                else
                                                {
                                                    size_t v955;
                                                    size_t v956;
                                                    if (v948 == 8u)
                                                    {
                                                        v955 = 7;
                                                        v956 = 4;
                                                    }
                                                    else
                                                    {
                                                        size_t v952;
                                                        size_t v953;
                                                        if (v948 == 9u)
                                                        {
                                                            v952 = 11;
                                                            v953 = 8;
                                                        }
                                                        else
                                                        {
                                                            size_t v949;
                                                            size_t v950;
                                                            if (v948 == 10u)
                                                            {
                                                                v949 = 13;
                                                                v950 = 8;
                                                            }
                                                            else
                                                            {
                                                                v949 = 31;
                                                                v950 = 16;
                                                            }

                                                            v952 = v949;
                                                            v953 = v950;
                                                        }

                                                        v955 = v952;
                                                        v956 = v953;
                                                    }

                                                    v958 = v955;
                                                    v959 = v956;
                                                }

                                                v961 = v958;
                                                v962 = v959;
                                            }

                                            v964 = v961;
                                            v965 = v962;
                                        }

                                        v967 = v964;
                                        v968 = v965;
                                    }

                                    v970 = v967;
                                    v971 = v968;
                                }

                                v973 = v970;
                                v974 = v971;
                            }

                            v976 = v973;
                            v977 = v974;
                        }

                        v980 = v976;
                        v981 = v977;
                    }

                    unsigned v987;
                    if (std::get<0>(v622[3]))
                    {
                        const bool v984 = (std::get<1>(std::get<1>(v622[3])) == true);
                        unsigned v986;
                        if (v984)
                        {
                            std::array<unsigned, 3> v985;
                            v985[0] = v614;
                            v985[1] = v615;
                            v985[2] = v616;
                            v986 = v985[std::get<0>(std::get<1>(v622[3]))];
                        }
                        else
                        {
                            v986 = 0u;
                        }

                        v987 = v986;
                    }
                    else
                    {
                        v987 = 0u;
                    }

                    size_t v1019;
                    size_t v1020;
                    if (v987 == 0u)
                    {
                        v1019 = 1;
                        v1020 = 1;
                    }
                    else
                    {
                        size_t v1015;
                        size_t v1016;
                        if (v987 == 1u)
                        {
                            v1015 = 1;
                            v1016 = 1;
                        }
                        else
                        {
                            size_t v1012;
                            size_t v1013;
                            if (v987 == 2u)
                            {
                                v1012 = 3;
                                v1013 = 2;
                            }
                            else
                            {
                                size_t v1009;
                                size_t v1010;
                                if (v987 == 3u)
                                {
                                    v1009 = 5;
                                    v1010 = 4;
                                }
                                else
                                {
                                    size_t v1006;
                                    size_t v1007;
                                    if (v987 == 4u)
                                    {
                                        v1006 = 4;
                                        v1007 = 3;
                                    }
                                    else
                                    {
                                        size_t v1003;
                                        size_t v1004;
                                        if (v987 == 5u)
                                        {
                                            v1003 = 6;
                                            v1004 = 5;
                                        }
                                        else
                                        {
                                            size_t v1000;
                                            size_t v1001;
                                            if (v987 == 6u)
                                            {
                                                v1000 = 9;
                                                v1001 = 8;
                                            }
                                            else
                                            {
                                                size_t v997;
                                                size_t v998;
                                                if (v987 == 7u)
                                                {
                                                    v997 = 16;
                                                    v998 = 15;
                                                }
                                                else
                                                {
                                                    size_t v994;
                                                    size_t v995;
                                                    if (v987 == 8u)
                                                    {
                                                        v994 = 7;
                                                        v995 = 4;
                                                    }
                                                    else
                                                    {
                                                        size_t v991;
                                                        size_t v992;
                                                        if (v987 == 9u)
                                                        {
                                                            v991 = 11;
                                                            v992 = 8;
                                                        }
                                                        else
                                                        {
                                                            size_t v988;
                                                            size_t v989;
                                                            if (v987 == 10u)
                                                            {
                                                                v988 = 13;
                                                                v989 = 8;
                                                            }
                                                            else
                                                            {
                                                                v988 = 31;
                                                                v989 = 16;
                                                            }

                                                            v991 = v988;
                                                            v992 = v989;
                                                        }

                                                        v994 = v991;
                                                        v995 = v992;
                                                    }

                                                    v997 = v994;
                                                    v998 = v995;
                                                }

                                                v1000 = v997;
                                                v1001 = v998;
                                            }

                                            v1003 = v1000;
                                            v1004 = v1001;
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

                        v1019 = v1015;
                        v1020 = v1016;
                    }

                    const size_t v1023 = (static_cast<size_t>(v980) * static_cast<size_t>(v1019));
                    const size_t v1024 = (static_cast<size_t>(v981) * static_cast<size_t>(v1020));
                    const size_t v1025 = (v1024 + v1024);
                    unsigned v1029;
                    if (std::get<0>(v622[2]))
                    {
                        const bool v1026 = (std::get<1>(std::get<1>(v622[2])) == true);
                        unsigned v1028;
                        if (v1026)
                        {
                            std::array<unsigned, 3> v1027;
                            v1027[0] = v614;
                            v1027[1] = v615;
                            v1027[2] = v616;
                            v1028 = v1027[std::get<0>(std::get<1>(v622[2]))];
                        }
                        else
                        {
                            v1028 = 0u;
                        }

                        v1029 = v1028;
                    }
                    else
                    {
                        v1029 = 0u;
                    }

                    size_t v1063;
                    if (v1029 == 0u)
                    {
                        v1063 = 0;
                    }
                    else
                    {
                        size_t v1059;
                        if (v1029 == 1u)
                        {
                            v1059 = 1;
                        }
                        else
                        {
                            if (v1029 == 2u)
                            {
                            }
                            else
                            {
                                if (v1029 == 3u)
                                {
                                }
                                else
                                {
                                    if (v1029 == 4u)
                                    {
                                    }
                                    else
                                    {
                                        if (v1029 == 5u)
                                        {
                                        }
                                        else
                                        {
                                            if (v1029 == 6u)
                                            {
                                            }
                                            else
                                            {
                                                if (v1029 == 7u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v1029 == 8u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v1029 == 9u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                            if (v1029 == 10u)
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

                            v1059 = 0;
                        }

                        v1063 = v1059;
                    }

                    unsigned v1068;
                    if (std::get<0>(v622[3]))
                    {
                        const bool v1065 = (std::get<1>(std::get<1>(v622[3])) == true);
                        unsigned v1067;
                        if (v1065)
                        {
                            std::array<unsigned, 3> v1066;
                            v1066[0] = v614;
                            v1066[1] = v615;
                            v1066[2] = v616;
                            v1067 = v1066[std::get<0>(std::get<1>(v622[3]))];
                        }
                        else
                        {
                            v1067 = 0u;
                        }

                        v1068 = v1067;
                    }
                    else
                    {
                        v1068 = 0u;
                    }

                    size_t v1102;
                    if (v1068 == 0u)
                    {
                        v1102 = 0;
                    }
                    else
                    {
                        size_t v1098;
                        if (v1068 == 1u)
                        {
                            v1098 = 1;
                        }
                        else
                        {
                            if (v1068 == 2u)
                            {
                            }
                            else
                            {
                                if (v1068 == 3u)
                                {
                                }
                                else
                                {
                                    if (v1068 == 4u)
                                    {
                                    }
                                    else
                                    {
                                        if (v1068 == 5u)
                                        {
                                        }
                                        else
                                        {
                                            if (v1068 == 6u)
                                            {
                                            }
                                            else
                                            {
                                                if (v1068 == 7u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v1068 == 8u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v1068 == 9u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                            if (v1068 == 10u)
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

                            v1098 = 0;
                        }

                        v1102 = v1098;
                    }

                    const size_t v1104 = (v1063 + v1102);
                    unsigned v1108;
                    if (std::get<0>(v622[2]))
                    {
                        const bool v1105 = (std::get<1>(std::get<1>(v622[2])) == true);
                        unsigned v1107;
                        if (v1105)
                        {
                            std::array<unsigned, 3> v1106;
                            v1106[0] = v614;
                            v1106[1] = v615;
                            v1106[2] = v616;
                            v1107 = v1106[std::get<0>(std::get<1>(v622[2]))];
                        }
                        else
                        {
                            v1107 = 0u;
                        }

                        v1108 = v1107;
                    }
                    else
                    {
                        v1108 = 0u;
                    }

                    double v1143;
                    if (v1108 == 0u)
                    {
                        v1143 = 0.0;
                    }
                    else
                    {
                        double v1139;
                        if (v1108 == 1u)
                        {
                            v1139 = 0.0;
                        }
                        else
                        {
                            double v1135;
                            if (v1108 == 2u)
                            {
                                v1135 = 0x12b803473f7ad1p-53;
                            }
                            else
                            {
                                double v1132;
                                if (v1108 == 3u)
                                {
                                    v1132 = 0x149a784bcd1b8bp-54;
                                }
                                else
                                {
                                    double v1129;
                                    if (v1108 == 4u)
                                    {
                                        v1129 = 0x1a8ff971810a5ep-54;
                                    }
                                    else
                                    {
                                        double v1126;
                                        if (v1108 == 5u)
                                        {
                                            v1126 = 0x10d58e42b1da17p-54;
                                        }
                                        else
                                        {
                                            double v1123;
                                            if (v1108 == 6u)
                                            {
                                                v1123 = 0x15c01a39fbd688p-55;
                                            }
                                            else
                                            {
                                                double v1120;
                                                if (v1108 == 7u)
                                                {
                                                    v1120 = 0x17d60496cfbb4cp-56;
                                                }
                                                else
                                                {
                                                    double v1117;
                                                    if (v1108 == 8u)
                                                    {
                                                        v1117 = 0x19d5d9fd5010b3p-53;
                                                    }
                                                    else
                                                    {
                                                        double v1114;
                                                        if (v1108 == 9u)
                                                        {
                                                            v1114 = 0x1d6753e032ea0fp-54;
                                                        }
                                                        else
                                                        {
                                                            double v1111;
                                                            if (v1108 == 10u)
                                                            {
                                                                v1111 = 0x166a008e4788ccp-53;
                                                            }
                                                            else
                                                            {
                                                                v1111 = 0x1e88c6b3626a73p-53;
                                                            }

                                                            v1114 = v1111;
                                                        }

                                                        v1117 = v1114;
                                                    }

                                                    v1120 = v1117;
                                                }

                                                v1123 = v1120;
                                            }

                                            v1126 = v1123;
                                        }

                                        v1129 = v1126;
                                    }

                                    v1132 = v1129;
                                }

                                v1135 = v1132;
                            }

                            v1139 = v1135;
                        }

                        v1143 = v1139;
                    }

                    unsigned v1147;
                    if (std::get<0>(v622[3]))
                    {
                        const bool v1144 = (std::get<1>(std::get<1>(v622[3])) == true);
                        unsigned v1146;
                        if (v1144)
                        {
                            std::array<unsigned, 3> v1145;
                            v1145[0] = v614;
                            v1145[1] = v615;
                            v1145[2] = v616;
                            v1146 = v1145[std::get<0>(std::get<1>(v622[3]))];
                        }
                        else
                        {
                            v1146 = 0u;
                        }

                        v1147 = v1146;
                    }
                    else
                    {
                        v1147 = 0u;
                    }

                    double v1182;
                    if (v1147 == 0u)
                    {
                        v1182 = 0.0;
                    }
                    else
                    {
                        double v1178;
                        if (v1147 == 1u)
                        {
                            v1178 = 0.0;
                        }
                        else
                        {
                            double v1174;
                            if (v1147 == 2u)
                            {
                                v1174 = 0x12b803473f7ad1p-53;
                            }
                            else
                            {
                                double v1171;
                                if (v1147 == 3u)
                                {
                                    v1171 = 0x149a784bcd1b8bp-54;
                                }
                                else
                                {
                                    double v1168;
                                    if (v1147 == 4u)
                                    {
                                        v1168 = 0x1a8ff971810a5ep-54;
                                    }
                                    else
                                    {
                                        double v1165;
                                        if (v1147 == 5u)
                                        {
                                            v1165 = 0x10d58e42b1da17p-54;
                                        }
                                        else
                                        {
                                            double v1162;
                                            if (v1147 == 6u)
                                            {
                                                v1162 = 0x15c01a39fbd688p-55;
                                            }
                                            else
                                            {
                                                double v1159;
                                                if (v1147 == 7u)
                                                {
                                                    v1159 = 0x17d60496cfbb4cp-56;
                                                }
                                                else
                                                {
                                                    double v1156;
                                                    if (v1147 == 8u)
                                                    {
                                                        v1156 = 0x19d5d9fd5010b3p-53;
                                                    }
                                                    else
                                                    {
                                                        double v1153;
                                                        if (v1147 == 9u)
                                                        {
                                                            v1153 = 0x1d6753e032ea0fp-54;
                                                        }
                                                        else
                                                        {
                                                            double v1150;
                                                            if (v1147 == 10u)
                                                            {
                                                                v1150 = 0x166a008e4788ccp-53;
                                                            }
                                                            else
                                                            {
                                                                v1150 = 0x1e88c6b3626a73p-53;
                                                            }

                                                            v1153 = v1150;
                                                        }

                                                        v1156 = v1153;
                                                    }

                                                    v1159 = v1156;
                                                }

                                                v1162 = v1159;
                                            }

                                            v1165 = v1162;
                                        }

                                        v1168 = v1165;
                                    }

                                    v1171 = v1168;
                                }

                                v1174 = v1171;
                            }

                            v1178 = v1174;
                        }

                        v1182 = v1178;
                    }

                    const double v1183 = (v1143 + v1182);
                    const bool v1184 = (v1025 <= v1023);
                    size_t v1191;
                    size_t v1192;
                    double v1193;
                    if (v1184)
                    {
                        const size_t v1185 = (v1104 + 1);
                        const bool v1186 = (v1023 == v1025);
                        bool v1187;
                        if (v1186)
                        {
                            v1187 = true;
                        }
                        else
                        {
                            v1187 = false;
                        }

                        const bool v1188 = (v1187 == true);
                        double v1190;
                        if (v1188)
                        {
                            v1190 = 0.0;
                        }
                        else
                        {
                            const double v1189 = (v1183 - 1.0);
                            v1190 = v1189;
                        }

                        v1191 = v1025;
                        v1192 = v1185;
                        v1193 = v1190;
                    }
                    else
                    {
                        v1191 = v1024;
                        v1192 = v1104;
                        v1193 = v1183;
                    }

                    unsigned v1197;
                    if (std::get<0>(v622[4]))
                    {
                        const bool v1194 = (std::get<1>(std::get<1>(v622[4])) == true);
                        unsigned v1196;
                        if (v1194)
                        {
                            std::array<unsigned, 3> v1195;
                            v1195[0] = v614;
                            v1195[1] = v615;
                            v1195[2] = v616;
                            v1196 = v1195[std::get<0>(std::get<1>(v622[4]))];
                        }
                        else
                        {
                            v1196 = 0u;
                        }

                        v1197 = v1196;
                    }
                    else
                    {
                        v1197 = 0u;
                    }

                    size_t v1229;
                    size_t v1230;
                    if (v1197 == 0u)
                    {
                        v1229 = 1;
                        v1230 = 1;
                    }
                    else
                    {
                        size_t v1225;
                        size_t v1226;
                        if (v1197 == 1u)
                        {
                            v1225 = 1;
                            v1226 = 1;
                        }
                        else
                        {
                            size_t v1222;
                            size_t v1223;
                            if (v1197 == 2u)
                            {
                                v1222 = 3;
                                v1223 = 2;
                            }
                            else
                            {
                                size_t v1219;
                                size_t v1220;
                                if (v1197 == 3u)
                                {
                                    v1219 = 5;
                                    v1220 = 4;
                                }
                                else
                                {
                                    size_t v1216;
                                    size_t v1217;
                                    if (v1197 == 4u)
                                    {
                                        v1216 = 4;
                                        v1217 = 3;
                                    }
                                    else
                                    {
                                        size_t v1213;
                                        size_t v1214;
                                        if (v1197 == 5u)
                                        {
                                            v1213 = 6;
                                            v1214 = 5;
                                        }
                                        else
                                        {
                                            size_t v1210;
                                            size_t v1211;
                                            if (v1197 == 6u)
                                            {
                                                v1210 = 9;
                                                v1211 = 8;
                                            }
                                            else
                                            {
                                                size_t v1207;
                                                size_t v1208;
                                                if (v1197 == 7u)
                                                {
                                                    v1207 = 16;
                                                    v1208 = 15;
                                                }
                                                else
                                                {
                                                    size_t v1204;
                                                    size_t v1205;
                                                    if (v1197 == 8u)
                                                    {
                                                        v1204 = 7;
                                                        v1205 = 4;
                                                    }
                                                    else
                                                    {
                                                        size_t v1201;
                                                        size_t v1202;
                                                        if (v1197 == 9u)
                                                        {
                                                            v1201 = 11;
                                                            v1202 = 8;
                                                        }
                                                        else
                                                        {
                                                            size_t v1198;
                                                            size_t v1199;
                                                            if (v1197 == 10u)
                                                            {
                                                                v1198 = 13;
                                                                v1199 = 8;
                                                            }
                                                            else
                                                            {
                                                                v1198 = 31;
                                                                v1199 = 16;
                                                            }

                                                            v1201 = v1198;
                                                            v1202 = v1199;
                                                        }

                                                        v1204 = v1201;
                                                        v1205 = v1202;
                                                    }

                                                    v1207 = v1204;
                                                    v1208 = v1205;
                                                }

                                                v1210 = v1207;
                                                v1211 = v1208;
                                            }

                                            v1213 = v1210;
                                            v1214 = v1211;
                                        }

                                        v1216 = v1213;
                                        v1217 = v1214;
                                    }

                                    v1219 = v1216;
                                    v1220 = v1217;
                                }

                                v1222 = v1219;
                                v1223 = v1220;
                            }

                            v1225 = v1222;
                            v1226 = v1223;
                        }

                        v1229 = v1225;
                        v1230 = v1226;
                    }

                    unsigned v1236;
                    if (std::get<0>(v622[5]))
                    {
                        const bool v1233 = (std::get<1>(std::get<1>(v622[5])) == true);
                        unsigned v1235;
                        if (v1233)
                        {
                            std::array<unsigned, 3> v1234;
                            v1234[0] = v614;
                            v1234[1] = v615;
                            v1234[2] = v616;
                            v1235 = v1234[std::get<0>(std::get<1>(v622[5]))];
                        }
                        else
                        {
                            v1235 = 0u;
                        }

                        v1236 = v1235;
                    }
                    else
                    {
                        v1236 = 0u;
                    }

                    size_t v1268;
                    size_t v1269;
                    if (v1236 == 0u)
                    {
                        v1268 = 1;
                        v1269 = 1;
                    }
                    else
                    {
                        size_t v1264;
                        size_t v1265;
                        if (v1236 == 1u)
                        {
                            v1264 = 1;
                            v1265 = 1;
                        }
                        else
                        {
                            size_t v1261;
                            size_t v1262;
                            if (v1236 == 2u)
                            {
                                v1261 = 3;
                                v1262 = 2;
                            }
                            else
                            {
                                size_t v1258;
                                size_t v1259;
                                if (v1236 == 3u)
                                {
                                    v1258 = 5;
                                    v1259 = 4;
                                }
                                else
                                {
                                    size_t v1255;
                                    size_t v1256;
                                    if (v1236 == 4u)
                                    {
                                        v1255 = 4;
                                        v1256 = 3;
                                    }
                                    else
                                    {
                                        size_t v1252;
                                        size_t v1253;
                                        if (v1236 == 5u)
                                        {
                                            v1252 = 6;
                                            v1253 = 5;
                                        }
                                        else
                                        {
                                            size_t v1249;
                                            size_t v1250;
                                            if (v1236 == 6u)
                                            {
                                                v1249 = 9;
                                                v1250 = 8;
                                            }
                                            else
                                            {
                                                size_t v1246;
                                                size_t v1247;
                                                if (v1236 == 7u)
                                                {
                                                    v1246 = 16;
                                                    v1247 = 15;
                                                }
                                                else
                                                {
                                                    size_t v1243;
                                                    size_t v1244;
                                                    if (v1236 == 8u)
                                                    {
                                                        v1243 = 7;
                                                        v1244 = 4;
                                                    }
                                                    else
                                                    {
                                                        size_t v1240;
                                                        size_t v1241;
                                                        if (v1236 == 9u)
                                                        {
                                                            v1240 = 11;
                                                            v1241 = 8;
                                                        }
                                                        else
                                                        {
                                                            size_t v1237;
                                                            size_t v1238;
                                                            if (v1236 == 10u)
                                                            {
                                                                v1237 = 13;
                                                                v1238 = 8;
                                                            }
                                                            else
                                                            {
                                                                v1237 = 31;
                                                                v1238 = 16;
                                                            }

                                                            v1240 = v1237;
                                                            v1241 = v1238;
                                                        }

                                                        v1243 = v1240;
                                                        v1244 = v1241;
                                                    }

                                                    v1246 = v1243;
                                                    v1247 = v1244;
                                                }

                                                v1249 = v1246;
                                                v1250 = v1247;
                                            }

                                            v1252 = v1249;
                                            v1253 = v1250;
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

                        v1268 = v1264;
                        v1269 = v1265;
                    }

                    const size_t v1272 = (static_cast<size_t>(v1229) * static_cast<size_t>(v1268));
                    const size_t v1273 = (static_cast<size_t>(v1230) * static_cast<size_t>(v1269));
                    const size_t v1274 = (v1273 + v1273);
                    unsigned v1278;
                    if (std::get<0>(v622[4]))
                    {
                        const bool v1275 = (std::get<1>(std::get<1>(v622[4])) == true);
                        unsigned v1277;
                        if (v1275)
                        {
                            std::array<unsigned, 3> v1276;
                            v1276[0] = v614;
                            v1276[1] = v615;
                            v1276[2] = v616;
                            v1277 = v1276[std::get<0>(std::get<1>(v622[4]))];
                        }
                        else
                        {
                            v1277 = 0u;
                        }

                        v1278 = v1277;
                    }
                    else
                    {
                        v1278 = 0u;
                    }

                    size_t v1312;
                    if (v1278 == 0u)
                    {
                        v1312 = 0;
                    }
                    else
                    {
                        size_t v1308;
                        if (v1278 == 1u)
                        {
                            v1308 = 1;
                        }
                        else
                        {
                            if (v1278 == 2u)
                            {
                            }
                            else
                            {
                                if (v1278 == 3u)
                                {
                                }
                                else
                                {
                                    if (v1278 == 4u)
                                    {
                                    }
                                    else
                                    {
                                        if (v1278 == 5u)
                                        {
                                        }
                                        else
                                        {
                                            if (v1278 == 6u)
                                            {
                                            }
                                            else
                                            {
                                                if (v1278 == 7u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v1278 == 8u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v1278 == 9u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                            if (v1278 == 10u)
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

                            v1308 = 0;
                        }

                        v1312 = v1308;
                    }

                    unsigned v1317;
                    if (std::get<0>(v622[5]))
                    {
                        const bool v1314 = (std::get<1>(std::get<1>(v622[5])) == true);
                        unsigned v1316;
                        if (v1314)
                        {
                            std::array<unsigned, 3> v1315;
                            v1315[0] = v614;
                            v1315[1] = v615;
                            v1315[2] = v616;
                            v1316 = v1315[std::get<0>(std::get<1>(v622[5]))];
                        }
                        else
                        {
                            v1316 = 0u;
                        }

                        v1317 = v1316;
                    }
                    else
                    {
                        v1317 = 0u;
                    }

                    size_t v1351;
                    if (v1317 == 0u)
                    {
                        v1351 = 0;
                    }
                    else
                    {
                        size_t v1347;
                        if (v1317 == 1u)
                        {
                            v1347 = 1;
                        }
                        else
                        {
                            if (v1317 == 2u)
                            {
                            }
                            else
                            {
                                if (v1317 == 3u)
                                {
                                }
                                else
                                {
                                    if (v1317 == 4u)
                                    {
                                    }
                                    else
                                    {
                                        if (v1317 == 5u)
                                        {
                                        }
                                        else
                                        {
                                            if (v1317 == 6u)
                                            {
                                            }
                                            else
                                            {
                                                if (v1317 == 7u)
                                                {
                                                }
                                                else
                                                {
                                                    if (v1317 == 8u)
                                                    {
                                                    }
                                                    else
                                                    {
                                                        if (v1317 == 9u)
                                                        {
                                                        }
                                                        else
                                                        {
                                                            if (v1317 == 10u)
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

                            v1347 = 0;
                        }

                        v1351 = v1347;
                    }

                    const size_t v1353 = (v1312 + v1351);
                    unsigned v1357;
                    if (std::get<0>(v622[4]))
                    {
                        const bool v1354 = (std::get<1>(std::get<1>(v622[4])) == true);
                        unsigned v1356;
                        if (v1354)
                        {
                            std::array<unsigned, 3> v1355;
                            v1355[0] = v614;
                            v1355[1] = v615;
                            v1355[2] = v616;
                            v1356 = v1355[std::get<0>(std::get<1>(v622[4]))];
                        }
                        else
                        {
                            v1356 = 0u;
                        }

                        v1357 = v1356;
                    }
                    else
                    {
                        v1357 = 0u;
                    }

                    double v1392;
                    if (v1357 == 0u)
                    {
                        v1392 = 0.0;
                    }
                    else
                    {
                        double v1388;
                        if (v1357 == 1u)
                        {
                            v1388 = 0.0;
                        }
                        else
                        {
                            double v1384;
                            if (v1357 == 2u)
                            {
                                v1384 = 0x12b803473f7ad1p-53;
                            }
                            else
                            {
                                double v1381;
                                if (v1357 == 3u)
                                {
                                    v1381 = 0x149a784bcd1b8bp-54;
                                }
                                else
                                {
                                    double v1378;
                                    if (v1357 == 4u)
                                    {
                                        v1378 = 0x1a8ff971810a5ep-54;
                                    }
                                    else
                                    {
                                        double v1375;
                                        if (v1357 == 5u)
                                        {
                                            v1375 = 0x10d58e42b1da17p-54;
                                        }
                                        else
                                        {
                                            double v1372;
                                            if (v1357 == 6u)
                                            {
                                                v1372 = 0x15c01a39fbd688p-55;
                                            }
                                            else
                                            {
                                                double v1369;
                                                if (v1357 == 7u)
                                                {
                                                    v1369 = 0x17d60496cfbb4cp-56;
                                                }
                                                else
                                                {
                                                    double v1366;
                                                    if (v1357 == 8u)
                                                    {
                                                        v1366 = 0x19d5d9fd5010b3p-53;
                                                    }
                                                    else
                                                    {
                                                        double v1363;
                                                        if (v1357 == 9u)
                                                        {
                                                            v1363 = 0x1d6753e032ea0fp-54;
                                                        }
                                                        else
                                                        {
                                                            double v1360;
                                                            if (v1357 == 10u)
                                                            {
                                                                v1360 = 0x166a008e4788ccp-53;
                                                            }
                                                            else
                                                            {
                                                                v1360 = 0x1e88c6b3626a73p-53;
                                                            }

                                                            v1363 = v1360;
                                                        }

                                                        v1366 = v1363;
                                                    }

                                                    v1369 = v1366;
                                                }

                                                v1372 = v1369;
                                            }

                                            v1375 = v1372;
                                        }

                                        v1378 = v1375;
                                    }

                                    v1381 = v1378;
                                }

                                v1384 = v1381;
                            }

                            v1388 = v1384;
                        }

                        v1392 = v1388;
                    }

                    unsigned v1396;
                    if (std::get<0>(v622[5]))
                    {
                        const bool v1393 = (std::get<1>(std::get<1>(v622[5])) == true);
                        unsigned v1395;
                        if (v1393)
                        {
                            std::array<unsigned, 3> v1394;
                            v1394[0] = v614;
                            v1394[1] = v615;
                            v1394[2] = v616;
                            v1395 = v1394[std::get<0>(std::get<1>(v622[5]))];
                        }
                        else
                        {
                            v1395 = 0u;
                        }

                        v1396 = v1395;
                    }
                    else
                    {
                        v1396 = 0u;
                    }

                    double v1431;
                    if (v1396 == 0u)
                    {
                        v1431 = 0.0;
                    }
                    else
                    {
                        double v1427;
                        if (v1396 == 1u)
                        {
                            v1427 = 0.0;
                        }
                        else
                        {
                            double v1423;
                            if (v1396 == 2u)
                            {
                                v1423 = 0x12b803473f7ad1p-53;
                            }
                            else
                            {
                                double v1420;
                                if (v1396 == 3u)
                                {
                                    v1420 = 0x149a784bcd1b8bp-54;
                                }
                                else
                                {
                                    double v1417;
                                    if (v1396 == 4u)
                                    {
                                        v1417 = 0x1a8ff971810a5ep-54;
                                    }
                                    else
                                    {
                                        double v1414;
                                        if (v1396 == 5u)
                                        {
                                            v1414 = 0x10d58e42b1da17p-54;
                                        }
                                        else
                                        {
                                            double v1411;
                                            if (v1396 == 6u)
                                            {
                                                v1411 = 0x15c01a39fbd688p-55;
                                            }
                                            else
                                            {
                                                double v1408;
                                                if (v1396 == 7u)
                                                {
                                                    v1408 = 0x17d60496cfbb4cp-56;
                                                }
                                                else
                                                {
                                                    double v1405;
                                                    if (v1396 == 8u)
                                                    {
                                                        v1405 = 0x19d5d9fd5010b3p-53;
                                                    }
                                                    else
                                                    {
                                                        double v1402;
                                                        if (v1396 == 9u)
                                                        {
                                                            v1402 = 0x1d6753e032ea0fp-54;
                                                        }
                                                        else
                                                        {
                                                            double v1399;
                                                            if (v1396 == 10u)
                                                            {
                                                                v1399 = 0x166a008e4788ccp-53;
                                                            }
                                                            else
                                                            {
                                                                v1399 = 0x1e88c6b3626a73p-53;
                                                            }

                                                            v1402 = v1399;
                                                        }

                                                        v1405 = v1402;
                                                    }

                                                    v1408 = v1405;
                                                }

                                                v1411 = v1408;
                                            }

                                            v1414 = v1411;
                                        }

                                        v1417 = v1414;
                                    }

                                    v1420 = v1417;
                                }

                                v1423 = v1420;
                            }

                            v1427 = v1423;
                        }

                        v1431 = v1427;
                    }

                    const double v1432 = (v1392 + v1431);
                    const bool v1433 = (v1274 <= v1272);
                    size_t v1440;
                    size_t v1441;
                    double v1442;
                    if (v1433)
                    {
                        const size_t v1434 = (v1353 + 1);
                        const bool v1435 = (v1272 == v1274);
                        bool v1436;
                        if (v1435)
                        {
                            v1436 = true;
                        }
                        else
                        {
                            v1436 = false;
                        }

                        const bool v1437 = (v1436 == true);
                        double v1439;
                        if (v1437)
                        {
                            v1439 = 0.0;
                        }
                        else
                        {
                            const double v1438 = (v1432 - 1.0);
                            v1439 = v1438;
                        }

                        v1440 = v1274;
                        v1441 = v1434;
                        v1442 = v1439;
                    }
                    else
                    {
                        v1440 = v1273;
                        v1441 = v1353;
                        v1442 = v1432;
                    }

                    const size_t v1443 = (static_cast<size_t>(v774) * static_cast<size_t>(v1023));
                    const size_t v1444 = (static_cast<size_t>(v942) * static_cast<size_t>(v1191));
                    const size_t v1445 = (v1444 + v1444);
                    const bool v1448 = (v1445 <= v1443);
                    size_t v1455;
                    if (v1448)
                    {
                        const bool v1450 = (v1443 == v1445);
                        bool v1451;
                        if (v1450)
                        {
                            v1451 = true;
                        }
                        else
                        {
                            v1451 = false;
                        }

                        const bool v1452 = (v1451 == true);
                        if (v1452)
                        {
                        }
                        else
                        {
                        }

                        v1455 = v1445;
                    }
                    else
                    {
                        v1455 = v1444;
                    }

                    const size_t v1458 = (static_cast<size_t>(v1443) * static_cast<size_t>(v1272));
                    const size_t v1459 = (static_cast<size_t>(v1455) * static_cast<size_t>(v1440));
                    const size_t v1460 = (v1459 + v1459);
                    const size_t v1461 = (static_cast<size_t>(v774) * static_cast<size_t>(v1023));
                    const size_t v1462 = (static_cast<size_t>(v942) * static_cast<size_t>(v1191));
                    const size_t v1463 = (v1462 + v1462);
                    const size_t v1464 = (v943 + v1192);
                    const bool v1466 = (v1463 <= v1461);
                    size_t v1474;
                    if (v1466)
                    {
                        const size_t v1467 = (v1464 + 1);
                        const bool v1468 = (v1461 == v1463);
                        bool v1469;
                        if (v1468)
                        {
                            v1469 = true;
                        }
                        else
                        {
                            v1469 = false;
                        }

                        const bool v1470 = (v1469 == true);
                        if (v1470)
                        {
                        }
                        else
                        {
                        }

                        v1474 = v1467;
                    }
                    else
                    {
                        v1474 = v1464;
                    }

                    const size_t v1476 = (v1474 + v1441);
                    const size_t v1477 = (static_cast<size_t>(v774) * static_cast<size_t>(v1023));
                    const size_t v1478 = (static_cast<size_t>(v942) * static_cast<size_t>(v1191));
                    const size_t v1479 = (v1478 + v1478);
                    const double v1481 = (v944 + v1193);
                    const bool v1482 = (v1479 <= v1477);
                    double v1491;
                    if (v1482)
                    {
                        const bool v1484 = (v1477 == v1479);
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
                        double v1488;
                        if (v1486)
                        {
                            v1488 = 0.0;
                        }
                        else
                        {
                            const double v1487 = (v1481 - 1.0);
                            v1488 = v1487;
                        }

                        v1491 = v1488;
                    }
                    else
                    {
                        v1491 = v1481;
                    }

                    const double v1492 = (v1491 + v1442);
                    const bool v1493 = (v1460 <= v1458);
                    size_t v1500;
                    size_t v1501;
                    double v1502;
                    if (v1493)
                    {
                        const size_t v1494 = (v1476 + 1);
                        const bool v1495 = (v1458 == v1460);
                        bool v1496;
                        if (v1495)
                        {
                            v1496 = true;
                        }
                        else
                        {
                            v1496 = false;
                        }

                        const bool v1497 = (v1496 == true);
                        double v1499;
                        if (v1497)
                        {
                            v1499 = 0.0;
                        }
                        else
                        {
                            const double v1498 = (v1492 - 1.0);
                            v1499 = v1498;
                        }

                        v1500 = v1460;
                        v1501 = v1494;
                        v1502 = v1499;
                    }
                    else
                    {
                        v1500 = v1459;
                        v1501 = v1476;
                        v1502 = v1492;
                    }

                    std::get<0>(std::get<0>(state.m_logic.m_snd.m_entries[v621]))[0] = v673[0];
                    std::get<0>(std::get<0>(state.m_logic.m_snd.m_entries[v621]))[1] = v673[1];
                    std::get<0>(std::get<0>(state.m_logic.m_snd.m_entries[v621]))[2] = v673[2];
                    std::get<1>(std::get<0>(state.m_logic.m_snd.m_entries[v621]))[0] = v685[0];
                    std::get<1>(std::get<0>(state.m_logic.m_snd.m_entries[v621]))[1] = v685[1];
                    std::get<1>(std::get<0>(state.m_logic.m_snd.m_entries[v621]))[2] = v685[2];
                    std::get<0>(std::get<0>(std::get<1>(state.m_logic.m_snd.m_entries[v621]))) = v1458;
                    std::get<1>(std::get<0>(std::get<1>(state.m_logic.m_snd.m_entries[v621]))) = v1500;
                    std::get<1>(std::get<1>(state.m_logic.m_snd.m_entries[v621])) = v1501;
                    std::get<2>(std::get<1>(state.m_logic.m_snd.m_entries[v621])) = v1502;
                }

                std::array<size_t, 64> v1504;
                for (std::size_t v1505 = 0; v1505 < 64; ++v1505)
                {
                    v1504[v1505] = v1505;
                }

                [[maybe_unused]] std::array<size_t, 64> loop_v1506;
                loop_v1506 = v1504;
                for (std::size_t v1507 = 0; v1507 < 64; ++v1507)
                {
                    [[maybe_unused]] unsigned char loop_v1508;
                    loop_v1508 = static_cast<unsigned char>(0ULL);
                    for (std::size_t v1509 = 0; v1509 < 64; ++v1509)
                    {
                        const size_t v1516 = std::get<0>(std::get<0>(std::get<1>(state.m_logic.m_snd.m_entries[v1509])));
                        const size_t v1517 = std::get<1>(std::get<0>(std::get<1>(state.m_logic.m_snd.m_entries[v1509])));
                        const size_t v1518 = std::get<1>(std::get<1>(state.m_logic.m_snd.m_entries[v1509]));
                        const size_t v1526 = std::get<0>(std::get<0>(std::get<1>(state.m_logic.m_snd.m_entries[v1507])));
                        const size_t v1527 = std::get<1>(std::get<0>(std::get<1>(state.m_logic.m_snd.m_entries[v1507])));
                        const size_t v1528 = std::get<1>(std::get<1>(state.m_logic.m_snd.m_entries[v1507]));
                        const bool v1530 = (v1509 < v1507);
                        bool v1558;
                        if (v1530)
                        {
                            const std::int64_t v1531 = static_cast<std::int64_t>(v1528);
                            const std::int64_t v1532 = static_cast<std::int64_t>(v1518);
                            const bool v1533 = (v1531 == v1532);
                            bool v1534;
                            if (v1533)
                            {
                                v1534 = true;
                            }
                            else
                            {
                                v1534 = false;
                            }

                            bool v1543;
                            if (v1534)
                            {
                                const size_t v1535 = (static_cast<size_t>(v1526) * static_cast<size_t>(v1517));
                                const size_t v1536 = (static_cast<size_t>(v1516) * static_cast<size_t>(v1527));
                                const bool v1537 = (v1535 < v1536);
                                bool v1538;
                                if (v1537)
                                {
                                    v1538 = true;
                                }
                                else
                                {
                                    v1538 = false;
                                }

                                v1543 = v1538;
                            }
                            else
                            {
                                const std::int64_t v1539 = static_cast<std::int64_t>(v1528);
                                const std::int64_t v1540 = static_cast<std::int64_t>(v1518);
                                const bool v1541 = (v1539 < v1540);
                                bool v1542;
                                if (v1541)
                                {
                                    v1542 = true;
                                }
                                else
                                {
                                    v1542 = false;
                                }

                                v1543 = v1542;
                            }

                            const bool v1544 = !v1543;
                            v1558 = v1544;
                        }
                        else
                        {
                            const std::int64_t v1545 = static_cast<std::int64_t>(v1518);
                            const std::int64_t v1546 = static_cast<std::int64_t>(v1528);
                            const bool v1547 = (v1545 == v1546);
                            bool v1548;
                            if (v1547)
                            {
                                v1548 = true;
                            }
                            else
                            {
                                v1548 = false;
                            }

                            bool v1557;
                            if (v1548)
                            {
                                const size_t v1549 = (static_cast<size_t>(v1516) * static_cast<size_t>(v1527));
                                const size_t v1550 = (static_cast<size_t>(v1526) * static_cast<size_t>(v1517));
                                const bool v1551 = (v1549 < v1550);
                                bool v1552;
                                if (v1551)
                                {
                                    v1552 = true;
                                }
                                else
                                {
                                    v1552 = false;
                                }

                                v1557 = v1552;
                            }
                            else
                            {
                                const std::int64_t v1553 = static_cast<std::int64_t>(v1518);
                                const std::int64_t v1554 = static_cast<std::int64_t>(v1528);
                                const bool v1555 = (v1553 < v1554);
                                bool v1556;
                                if (v1555)
                                {
                                    v1556 = true;
                                }
                                else
                                {
                                    v1556 = false;
                                }

                                v1557 = v1556;
                            }

                            v1558 = v1557;
                        }

                        const bool v1559 = (v1558 == true);
                        unsigned char v1563;
                        if (v1559)
                        {
                            const size_t v1560 = static_cast<size_t>(loop_v1508);
                            const size_t v1561 = (v1560 + 1);
                            const unsigned char v1562 = static_cast<unsigned char>((static_cast<unsigned long long>(v1561)) & 127ULL);
                            v1563 = v1562;
                        }
                        else
                        {
                            v1563 = loop_v1508;
                        }

                        loop_v1508 = v1563;
                    }

                    const size_t v1564 = static_cast<size_t>(loop_v1508);
                    loop_v1506[v1564] = v1507;
                }

                const std::array<size_t, 64> v1565 = loop_v1506;
                state.m_logic.m_snd.m_pitchOrder = v1565;
            }
            else
            {
            }

            const unsigned v1566 = state.m_logic.m_fst.m_operations[0].m_inputs[0];
            const unsigned v1567 = state.m_logic.m_fst.m_operations[0].m_inputs[1];
            const unsigned v1568 = state.m_logic.m_fst.m_operations[0].m_inputs[2];
            const unsigned v1569 = state.m_logic.m_fst.m_operations[0].m_inputs[3];
            const unsigned v1570 = state.m_logic.m_fst.m_operations[0].m_inputs[4];
            const unsigned v1571 = state.m_logic.m_fst.m_operations[0].m_inputs[5];
            const unsigned char v1572 = state.m_logic.m_fst.m_operations[0].m_rhs;
            const size_t v1573 = state.m_logic.m_fst.m_operations[0].m_target;
            const unsigned v1574 = state.m_logic.m_fst.m_operations[1].m_inputs[0];
            const unsigned v1575 = state.m_logic.m_fst.m_operations[1].m_inputs[1];
            const unsigned v1576 = state.m_logic.m_fst.m_operations[1].m_inputs[2];
            const unsigned v1577 = state.m_logic.m_fst.m_operations[1].m_inputs[3];
            const unsigned v1578 = state.m_logic.m_fst.m_operations[1].m_inputs[4];
            const unsigned v1579 = state.m_logic.m_fst.m_operations[1].m_inputs[5];
            const unsigned char v1580 = state.m_logic.m_fst.m_operations[1].m_rhs;
            const size_t v1581 = state.m_logic.m_fst.m_operations[1].m_target;
            const unsigned v1582 = state.m_logic.m_fst.m_operations[2].m_inputs[0];
            const unsigned v1583 = state.m_logic.m_fst.m_operations[2].m_inputs[1];
            const unsigned v1584 = state.m_logic.m_fst.m_operations[2].m_inputs[2];
            const unsigned v1585 = state.m_logic.m_fst.m_operations[2].m_inputs[3];
            const unsigned v1586 = state.m_logic.m_fst.m_operations[2].m_inputs[4];
            const unsigned v1587 = state.m_logic.m_fst.m_operations[2].m_inputs[5];
            const unsigned char v1588 = state.m_logic.m_fst.m_operations[2].m_rhs;
            const size_t v1589 = state.m_logic.m_fst.m_operations[2].m_target;
            const unsigned v1590 = state.m_logic.m_fst.m_operations[3].m_inputs[0];
            const unsigned v1591 = state.m_logic.m_fst.m_operations[3].m_inputs[1];
            const unsigned v1592 = state.m_logic.m_fst.m_operations[3].m_inputs[2];
            const unsigned v1593 = state.m_logic.m_fst.m_operations[3].m_inputs[3];
            const unsigned v1594 = state.m_logic.m_fst.m_operations[3].m_inputs[4];
            const unsigned v1595 = state.m_logic.m_fst.m_operations[3].m_inputs[5];
            const unsigned char v1596 = state.m_logic.m_fst.m_operations[3].m_rhs;
            const size_t v1597 = state.m_logic.m_fst.m_operations[3].m_target;
            const unsigned v1598 = state.m_logic.m_fst.m_operations[4].m_inputs[0];
            const unsigned v1599 = state.m_logic.m_fst.m_operations[4].m_inputs[1];
            const unsigned v1600 = state.m_logic.m_fst.m_operations[4].m_inputs[2];
            const unsigned v1601 = state.m_logic.m_fst.m_operations[4].m_inputs[3];
            const unsigned v1602 = state.m_logic.m_fst.m_operations[4].m_inputs[4];
            const unsigned v1603 = state.m_logic.m_fst.m_operations[4].m_inputs[5];
            const unsigned char v1604 = state.m_logic.m_fst.m_operations[4].m_rhs;
            const size_t v1605 = state.m_logic.m_fst.m_operations[4].m_target;
            const unsigned v1606 = state.m_logic.m_fst.m_operations[5].m_inputs[0];
            const unsigned v1607 = state.m_logic.m_fst.m_operations[5].m_inputs[1];
            const unsigned v1608 = state.m_logic.m_fst.m_operations[5].m_inputs[2];
            const unsigned v1609 = state.m_logic.m_fst.m_operations[5].m_inputs[3];
            const unsigned v1610 = state.m_logic.m_fst.m_operations[5].m_inputs[4];
            const unsigned v1611 = state.m_logic.m_fst.m_operations[5].m_inputs[5];
            const unsigned char v1612 = state.m_logic.m_fst.m_operations[5].m_rhs;
            const size_t v1613 = state.m_logic.m_fst.m_operations[5].m_target;
            std::array<size_t, 3> v1790;
            for (std::size_t v1791 = 0; v1791 < 3; ++v1791)
            {
                [[maybe_unused]] size_t loop_v1792;
                loop_v1792 = input.m_change.m_time.m_period[5];
                for (std::size_t v1793 = 0; v1793 < 6; ++v1793)
                {
                    const size_t v1794 = (static_cast<size_t>(3) * static_cast<size_t>(v1791));
                    const size_t v1795 = (v1794 + 0);
                    const unsigned char v1796 = state.m_logic.m_snd.m_chooser[v1795].m_lens;
                    const bool v1799 = (((static_cast<unsigned long long>(v1796) >> v1793) & 1u) != 0);
                    bool v1814;
                    if (v1799)
                    {
                        v1814 = true;
                    }
                    else
                    {
                        const size_t v1800 = (static_cast<size_t>(3) * static_cast<size_t>(v1791));
                        const size_t v1801 = (v1800 + 1);
                        const unsigned char v1802 = state.m_logic.m_snd.m_chooser[v1801].m_lens;
                        const bool v1805 = (((static_cast<unsigned long long>(v1802) >> v1793) & 1u) != 0);
                        bool v1813;
                        if (v1805)
                        {
                            v1813 = true;
                        }
                        else
                        {
                            const size_t v1806 = (static_cast<size_t>(3) * static_cast<size_t>(v1791));
                            const size_t v1807 = (v1806 + 2);
                            const unsigned char v1808 = state.m_logic.m_snd.m_chooser[v1807].m_lens;
                            const bool v1811 = (((static_cast<unsigned long long>(v1808) >> v1793) & 1u) != 0);
                            bool v1812;
                            if (v1811)
                            {
                                v1812 = true;
                            }
                            else
                            {
                                v1812 = false;
                            }

                            v1813 = v1812;
                        }

                        v1814 = v1813;
                    }

                    bool v1817;
                    if (input.m_settings.m_arp.m_clock[v1791].m_present)
                    {
                        const bool v1815 = (input.m_settings.m_arp.m_clock[v1791].m_value == v1793);
                        bool v1816;
                        if (v1815)
                        {
                            v1816 = true;
                        }
                        else
                        {
                            v1816 = false;
                        }

                        v1817 = v1816;
                    }
                    else
                    {
                        v1817 = false;
                    }

                    bool v1818;
                    if (v1817)
                    {
                        v1818 = true;
                    }
                    else
                    {
                        v1818 = v1814;
                    }

                    const bool v1819 = (v1818 == true);
                    size_t v1821;
                    if (v1819)
                    {
                        const size_t v1820 = std::gcd<size_t, size_t>(loop_v1792, input.m_change.m_time.m_period[v1793]);
                        v1821 = v1820;
                    }
                    else
                    {
                        v1821 = loop_v1792;
                    }

                    loop_v1792 = v1821;
                }

                v1790[v1791] = loop_v1792;
            }

            std::array<std::tuple<bool, std::tuple<std::int64_t, unsigned>>, 3> v1822;
            for (std::size_t v1823 = 0; v1823 < 3; ++v1823)
            {
                const bool v1824 = (input.m_sample.m_clockRunning == true);
                bool v1846;
                std::int64_t v1847;
                unsigned v1848;
                if (v1824)
                {
                    bool v1825;
                    std::int64_t v1826;
                    std::int64_t v1827;
                    if (input.m_change.m_previousTick.m_present)
                    {
                        v1825 = true;
                        v1826 = input.m_change.m_previousTick.m_value;
                        v1827 = input.m_change.m_currentTick;
                    }
                    else
                    {
                        v1825 = false;
                        v1826 = std::int64_t{};
                        v1827 = std::int64_t{};
                    }

                    bool v1843;
                    std::int64_t v1844;
                    unsigned v1845;
                    if (v1825)
                    {
                        const std::int64_t v1828 = static_cast<std::int64_t>(v1790[v1823]);
                        const std::int64_t v1829 = CodegenInteger::FloorDiv(v1826, v1828);
                        const std::int64_t v1830 = CodegenInteger::FloorDiv(v1827, v1828);
                        const bool v1831 = (v1829 < v1830);
                        bool v1840;
                        std::int64_t v1841;
                        unsigned v1842;
                        if (v1831)
                        {
                            const std::int64_t v1832 = (v1830 * v1828);
                            v1840 = true;
                            v1841 = v1832;
                            v1842 = 0u;
                        }
                        else
                        {
                            const bool v1833 = (v1830 < v1829);
                            bool v1837;
                            std::int64_t v1838;
                            unsigned v1839;
                            if (v1833)
                            {
                                const std::int64_t v1834 = static_cast<std::int64_t>(1);
                                const std::int64_t v1835 = (v1830 + v1834);
                                const std::int64_t v1836 = (v1835 * v1828);
                                v1837 = true;
                                v1838 = v1836;
                                v1839 = 1u;
                            }
                            else
                            {
                                v1837 = false;
                                v1838 = std::int64_t{};
                                v1839 = unsigned{};
                            }

                            v1840 = v1837;
                            v1841 = v1838;
                            v1842 = v1839;
                        }

                        v1843 = v1840;
                        v1844 = v1841;
                        v1845 = v1842;
                    }
                    else
                    {
                        v1843 = false;
                        v1844 = std::int64_t{};
                        v1845 = unsigned{};
                    }

                    v1846 = v1843;
                    v1847 = v1844;
                    v1848 = v1845;
                }
                else
                {
                    v1846 = false;
                    v1847 = std::int64_t{};
                    v1848 = unsigned{};
                }

                std::get<0>(v1822[v1823]) = v1846;
                std::get<0>(std::get<1>(v1822[v1823])) = v1847;
                std::get<1>(std::get<1>(v1822[v1823])) = v1848;
            }

            bool v1849;
            std::int64_t v1850;
            std::int64_t v1851;
            if (input.m_change.m_previousTick.m_present)
            {
                v1849 = true;
                v1850 = input.m_change.m_previousTick.m_value;
                v1851 = input.m_change.m_currentTick;
            }
            else
            {
                v1849 = false;
                v1850 = std::int64_t{};
                v1851 = std::int64_t{};
            }

            bool v1854;
            if (v1849)
            {
                const bool v1852 = (v1850 < v1851);
                bool v1853;
                if (v1852)
                {
                    v1853 = true;
                }
                else
                {
                    v1853 = false;
                }

                v1854 = v1853;
            }
            else
            {
                v1854 = false;
            }

            std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>>, 9> v1855;
            for (std::size_t v1856 = 0; v1856 < 9; ++v1856)
            {
                std::get<0>(v1855[v1856]) = false;
                std::get<0>(std::get<0>(std::get<0>(std::get<1>(v1855[v1856]))))[0] = std::uint8_t{};
                std::get<0>(std::get<0>(std::get<0>(std::get<1>(v1855[v1856]))))[1] = std::uint8_t{};
                std::get<0>(std::get<0>(std::get<0>(std::get<1>(v1855[v1856]))))[2] = std::uint8_t{};
                std::get<1>(std::get<0>(std::get<0>(std::get<1>(v1855[v1856]))))[0] = std::uint8_t{};
                std::get<1>(std::get<0>(std::get<0>(std::get<1>(v1855[v1856]))))[1] = std::uint8_t{};
                std::get<1>(std::get<0>(std::get<0>(std::get<1>(v1855[v1856]))))[2] = std::uint8_t{};
                std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v1855[v1856]))))) = size_t{};
                std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v1855[v1856]))))) = size_t{};
                std::get<1>(std::get<1>(std::get<0>(std::get<1>(v1855[v1856])))) = std::int64_t{};
                std::get<2>(std::get<1>(std::get<0>(std::get<1>(v1855[v1856])))) = double{};
                std::get<1>(std::get<1>(v1855[v1856])) = std::int64_t{};
                std::get<2>(std::get<1>(v1855[v1856])) = size_t{};
            }

            std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v1857;
            for (std::size_t v1858 = 0; v1858 < 3; ++v1858)
            {
                std::get<0>(v1857[v1858]) = false;
                std::get<0>(std::get<1>(v1857[v1858])) = std::int64_t{};
                std::get<0>(std::get<1>(std::get<1>(v1857[v1858]))) = static_cast<unsigned short>(0);
                std::get<1>(std::get<1>(std::get<1>(v1857[v1858]))) = bool{};
                std::get<2>(std::get<1>(std::get<1>(v1857[v1858]))) = static_cast<unsigned short>(0);
                std::get<3>(std::get<1>(std::get<1>(v1857[v1858])))[0] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1857[v1858])))[1] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1857[v1858])))[2] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1857[v1858])))[3] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1857[v1858])))[4] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1857[v1858])))[5] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1857[v1858])))[6] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1857[v1858])))[7] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1857[v1858])))[8] = size_t{};
            }

            bool v1859;
            if (input.m_sample.m_transportRunning)
            {
                v1859 = input.m_sample.m_clockRunning;
            }
            else
            {
                v1859 = false;
            }

            const bool v1860 = (v1859 == true);
            std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>>, 9> v3618;
            std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3619;
            if (v1860)
            {
                bool v1861;
                std::int64_t v1862;
                std::int64_t v1863;
                if (input.m_change.m_previousTick.m_present)
                {
                    v1861 = true;
                    v1862 = input.m_change.m_previousTick.m_value;
                    v1863 = input.m_change.m_currentTick;
                }
                else
                {
                    v1861 = false;
                    v1862 = std::int64_t{};
                    v1863 = std::int64_t{};
                }

                std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>>, 9> v3616;
                std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3617;
                if (v1861)
                {
                    const bool v1864 = (v1854 == true);
                    std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>>, 9> v3614;
                    std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3615;
                    if (v1864)
                    {
                        [[maybe_unused]] unsigned char loop_v1865;
                        loop_v1865 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v1866 = 0; v1866 < 6; ++v1866)
                        {
                            const std::int64_t v1867 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v1866]);
                            const std::int64_t v1868 = CodegenInteger::FloorDiv(v1862, v1867);
                            bool v1869;
                            size_t v1870;
                            if (input.m_change.m_time.m_rhythm[v1866].m_reset.m_present)
                            {
                                v1869 = true;
                                v1870 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v1866].m_reset.m_value];
                            }
                            else
                            {
                                v1869 = false;
                                v1870 = size_t{};
                            }

                            size_t v1877;
                            if (v1869)
                            {
                                const size_t v1871 = CodegenInteger::NatMod(v1870, input.m_change.m_time.m_period[v1866]);
                                const bool v1872 = (v1871 == 0);
                                bool v1873;
                                if (v1872)
                                {
                                    v1873 = true;
                                }
                                else
                                {
                                    v1873 = false;
                                }

                                const bool v1874 = (v1873 == true);
                                size_t v1876;
                                if (v1874)
                                {
                                    const size_t v1875 = CodegenInteger::NatDiv(v1870, input.m_change.m_time.m_period[v1866]);
                                    v1876 = v1875;
                                }
                                else
                                {
                                    v1876 = 0;
                                }

                                v1877 = v1876;
                            }
                            else
                            {
                                v1877 = 0;
                            }

                            const bool v1878 = (0 < v1877);
                            std::int64_t v1881;
                            if (v1878)
                            {
                                const std::int64_t v1879 = static_cast<std::int64_t>(v1877);
                                const std::int64_t v1880 = CodegenInteger::EuclideanMod(v1868, v1879);
                                v1881 = v1880;
                            }
                            else
                            {
                                v1881 = v1868;
                            }

                            const std::int64_t v1882 = CodegenInteger::FromIndex(input.m_change.m_time.m_rhythm[v1866].m_gates.m_size);
                            const std::int64_t v1883 = CodegenInteger::EuclideanMod(v1881, v1882);
                            const size_t v1884 = static_cast<size_t>(v1883);
                            const bool v1885 = (((((input.m_change.m_time.m_rhythm[v1866].m_gates.m_gate) >> v1884) & 1u) != 0) == true);
                            unsigned char v1888;
                            if (v1885)
                            {
                                const unsigned char v1886 = static_cast<unsigned char>((v1866 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v1866 : 0ULL) & 63ULL);
                                const unsigned char v1887 = (loop_v1865 | v1886);
                                v1888 = v1887;
                            }
                            else
                            {
                                v1888 = loop_v1865;
                            }

                            loop_v1865 = v1888;
                        }

                        std::array<std::tuple<size_t, size_t>, 3> v1889;
                        for (std::size_t v1890 = 0; v1890 < 3; ++v1890)
                        {
                            bool v1891;
                            size_t v1892;
                            if (input.m_settings.m_arp.m_clock[v1890].m_present)
                            {
                                v1891 = true;
                                v1892 = input.m_settings.m_arp.m_clock[v1890].m_value;
                            }
                            else
                            {
                                v1891 = false;
                                v1892 = size_t{};
                            }

                            size_t v1893;
                            if (v1891)
                            {
                                v1893 = v1892;
                            }
                            else
                            {
                                v1893 = 6;
                            }

                            bool v1894;
                            size_t v1895;
                            if (input.m_settings.m_arp.m_reset[v1890].m_present)
                            {
                                v1894 = true;
                                v1895 = input.m_settings.m_arp.m_reset[v1890].m_value;
                            }
                            else
                            {
                                v1894 = false;
                                v1895 = size_t{};
                            }

                            size_t v1896;
                            if (v1894)
                            {
                                v1896 = v1895;
                            }
                            else
                            {
                                v1896 = 6;
                            }

                            std::get<0>(v1889[v1890]) = v1893;
                            std::get<1>(v1889[v1890]) = v1896;
                        }

                        std::array<size_t, 3> v1897;
                        for (std::size_t v1898 = 0; v1898 < 3; ++v1898)
                        {
                            [[maybe_unused]] size_t loop_v1899;
                            loop_v1899 = v1898;
                            for (std::size_t v1900 = 0; v1900 < 3; ++v1900)
                            {
                                const bool v1901 = (v1900 < loop_v1899);
                                bool v1902;
                                if (v1901)
                                {
                                    v1902 = true;
                                }
                                else
                                {
                                    v1902 = false;
                                }

                                bool v1905;
                                if (v1902)
                                {
                                    const bool v1903 = (std::get<0>(v1889[v1900]) == std::get<0>(v1889[v1898]));
                                    bool v1904;
                                    if (v1903)
                                    {
                                        v1904 = true;
                                    }
                                    else
                                    {
                                        v1904 = false;
                                    }

                                    v1905 = v1904;
                                }
                                else
                                {
                                    v1905 = false;
                                }

                                bool v1908;
                                if (v1905)
                                {
                                    const bool v1906 = (std::get<1>(v1889[v1900]) == std::get<1>(v1889[v1898]));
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

                                const bool v1909 = (v1908 == true);
                                size_t v1910;
                                if (v1909)
                                {
                                    v1910 = v1900;
                                }
                                else
                                {
                                    v1910 = loop_v1899;
                                }

                                loop_v1899 = v1910;
                            }

                            v1897[v1898] = loop_v1899;
                        }

                        std::array<std::tuple<size_t, std::int64_t>, 3> v1911;
                        for (std::size_t v1912 = 0; v1912 < 3; ++v1912)
                        {
                            const bool v1913 = (v1897[v1912] == v1912);
                            bool v1914;
                            if (v1913)
                            {
                                v1914 = true;
                            }
                            else
                            {
                                v1914 = false;
                            }

                            const bool v1915 = (v1914 == true);
                            size_t v1935;
                            std::int64_t v1936;
                            if (v1915)
                            {
                                size_t v1932;
                                std::int64_t v1933;
                                if (input.m_settings.m_arp.m_clock[v1912].m_present)
                                {
                                    const std::int64_t v1916 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v1912].m_value]);
                                    const std::int64_t v1917 = CodegenInteger::FloorDiv(v1862, v1916);
                                    bool v1918;
                                    size_t v1919;
                                    if (input.m_settings.m_arp.m_reset[v1912].m_present)
                                    {
                                        v1918 = true;
                                        v1919 = input.m_change.m_time.m_period[input.m_settings.m_arp.m_reset[v1912].m_value];
                                    }
                                    else
                                    {
                                        v1918 = false;
                                        v1919 = size_t{};
                                    }

                                    size_t v1926;
                                    if (v1918)
                                    {
                                        const size_t v1920 = CodegenInteger::NatMod(v1919, input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v1912].m_value]);
                                        const bool v1921 = (v1920 == 0);
                                        bool v1922;
                                        if (v1921)
                                        {
                                            v1922 = true;
                                        }
                                        else
                                        {
                                            v1922 = false;
                                        }

                                        const bool v1923 = (v1922 == true);
                                        size_t v1925;
                                        if (v1923)
                                        {
                                            const size_t v1924 = CodegenInteger::NatDiv(v1919, input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v1912].m_value]);
                                            v1925 = v1924;
                                        }
                                        else
                                        {
                                            v1925 = 0;
                                        }

                                        v1926 = v1925;
                                    }
                                    else
                                    {
                                        v1926 = 0;
                                    }

                                    const bool v1927 = (0 < v1926);
                                    std::int64_t v1930;
                                    if (v1927)
                                    {
                                        const std::int64_t v1928 = static_cast<std::int64_t>(v1926);
                                        const std::int64_t v1929 = CodegenInteger::EuclideanMod(v1917, v1928);
                                        v1930 = v1929;
                                    }
                                    else
                                    {
                                        v1930 = v1917;
                                    }

                                    v1932 = v1926;
                                    v1933 = v1930;
                                }
                                else
                                {
                                    const std::int64_t v1931 = CodegenInteger::FromIndex(0);
                                    v1932 = 0;
                                    v1933 = v1931;
                                }

                                v1935 = v1932;
                                v1936 = v1933;
                            }
                            else
                            {
                                const std::int64_t v1934 = CodegenInteger::FromIndex(0);
                                v1935 = 0;
                                v1936 = v1934;
                            }

                            std::get<0>(v1911[v1912]) = v1935;
                            std::get<1>(v1911[v1912]) = v1936;
                        }

                        std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v1937;
                        for (std::size_t v1938 = 0; v1938 < 9; ++v1938)
                        {
                            const size_t v1939 = CodegenInteger::NatDiv(v1938, 3);
                            const bool v1940 = !input.m_settings.m_arp.m_clock[v1939].m_present;
                            const bool v1941 = (v1940 == true);
                            double v2193;
                            if (v1941)
                            {
                                const bool v1942 = (input.m_settings.m_arp.m_settings[v1938].m_cycle == true);
                                double v2024;
                                if (v1942)
                                {
                                    [[maybe_unused]] size_t loop_v1943;
                                    loop_v1943 = 0;
                                    for (std::size_t v1944 = 0; v1944 < 8; ++v1944)
                                    {
                                        const bool v1945 = (((((input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_gate) >> v1944) & 1u) != 0) == true);
                                        size_t v1947;
                                        if (v1945)
                                        {
                                            const size_t v1946 = CodegenInteger::Add<size_t>(loop_v1943, 1);
                                            v1947 = v1946;
                                        }
                                        else
                                        {
                                            v1947 = loop_v1943;
                                        }

                                        loop_v1943 = v1947;
                                    }

                                    const bool v1948 = (input.m_settings.m_arp.m_settings[v1938].m_retro == true);
                                    std::int64_t v1953;
                                    if (v1948)
                                    {
                                        const std::int64_t v1949 = CodegenInteger::FromIndex(loop_v1943);
                                        const std::int64_t v1950 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v1951 = CodegenInteger::Subtract(v1949, v1950);
                                        v1953 = v1951;
                                    }
                                    else
                                    {
                                        const std::int64_t v1952 = CodegenInteger::FromIndex(0);
                                        v1953 = v1952;
                                    }

                                    const double v1954 = static_cast<double>(v1953);
                                    const double v1955 = (v1954 * input.m_settings.m_arp.m_settings[v1938].m_interval);
                                    const double v1956 = (input.m_settings.m_arp.m_settings[v1938].m_offset + v1955);
                                    const std::int64_t v1957 = CodegenInteger::FromIndex(0);
                                    const double v1958 = static_cast<double>(v1957);
                                    const double v1959 = (v1958 * input.m_settings.m_arp.m_settings[v1938].m_pageInterval);
                                    const double v1960 = (v1956 + v1959);
                                    [[maybe_unused]] size_t loop_v1961;
                                    loop_v1961 = 0;
                                    for (std::size_t v1962 = 0; v1962 < 8; ++v1962)
                                    {
                                        const bool v1963 = (((((input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_gate) >> v1962) & 1u) != 0) == true);
                                        size_t v1965;
                                        if (v1963)
                                        {
                                            const size_t v1964 = CodegenInteger::Add<size_t>(loop_v1961, 1);
                                            v1965 = v1964;
                                        }
                                        else
                                        {
                                            v1965 = loop_v1961;
                                        }

                                        loop_v1961 = v1965;
                                    }

                                    const bool v1966 = (input.m_settings.m_arp.m_settings[v1938].m_retro == true);
                                    std::int64_t v1971;
                                    if (v1966)
                                    {
                                        const std::int64_t v1967 = CodegenInteger::FromIndex(loop_v1961);
                                        const std::int64_t v1968 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v1969 = CodegenInteger::Subtract(v1967, v1968);
                                        v1971 = v1969;
                                    }
                                    else
                                    {
                                        const std::int64_t v1970 = CodegenInteger::FromIndex(0);
                                        v1971 = v1970;
                                    }

                                    const double v1972 = static_cast<double>(v1971);
                                    const double v1973 = (v1972 * input.m_settings.m_arp.m_settings[v1938].m_interval);
                                    const double v1974 = (input.m_settings.m_arp.m_settings[v1938].m_offset + v1973);
                                    const std::int64_t v1975 = CodegenInteger::FromIndex(0);
                                    const double v1976 = static_cast<double>(v1975);
                                    const double v1977 = (v1976 * input.m_settings.m_arp.m_settings[v1938].m_pageInterval);
                                    const double v1978 = (v1974 + v1977);
                                    const double v1979 = (v1978 / 0x10000000000000p-51);
                                    const double v1980 = std::floor(v1979);
                                    const double v1981 = (0x10000000000000p-51 * v1980);
                                    const double v1982 = (v1960 - v1981);
                                    const bool v1983 = (1.0 < v1982);
                                    double v1985;
                                    if (v1983)
                                    {
                                        const double v1984 = (0x10000000000000p-51 - v1982);
                                        v1985 = v1984;
                                    }
                                    else
                                    {
                                        v1985 = v1982;
                                    }

                                    v2024 = v1985;
                                }
                                else
                                {
                                    [[maybe_unused]] size_t loop_v1986;
                                    loop_v1986 = 0;
                                    for (std::size_t v1987 = 0; v1987 < 8; ++v1987)
                                    {
                                        const bool v1988 = (((((input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_gate) >> v1987) & 1u) != 0) == true);
                                        size_t v1990;
                                        if (v1988)
                                        {
                                            const size_t v1989 = CodegenInteger::Add<size_t>(loop_v1986, 1);
                                            v1990 = v1989;
                                        }
                                        else
                                        {
                                            v1990 = loop_v1986;
                                        }

                                        loop_v1986 = v1990;
                                    }

                                    const bool v1991 = (input.m_settings.m_arp.m_settings[v1938].m_retro == true);
                                    std::int64_t v1996;
                                    if (v1991)
                                    {
                                        const std::int64_t v1992 = CodegenInteger::FromIndex(loop_v1986);
                                        const std::int64_t v1993 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v1994 = CodegenInteger::Subtract(v1992, v1993);
                                        v1996 = v1994;
                                    }
                                    else
                                    {
                                        const std::int64_t v1995 = CodegenInteger::FromIndex(0);
                                        v1996 = v1995;
                                    }

                                    const double v1997 = static_cast<double>(v1996);
                                    const double v1998 = (v1997 * input.m_settings.m_arp.m_settings[v1938].m_interval);
                                    const double v1999 = (input.m_settings.m_arp.m_settings[v1938].m_offset + v1998);
                                    const std::int64_t v2000 = CodegenInteger::FromIndex(0);
                                    const double v2001 = static_cast<double>(v2000);
                                    const double v2002 = (v2001 * input.m_settings.m_arp.m_settings[v1938].m_pageInterval);
                                    const double v2003 = (v1999 + v2002);
                                    [[maybe_unused]] size_t loop_v2004;
                                    loop_v2004 = 0;
                                    for (std::size_t v2005 = 0; v2005 < 8; ++v2005)
                                    {
                                        const bool v2006 = (((((input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_gate) >> v2005) & 1u) != 0) == true);
                                        size_t v2008;
                                        if (v2006)
                                        {
                                            const size_t v2007 = CodegenInteger::Add<size_t>(loop_v2004, 1);
                                            v2008 = v2007;
                                        }
                                        else
                                        {
                                            v2008 = loop_v2004;
                                        }

                                        loop_v2004 = v2008;
                                    }

                                    const bool v2009 = (input.m_settings.m_arp.m_settings[v1938].m_retro == true);
                                    std::int64_t v2014;
                                    if (v2009)
                                    {
                                        const std::int64_t v2010 = CodegenInteger::FromIndex(loop_v2004);
                                        const std::int64_t v2011 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v2012 = CodegenInteger::Subtract(v2010, v2011);
                                        v2014 = v2012;
                                    }
                                    else
                                    {
                                        const std::int64_t v2013 = CodegenInteger::FromIndex(0);
                                        v2014 = v2013;
                                    }

                                    const double v2015 = static_cast<double>(v2014);
                                    const double v2016 = (v2015 * input.m_settings.m_arp.m_settings[v1938].m_interval);
                                    const double v2017 = (input.m_settings.m_arp.m_settings[v1938].m_offset + v2016);
                                    const std::int64_t v2018 = CodegenInteger::FromIndex(0);
                                    const double v2019 = static_cast<double>(v2018);
                                    const double v2020 = (v2019 * input.m_settings.m_arp.m_settings[v1938].m_pageInterval);
                                    const double v2021 = (v2017 + v2020);
                                    const double v2022 = std::floor(v2021);
                                    const double v2023 = (v2003 - v2022);
                                    v2024 = v2023;
                                }

                                const bool v2025 = (input.m_settings.m_arp.m_settings[v1938].m_invert == true);
                                double v2027;
                                if (v2025)
                                {
                                    const double v2026 = (1.0 - v2024);
                                    v2027 = v2026;
                                }
                                else
                                {
                                    v2027 = v2024;
                                }

                                const double v2028 = (input.m_settings.m_arp.m_settings[v1938].m_max - input.m_settings.m_arp.m_settings[v1938].m_min);
                                const double v2029 = (v2027 * v2028);
                                const double v2030 = (input.m_settings.m_arp.m_settings[v1938].m_min + v2029);
                                v2193 = v2030;
                            }
                            else
                            {
                                const size_t v2031 = CodegenInteger::NatDiv(v1938, 3);
                                const std::int64_t v2032 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_size);
                                const std::int64_t v2033 = CodegenInteger::EuclideanMod(std::get<1>(v1911[v1897[v2031]]), v2032);
                                const size_t v2034 = static_cast<size_t>(v2033);
                                const size_t v2035 = CodegenInteger::NatDiv(v1938, 3);
                                const std::int64_t v2036 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_size);
                                const std::int64_t v2037 = CodegenInteger::EuclideanDiv(std::get<1>(v1911[v1897[v2035]]), v2036);
                                [[maybe_unused]] size_t loop_v2038;
                                loop_v2038 = 0;
                                for (std::size_t v2039 = 0; v2039 < 8; ++v2039)
                                {
                                    const bool v2040 = (v2039 <= v2034);
                                    bool v2041;
                                    if (v2040)
                                    {
                                        v2041 = true;
                                    }
                                    else
                                    {
                                        v2041 = false;
                                    }

                                    bool v2042;
                                    if (v2041)
                                    {
                                        v2042 = ((((input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_gate) >> v2039) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v2042 = false;
                                    }

                                    const bool v2043 = (v2042 == true);
                                    size_t v2045;
                                    if (v2043)
                                    {
                                        const size_t v2044 = CodegenInteger::Add<size_t>(loop_v2038, 1);
                                        v2045 = v2044;
                                    }
                                    else
                                    {
                                        v2045 = loop_v2038;
                                    }

                                    loop_v2038 = v2045;
                                }

                                const std::int64_t v2046 = CodegenInteger::FromIndex(loop_v2038);
                                const std::int64_t v2047 = CodegenInteger::FromIndex(1);
                                const std::int64_t v2048 = CodegenInteger::Subtract(v2046, v2047);
                                const bool v2049 = (((((input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_gate) >> v2034) & 1u) != 0) == true);
                                std::int64_t v2114;
                                std::int64_t v2115;
                                if (v2049)
                                {
                                    v2114 = v2037;
                                    v2115 = v2048;
                                }
                                else
                                {
                                    const size_t v2050 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_size));
                                    const size_t v2051 = CodegenInteger::NatDiv(v1938, 3);
                                    const bool v2052 = (std::get<0>(v1911[v1897[v2051]]) == 0);
                                    bool v2053;
                                    if (v2052)
                                    {
                                        v2053 = true;
                                    }
                                    else
                                    {
                                        v2053 = false;
                                    }

                                    const bool v2054 = (v2053 == true);
                                    size_t v2059;
                                    if (v2054)
                                    {
                                        v2059 = input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_size;
                                    }
                                    else
                                    {
                                        const size_t v2055 = CodegenInteger::NatDiv(v1938, 3);
                                        const bool v2056 = (v2050 <= std::get<0>(v1911[v1897[v2055]]));
                                        size_t v2058;
                                        if (v2056)
                                        {
                                            v2058 = v2050;
                                        }
                                        else
                                        {
                                            const size_t v2057 = CodegenInteger::NatDiv(v1938, 3);
                                            v2058 = std::get<0>(v1911[v1897[v2057]]);
                                        }

                                        v2059 = v2058;
                                    }

                                    const std::int64_t v2060 = CodegenInteger::FromIndex(0);
                                    const std::int64_t v2061 = CodegenInteger::FromIndex(0);
                                    struct loop_v2062_Type
                                    {
                                        size_t m_rhythmSlot;
                                        std::int64_t m_motivePosition;
                                        std::int64_t m_noteIndex;
                                    };

                                    [[maybe_unused]] loop_v2062_Type loop_v2062;
                                    loop_v2062.m_rhythmSlot = v2034;
                                    loop_v2062.m_motivePosition = v2060;
                                    loop_v2062.m_noteIndex = v2061;
                                    for (std::size_t v2063 = 0; v2063 < 15; ++v2063)
                                    {
                                        const size_t v2064 = (15 < v2063 ? 0 : 15 - v2063);
                                        const bool v2065 = (v2064 < v2059);
                                        size_t v2110;
                                        std::int64_t v2111;
                                        std::int64_t v2112;
                                        if (v2065)
                                        {
                                            const std::int64_t v2066 = static_cast<std::int64_t>(v2064);
                                            const size_t v2067 = CodegenInteger::NatDiv(v1938, 3);
                                            const std::int64_t v2068 = (std::get<1>(v1911[v1897[v2067]]) - v2066);
                                            const size_t v2069 = CodegenInteger::NatDiv(v1938, 3);
                                            const bool v2070 = (0 < std::get<0>(v1911[v1897[v2069]]));
                                            std::int64_t v2077;
                                            if (v2070)
                                            {
                                                const std::int64_t v2071 = CodegenInteger::FromIndex(0);
                                                const bool v2072 = (v2068 < v2071);
                                                std::int64_t v2076;
                                                if (v2072)
                                                {
                                                    const size_t v2073 = CodegenInteger::NatDiv(v1938, 3);
                                                    const std::int64_t v2074 = static_cast<std::int64_t>(std::get<0>(v1911[v1897[v2073]]));
                                                    const std::int64_t v2075 = (v2068 + v2074);
                                                    v2076 = v2075;
                                                }
                                                else
                                                {
                                                    v2076 = v2068;
                                                }

                                                v2077 = v2076;
                                            }
                                            else
                                            {
                                                v2077 = v2068;
                                            }

                                            const std::int64_t v2078 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_size);
                                            const std::int64_t v2079 = CodegenInteger::EuclideanMod(v2077, v2078);
                                            const size_t v2080 = static_cast<size_t>(v2079);
                                            const std::int64_t v2081 = static_cast<std::int64_t>(v2064);
                                            const size_t v2082 = CodegenInteger::NatDiv(v1938, 3);
                                            const std::int64_t v2083 = (std::get<1>(v1911[v1897[v2082]]) - v2081);
                                            const size_t v2084 = CodegenInteger::NatDiv(v1938, 3);
                                            const bool v2085 = (0 < std::get<0>(v1911[v1897[v2084]]));
                                            std::int64_t v2092;
                                            if (v2085)
                                            {
                                                const std::int64_t v2086 = CodegenInteger::FromIndex(0);
                                                const bool v2087 = (v2083 < v2086);
                                                std::int64_t v2091;
                                                if (v2087)
                                                {
                                                    const size_t v2088 = CodegenInteger::NatDiv(v1938, 3);
                                                    const std::int64_t v2089 = static_cast<std::int64_t>(std::get<0>(v1911[v1897[v2088]]));
                                                    const std::int64_t v2090 = (v2083 + v2089);
                                                    v2091 = v2090;
                                                }
                                                else
                                                {
                                                    v2091 = v2083;
                                                }

                                                v2092 = v2091;
                                            }
                                            else
                                            {
                                                v2092 = v2083;
                                            }

                                            const std::int64_t v2093 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_size);
                                            const std::int64_t v2094 = CodegenInteger::EuclideanDiv(v2092, v2093);
                                            [[maybe_unused]] size_t loop_v2095;
                                            loop_v2095 = 0;
                                            for (std::size_t v2096 = 0; v2096 < 8; ++v2096)
                                            {
                                                const bool v2097 = (v2096 <= v2080);
                                                bool v2098;
                                                if (v2097)
                                                {
                                                    v2098 = true;
                                                }
                                                else
                                                {
                                                    v2098 = false;
                                                }

                                                bool v2099;
                                                if (v2098)
                                                {
                                                    v2099 = ((((input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_gate) >> v2096) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v2099 = false;
                                                }

                                                const bool v2100 = (v2099 == true);
                                                size_t v2102;
                                                if (v2100)
                                                {
                                                    const size_t v2101 = CodegenInteger::Add<size_t>(loop_v2095, 1);
                                                    v2102 = v2101;
                                                }
                                                else
                                                {
                                                    v2102 = loop_v2095;
                                                }

                                                loop_v2095 = v2102;
                                            }

                                            const std::int64_t v2103 = CodegenInteger::FromIndex(loop_v2095);
                                            const std::int64_t v2104 = CodegenInteger::FromIndex(1);
                                            const std::int64_t v2105 = CodegenInteger::Subtract(v2103, v2104);
                                            const bool v2106 = (((((input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_gate) >> v2080) & 1u) != 0) == true);
                                            size_t v2107;
                                            std::int64_t v2108;
                                            std::int64_t v2109;
                                            if (v2106)
                                            {
                                                v2107 = v2080;
                                                v2108 = v2094;
                                                v2109 = v2105;
                                            }
                                            else
                                            {
                                                v2107 = loop_v2062.m_rhythmSlot;
                                                v2108 = loop_v2062.m_motivePosition;
                                                v2109 = loop_v2062.m_noteIndex;
                                            }

                                            v2110 = v2107;
                                            v2111 = v2108;
                                            v2112 = v2109;
                                        }
                                        else
                                        {
                                            v2110 = loop_v2062.m_rhythmSlot;
                                            v2111 = loop_v2062.m_motivePosition;
                                            v2112 = loop_v2062.m_noteIndex;
                                        }

                                        loop_v2062.m_rhythmSlot = v2110;
                                        loop_v2062.m_motivePosition = v2111;
                                        loop_v2062.m_noteIndex = v2112;
                                    }

                                    v2114 = loop_v2062.m_motivePosition;
                                    v2115 = loop_v2062.m_noteIndex;
                                }

                                const bool v2116 = (input.m_settings.m_arp.m_settings[v1938].m_cycle == true);
                                double v2186;
                                if (v2116)
                                {
                                    [[maybe_unused]] size_t loop_v2117;
                                    loop_v2117 = 0;
                                    for (std::size_t v2118 = 0; v2118 < 8; ++v2118)
                                    {
                                        const bool v2119 = (((((input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_gate) >> v2118) & 1u) != 0) == true);
                                        size_t v2121;
                                        if (v2119)
                                        {
                                            const size_t v2120 = CodegenInteger::Add<size_t>(loop_v2117, 1);
                                            v2121 = v2120;
                                        }
                                        else
                                        {
                                            v2121 = loop_v2117;
                                        }

                                        loop_v2117 = v2121;
                                    }

                                    const bool v2122 = (input.m_settings.m_arp.m_settings[v1938].m_retro == true);
                                    std::int64_t v2125;
                                    if (v2122)
                                    {
                                        const std::int64_t v2123 = CodegenInteger::FromIndex(loop_v2117);
                                        const std::int64_t v2124 = CodegenInteger::Subtract(v2123, v2115);
                                        v2125 = v2124;
                                    }
                                    else
                                    {
                                        v2125 = v2115;
                                    }

                                    const double v2126 = static_cast<double>(v2125);
                                    const double v2127 = (v2126 * input.m_settings.m_arp.m_settings[v1938].m_interval);
                                    const double v2128 = (input.m_settings.m_arp.m_settings[v1938].m_offset + v2127);
                                    const double v2129 = static_cast<double>(v2114);
                                    const double v2130 = (v2129 * input.m_settings.m_arp.m_settings[v1938].m_pageInterval);
                                    const double v2131 = (v2128 + v2130);
                                    [[maybe_unused]] size_t loop_v2132;
                                    loop_v2132 = 0;
                                    for (std::size_t v2133 = 0; v2133 < 8; ++v2133)
                                    {
                                        const bool v2134 = (((((input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_gate) >> v2133) & 1u) != 0) == true);
                                        size_t v2136;
                                        if (v2134)
                                        {
                                            const size_t v2135 = CodegenInteger::Add<size_t>(loop_v2132, 1);
                                            v2136 = v2135;
                                        }
                                        else
                                        {
                                            v2136 = loop_v2132;
                                        }

                                        loop_v2132 = v2136;
                                    }

                                    const bool v2137 = (input.m_settings.m_arp.m_settings[v1938].m_retro == true);
                                    std::int64_t v2140;
                                    if (v2137)
                                    {
                                        const std::int64_t v2138 = CodegenInteger::FromIndex(loop_v2132);
                                        const std::int64_t v2139 = CodegenInteger::Subtract(v2138, v2115);
                                        v2140 = v2139;
                                    }
                                    else
                                    {
                                        v2140 = v2115;
                                    }

                                    const double v2141 = static_cast<double>(v2140);
                                    const double v2142 = (v2141 * input.m_settings.m_arp.m_settings[v1938].m_interval);
                                    const double v2143 = (input.m_settings.m_arp.m_settings[v1938].m_offset + v2142);
                                    const double v2144 = static_cast<double>(v2114);
                                    const double v2145 = (v2144 * input.m_settings.m_arp.m_settings[v1938].m_pageInterval);
                                    const double v2146 = (v2143 + v2145);
                                    const double v2147 = (v2146 / 0x10000000000000p-51);
                                    const double v2148 = std::floor(v2147);
                                    const double v2149 = (0x10000000000000p-51 * v2148);
                                    const double v2150 = (v2131 - v2149);
                                    const bool v2151 = (1.0 < v2150);
                                    double v2153;
                                    if (v2151)
                                    {
                                        const double v2152 = (0x10000000000000p-51 - v2150);
                                        v2153 = v2152;
                                    }
                                    else
                                    {
                                        v2153 = v2150;
                                    }

                                    v2186 = v2153;
                                }
                                else
                                {
                                    [[maybe_unused]] size_t loop_v2154;
                                    loop_v2154 = 0;
                                    for (std::size_t v2155 = 0; v2155 < 8; ++v2155)
                                    {
                                        const bool v2156 = (((((input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_gate) >> v2155) & 1u) != 0) == true);
                                        size_t v2158;
                                        if (v2156)
                                        {
                                            const size_t v2157 = CodegenInteger::Add<size_t>(loop_v2154, 1);
                                            v2158 = v2157;
                                        }
                                        else
                                        {
                                            v2158 = loop_v2154;
                                        }

                                        loop_v2154 = v2158;
                                    }

                                    const bool v2159 = (input.m_settings.m_arp.m_settings[v1938].m_retro == true);
                                    std::int64_t v2162;
                                    if (v2159)
                                    {
                                        const std::int64_t v2160 = CodegenInteger::FromIndex(loop_v2154);
                                        const std::int64_t v2161 = CodegenInteger::Subtract(v2160, v2115);
                                        v2162 = v2161;
                                    }
                                    else
                                    {
                                        v2162 = v2115;
                                    }

                                    const double v2163 = static_cast<double>(v2162);
                                    const double v2164 = (v2163 * input.m_settings.m_arp.m_settings[v1938].m_interval);
                                    const double v2165 = (input.m_settings.m_arp.m_settings[v1938].m_offset + v2164);
                                    const double v2166 = static_cast<double>(v2114);
                                    const double v2167 = (v2166 * input.m_settings.m_arp.m_settings[v1938].m_pageInterval);
                                    const double v2168 = (v2165 + v2167);
                                    [[maybe_unused]] size_t loop_v2169;
                                    loop_v2169 = 0;
                                    for (std::size_t v2170 = 0; v2170 < 8; ++v2170)
                                    {
                                        const bool v2171 = (((((input.m_settings.m_arp.m_settings[v1938].m_rhythm.m_gate) >> v2170) & 1u) != 0) == true);
                                        size_t v2173;
                                        if (v2171)
                                        {
                                            const size_t v2172 = CodegenInteger::Add<size_t>(loop_v2169, 1);
                                            v2173 = v2172;
                                        }
                                        else
                                        {
                                            v2173 = loop_v2169;
                                        }

                                        loop_v2169 = v2173;
                                    }

                                    const bool v2174 = (input.m_settings.m_arp.m_settings[v1938].m_retro == true);
                                    std::int64_t v2177;
                                    if (v2174)
                                    {
                                        const std::int64_t v2175 = CodegenInteger::FromIndex(loop_v2169);
                                        const std::int64_t v2176 = CodegenInteger::Subtract(v2175, v2115);
                                        v2177 = v2176;
                                    }
                                    else
                                    {
                                        v2177 = v2115;
                                    }

                                    const double v2178 = static_cast<double>(v2177);
                                    const double v2179 = (v2178 * input.m_settings.m_arp.m_settings[v1938].m_interval);
                                    const double v2180 = (input.m_settings.m_arp.m_settings[v1938].m_offset + v2179);
                                    const double v2181 = static_cast<double>(v2114);
                                    const double v2182 = (v2181 * input.m_settings.m_arp.m_settings[v1938].m_pageInterval);
                                    const double v2183 = (v2180 + v2182);
                                    const double v2184 = std::floor(v2183);
                                    const double v2185 = (v2168 - v2184);
                                    v2186 = v2185;
                                }

                                const bool v2187 = (input.m_settings.m_arp.m_settings[v1938].m_invert == true);
                                double v2189;
                                if (v2187)
                                {
                                    const double v2188 = (1.0 - v2186);
                                    v2189 = v2188;
                                }
                                else
                                {
                                    v2189 = v2186;
                                }

                                const double v2190 = (input.m_settings.m_arp.m_settings[v1938].m_max - input.m_settings.m_arp.m_settings[v1938].m_min);
                                const double v2191 = (v2189 * v2190);
                                const double v2192 = (input.m_settings.m_arp.m_settings[v1938].m_min + v2191);
                                v2193 = v2192;
                            }

                            const size_t v2194 = CodegenInteger::NatDiv(v1938, 3);
                            [[maybe_unused]] const auto v2195 = SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd, v1938, loop_v1865, v2193);
                            std::get<0>(std::get<0>(v1937[v1938])) = v1862;
                            std::get<1>(std::get<0>(v1937[v1938])) = loop_v1865;
                            std::get<0>(std::get<2>(std::get<0>(v1937[v1938]))) = std::get<0>(v1911[v1897[v2194]]);
                            std::get<1>(std::get<2>(std::get<0>(v1937[v1938]))) = std::get<1>(v1911[v1897[v2194]]);
                            std::get<1>(v1937[v1938]) = v2193;
                            std::get<0>(std::get<0>(std::get<2>(v1937[v1938])))[0] = v2195.m_selectedSection.m_high[0];
                            std::get<0>(std::get<0>(std::get<2>(v1937[v1938])))[1] = v2195.m_selectedSection.m_high[1];
                            std::get<0>(std::get<0>(std::get<2>(v1937[v1938])))[2] = v2195.m_selectedSection.m_high[2];
                            std::get<1>(std::get<0>(std::get<2>(v1937[v1938])))[0] = v2195.m_selectedSection.m_total[0];
                            std::get<1>(std::get<0>(std::get<2>(v1937[v1938])))[1] = v2195.m_selectedSection.m_total[1];
                            std::get<1>(std::get<0>(std::get<2>(v1937[v1938])))[2] = v2195.m_selectedSection.m_total[2];
                            std::get<0>(std::get<0>(std::get<1>(std::get<2>(v1937[v1938])))) = v2195.m_value.m_fraction.m_numerator;
                            std::get<1>(std::get<0>(std::get<1>(std::get<2>(v1937[v1938])))) = v2195.m_value.m_fraction.m_denominator;
                            std::get<1>(std::get<1>(std::get<2>(v1937[v1938]))) = v2195.m_value.m_octave;
                            std::get<2>(std::get<1>(std::get<2>(v1937[v1938]))) = v2195.m_value.m_fractionOctaves;
                        }

                        [[maybe_unused]] unsigned char loop_v2196;
                        loop_v2196 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v2197 = 0; v2197 < 6; ++v2197)
                        {
                            const std::int64_t v2198 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v2197]);
                            const std::int64_t v2199 = CodegenInteger::FloorDiv(v1863, v2198);
                            bool v2200;
                            size_t v2201;
                            if (input.m_change.m_time.m_rhythm[v2197].m_reset.m_present)
                            {
                                v2200 = true;
                                v2201 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v2197].m_reset.m_value];
                            }
                            else
                            {
                                v2200 = false;
                                v2201 = size_t{};
                            }

                            size_t v2208;
                            if (v2200)
                            {
                                const size_t v2202 = CodegenInteger::NatMod(v2201, input.m_change.m_time.m_period[v2197]);
                                const bool v2203 = (v2202 == 0);
                                bool v2204;
                                if (v2203)
                                {
                                    v2204 = true;
                                }
                                else
                                {
                                    v2204 = false;
                                }

                                const bool v2205 = (v2204 == true);
                                size_t v2207;
                                if (v2205)
                                {
                                    const size_t v2206 = CodegenInteger::NatDiv(v2201, input.m_change.m_time.m_period[v2197]);
                                    v2207 = v2206;
                                }
                                else
                                {
                                    v2207 = 0;
                                }

                                v2208 = v2207;
                            }
                            else
                            {
                                v2208 = 0;
                            }

                            const bool v2209 = (0 < v2208);
                            std::int64_t v2212;
                            if (v2209)
                            {
                                const std::int64_t v2210 = static_cast<std::int64_t>(v2208);
                                const std::int64_t v2211 = CodegenInteger::EuclideanMod(v2199, v2210);
                                v2212 = v2211;
                            }
                            else
                            {
                                v2212 = v2199;
                            }

                            const std::int64_t v2213 = CodegenInteger::FromIndex(input.m_change.m_time.m_rhythm[v2197].m_gates.m_size);
                            const std::int64_t v2214 = CodegenInteger::EuclideanMod(v2212, v2213);
                            const size_t v2215 = static_cast<size_t>(v2214);
                            const bool v2216 = (((((input.m_change.m_time.m_rhythm[v2197].m_gates.m_gate) >> v2215) & 1u) != 0) == true);
                            unsigned char v2219;
                            if (v2216)
                            {
                                const unsigned char v2217 = static_cast<unsigned char>((v2197 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v2197 : 0ULL) & 63ULL);
                                const unsigned char v2218 = (loop_v2196 | v2217);
                                v2219 = v2218;
                            }
                            else
                            {
                                v2219 = loop_v2196;
                            }

                            loop_v2196 = v2219;
                        }

                        std::array<std::tuple<size_t, size_t>, 3> v2220;
                        for (std::size_t v2221 = 0; v2221 < 3; ++v2221)
                        {
                            bool v2222;
                            size_t v2223;
                            if (input.m_settings.m_arp.m_clock[v2221].m_present)
                            {
                                v2222 = true;
                                v2223 = input.m_settings.m_arp.m_clock[v2221].m_value;
                            }
                            else
                            {
                                v2222 = false;
                                v2223 = size_t{};
                            }

                            size_t v2224;
                            if (v2222)
                            {
                                v2224 = v2223;
                            }
                            else
                            {
                                v2224 = 6;
                            }

                            bool v2225;
                            size_t v2226;
                            if (input.m_settings.m_arp.m_reset[v2221].m_present)
                            {
                                v2225 = true;
                                v2226 = input.m_settings.m_arp.m_reset[v2221].m_value;
                            }
                            else
                            {
                                v2225 = false;
                                v2226 = size_t{};
                            }

                            size_t v2227;
                            if (v2225)
                            {
                                v2227 = v2226;
                            }
                            else
                            {
                                v2227 = 6;
                            }

                            std::get<0>(v2220[v2221]) = v2224;
                            std::get<1>(v2220[v2221]) = v2227;
                        }

                        std::array<size_t, 3> v2228;
                        for (std::size_t v2229 = 0; v2229 < 3; ++v2229)
                        {
                            [[maybe_unused]] size_t loop_v2230;
                            loop_v2230 = v2229;
                            for (std::size_t v2231 = 0; v2231 < 3; ++v2231)
                            {
                                const bool v2232 = (v2231 < loop_v2230);
                                bool v2233;
                                if (v2232)
                                {
                                    v2233 = true;
                                }
                                else
                                {
                                    v2233 = false;
                                }

                                bool v2236;
                                if (v2233)
                                {
                                    const bool v2234 = (std::get<0>(v2220[v2231]) == std::get<0>(v2220[v2229]));
                                    bool v2235;
                                    if (v2234)
                                    {
                                        v2235 = true;
                                    }
                                    else
                                    {
                                        v2235 = false;
                                    }

                                    v2236 = v2235;
                                }
                                else
                                {
                                    v2236 = false;
                                }

                                bool v2239;
                                if (v2236)
                                {
                                    const bool v2237 = (std::get<1>(v2220[v2231]) == std::get<1>(v2220[v2229]));
                                    bool v2238;
                                    if (v2237)
                                    {
                                        v2238 = true;
                                    }
                                    else
                                    {
                                        v2238 = false;
                                    }

                                    v2239 = v2238;
                                }
                                else
                                {
                                    v2239 = false;
                                }

                                const bool v2240 = (v2239 == true);
                                size_t v2241;
                                if (v2240)
                                {
                                    v2241 = v2231;
                                }
                                else
                                {
                                    v2241 = loop_v2230;
                                }

                                loop_v2230 = v2241;
                            }

                            v2228[v2229] = loop_v2230;
                        }

                        std::array<std::tuple<size_t, std::int64_t>, 3> v2242;
                        for (std::size_t v2243 = 0; v2243 < 3; ++v2243)
                        {
                            const bool v2244 = (v2228[v2243] == v2243);
                            bool v2245;
                            if (v2244)
                            {
                                v2245 = true;
                            }
                            else
                            {
                                v2245 = false;
                            }

                            const bool v2246 = (v2245 == true);
                            size_t v2266;
                            std::int64_t v2267;
                            if (v2246)
                            {
                                size_t v2263;
                                std::int64_t v2264;
                                if (input.m_settings.m_arp.m_clock[v2243].m_present)
                                {
                                    const std::int64_t v2247 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2243].m_value]);
                                    const std::int64_t v2248 = CodegenInteger::FloorDiv(v1863, v2247);
                                    bool v2249;
                                    size_t v2250;
                                    if (input.m_settings.m_arp.m_reset[v2243].m_present)
                                    {
                                        v2249 = true;
                                        v2250 = input.m_change.m_time.m_period[input.m_settings.m_arp.m_reset[v2243].m_value];
                                    }
                                    else
                                    {
                                        v2249 = false;
                                        v2250 = size_t{};
                                    }

                                    size_t v2257;
                                    if (v2249)
                                    {
                                        const size_t v2251 = CodegenInteger::NatMod(v2250, input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2243].m_value]);
                                        const bool v2252 = (v2251 == 0);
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
                                        size_t v2256;
                                        if (v2254)
                                        {
                                            const size_t v2255 = CodegenInteger::NatDiv(v2250, input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2243].m_value]);
                                            v2256 = v2255;
                                        }
                                        else
                                        {
                                            v2256 = 0;
                                        }

                                        v2257 = v2256;
                                    }
                                    else
                                    {
                                        v2257 = 0;
                                    }

                                    const bool v2258 = (0 < v2257);
                                    std::int64_t v2261;
                                    if (v2258)
                                    {
                                        const std::int64_t v2259 = static_cast<std::int64_t>(v2257);
                                        const std::int64_t v2260 = CodegenInteger::EuclideanMod(v2248, v2259);
                                        v2261 = v2260;
                                    }
                                    else
                                    {
                                        v2261 = v2248;
                                    }

                                    v2263 = v2257;
                                    v2264 = v2261;
                                }
                                else
                                {
                                    const std::int64_t v2262 = CodegenInteger::FromIndex(0);
                                    v2263 = 0;
                                    v2264 = v2262;
                                }

                                v2266 = v2263;
                                v2267 = v2264;
                            }
                            else
                            {
                                const std::int64_t v2265 = CodegenInteger::FromIndex(0);
                                v2266 = 0;
                                v2267 = v2265;
                            }

                            std::get<0>(v2242[v2243]) = v2266;
                            std::get<1>(v2242[v2243]) = v2267;
                        }

                        std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v2268;
                        for (std::size_t v2269 = 0; v2269 < 9; ++v2269)
                        {
                            const size_t v2270 = CodegenInteger::NatDiv(v2269, 3);
                            const bool v2271 = !input.m_settings.m_arp.m_clock[v2270].m_present;
                            const bool v2272 = (v2271 == true);
                            double v2524;
                            if (v2272)
                            {
                                const bool v2273 = (input.m_settings.m_arp.m_settings[v2269].m_cycle == true);
                                double v2355;
                                if (v2273)
                                {
                                    [[maybe_unused]] size_t loop_v2274;
                                    loop_v2274 = 0;
                                    for (std::size_t v2275 = 0; v2275 < 8; ++v2275)
                                    {
                                        const bool v2276 = (((((input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_gate) >> v2275) & 1u) != 0) == true);
                                        size_t v2278;
                                        if (v2276)
                                        {
                                            const size_t v2277 = CodegenInteger::Add<size_t>(loop_v2274, 1);
                                            v2278 = v2277;
                                        }
                                        else
                                        {
                                            v2278 = loop_v2274;
                                        }

                                        loop_v2274 = v2278;
                                    }

                                    const bool v2279 = (input.m_settings.m_arp.m_settings[v2269].m_retro == true);
                                    std::int64_t v2284;
                                    if (v2279)
                                    {
                                        const std::int64_t v2280 = CodegenInteger::FromIndex(loop_v2274);
                                        const std::int64_t v2281 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v2282 = CodegenInteger::Subtract(v2280, v2281);
                                        v2284 = v2282;
                                    }
                                    else
                                    {
                                        const std::int64_t v2283 = CodegenInteger::FromIndex(0);
                                        v2284 = v2283;
                                    }

                                    const double v2285 = static_cast<double>(v2284);
                                    const double v2286 = (v2285 * input.m_settings.m_arp.m_settings[v2269].m_interval);
                                    const double v2287 = (input.m_settings.m_arp.m_settings[v2269].m_offset + v2286);
                                    const std::int64_t v2288 = CodegenInteger::FromIndex(0);
                                    const double v2289 = static_cast<double>(v2288);
                                    const double v2290 = (v2289 * input.m_settings.m_arp.m_settings[v2269].m_pageInterval);
                                    const double v2291 = (v2287 + v2290);
                                    [[maybe_unused]] size_t loop_v2292;
                                    loop_v2292 = 0;
                                    for (std::size_t v2293 = 0; v2293 < 8; ++v2293)
                                    {
                                        const bool v2294 = (((((input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_gate) >> v2293) & 1u) != 0) == true);
                                        size_t v2296;
                                        if (v2294)
                                        {
                                            const size_t v2295 = CodegenInteger::Add<size_t>(loop_v2292, 1);
                                            v2296 = v2295;
                                        }
                                        else
                                        {
                                            v2296 = loop_v2292;
                                        }

                                        loop_v2292 = v2296;
                                    }

                                    const bool v2297 = (input.m_settings.m_arp.m_settings[v2269].m_retro == true);
                                    std::int64_t v2302;
                                    if (v2297)
                                    {
                                        const std::int64_t v2298 = CodegenInteger::FromIndex(loop_v2292);
                                        const std::int64_t v2299 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v2300 = CodegenInteger::Subtract(v2298, v2299);
                                        v2302 = v2300;
                                    }
                                    else
                                    {
                                        const std::int64_t v2301 = CodegenInteger::FromIndex(0);
                                        v2302 = v2301;
                                    }

                                    const double v2303 = static_cast<double>(v2302);
                                    const double v2304 = (v2303 * input.m_settings.m_arp.m_settings[v2269].m_interval);
                                    const double v2305 = (input.m_settings.m_arp.m_settings[v2269].m_offset + v2304);
                                    const std::int64_t v2306 = CodegenInteger::FromIndex(0);
                                    const double v2307 = static_cast<double>(v2306);
                                    const double v2308 = (v2307 * input.m_settings.m_arp.m_settings[v2269].m_pageInterval);
                                    const double v2309 = (v2305 + v2308);
                                    const double v2310 = (v2309 / 0x10000000000000p-51);
                                    const double v2311 = std::floor(v2310);
                                    const double v2312 = (0x10000000000000p-51 * v2311);
                                    const double v2313 = (v2291 - v2312);
                                    const bool v2314 = (1.0 < v2313);
                                    double v2316;
                                    if (v2314)
                                    {
                                        const double v2315 = (0x10000000000000p-51 - v2313);
                                        v2316 = v2315;
                                    }
                                    else
                                    {
                                        v2316 = v2313;
                                    }

                                    v2355 = v2316;
                                }
                                else
                                {
                                    [[maybe_unused]] size_t loop_v2317;
                                    loop_v2317 = 0;
                                    for (std::size_t v2318 = 0; v2318 < 8; ++v2318)
                                    {
                                        const bool v2319 = (((((input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_gate) >> v2318) & 1u) != 0) == true);
                                        size_t v2321;
                                        if (v2319)
                                        {
                                            const size_t v2320 = CodegenInteger::Add<size_t>(loop_v2317, 1);
                                            v2321 = v2320;
                                        }
                                        else
                                        {
                                            v2321 = loop_v2317;
                                        }

                                        loop_v2317 = v2321;
                                    }

                                    const bool v2322 = (input.m_settings.m_arp.m_settings[v2269].m_retro == true);
                                    std::int64_t v2327;
                                    if (v2322)
                                    {
                                        const std::int64_t v2323 = CodegenInteger::FromIndex(loop_v2317);
                                        const std::int64_t v2324 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v2325 = CodegenInteger::Subtract(v2323, v2324);
                                        v2327 = v2325;
                                    }
                                    else
                                    {
                                        const std::int64_t v2326 = CodegenInteger::FromIndex(0);
                                        v2327 = v2326;
                                    }

                                    const double v2328 = static_cast<double>(v2327);
                                    const double v2329 = (v2328 * input.m_settings.m_arp.m_settings[v2269].m_interval);
                                    const double v2330 = (input.m_settings.m_arp.m_settings[v2269].m_offset + v2329);
                                    const std::int64_t v2331 = CodegenInteger::FromIndex(0);
                                    const double v2332 = static_cast<double>(v2331);
                                    const double v2333 = (v2332 * input.m_settings.m_arp.m_settings[v2269].m_pageInterval);
                                    const double v2334 = (v2330 + v2333);
                                    [[maybe_unused]] size_t loop_v2335;
                                    loop_v2335 = 0;
                                    for (std::size_t v2336 = 0; v2336 < 8; ++v2336)
                                    {
                                        const bool v2337 = (((((input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_gate) >> v2336) & 1u) != 0) == true);
                                        size_t v2339;
                                        if (v2337)
                                        {
                                            const size_t v2338 = CodegenInteger::Add<size_t>(loop_v2335, 1);
                                            v2339 = v2338;
                                        }
                                        else
                                        {
                                            v2339 = loop_v2335;
                                        }

                                        loop_v2335 = v2339;
                                    }

                                    const bool v2340 = (input.m_settings.m_arp.m_settings[v2269].m_retro == true);
                                    std::int64_t v2345;
                                    if (v2340)
                                    {
                                        const std::int64_t v2341 = CodegenInteger::FromIndex(loop_v2335);
                                        const std::int64_t v2342 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v2343 = CodegenInteger::Subtract(v2341, v2342);
                                        v2345 = v2343;
                                    }
                                    else
                                    {
                                        const std::int64_t v2344 = CodegenInteger::FromIndex(0);
                                        v2345 = v2344;
                                    }

                                    const double v2346 = static_cast<double>(v2345);
                                    const double v2347 = (v2346 * input.m_settings.m_arp.m_settings[v2269].m_interval);
                                    const double v2348 = (input.m_settings.m_arp.m_settings[v2269].m_offset + v2347);
                                    const std::int64_t v2349 = CodegenInteger::FromIndex(0);
                                    const double v2350 = static_cast<double>(v2349);
                                    const double v2351 = (v2350 * input.m_settings.m_arp.m_settings[v2269].m_pageInterval);
                                    const double v2352 = (v2348 + v2351);
                                    const double v2353 = std::floor(v2352);
                                    const double v2354 = (v2334 - v2353);
                                    v2355 = v2354;
                                }

                                const bool v2356 = (input.m_settings.m_arp.m_settings[v2269].m_invert == true);
                                double v2358;
                                if (v2356)
                                {
                                    const double v2357 = (1.0 - v2355);
                                    v2358 = v2357;
                                }
                                else
                                {
                                    v2358 = v2355;
                                }

                                const double v2359 = (input.m_settings.m_arp.m_settings[v2269].m_max - input.m_settings.m_arp.m_settings[v2269].m_min);
                                const double v2360 = (v2358 * v2359);
                                const double v2361 = (input.m_settings.m_arp.m_settings[v2269].m_min + v2360);
                                v2524 = v2361;
                            }
                            else
                            {
                                const size_t v2362 = CodegenInteger::NatDiv(v2269, 3);
                                const std::int64_t v2363 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_size);
                                const std::int64_t v2364 = CodegenInteger::EuclideanMod(std::get<1>(v2242[v2228[v2362]]), v2363);
                                const size_t v2365 = static_cast<size_t>(v2364);
                                const size_t v2366 = CodegenInteger::NatDiv(v2269, 3);
                                const std::int64_t v2367 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_size);
                                const std::int64_t v2368 = CodegenInteger::EuclideanDiv(std::get<1>(v2242[v2228[v2366]]), v2367);
                                [[maybe_unused]] size_t loop_v2369;
                                loop_v2369 = 0;
                                for (std::size_t v2370 = 0; v2370 < 8; ++v2370)
                                {
                                    const bool v2371 = (v2370 <= v2365);
                                    bool v2372;
                                    if (v2371)
                                    {
                                        v2372 = true;
                                    }
                                    else
                                    {
                                        v2372 = false;
                                    }

                                    bool v2373;
                                    if (v2372)
                                    {
                                        v2373 = ((((input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_gate) >> v2370) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v2373 = false;
                                    }

                                    const bool v2374 = (v2373 == true);
                                    size_t v2376;
                                    if (v2374)
                                    {
                                        const size_t v2375 = CodegenInteger::Add<size_t>(loop_v2369, 1);
                                        v2376 = v2375;
                                    }
                                    else
                                    {
                                        v2376 = loop_v2369;
                                    }

                                    loop_v2369 = v2376;
                                }

                                const std::int64_t v2377 = CodegenInteger::FromIndex(loop_v2369);
                                const std::int64_t v2378 = CodegenInteger::FromIndex(1);
                                const std::int64_t v2379 = CodegenInteger::Subtract(v2377, v2378);
                                const bool v2380 = (((((input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_gate) >> v2365) & 1u) != 0) == true);
                                std::int64_t v2445;
                                std::int64_t v2446;
                                if (v2380)
                                {
                                    v2445 = v2368;
                                    v2446 = v2379;
                                }
                                else
                                {
                                    const size_t v2381 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_size));
                                    const size_t v2382 = CodegenInteger::NatDiv(v2269, 3);
                                    const bool v2383 = (std::get<0>(v2242[v2228[v2382]]) == 0);
                                    bool v2384;
                                    if (v2383)
                                    {
                                        v2384 = true;
                                    }
                                    else
                                    {
                                        v2384 = false;
                                    }

                                    const bool v2385 = (v2384 == true);
                                    size_t v2390;
                                    if (v2385)
                                    {
                                        v2390 = input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_size;
                                    }
                                    else
                                    {
                                        const size_t v2386 = CodegenInteger::NatDiv(v2269, 3);
                                        const bool v2387 = (v2381 <= std::get<0>(v2242[v2228[v2386]]));
                                        size_t v2389;
                                        if (v2387)
                                        {
                                            v2389 = v2381;
                                        }
                                        else
                                        {
                                            const size_t v2388 = CodegenInteger::NatDiv(v2269, 3);
                                            v2389 = std::get<0>(v2242[v2228[v2388]]);
                                        }

                                        v2390 = v2389;
                                    }

                                    const std::int64_t v2391 = CodegenInteger::FromIndex(0);
                                    const std::int64_t v2392 = CodegenInteger::FromIndex(0);
                                    struct loop_v2393_Type
                                    {
                                        size_t m_rhythmSlot;
                                        std::int64_t m_motivePosition;
                                        std::int64_t m_noteIndex;
                                    };

                                    [[maybe_unused]] loop_v2393_Type loop_v2393;
                                    loop_v2393.m_rhythmSlot = v2365;
                                    loop_v2393.m_motivePosition = v2391;
                                    loop_v2393.m_noteIndex = v2392;
                                    for (std::size_t v2394 = 0; v2394 < 15; ++v2394)
                                    {
                                        const size_t v2395 = (15 < v2394 ? 0 : 15 - v2394);
                                        const bool v2396 = (v2395 < v2390);
                                        size_t v2441;
                                        std::int64_t v2442;
                                        std::int64_t v2443;
                                        if (v2396)
                                        {
                                            const std::int64_t v2397 = static_cast<std::int64_t>(v2395);
                                            const size_t v2398 = CodegenInteger::NatDiv(v2269, 3);
                                            const std::int64_t v2399 = (std::get<1>(v2242[v2228[v2398]]) - v2397);
                                            const size_t v2400 = CodegenInteger::NatDiv(v2269, 3);
                                            const bool v2401 = (0 < std::get<0>(v2242[v2228[v2400]]));
                                            std::int64_t v2408;
                                            if (v2401)
                                            {
                                                const std::int64_t v2402 = CodegenInteger::FromIndex(0);
                                                const bool v2403 = (v2399 < v2402);
                                                std::int64_t v2407;
                                                if (v2403)
                                                {
                                                    const size_t v2404 = CodegenInteger::NatDiv(v2269, 3);
                                                    const std::int64_t v2405 = static_cast<std::int64_t>(std::get<0>(v2242[v2228[v2404]]));
                                                    const std::int64_t v2406 = (v2399 + v2405);
                                                    v2407 = v2406;
                                                }
                                                else
                                                {
                                                    v2407 = v2399;
                                                }

                                                v2408 = v2407;
                                            }
                                            else
                                            {
                                                v2408 = v2399;
                                            }

                                            const std::int64_t v2409 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_size);
                                            const std::int64_t v2410 = CodegenInteger::EuclideanMod(v2408, v2409);
                                            const size_t v2411 = static_cast<size_t>(v2410);
                                            const std::int64_t v2412 = static_cast<std::int64_t>(v2395);
                                            const size_t v2413 = CodegenInteger::NatDiv(v2269, 3);
                                            const std::int64_t v2414 = (std::get<1>(v2242[v2228[v2413]]) - v2412);
                                            const size_t v2415 = CodegenInteger::NatDiv(v2269, 3);
                                            const bool v2416 = (0 < std::get<0>(v2242[v2228[v2415]]));
                                            std::int64_t v2423;
                                            if (v2416)
                                            {
                                                const std::int64_t v2417 = CodegenInteger::FromIndex(0);
                                                const bool v2418 = (v2414 < v2417);
                                                std::int64_t v2422;
                                                if (v2418)
                                                {
                                                    const size_t v2419 = CodegenInteger::NatDiv(v2269, 3);
                                                    const std::int64_t v2420 = static_cast<std::int64_t>(std::get<0>(v2242[v2228[v2419]]));
                                                    const std::int64_t v2421 = (v2414 + v2420);
                                                    v2422 = v2421;
                                                }
                                                else
                                                {
                                                    v2422 = v2414;
                                                }

                                                v2423 = v2422;
                                            }
                                            else
                                            {
                                                v2423 = v2414;
                                            }

                                            const std::int64_t v2424 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_size);
                                            const std::int64_t v2425 = CodegenInteger::EuclideanDiv(v2423, v2424);
                                            [[maybe_unused]] size_t loop_v2426;
                                            loop_v2426 = 0;
                                            for (std::size_t v2427 = 0; v2427 < 8; ++v2427)
                                            {
                                                const bool v2428 = (v2427 <= v2411);
                                                bool v2429;
                                                if (v2428)
                                                {
                                                    v2429 = true;
                                                }
                                                else
                                                {
                                                    v2429 = false;
                                                }

                                                bool v2430;
                                                if (v2429)
                                                {
                                                    v2430 = ((((input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_gate) >> v2427) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v2430 = false;
                                                }

                                                const bool v2431 = (v2430 == true);
                                                size_t v2433;
                                                if (v2431)
                                                {
                                                    const size_t v2432 = CodegenInteger::Add<size_t>(loop_v2426, 1);
                                                    v2433 = v2432;
                                                }
                                                else
                                                {
                                                    v2433 = loop_v2426;
                                                }

                                                loop_v2426 = v2433;
                                            }

                                            const std::int64_t v2434 = CodegenInteger::FromIndex(loop_v2426);
                                            const std::int64_t v2435 = CodegenInteger::FromIndex(1);
                                            const std::int64_t v2436 = CodegenInteger::Subtract(v2434, v2435);
                                            const bool v2437 = (((((input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_gate) >> v2411) & 1u) != 0) == true);
                                            size_t v2438;
                                            std::int64_t v2439;
                                            std::int64_t v2440;
                                            if (v2437)
                                            {
                                                v2438 = v2411;
                                                v2439 = v2425;
                                                v2440 = v2436;
                                            }
                                            else
                                            {
                                                v2438 = loop_v2393.m_rhythmSlot;
                                                v2439 = loop_v2393.m_motivePosition;
                                                v2440 = loop_v2393.m_noteIndex;
                                            }

                                            v2441 = v2438;
                                            v2442 = v2439;
                                            v2443 = v2440;
                                        }
                                        else
                                        {
                                            v2441 = loop_v2393.m_rhythmSlot;
                                            v2442 = loop_v2393.m_motivePosition;
                                            v2443 = loop_v2393.m_noteIndex;
                                        }

                                        loop_v2393.m_rhythmSlot = v2441;
                                        loop_v2393.m_motivePosition = v2442;
                                        loop_v2393.m_noteIndex = v2443;
                                    }

                                    v2445 = loop_v2393.m_motivePosition;
                                    v2446 = loop_v2393.m_noteIndex;
                                }

                                const bool v2447 = (input.m_settings.m_arp.m_settings[v2269].m_cycle == true);
                                double v2517;
                                if (v2447)
                                {
                                    [[maybe_unused]] size_t loop_v2448;
                                    loop_v2448 = 0;
                                    for (std::size_t v2449 = 0; v2449 < 8; ++v2449)
                                    {
                                        const bool v2450 = (((((input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_gate) >> v2449) & 1u) != 0) == true);
                                        size_t v2452;
                                        if (v2450)
                                        {
                                            const size_t v2451 = CodegenInteger::Add<size_t>(loop_v2448, 1);
                                            v2452 = v2451;
                                        }
                                        else
                                        {
                                            v2452 = loop_v2448;
                                        }

                                        loop_v2448 = v2452;
                                    }

                                    const bool v2453 = (input.m_settings.m_arp.m_settings[v2269].m_retro == true);
                                    std::int64_t v2456;
                                    if (v2453)
                                    {
                                        const std::int64_t v2454 = CodegenInteger::FromIndex(loop_v2448);
                                        const std::int64_t v2455 = CodegenInteger::Subtract(v2454, v2446);
                                        v2456 = v2455;
                                    }
                                    else
                                    {
                                        v2456 = v2446;
                                    }

                                    const double v2457 = static_cast<double>(v2456);
                                    const double v2458 = (v2457 * input.m_settings.m_arp.m_settings[v2269].m_interval);
                                    const double v2459 = (input.m_settings.m_arp.m_settings[v2269].m_offset + v2458);
                                    const double v2460 = static_cast<double>(v2445);
                                    const double v2461 = (v2460 * input.m_settings.m_arp.m_settings[v2269].m_pageInterval);
                                    const double v2462 = (v2459 + v2461);
                                    [[maybe_unused]] size_t loop_v2463;
                                    loop_v2463 = 0;
                                    for (std::size_t v2464 = 0; v2464 < 8; ++v2464)
                                    {
                                        const bool v2465 = (((((input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_gate) >> v2464) & 1u) != 0) == true);
                                        size_t v2467;
                                        if (v2465)
                                        {
                                            const size_t v2466 = CodegenInteger::Add<size_t>(loop_v2463, 1);
                                            v2467 = v2466;
                                        }
                                        else
                                        {
                                            v2467 = loop_v2463;
                                        }

                                        loop_v2463 = v2467;
                                    }

                                    const bool v2468 = (input.m_settings.m_arp.m_settings[v2269].m_retro == true);
                                    std::int64_t v2471;
                                    if (v2468)
                                    {
                                        const std::int64_t v2469 = CodegenInteger::FromIndex(loop_v2463);
                                        const std::int64_t v2470 = CodegenInteger::Subtract(v2469, v2446);
                                        v2471 = v2470;
                                    }
                                    else
                                    {
                                        v2471 = v2446;
                                    }

                                    const double v2472 = static_cast<double>(v2471);
                                    const double v2473 = (v2472 * input.m_settings.m_arp.m_settings[v2269].m_interval);
                                    const double v2474 = (input.m_settings.m_arp.m_settings[v2269].m_offset + v2473);
                                    const double v2475 = static_cast<double>(v2445);
                                    const double v2476 = (v2475 * input.m_settings.m_arp.m_settings[v2269].m_pageInterval);
                                    const double v2477 = (v2474 + v2476);
                                    const double v2478 = (v2477 / 0x10000000000000p-51);
                                    const double v2479 = std::floor(v2478);
                                    const double v2480 = (0x10000000000000p-51 * v2479);
                                    const double v2481 = (v2462 - v2480);
                                    const bool v2482 = (1.0 < v2481);
                                    double v2484;
                                    if (v2482)
                                    {
                                        const double v2483 = (0x10000000000000p-51 - v2481);
                                        v2484 = v2483;
                                    }
                                    else
                                    {
                                        v2484 = v2481;
                                    }

                                    v2517 = v2484;
                                }
                                else
                                {
                                    [[maybe_unused]] size_t loop_v2485;
                                    loop_v2485 = 0;
                                    for (std::size_t v2486 = 0; v2486 < 8; ++v2486)
                                    {
                                        const bool v2487 = (((((input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_gate) >> v2486) & 1u) != 0) == true);
                                        size_t v2489;
                                        if (v2487)
                                        {
                                            const size_t v2488 = CodegenInteger::Add<size_t>(loop_v2485, 1);
                                            v2489 = v2488;
                                        }
                                        else
                                        {
                                            v2489 = loop_v2485;
                                        }

                                        loop_v2485 = v2489;
                                    }

                                    const bool v2490 = (input.m_settings.m_arp.m_settings[v2269].m_retro == true);
                                    std::int64_t v2493;
                                    if (v2490)
                                    {
                                        const std::int64_t v2491 = CodegenInteger::FromIndex(loop_v2485);
                                        const std::int64_t v2492 = CodegenInteger::Subtract(v2491, v2446);
                                        v2493 = v2492;
                                    }
                                    else
                                    {
                                        v2493 = v2446;
                                    }

                                    const double v2494 = static_cast<double>(v2493);
                                    const double v2495 = (v2494 * input.m_settings.m_arp.m_settings[v2269].m_interval);
                                    const double v2496 = (input.m_settings.m_arp.m_settings[v2269].m_offset + v2495);
                                    const double v2497 = static_cast<double>(v2445);
                                    const double v2498 = (v2497 * input.m_settings.m_arp.m_settings[v2269].m_pageInterval);
                                    const double v2499 = (v2496 + v2498);
                                    [[maybe_unused]] size_t loop_v2500;
                                    loop_v2500 = 0;
                                    for (std::size_t v2501 = 0; v2501 < 8; ++v2501)
                                    {
                                        const bool v2502 = (((((input.m_settings.m_arp.m_settings[v2269].m_rhythm.m_gate) >> v2501) & 1u) != 0) == true);
                                        size_t v2504;
                                        if (v2502)
                                        {
                                            const size_t v2503 = CodegenInteger::Add<size_t>(loop_v2500, 1);
                                            v2504 = v2503;
                                        }
                                        else
                                        {
                                            v2504 = loop_v2500;
                                        }

                                        loop_v2500 = v2504;
                                    }

                                    const bool v2505 = (input.m_settings.m_arp.m_settings[v2269].m_retro == true);
                                    std::int64_t v2508;
                                    if (v2505)
                                    {
                                        const std::int64_t v2506 = CodegenInteger::FromIndex(loop_v2500);
                                        const std::int64_t v2507 = CodegenInteger::Subtract(v2506, v2446);
                                        v2508 = v2507;
                                    }
                                    else
                                    {
                                        v2508 = v2446;
                                    }

                                    const double v2509 = static_cast<double>(v2508);
                                    const double v2510 = (v2509 * input.m_settings.m_arp.m_settings[v2269].m_interval);
                                    const double v2511 = (input.m_settings.m_arp.m_settings[v2269].m_offset + v2510);
                                    const double v2512 = static_cast<double>(v2445);
                                    const double v2513 = (v2512 * input.m_settings.m_arp.m_settings[v2269].m_pageInterval);
                                    const double v2514 = (v2511 + v2513);
                                    const double v2515 = std::floor(v2514);
                                    const double v2516 = (v2499 - v2515);
                                    v2517 = v2516;
                                }

                                const bool v2518 = (input.m_settings.m_arp.m_settings[v2269].m_invert == true);
                                double v2520;
                                if (v2518)
                                {
                                    const double v2519 = (1.0 - v2517);
                                    v2520 = v2519;
                                }
                                else
                                {
                                    v2520 = v2517;
                                }

                                const double v2521 = (input.m_settings.m_arp.m_settings[v2269].m_max - input.m_settings.m_arp.m_settings[v2269].m_min);
                                const double v2522 = (v2520 * v2521);
                                const double v2523 = (input.m_settings.m_arp.m_settings[v2269].m_min + v2522);
                                v2524 = v2523;
                            }

                            const size_t v2525 = CodegenInteger::NatDiv(v2269, 3);
                            [[maybe_unused]] const auto v2526 = SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd, v2269, loop_v2196, v2524);
                            std::get<0>(std::get<0>(v2268[v2269])) = v1863;
                            std::get<1>(std::get<0>(v2268[v2269])) = loop_v2196;
                            std::get<0>(std::get<2>(std::get<0>(v2268[v2269]))) = std::get<0>(v2242[v2228[v2525]]);
                            std::get<1>(std::get<2>(std::get<0>(v2268[v2269]))) = std::get<1>(v2242[v2228[v2525]]);
                            std::get<1>(v2268[v2269]) = v2524;
                            std::get<0>(std::get<0>(std::get<2>(v2268[v2269])))[0] = v2526.m_selectedSection.m_high[0];
                            std::get<0>(std::get<0>(std::get<2>(v2268[v2269])))[1] = v2526.m_selectedSection.m_high[1];
                            std::get<0>(std::get<0>(std::get<2>(v2268[v2269])))[2] = v2526.m_selectedSection.m_high[2];
                            std::get<1>(std::get<0>(std::get<2>(v2268[v2269])))[0] = v2526.m_selectedSection.m_total[0];
                            std::get<1>(std::get<0>(std::get<2>(v2268[v2269])))[1] = v2526.m_selectedSection.m_total[1];
                            std::get<1>(std::get<0>(std::get<2>(v2268[v2269])))[2] = v2526.m_selectedSection.m_total[2];
                            std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2268[v2269])))) = v2526.m_value.m_fraction.m_numerator;
                            std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2268[v2269])))) = v2526.m_value.m_fraction.m_denominator;
                            std::get<1>(std::get<1>(std::get<2>(v2268[v2269]))) = v2526.m_value.m_octave;
                            std::get<2>(std::get<1>(std::get<2>(v2268[v2269]))) = v2526.m_value.m_fractionOctaves;
                        }

                        std::array<std::tuple<bool, bool>, 9> v2527;
                        for (std::size_t v2528 = 0; v2528 < 9; ++v2528)
                        {
                            const unsigned char v2529 = state.m_logic.m_snd.m_chooser[v2528].m_lens;
                            const bool v2532 = (((static_cast<unsigned long long>(v2529) >> 0) & 1u) != 0);
                            bool v2541;
                            if (v2532)
                            {
                                bool v2540;
                                if (input.m_change.m_previousTick.m_present)
                                {
                                    const std::int64_t v2533 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                                    const std::int64_t v2534 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2533);
                                    const std::int64_t v2535 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                                    const std::int64_t v2536 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2535);
                                    const bool v2537 = (v2534 == v2536);
                                    bool v2538;
                                    if (v2537)
                                    {
                                        v2538 = true;
                                    }
                                    else
                                    {
                                        v2538 = false;
                                    }

                                    const bool v2539 = !v2538;
                                    v2540 = v2539;
                                }
                                else
                                {
                                    v2540 = false;
                                }

                                v2541 = v2540;
                            }
                            else
                            {
                                v2541 = false;
                            }

                            bool v2597;
                            if (v2541)
                            {
                                v2597 = true;
                            }
                            else
                            {
                                const bool v2542 = (((static_cast<unsigned long long>(v2529) >> 1) & 1u) != 0);
                                bool v2551;
                                if (v2542)
                                {
                                    bool v2550;
                                    if (input.m_change.m_previousTick.m_present)
                                    {
                                        const std::int64_t v2543 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                                        const std::int64_t v2544 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2543);
                                        const std::int64_t v2545 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                                        const std::int64_t v2546 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2545);
                                        const bool v2547 = (v2544 == v2546);
                                        bool v2548;
                                        if (v2547)
                                        {
                                            v2548 = true;
                                        }
                                        else
                                        {
                                            v2548 = false;
                                        }

                                        const bool v2549 = !v2548;
                                        v2550 = v2549;
                                    }
                                    else
                                    {
                                        v2550 = false;
                                    }

                                    v2551 = v2550;
                                }
                                else
                                {
                                    v2551 = false;
                                }

                                bool v2596;
                                if (v2551)
                                {
                                    v2596 = true;
                                }
                                else
                                {
                                    const bool v2552 = (((static_cast<unsigned long long>(v2529) >> 2) & 1u) != 0);
                                    bool v2561;
                                    if (v2552)
                                    {
                                        bool v2560;
                                        if (input.m_change.m_previousTick.m_present)
                                        {
                                            const std::int64_t v2553 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                            const std::int64_t v2554 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2553);
                                            const std::int64_t v2555 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                            const std::int64_t v2556 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2555);
                                            const bool v2557 = (v2554 == v2556);
                                            bool v2558;
                                            if (v2557)
                                            {
                                                v2558 = true;
                                            }
                                            else
                                            {
                                                v2558 = false;
                                            }

                                            const bool v2559 = !v2558;
                                            v2560 = v2559;
                                        }
                                        else
                                        {
                                            v2560 = false;
                                        }

                                        v2561 = v2560;
                                    }
                                    else
                                    {
                                        v2561 = false;
                                    }

                                    bool v2595;
                                    if (v2561)
                                    {
                                        v2595 = true;
                                    }
                                    else
                                    {
                                        const bool v2562 = (((static_cast<unsigned long long>(v2529) >> 3) & 1u) != 0);
                                        bool v2571;
                                        if (v2562)
                                        {
                                            bool v2570;
                                            if (input.m_change.m_previousTick.m_present)
                                            {
                                                const std::int64_t v2563 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                                const std::int64_t v2564 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2563);
                                                const std::int64_t v2565 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                                const std::int64_t v2566 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2565);
                                                const bool v2567 = (v2564 == v2566);
                                                bool v2568;
                                                if (v2567)
                                                {
                                                    v2568 = true;
                                                }
                                                else
                                                {
                                                    v2568 = false;
                                                }

                                                const bool v2569 = !v2568;
                                                v2570 = v2569;
                                            }
                                            else
                                            {
                                                v2570 = false;
                                            }

                                            v2571 = v2570;
                                        }
                                        else
                                        {
                                            v2571 = false;
                                        }

                                        bool v2594;
                                        if (v2571)
                                        {
                                            v2594 = true;
                                        }
                                        else
                                        {
                                            const bool v2572 = (((static_cast<unsigned long long>(v2529) >> 4) & 1u) != 0);
                                            bool v2581;
                                            if (v2572)
                                            {
                                                bool v2580;
                                                if (input.m_change.m_previousTick.m_present)
                                                {
                                                    const std::int64_t v2573 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                                    const std::int64_t v2574 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2573);
                                                    const std::int64_t v2575 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                                    const std::int64_t v2576 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2575);
                                                    const bool v2577 = (v2574 == v2576);
                                                    bool v2578;
                                                    if (v2577)
                                                    {
                                                        v2578 = true;
                                                    }
                                                    else
                                                    {
                                                        v2578 = false;
                                                    }

                                                    const bool v2579 = !v2578;
                                                    v2580 = v2579;
                                                }
                                                else
                                                {
                                                    v2580 = false;
                                                }

                                                v2581 = v2580;
                                            }
                                            else
                                            {
                                                v2581 = false;
                                            }

                                            bool v2593;
                                            if (v2581)
                                            {
                                                v2593 = true;
                                            }
                                            else
                                            {
                                                const bool v2582 = (((static_cast<unsigned long long>(v2529) >> 5) & 1u) != 0);
                                                bool v2591;
                                                if (v2582)
                                                {
                                                    bool v2590;
                                                    if (input.m_change.m_previousTick.m_present)
                                                    {
                                                        const std::int64_t v2583 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                                        const std::int64_t v2584 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2583);
                                                        const std::int64_t v2585 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                                        const std::int64_t v2586 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2585);
                                                        const bool v2587 = (v2584 == v2586);
                                                        bool v2588;
                                                        if (v2587)
                                                        {
                                                            v2588 = true;
                                                        }
                                                        else
                                                        {
                                                            v2588 = false;
                                                        }

                                                        const bool v2589 = !v2588;
                                                        v2590 = v2589;
                                                    }
                                                    else
                                                    {
                                                        v2590 = false;
                                                    }

                                                    v2591 = v2590;
                                                }
                                                else
                                                {
                                                    v2591 = false;
                                                }

                                                bool v2592;
                                                if (v2591)
                                                {
                                                    v2592 = true;
                                                }
                                                else
                                                {
                                                    v2592 = false;
                                                }

                                                v2593 = v2592;
                                            }

                                            v2594 = v2593;
                                        }

                                        v2595 = v2594;
                                    }

                                    v2596 = v2595;
                                }

                                v2597 = v2596;
                            }

                            const size_t v2598 = CodegenInteger::NatDiv(v2528, 3);
                            bool v2607;
                            if (input.m_settings.m_arp.m_clock[v2598].m_present)
                            {
                                bool v2606;
                                if (input.m_change.m_previousTick.m_present)
                                {
                                    const std::int64_t v2599 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2598].m_value]);
                                    const std::int64_t v2600 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2599);
                                    const std::int64_t v2601 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2598].m_value]);
                                    const std::int64_t v2602 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2601);
                                    const bool v2603 = (v2600 == v2602);
                                    bool v2604;
                                    if (v2603)
                                    {
                                        v2604 = true;
                                    }
                                    else
                                    {
                                        v2604 = false;
                                    }

                                    const bool v2605 = !v2604;
                                    v2606 = v2605;
                                }
                                else
                                {
                                    v2606 = false;
                                }

                                v2607 = v2606;
                            }
                            else
                            {
                                v2607 = false;
                            }

                            bool v2608;
                            if (v2597)
                            {
                                v2608 = true;
                            }
                            else
                            {
                                v2608 = v2607;
                            }

                            bool v2617;
                            if (v2608)
                            {
                                const bool v2609 = (std::get<1>(std::get<1>(std::get<2>(v1937[v2528]))) == std::get<1>(std::get<1>(std::get<2>(v2268[v2528]))));
                                bool v2610;
                                if (v2609)
                                {
                                    v2610 = true;
                                }
                                else
                                {
                                    v2610 = false;
                                }

                                bool v2615;
                                if (v2610)
                                {
                                    const size_t v2611 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(v1937[v2528]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2268[v2528]))))));
                                    const size_t v2612 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2268[v2528]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(v1937[v2528]))))));
                                    const bool v2613 = (v2611 == v2612);
                                    bool v2614;
                                    if (v2613)
                                    {
                                        v2614 = true;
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

                                const bool v2616 = !v2615;
                                v2617 = v2616;
                            }
                            else
                            {
                                v2617 = false;
                            }

                            bool v2621;
                            if (v2607)
                            {
                                const std::int64_t v2618 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v2528].m_rhythm.m_size);
                                const std::int64_t v2619 = CodegenInteger::EuclideanMod(std::get<1>(std::get<2>(std::get<0>(v2268[v2528]))), v2618);
                                const size_t v2620 = static_cast<size_t>(v2619);
                                v2621 = ((((input.m_settings.m_arp.m_settings[v2528].m_rhythm.m_gate) >> v2620) & 1u) != 0);
                            }
                            else
                            {
                                v2621 = false;
                            }

                            std::get<0>(v2527[v2528]) = v2617;
                            std::get<1>(v2527[v2528]) = v2621;
                        }

                        std::array<bool, 9> v2622;
                        for (std::size_t v2623 = 0; v2623 < 9; ++v2623)
                        {
                            v2622[v2623] = false;
                        }

                        [[maybe_unused]] std::array<bool, 9> loop_v2624;
                        loop_v2624 = v2622;
                        for (std::size_t v2625 = 0; v2625 < 9; ++v2625)
                        {
                            const size_t v2626 = CodegenInteger::NatDiv(v2625, 3);
                            const bool v2627 = (0 < v2625);
                            bool v2628;
                            if (v2627)
                            {
                                v2628 = true;
                            }
                            else
                            {
                                v2628 = false;
                            }

                            bool v2634;
                            if (v2628)
                            {
                                const bool v2629 = (0 == v2626);
                                bool v2630;
                                if (v2629)
                                {
                                    v2630 = true;
                                }
                                else
                                {
                                    v2630 = false;
                                }

                                const bool v2631 = !v2630;
                                bool v2633;
                                if (v2631)
                                {
                                    v2633 = true;
                                }
                                else
                                {
                                    const bool v2632 = !input.m_settings.m_routing.m_unisonMaster[v2626].m_present;
                                    v2633 = v2632;
                                }

                                v2634 = v2633;
                            }
                            else
                            {
                                v2634 = false;
                            }

                            bool v2635;
                            if (v2634)
                            {
                                v2635 = ((((input.m_settings.m_routing.m_interrupts[v2626]) >> 0) & 1u) != 0);
                            }
                            else
                            {
                                v2635 = false;
                            }

                            bool v2636;
                            if (v2635)
                            {
                                v2636 = loop_v2624[0];
                            }
                            else
                            {
                                v2636 = false;
                            }

                            bool v2638;
                            if (v2636)
                            {
                                const bool v2637 = !((((input.m_settings.m_routing.m_muted) >> 0) & 1u) != 0);
                                v2638 = v2637;
                            }
                            else
                            {
                                v2638 = false;
                            }

                            bool v2743;
                            if (v2638)
                            {
                                v2743 = true;
                            }
                            else
                            {
                                const bool v2639 = (1 < v2625);
                                bool v2640;
                                if (v2639)
                                {
                                    v2640 = true;
                                }
                                else
                                {
                                    v2640 = false;
                                }

                                bool v2646;
                                if (v2640)
                                {
                                    const bool v2641 = (0 == v2626);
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
                                    bool v2645;
                                    if (v2643)
                                    {
                                        v2645 = true;
                                    }
                                    else
                                    {
                                        const bool v2644 = !input.m_settings.m_routing.m_unisonMaster[v2626].m_present;
                                        v2645 = v2644;
                                    }

                                    v2646 = v2645;
                                }
                                else
                                {
                                    v2646 = false;
                                }

                                bool v2647;
                                if (v2646)
                                {
                                    v2647 = ((((input.m_settings.m_routing.m_interrupts[v2626]) >> 0) & 1u) != 0);
                                }
                                else
                                {
                                    v2647 = false;
                                }

                                bool v2648;
                                if (v2647)
                                {
                                    v2648 = loop_v2624[1];
                                }
                                else
                                {
                                    v2648 = false;
                                }

                                bool v2650;
                                if (v2648)
                                {
                                    const bool v2649 = !((((input.m_settings.m_routing.m_muted) >> 1) & 1u) != 0);
                                    v2650 = v2649;
                                }
                                else
                                {
                                    v2650 = false;
                                }

                                bool v2742;
                                if (v2650)
                                {
                                    v2742 = true;
                                }
                                else
                                {
                                    const bool v2651 = (2 < v2625);
                                    bool v2652;
                                    if (v2651)
                                    {
                                        v2652 = true;
                                    }
                                    else
                                    {
                                        v2652 = false;
                                    }

                                    bool v2658;
                                    if (v2652)
                                    {
                                        const bool v2653 = (0 == v2626);
                                        bool v2654;
                                        if (v2653)
                                        {
                                            v2654 = true;
                                        }
                                        else
                                        {
                                            v2654 = false;
                                        }

                                        const bool v2655 = !v2654;
                                        bool v2657;
                                        if (v2655)
                                        {
                                            v2657 = true;
                                        }
                                        else
                                        {
                                            const bool v2656 = !input.m_settings.m_routing.m_unisonMaster[v2626].m_present;
                                            v2657 = v2656;
                                        }

                                        v2658 = v2657;
                                    }
                                    else
                                    {
                                        v2658 = false;
                                    }

                                    bool v2659;
                                    if (v2658)
                                    {
                                        v2659 = ((((input.m_settings.m_routing.m_interrupts[v2626]) >> 0) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v2659 = false;
                                    }

                                    bool v2660;
                                    if (v2659)
                                    {
                                        v2660 = loop_v2624[2];
                                    }
                                    else
                                    {
                                        v2660 = false;
                                    }

                                    bool v2662;
                                    if (v2660)
                                    {
                                        const bool v2661 = !((((input.m_settings.m_routing.m_muted) >> 2) & 1u) != 0);
                                        v2662 = v2661;
                                    }
                                    else
                                    {
                                        v2662 = false;
                                    }

                                    bool v2741;
                                    if (v2662)
                                    {
                                        v2741 = true;
                                    }
                                    else
                                    {
                                        const bool v2663 = (3 < v2625);
                                        bool v2664;
                                        if (v2663)
                                        {
                                            v2664 = true;
                                        }
                                        else
                                        {
                                            v2664 = false;
                                        }

                                        bool v2670;
                                        if (v2664)
                                        {
                                            const bool v2665 = (1 == v2626);
                                            bool v2666;
                                            if (v2665)
                                            {
                                                v2666 = true;
                                            }
                                            else
                                            {
                                                v2666 = false;
                                            }

                                            const bool v2667 = !v2666;
                                            bool v2669;
                                            if (v2667)
                                            {
                                                v2669 = true;
                                            }
                                            else
                                            {
                                                const bool v2668 = !input.m_settings.m_routing.m_unisonMaster[v2626].m_present;
                                                v2669 = v2668;
                                            }

                                            v2670 = v2669;
                                        }
                                        else
                                        {
                                            v2670 = false;
                                        }

                                        bool v2671;
                                        if (v2670)
                                        {
                                            v2671 = ((((input.m_settings.m_routing.m_interrupts[v2626]) >> 1) & 1u) != 0);
                                        }
                                        else
                                        {
                                            v2671 = false;
                                        }

                                        bool v2672;
                                        if (v2671)
                                        {
                                            v2672 = loop_v2624[3];
                                        }
                                        else
                                        {
                                            v2672 = false;
                                        }

                                        bool v2674;
                                        if (v2672)
                                        {
                                            const bool v2673 = !((((input.m_settings.m_routing.m_muted) >> 3) & 1u) != 0);
                                            v2674 = v2673;
                                        }
                                        else
                                        {
                                            v2674 = false;
                                        }

                                        bool v2740;
                                        if (v2674)
                                        {
                                            v2740 = true;
                                        }
                                        else
                                        {
                                            const bool v2675 = (4 < v2625);
                                            bool v2676;
                                            if (v2675)
                                            {
                                                v2676 = true;
                                            }
                                            else
                                            {
                                                v2676 = false;
                                            }

                                            bool v2682;
                                            if (v2676)
                                            {
                                                const bool v2677 = (1 == v2626);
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
                                                bool v2681;
                                                if (v2679)
                                                {
                                                    v2681 = true;
                                                }
                                                else
                                                {
                                                    const bool v2680 = !input.m_settings.m_routing.m_unisonMaster[v2626].m_present;
                                                    v2681 = v2680;
                                                }

                                                v2682 = v2681;
                                            }
                                            else
                                            {
                                                v2682 = false;
                                            }

                                            bool v2683;
                                            if (v2682)
                                            {
                                                v2683 = ((((input.m_settings.m_routing.m_interrupts[v2626]) >> 1) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v2683 = false;
                                            }

                                            bool v2684;
                                            if (v2683)
                                            {
                                                v2684 = loop_v2624[4];
                                            }
                                            else
                                            {
                                                v2684 = false;
                                            }

                                            bool v2686;
                                            if (v2684)
                                            {
                                                const bool v2685 = !((((input.m_settings.m_routing.m_muted) >> 4) & 1u) != 0);
                                                v2686 = v2685;
                                            }
                                            else
                                            {
                                                v2686 = false;
                                            }

                                            bool v2739;
                                            if (v2686)
                                            {
                                                v2739 = true;
                                            }
                                            else
                                            {
                                                const bool v2687 = (5 < v2625);
                                                bool v2688;
                                                if (v2687)
                                                {
                                                    v2688 = true;
                                                }
                                                else
                                                {
                                                    v2688 = false;
                                                }

                                                bool v2694;
                                                if (v2688)
                                                {
                                                    const bool v2689 = (1 == v2626);
                                                    bool v2690;
                                                    if (v2689)
                                                    {
                                                        v2690 = true;
                                                    }
                                                    else
                                                    {
                                                        v2690 = false;
                                                    }

                                                    const bool v2691 = !v2690;
                                                    bool v2693;
                                                    if (v2691)
                                                    {
                                                        v2693 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v2692 = !input.m_settings.m_routing.m_unisonMaster[v2626].m_present;
                                                        v2693 = v2692;
                                                    }

                                                    v2694 = v2693;
                                                }
                                                else
                                                {
                                                    v2694 = false;
                                                }

                                                bool v2695;
                                                if (v2694)
                                                {
                                                    v2695 = ((((input.m_settings.m_routing.m_interrupts[v2626]) >> 1) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v2695 = false;
                                                }

                                                bool v2696;
                                                if (v2695)
                                                {
                                                    v2696 = loop_v2624[5];
                                                }
                                                else
                                                {
                                                    v2696 = false;
                                                }

                                                bool v2698;
                                                if (v2696)
                                                {
                                                    const bool v2697 = !((((input.m_settings.m_routing.m_muted) >> 5) & 1u) != 0);
                                                    v2698 = v2697;
                                                }
                                                else
                                                {
                                                    v2698 = false;
                                                }

                                                bool v2738;
                                                if (v2698)
                                                {
                                                    v2738 = true;
                                                }
                                                else
                                                {
                                                    const bool v2699 = (6 < v2625);
                                                    bool v2700;
                                                    if (v2699)
                                                    {
                                                        v2700 = true;
                                                    }
                                                    else
                                                    {
                                                        v2700 = false;
                                                    }

                                                    bool v2706;
                                                    if (v2700)
                                                    {
                                                        const bool v2701 = (2 == v2626);
                                                        bool v2702;
                                                        if (v2701)
                                                        {
                                                            v2702 = true;
                                                        }
                                                        else
                                                        {
                                                            v2702 = false;
                                                        }

                                                        const bool v2703 = !v2702;
                                                        bool v2705;
                                                        if (v2703)
                                                        {
                                                            v2705 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v2704 = !input.m_settings.m_routing.m_unisonMaster[v2626].m_present;
                                                            v2705 = v2704;
                                                        }

                                                        v2706 = v2705;
                                                    }
                                                    else
                                                    {
                                                        v2706 = false;
                                                    }

                                                    bool v2707;
                                                    if (v2706)
                                                    {
                                                        v2707 = ((((input.m_settings.m_routing.m_interrupts[v2626]) >> 2) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v2707 = false;
                                                    }

                                                    bool v2708;
                                                    if (v2707)
                                                    {
                                                        v2708 = loop_v2624[6];
                                                    }
                                                    else
                                                    {
                                                        v2708 = false;
                                                    }

                                                    bool v2710;
                                                    if (v2708)
                                                    {
                                                        const bool v2709 = !((((input.m_settings.m_routing.m_muted) >> 6) & 1u) != 0);
                                                        v2710 = v2709;
                                                    }
                                                    else
                                                    {
                                                        v2710 = false;
                                                    }

                                                    bool v2737;
                                                    if (v2710)
                                                    {
                                                        v2737 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v2711 = (7 < v2625);
                                                        bool v2712;
                                                        if (v2711)
                                                        {
                                                            v2712 = true;
                                                        }
                                                        else
                                                        {
                                                            v2712 = false;
                                                        }

                                                        bool v2718;
                                                        if (v2712)
                                                        {
                                                            const bool v2713 = (2 == v2626);
                                                            bool v2714;
                                                            if (v2713)
                                                            {
                                                                v2714 = true;
                                                            }
                                                            else
                                                            {
                                                                v2714 = false;
                                                            }

                                                            const bool v2715 = !v2714;
                                                            bool v2717;
                                                            if (v2715)
                                                            {
                                                                v2717 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v2716 = !input.m_settings.m_routing.m_unisonMaster[v2626].m_present;
                                                                v2717 = v2716;
                                                            }

                                                            v2718 = v2717;
                                                        }
                                                        else
                                                        {
                                                            v2718 = false;
                                                        }

                                                        bool v2719;
                                                        if (v2718)
                                                        {
                                                            v2719 = ((((input.m_settings.m_routing.m_interrupts[v2626]) >> 2) & 1u) != 0);
                                                        }
                                                        else
                                                        {
                                                            v2719 = false;
                                                        }

                                                        bool v2720;
                                                        if (v2719)
                                                        {
                                                            v2720 = loop_v2624[7];
                                                        }
                                                        else
                                                        {
                                                            v2720 = false;
                                                        }

                                                        bool v2722;
                                                        if (v2720)
                                                        {
                                                            const bool v2721 = !((((input.m_settings.m_routing.m_muted) >> 7) & 1u) != 0);
                                                            v2722 = v2721;
                                                        }
                                                        else
                                                        {
                                                            v2722 = false;
                                                        }

                                                        bool v2736;
                                                        if (v2722)
                                                        {
                                                            v2736 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v2723 = (8 < v2625);
                                                            bool v2724;
                                                            if (v2723)
                                                            {
                                                                v2724 = true;
                                                            }
                                                            else
                                                            {
                                                                v2724 = false;
                                                            }

                                                            bool v2730;
                                                            if (v2724)
                                                            {
                                                                const bool v2725 = (2 == v2626);
                                                                bool v2726;
                                                                if (v2725)
                                                                {
                                                                    v2726 = true;
                                                                }
                                                                else
                                                                {
                                                                    v2726 = false;
                                                                }

                                                                const bool v2727 = !v2726;
                                                                bool v2729;
                                                                if (v2727)
                                                                {
                                                                    v2729 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v2728 = !input.m_settings.m_routing.m_unisonMaster[v2626].m_present;
                                                                    v2729 = v2728;
                                                                }

                                                                v2730 = v2729;
                                                            }
                                                            else
                                                            {
                                                                v2730 = false;
                                                            }

                                                            bool v2731;
                                                            if (v2730)
                                                            {
                                                                v2731 = ((((input.m_settings.m_routing.m_interrupts[v2626]) >> 2) & 1u) != 0);
                                                            }
                                                            else
                                                            {
                                                                v2731 = false;
                                                            }

                                                            bool v2732;
                                                            if (v2731)
                                                            {
                                                                v2732 = loop_v2624[8];
                                                            }
                                                            else
                                                            {
                                                                v2732 = false;
                                                            }

                                                            bool v2734;
                                                            if (v2732)
                                                            {
                                                                const bool v2733 = !((((input.m_settings.m_routing.m_muted) >> 8) & 1u) != 0);
                                                                v2734 = v2733;
                                                            }
                                                            else
                                                            {
                                                                v2734 = false;
                                                            }

                                                            bool v2735;
                                                            if (v2734)
                                                            {
                                                                v2735 = true;
                                                            }
                                                            else
                                                            {
                                                                v2735 = false;
                                                            }

                                                            v2736 = v2735;
                                                        }

                                                        v2737 = v2736;
                                                    }

                                                    v2738 = v2737;
                                                }

                                                v2739 = v2738;
                                            }

                                            v2740 = v2739;
                                        }

                                        v2741 = v2740;
                                    }

                                    v2742 = v2741;
                                }

                                v2743 = v2742;
                            }

                            const size_t v2744 = CodegenInteger::NatDiv(v2625, 3);
                            const size_t v2745 = CodegenInteger::NatDiv(v2625, 3);
                            bool v2748;
                            size_t v2749;
                            if (input.m_settings.m_routing.m_unisonMaster[v2745].m_present)
                            {
                                const size_t v2746 = (static_cast<size_t>(3) * static_cast<size_t>(v2745));
                                const size_t v2747 = (v2746 + input.m_settings.m_routing.m_unisonMaster[v2745].m_value);
                                v2748 = true;
                                v2749 = v2747;
                            }
                            else
                            {
                                v2748 = false;
                                v2749 = size_t{};
                            }

                            size_t v2750;
                            if (v2748)
                            {
                                v2750 = v2749;
                            }
                            else
                            {
                                v2750 = v2625;
                            }

                            bool v2751;
                            if (((((input.m_settings.m_routing.m_onPitchChange) >> v2744) & 1u) != 0))
                            {
                                v2751 = std::get<0>(v2527[v2750]);
                            }
                            else
                            {
                                v2751 = false;
                            }

                            bool v2753;
                            if (v2751)
                            {
                                v2753 = true;
                            }
                            else
                            {
                                bool v2752;
                                if (((((input.m_settings.m_routing.m_onSubTrigger) >> v2744) & 1u) != 0))
                                {
                                    v2752 = std::get<1>(v2527[v2750]);
                                }
                                else
                                {
                                    v2752 = false;
                                }

                                v2753 = v2752;
                            }

                            bool v2755;
                            if (v2753)
                            {
                                const bool v2754 = !v2743;
                                v2755 = v2754;
                            }
                            else
                            {
                                v2755 = false;
                            }

                            loop_v2624[v2625] = v2755;
                        }

                        unsigned short v2756{};
                        for (std::size_t v2757 = 0; v2757 < 9; ++v2757)
                        {
                            v2756 |= static_cast<unsigned short>(static_cast<unsigned long long>(loop_v2624[v2757]) << v2757);
                        }

                        bool v2760;
                        size_t v2761;
                        if (input.m_settings.m_routing.m_unisonMaster[0].m_present)
                        {
                            const size_t v2758 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                            const size_t v2759 = (v2758 + input.m_settings.m_routing.m_unisonMaster[0].m_value);
                            v2760 = true;
                            v2761 = v2759;
                        }
                        else
                        {
                            v2760 = false;
                            v2761 = size_t{};
                        }

                        size_t v2762;
                        if (v2760)
                        {
                            v2762 = v2761;
                        }
                        else
                        {
                            v2762 = 0;
                        }

                        bool v2765;
                        size_t v2766;
                        if (input.m_settings.m_routing.m_unisonMaster[0].m_present)
                        {
                            const size_t v2763 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                            const size_t v2764 = (v2763 + input.m_settings.m_routing.m_unisonMaster[0].m_value);
                            v2765 = true;
                            v2766 = v2764;
                        }
                        else
                        {
                            v2765 = false;
                            v2766 = size_t{};
                        }

                        size_t v2767;
                        if (v2765)
                        {
                            v2767 = v2766;
                        }
                        else
                        {
                            v2767 = 1;
                        }

                        bool v2770;
                        size_t v2771;
                        if (input.m_settings.m_routing.m_unisonMaster[0].m_present)
                        {
                            const size_t v2768 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                            const size_t v2769 = (v2768 + input.m_settings.m_routing.m_unisonMaster[0].m_value);
                            v2770 = true;
                            v2771 = v2769;
                        }
                        else
                        {
                            v2770 = false;
                            v2771 = size_t{};
                        }

                        size_t v2772;
                        if (v2770)
                        {
                            v2772 = v2771;
                        }
                        else
                        {
                            v2772 = 2;
                        }

                        bool v2775;
                        size_t v2776;
                        if (input.m_settings.m_routing.m_unisonMaster[1].m_present)
                        {
                            const size_t v2773 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                            const size_t v2774 = (v2773 + input.m_settings.m_routing.m_unisonMaster[1].m_value);
                            v2775 = true;
                            v2776 = v2774;
                        }
                        else
                        {
                            v2775 = false;
                            v2776 = size_t{};
                        }

                        size_t v2777;
                        if (v2775)
                        {
                            v2777 = v2776;
                        }
                        else
                        {
                            v2777 = 3;
                        }

                        bool v2780;
                        size_t v2781;
                        if (input.m_settings.m_routing.m_unisonMaster[1].m_present)
                        {
                            const size_t v2778 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                            const size_t v2779 = (v2778 + input.m_settings.m_routing.m_unisonMaster[1].m_value);
                            v2780 = true;
                            v2781 = v2779;
                        }
                        else
                        {
                            v2780 = false;
                            v2781 = size_t{};
                        }

                        size_t v2782;
                        if (v2780)
                        {
                            v2782 = v2781;
                        }
                        else
                        {
                            v2782 = 4;
                        }

                        bool v2785;
                        size_t v2786;
                        if (input.m_settings.m_routing.m_unisonMaster[1].m_present)
                        {
                            const size_t v2783 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                            const size_t v2784 = (v2783 + input.m_settings.m_routing.m_unisonMaster[1].m_value);
                            v2785 = true;
                            v2786 = v2784;
                        }
                        else
                        {
                            v2785 = false;
                            v2786 = size_t{};
                        }

                        size_t v2787;
                        if (v2785)
                        {
                            v2787 = v2786;
                        }
                        else
                        {
                            v2787 = 5;
                        }

                        bool v2790;
                        size_t v2791;
                        if (input.m_settings.m_routing.m_unisonMaster[2].m_present)
                        {
                            const size_t v2788 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                            const size_t v2789 = (v2788 + input.m_settings.m_routing.m_unisonMaster[2].m_value);
                            v2790 = true;
                            v2791 = v2789;
                        }
                        else
                        {
                            v2790 = false;
                            v2791 = size_t{};
                        }

                        size_t v2792;
                        if (v2790)
                        {
                            v2792 = v2791;
                        }
                        else
                        {
                            v2792 = 6;
                        }

                        bool v2795;
                        size_t v2796;
                        if (input.m_settings.m_routing.m_unisonMaster[2].m_present)
                        {
                            const size_t v2793 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                            const size_t v2794 = (v2793 + input.m_settings.m_routing.m_unisonMaster[2].m_value);
                            v2795 = true;
                            v2796 = v2794;
                        }
                        else
                        {
                            v2795 = false;
                            v2796 = size_t{};
                        }

                        size_t v2797;
                        if (v2795)
                        {
                            v2797 = v2796;
                        }
                        else
                        {
                            v2797 = 7;
                        }

                        bool v2800;
                        size_t v2801;
                        if (input.m_settings.m_routing.m_unisonMaster[2].m_present)
                        {
                            const size_t v2798 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                            const size_t v2799 = (v2798 + input.m_settings.m_routing.m_unisonMaster[2].m_value);
                            v2800 = true;
                            v2801 = v2799;
                        }
                        else
                        {
                            v2800 = false;
                            v2801 = size_t{};
                        }

                        size_t v2802;
                        if (v2800)
                        {
                            v2802 = v2801;
                        }
                        else
                        {
                            v2802 = 8;
                        }

                        std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>>, 9> v2803;
                        for (std::size_t v2804 = 0; v2804 < 9; ++v2804)
                        {
                            bool v2805;
                            if (((((v2756) >> v2804) & 1u) != 0))
                            {
                                v2805 = true;
                            }
                            else
                            {
                                v2805 = false;
                            }

                            bool v2807;
                            if (v2805)
                            {
                                const bool v2806 = !((((input.m_settings.m_routing.m_muted) >> v2804) & 1u) != 0);
                                v2807 = v2806;
                            }
                            else
                            {
                                v2807 = false;
                            }

                            bool v2809;
                            if (v2807)
                            {
                                const size_t v2808 = CodegenInteger::NatDiv(v2804, 3);
                                v2809 = std::get<0>(v1822[v2808]);
                            }
                            else
                            {
                                v2809 = false;
                            }

                            const bool v2810 = (v2809 == true);
                            bool v2812;
                            std::uint8_t v2813;
                            std::uint8_t v2814;
                            std::uint8_t v2815;
                            std::uint8_t v2816;
                            std::uint8_t v2817;
                            std::uint8_t v2818;
                            size_t v2819;
                            size_t v2820;
                            std::int64_t v2821;
                            double v2822;
                            std::int64_t v2823;
                            size_t v2824;
                            if (v2810)
                            {
                                std::array<size_t, 9> v2811;
                                v2811[0] = v2762;
                                v2811[1] = v2767;
                                v2811[2] = v2772;
                                v2811[3] = v2777;
                                v2811[4] = v2782;
                                v2811[5] = v2787;
                                v2811[6] = v2792;
                                v2811[7] = v2797;
                                v2811[8] = v2802;
                                v2812 = true;
                                v2813 = std::get<0>(std::get<0>(std::get<2>(v2268[v2811[v2804]])))[0];
                                v2814 = std::get<0>(std::get<0>(std::get<2>(v2268[v2811[v2804]])))[1];
                                v2815 = std::get<0>(std::get<0>(std::get<2>(v2268[v2811[v2804]])))[2];
                                v2816 = std::get<1>(std::get<0>(std::get<2>(v2268[v2811[v2804]])))[0];
                                v2817 = std::get<1>(std::get<0>(std::get<2>(v2268[v2811[v2804]])))[1];
                                v2818 = std::get<1>(std::get<0>(std::get<2>(v2268[v2811[v2804]])))[2];
                                v2819 = std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2268[v2811[v2804]]))));
                                v2820 = std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2268[v2811[v2804]]))));
                                v2821 = std::get<1>(std::get<1>(std::get<2>(v2268[v2811[v2804]])));
                                v2822 = std::get<2>(std::get<1>(std::get<2>(v2268[v2811[v2804]])));
                                v2823 = input.m_settings.m_octaveOffset[v2804];
                                v2824 = v2811[v2804];
                            }
                            else
                            {
                                v2812 = false;
                                v2813 = std::uint8_t{};
                                v2814 = std::uint8_t{};
                                v2815 = std::uint8_t{};
                                v2816 = std::uint8_t{};
                                v2817 = std::uint8_t{};
                                v2818 = std::uint8_t{};
                                v2819 = size_t{};
                                v2820 = size_t{};
                                v2821 = std::int64_t{};
                                v2822 = double{};
                                v2823 = std::int64_t{};
                                v2824 = size_t{};
                            }

                            std::get<0>(v2803[v2804]) = v2812;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v2803[v2804]))))[0] = v2813;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v2803[v2804]))))[1] = v2814;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v2803[v2804]))))[2] = v2815;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v2803[v2804]))))[0] = v2816;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v2803[v2804]))))[1] = v2817;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v2803[v2804]))))[2] = v2818;
                            std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v2803[v2804]))))) = v2819;
                            std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v2803[v2804]))))) = v2820;
                            std::get<1>(std::get<1>(std::get<0>(std::get<1>(v2803[v2804])))) = v2821;
                            std::get<2>(std::get<1>(std::get<0>(std::get<1>(v2803[v2804])))) = v2822;
                            std::get<1>(std::get<1>(v2803[v2804])) = v2823;
                            std::get<2>(std::get<1>(v2803[v2804])) = v2824;
                        }

                        v3614 = v2803;
                        v3615 = v1857;
                    }
                    else
                    {
                        std::array<std::tuple<bool, std::int64_t>, 6> v2825;
                        for (std::size_t v2826 = 0; v2826 < 6; ++v2826)
                        {
                            const size_t v2827 = CodegenInteger::NatMod(v2826, 3);
                            bool v2838;
                            std::int64_t v2839;
                            if (std::get<0>(v1822[v2827]))
                            {
                                const bool v2828 = (v2826 < 3);
                                bool v2836;
                                std::int64_t v2837;
                                if (v2828)
                                {
                                    v2836 = true;
                                    v2837 = std::get<0>(std::get<1>(v1822[v2827]));
                                }
                                else
                                {
                                    const bool v2829 = (std::get<1>(std::get<1>(v1822[v2827])) == 1u);
                                    bool v2830;
                                    if (v2829)
                                    {
                                        v2830 = true;
                                    }
                                    else
                                    {
                                        v2830 = false;
                                    }

                                    const bool v2831 = (v2830 == true);
                                    bool v2834;
                                    std::int64_t v2835;
                                    if (v2831)
                                    {
                                        const std::int64_t v2832 = static_cast<std::int64_t>(v1790[v2827]);
                                        const std::int64_t v2833 = (std::get<0>(std::get<1>(v1822[v2827])) - v2832);
                                        v2834 = true;
                                        v2835 = v2833;
                                    }
                                    else
                                    {
                                        v2834 = false;
                                        v2835 = std::int64_t{};
                                    }

                                    v2836 = v2834;
                                    v2837 = v2835;
                                }

                                v2838 = v2836;
                                v2839 = v2837;
                            }
                            else
                            {
                                v2838 = false;
                                v2839 = std::int64_t{};
                            }

                            std::get<0>(v2825[v2826]) = v2838;
                            std::get<1>(v2825[v2826]) = v2839;
                        }

                        std::array<std::tuple<bool, std::int64_t>, 12> v2840;
                        for (std::size_t v2841 = 0; v2841 < 12; ++v2841)
                        {
                            const size_t v2842 = CodegenInteger::NatDiv(v2841, 2);
                            bool v2850;
                            std::int64_t v2851;
                            if (std::get<0>(v2825[v2842]))
                            {
                                const size_t v2843 = CodegenInteger::NatMod(v2841, 2);
                                const bool v2844 = (v2843 == 0);
                                bool v2845;
                                if (v2844)
                                {
                                    v2845 = true;
                                }
                                else
                                {
                                    v2845 = false;
                                }

                                const bool v2846 = (v2845 == true);
                                std::int64_t v2849;
                                if (v2846)
                                {
                                    const std::int64_t v2847 = static_cast<std::int64_t>(1);
                                    const std::int64_t v2848 = (std::get<1>(v2825[v2842]) - v2847);
                                    v2849 = v2848;
                                }
                                else
                                {
                                    v2849 = std::get<1>(v2825[v2842]);
                                }

                                v2850 = true;
                                v2851 = v2849;
                            }
                            else
                            {
                                v2850 = false;
                                v2851 = std::int64_t{};
                            }

                            std::get<0>(v2840[v2841]) = v2850;
                            std::get<1>(v2840[v2841]) = v2851;
                        }

                        std::array<size_t, 12> v2852;
                        for (std::size_t v2853 = 0; v2853 < 12; ++v2853)
                        {
                            size_t v2864;
                            if (std::get<0>(v2840[v2853]))
                            {
                                [[maybe_unused]] size_t loop_v2854;
                                loop_v2854 = v2853;
                                for (std::size_t v2855 = 0; v2855 < 12; ++v2855)
                                {
                                    const bool v2856 = (v2855 < loop_v2854);
                                    bool v2857;
                                    if (v2856)
                                    {
                                        v2857 = true;
                                    }
                                    else
                                    {
                                        v2857 = false;
                                    }

                                    bool v2861;
                                    if (v2857)
                                    {
                                        bool v2860;
                                        if (std::get<0>(v2840[v2855]))
                                        {
                                            const bool v2858 = (std::get<1>(v2840[v2855]) == std::get<1>(v2840[v2853]));
                                            bool v2859;
                                            if (v2858)
                                            {
                                                v2859 = true;
                                            }
                                            else
                                            {
                                                v2859 = false;
                                            }

                                            v2860 = v2859;
                                        }
                                        else
                                        {
                                            v2860 = false;
                                        }

                                        v2861 = v2860;
                                    }
                                    else
                                    {
                                        v2861 = false;
                                    }

                                    const bool v2862 = (v2861 == true);
                                    size_t v2863;
                                    if (v2862)
                                    {
                                        v2863 = v2855;
                                    }
                                    else
                                    {
                                        v2863 = loop_v2854;
                                    }

                                    loop_v2854 = v2863;
                                }

                                v2864 = loop_v2854;
                            }
                            else
                            {
                                v2864 = v2853;
                            }

                            v2852[v2853] = v2864;
                        }

                        std::array<std::tuple<bool, std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9>>, 12> v2865;
                        for (std::size_t v2866 = 0; v2866 < 12; ++v2866)
                        {
                            const bool v2867 = (v2852[v2866] == v2866);
                            bool v2868;
                            if (v2867)
                            {
                                v2868 = true;
                            }
                            else
                            {
                                v2868 = false;
                            }

                            const bool v2869 = (v2868 == true);
                            bool v3203;
                            std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v3204;
                            if (v2869)
                            {
                                bool v3201;
                                std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v3202;
                                if (std::get<0>(v2840[v2866]))
                                {
                                    [[maybe_unused]] unsigned char loop_v2870;
                                    loop_v2870 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2871 = 0; v2871 < 6; ++v2871)
                                    {
                                        const std::int64_t v2872 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v2871]);
                                        const std::int64_t v2873 = CodegenInteger::FloorDiv(std::get<1>(v2840[v2866]), v2872);
                                        bool v2874;
                                        size_t v2875;
                                        if (input.m_change.m_time.m_rhythm[v2871].m_reset.m_present)
                                        {
                                            v2874 = true;
                                            v2875 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v2871].m_reset.m_value];
                                        }
                                        else
                                        {
                                            v2874 = false;
                                            v2875 = size_t{};
                                        }

                                        size_t v2882;
                                        if (v2874)
                                        {
                                            const size_t v2876 = CodegenInteger::NatMod(v2875, input.m_change.m_time.m_period[v2871]);
                                            const bool v2877 = (v2876 == 0);
                                            bool v2878;
                                            if (v2877)
                                            {
                                                v2878 = true;
                                            }
                                            else
                                            {
                                                v2878 = false;
                                            }

                                            const bool v2879 = (v2878 == true);
                                            size_t v2881;
                                            if (v2879)
                                            {
                                                const size_t v2880 = CodegenInteger::NatDiv(v2875, input.m_change.m_time.m_period[v2871]);
                                                v2881 = v2880;
                                            }
                                            else
                                            {
                                                v2881 = 0;
                                            }

                                            v2882 = v2881;
                                        }
                                        else
                                        {
                                            v2882 = 0;
                                        }

                                        const bool v2883 = (0 < v2882);
                                        std::int64_t v2886;
                                        if (v2883)
                                        {
                                            const std::int64_t v2884 = static_cast<std::int64_t>(v2882);
                                            const std::int64_t v2885 = CodegenInteger::EuclideanMod(v2873, v2884);
                                            v2886 = v2885;
                                        }
                                        else
                                        {
                                            v2886 = v2873;
                                        }

                                        const std::int64_t v2887 = CodegenInteger::FromIndex(input.m_change.m_time.m_rhythm[v2871].m_gates.m_size);
                                        const std::int64_t v2888 = CodegenInteger::EuclideanMod(v2886, v2887);
                                        const size_t v2889 = static_cast<size_t>(v2888);
                                        const bool v2890 = (((((input.m_change.m_time.m_rhythm[v2871].m_gates.m_gate) >> v2889) & 1u) != 0) == true);
                                        unsigned char v2893;
                                        if (v2890)
                                        {
                                            const unsigned char v2891 = static_cast<unsigned char>((v2871 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v2871 : 0ULL) & 63ULL);
                                            const unsigned char v2892 = (loop_v2870 | v2891);
                                            v2893 = v2892;
                                        }
                                        else
                                        {
                                            v2893 = loop_v2870;
                                        }

                                        loop_v2870 = v2893;
                                    }

                                    std::array<std::tuple<size_t, size_t>, 3> v2894;
                                    for (std::size_t v2895 = 0; v2895 < 3; ++v2895)
                                    {
                                        bool v2896;
                                        size_t v2897;
                                        if (input.m_settings.m_arp.m_clock[v2895].m_present)
                                        {
                                            v2896 = true;
                                            v2897 = input.m_settings.m_arp.m_clock[v2895].m_value;
                                        }
                                        else
                                        {
                                            v2896 = false;
                                            v2897 = size_t{};
                                        }

                                        size_t v2898;
                                        if (v2896)
                                        {
                                            v2898 = v2897;
                                        }
                                        else
                                        {
                                            v2898 = 6;
                                        }

                                        bool v2899;
                                        size_t v2900;
                                        if (input.m_settings.m_arp.m_reset[v2895].m_present)
                                        {
                                            v2899 = true;
                                            v2900 = input.m_settings.m_arp.m_reset[v2895].m_value;
                                        }
                                        else
                                        {
                                            v2899 = false;
                                            v2900 = size_t{};
                                        }

                                        size_t v2901;
                                        if (v2899)
                                        {
                                            v2901 = v2900;
                                        }
                                        else
                                        {
                                            v2901 = 6;
                                        }

                                        std::get<0>(v2894[v2895]) = v2898;
                                        std::get<1>(v2894[v2895]) = v2901;
                                    }

                                    std::array<size_t, 3> v2902;
                                    for (std::size_t v2903 = 0; v2903 < 3; ++v2903)
                                    {
                                        [[maybe_unused]] size_t loop_v2904;
                                        loop_v2904 = v2903;
                                        for (std::size_t v2905 = 0; v2905 < 3; ++v2905)
                                        {
                                            const bool v2906 = (v2905 < loop_v2904);
                                            bool v2907;
                                            if (v2906)
                                            {
                                                v2907 = true;
                                            }
                                            else
                                            {
                                                v2907 = false;
                                            }

                                            bool v2910;
                                            if (v2907)
                                            {
                                                const bool v2908 = (std::get<0>(v2894[v2905]) == std::get<0>(v2894[v2903]));
                                                bool v2909;
                                                if (v2908)
                                                {
                                                    v2909 = true;
                                                }
                                                else
                                                {
                                                    v2909 = false;
                                                }

                                                v2910 = v2909;
                                            }
                                            else
                                            {
                                                v2910 = false;
                                            }

                                            bool v2913;
                                            if (v2910)
                                            {
                                                const bool v2911 = (std::get<1>(v2894[v2905]) == std::get<1>(v2894[v2903]));
                                                bool v2912;
                                                if (v2911)
                                                {
                                                    v2912 = true;
                                                }
                                                else
                                                {
                                                    v2912 = false;
                                                }

                                                v2913 = v2912;
                                            }
                                            else
                                            {
                                                v2913 = false;
                                            }

                                            const bool v2914 = (v2913 == true);
                                            size_t v2915;
                                            if (v2914)
                                            {
                                                v2915 = v2905;
                                            }
                                            else
                                            {
                                                v2915 = loop_v2904;
                                            }

                                            loop_v2904 = v2915;
                                        }

                                        v2902[v2903] = loop_v2904;
                                    }

                                    std::array<std::tuple<size_t, std::int64_t>, 3> v2916;
                                    for (std::size_t v2917 = 0; v2917 < 3; ++v2917)
                                    {
                                        const bool v2918 = (v2902[v2917] == v2917);
                                        bool v2919;
                                        if (v2918)
                                        {
                                            v2919 = true;
                                        }
                                        else
                                        {
                                            v2919 = false;
                                        }

                                        const bool v2920 = (v2919 == true);
                                        size_t v2940;
                                        std::int64_t v2941;
                                        if (v2920)
                                        {
                                            size_t v2937;
                                            std::int64_t v2938;
                                            if (input.m_settings.m_arp.m_clock[v2917].m_present)
                                            {
                                                const std::int64_t v2921 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2917].m_value]);
                                                const std::int64_t v2922 = CodegenInteger::FloorDiv(std::get<1>(v2840[v2866]), v2921);
                                                bool v2923;
                                                size_t v2924;
                                                if (input.m_settings.m_arp.m_reset[v2917].m_present)
                                                {
                                                    v2923 = true;
                                                    v2924 = input.m_change.m_time.m_period[input.m_settings.m_arp.m_reset[v2917].m_value];
                                                }
                                                else
                                                {
                                                    v2923 = false;
                                                    v2924 = size_t{};
                                                }

                                                size_t v2931;
                                                if (v2923)
                                                {
                                                    const size_t v2925 = CodegenInteger::NatMod(v2924, input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2917].m_value]);
                                                    const bool v2926 = (v2925 == 0);
                                                    bool v2927;
                                                    if (v2926)
                                                    {
                                                        v2927 = true;
                                                    }
                                                    else
                                                    {
                                                        v2927 = false;
                                                    }

                                                    const bool v2928 = (v2927 == true);
                                                    size_t v2930;
                                                    if (v2928)
                                                    {
                                                        const size_t v2929 = CodegenInteger::NatDiv(v2924, input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2917].m_value]);
                                                        v2930 = v2929;
                                                    }
                                                    else
                                                    {
                                                        v2930 = 0;
                                                    }

                                                    v2931 = v2930;
                                                }
                                                else
                                                {
                                                    v2931 = 0;
                                                }

                                                const bool v2932 = (0 < v2931);
                                                std::int64_t v2935;
                                                if (v2932)
                                                {
                                                    const std::int64_t v2933 = static_cast<std::int64_t>(v2931);
                                                    const std::int64_t v2934 = CodegenInteger::EuclideanMod(v2922, v2933);
                                                    v2935 = v2934;
                                                }
                                                else
                                                {
                                                    v2935 = v2922;
                                                }

                                                v2937 = v2931;
                                                v2938 = v2935;
                                            }
                                            else
                                            {
                                                const std::int64_t v2936 = CodegenInteger::FromIndex(0);
                                                v2937 = 0;
                                                v2938 = v2936;
                                            }

                                            v2940 = v2937;
                                            v2941 = v2938;
                                        }
                                        else
                                        {
                                            const std::int64_t v2939 = CodegenInteger::FromIndex(0);
                                            v2940 = 0;
                                            v2941 = v2939;
                                        }

                                        std::get<0>(v2916[v2917]) = v2940;
                                        std::get<1>(v2916[v2917]) = v2941;
                                    }

                                    std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v2942;
                                    for (std::size_t v2943 = 0; v2943 < 9; ++v2943)
                                    {
                                        const size_t v2944 = CodegenInteger::NatDiv(v2943, 3);
                                        const bool v2945 = !input.m_settings.m_arp.m_clock[v2944].m_present;
                                        const bool v2946 = (v2945 == true);
                                        double v3198;
                                        if (v2946)
                                        {
                                            const bool v2947 = (input.m_settings.m_arp.m_settings[v2943].m_cycle == true);
                                            double v3029;
                                            if (v2947)
                                            {
                                                [[maybe_unused]] size_t loop_v2948;
                                                loop_v2948 = 0;
                                                for (std::size_t v2949 = 0; v2949 < 8; ++v2949)
                                                {
                                                    const bool v2950 = (((((input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_gate) >> v2949) & 1u) != 0) == true);
                                                    size_t v2952;
                                                    if (v2950)
                                                    {
                                                        const size_t v2951 = CodegenInteger::Add<size_t>(loop_v2948, 1);
                                                        v2952 = v2951;
                                                    }
                                                    else
                                                    {
                                                        v2952 = loop_v2948;
                                                    }

                                                    loop_v2948 = v2952;
                                                }

                                                const bool v2953 = (input.m_settings.m_arp.m_settings[v2943].m_retro == true);
                                                std::int64_t v2958;
                                                if (v2953)
                                                {
                                                    const std::int64_t v2954 = CodegenInteger::FromIndex(loop_v2948);
                                                    const std::int64_t v2955 = CodegenInteger::FromIndex(0);
                                                    const std::int64_t v2956 = CodegenInteger::Subtract(v2954, v2955);
                                                    v2958 = v2956;
                                                }
                                                else
                                                {
                                                    const std::int64_t v2957 = CodegenInteger::FromIndex(0);
                                                    v2958 = v2957;
                                                }

                                                const double v2959 = static_cast<double>(v2958);
                                                const double v2960 = (v2959 * input.m_settings.m_arp.m_settings[v2943].m_interval);
                                                const double v2961 = (input.m_settings.m_arp.m_settings[v2943].m_offset + v2960);
                                                const std::int64_t v2962 = CodegenInteger::FromIndex(0);
                                                const double v2963 = static_cast<double>(v2962);
                                                const double v2964 = (v2963 * input.m_settings.m_arp.m_settings[v2943].m_pageInterval);
                                                const double v2965 = (v2961 + v2964);
                                                [[maybe_unused]] size_t loop_v2966;
                                                loop_v2966 = 0;
                                                for (std::size_t v2967 = 0; v2967 < 8; ++v2967)
                                                {
                                                    const bool v2968 = (((((input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_gate) >> v2967) & 1u) != 0) == true);
                                                    size_t v2970;
                                                    if (v2968)
                                                    {
                                                        const size_t v2969 = CodegenInteger::Add<size_t>(loop_v2966, 1);
                                                        v2970 = v2969;
                                                    }
                                                    else
                                                    {
                                                        v2970 = loop_v2966;
                                                    }

                                                    loop_v2966 = v2970;
                                                }

                                                const bool v2971 = (input.m_settings.m_arp.m_settings[v2943].m_retro == true);
                                                std::int64_t v2976;
                                                if (v2971)
                                                {
                                                    const std::int64_t v2972 = CodegenInteger::FromIndex(loop_v2966);
                                                    const std::int64_t v2973 = CodegenInteger::FromIndex(0);
                                                    const std::int64_t v2974 = CodegenInteger::Subtract(v2972, v2973);
                                                    v2976 = v2974;
                                                }
                                                else
                                                {
                                                    const std::int64_t v2975 = CodegenInteger::FromIndex(0);
                                                    v2976 = v2975;
                                                }

                                                const double v2977 = static_cast<double>(v2976);
                                                const double v2978 = (v2977 * input.m_settings.m_arp.m_settings[v2943].m_interval);
                                                const double v2979 = (input.m_settings.m_arp.m_settings[v2943].m_offset + v2978);
                                                const std::int64_t v2980 = CodegenInteger::FromIndex(0);
                                                const double v2981 = static_cast<double>(v2980);
                                                const double v2982 = (v2981 * input.m_settings.m_arp.m_settings[v2943].m_pageInterval);
                                                const double v2983 = (v2979 + v2982);
                                                const double v2984 = (v2983 / 0x10000000000000p-51);
                                                const double v2985 = std::floor(v2984);
                                                const double v2986 = (0x10000000000000p-51 * v2985);
                                                const double v2987 = (v2965 - v2986);
                                                const bool v2988 = (1.0 < v2987);
                                                double v2990;
                                                if (v2988)
                                                {
                                                    const double v2989 = (0x10000000000000p-51 - v2987);
                                                    v2990 = v2989;
                                                }
                                                else
                                                {
                                                    v2990 = v2987;
                                                }

                                                v3029 = v2990;
                                            }
                                            else
                                            {
                                                [[maybe_unused]] size_t loop_v2991;
                                                loop_v2991 = 0;
                                                for (std::size_t v2992 = 0; v2992 < 8; ++v2992)
                                                {
                                                    const bool v2993 = (((((input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_gate) >> v2992) & 1u) != 0) == true);
                                                    size_t v2995;
                                                    if (v2993)
                                                    {
                                                        const size_t v2994 = CodegenInteger::Add<size_t>(loop_v2991, 1);
                                                        v2995 = v2994;
                                                    }
                                                    else
                                                    {
                                                        v2995 = loop_v2991;
                                                    }

                                                    loop_v2991 = v2995;
                                                }

                                                const bool v2996 = (input.m_settings.m_arp.m_settings[v2943].m_retro == true);
                                                std::int64_t v3001;
                                                if (v2996)
                                                {
                                                    const std::int64_t v2997 = CodegenInteger::FromIndex(loop_v2991);
                                                    const std::int64_t v2998 = CodegenInteger::FromIndex(0);
                                                    const std::int64_t v2999 = CodegenInteger::Subtract(v2997, v2998);
                                                    v3001 = v2999;
                                                }
                                                else
                                                {
                                                    const std::int64_t v3000 = CodegenInteger::FromIndex(0);
                                                    v3001 = v3000;
                                                }

                                                const double v3002 = static_cast<double>(v3001);
                                                const double v3003 = (v3002 * input.m_settings.m_arp.m_settings[v2943].m_interval);
                                                const double v3004 = (input.m_settings.m_arp.m_settings[v2943].m_offset + v3003);
                                                const std::int64_t v3005 = CodegenInteger::FromIndex(0);
                                                const double v3006 = static_cast<double>(v3005);
                                                const double v3007 = (v3006 * input.m_settings.m_arp.m_settings[v2943].m_pageInterval);
                                                const double v3008 = (v3004 + v3007);
                                                [[maybe_unused]] size_t loop_v3009;
                                                loop_v3009 = 0;
                                                for (std::size_t v3010 = 0; v3010 < 8; ++v3010)
                                                {
                                                    const bool v3011 = (((((input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_gate) >> v3010) & 1u) != 0) == true);
                                                    size_t v3013;
                                                    if (v3011)
                                                    {
                                                        const size_t v3012 = CodegenInteger::Add<size_t>(loop_v3009, 1);
                                                        v3013 = v3012;
                                                    }
                                                    else
                                                    {
                                                        v3013 = loop_v3009;
                                                    }

                                                    loop_v3009 = v3013;
                                                }

                                                const bool v3014 = (input.m_settings.m_arp.m_settings[v2943].m_retro == true);
                                                std::int64_t v3019;
                                                if (v3014)
                                                {
                                                    const std::int64_t v3015 = CodegenInteger::FromIndex(loop_v3009);
                                                    const std::int64_t v3016 = CodegenInteger::FromIndex(0);
                                                    const std::int64_t v3017 = CodegenInteger::Subtract(v3015, v3016);
                                                    v3019 = v3017;
                                                }
                                                else
                                                {
                                                    const std::int64_t v3018 = CodegenInteger::FromIndex(0);
                                                    v3019 = v3018;
                                                }

                                                const double v3020 = static_cast<double>(v3019);
                                                const double v3021 = (v3020 * input.m_settings.m_arp.m_settings[v2943].m_interval);
                                                const double v3022 = (input.m_settings.m_arp.m_settings[v2943].m_offset + v3021);
                                                const std::int64_t v3023 = CodegenInteger::FromIndex(0);
                                                const double v3024 = static_cast<double>(v3023);
                                                const double v3025 = (v3024 * input.m_settings.m_arp.m_settings[v2943].m_pageInterval);
                                                const double v3026 = (v3022 + v3025);
                                                const double v3027 = std::floor(v3026);
                                                const double v3028 = (v3008 - v3027);
                                                v3029 = v3028;
                                            }

                                            const bool v3030 = (input.m_settings.m_arp.m_settings[v2943].m_invert == true);
                                            double v3032;
                                            if (v3030)
                                            {
                                                const double v3031 = (1.0 - v3029);
                                                v3032 = v3031;
                                            }
                                            else
                                            {
                                                v3032 = v3029;
                                            }

                                            const double v3033 = (input.m_settings.m_arp.m_settings[v2943].m_max - input.m_settings.m_arp.m_settings[v2943].m_min);
                                            const double v3034 = (v3032 * v3033);
                                            const double v3035 = (input.m_settings.m_arp.m_settings[v2943].m_min + v3034);
                                            v3198 = v3035;
                                        }
                                        else
                                        {
                                            const size_t v3036 = CodegenInteger::NatDiv(v2943, 3);
                                            const std::int64_t v3037 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_size);
                                            const std::int64_t v3038 = CodegenInteger::EuclideanMod(std::get<1>(v2916[v2902[v3036]]), v3037);
                                            const size_t v3039 = static_cast<size_t>(v3038);
                                            const size_t v3040 = CodegenInteger::NatDiv(v2943, 3);
                                            const std::int64_t v3041 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_size);
                                            const std::int64_t v3042 = CodegenInteger::EuclideanDiv(std::get<1>(v2916[v2902[v3040]]), v3041);
                                            [[maybe_unused]] size_t loop_v3043;
                                            loop_v3043 = 0;
                                            for (std::size_t v3044 = 0; v3044 < 8; ++v3044)
                                            {
                                                const bool v3045 = (v3044 <= v3039);
                                                bool v3046;
                                                if (v3045)
                                                {
                                                    v3046 = true;
                                                }
                                                else
                                                {
                                                    v3046 = false;
                                                }

                                                bool v3047;
                                                if (v3046)
                                                {
                                                    v3047 = ((((input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_gate) >> v3044) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v3047 = false;
                                                }

                                                const bool v3048 = (v3047 == true);
                                                size_t v3050;
                                                if (v3048)
                                                {
                                                    const size_t v3049 = CodegenInteger::Add<size_t>(loop_v3043, 1);
                                                    v3050 = v3049;
                                                }
                                                else
                                                {
                                                    v3050 = loop_v3043;
                                                }

                                                loop_v3043 = v3050;
                                            }

                                            const std::int64_t v3051 = CodegenInteger::FromIndex(loop_v3043);
                                            const std::int64_t v3052 = CodegenInteger::FromIndex(1);
                                            const std::int64_t v3053 = CodegenInteger::Subtract(v3051, v3052);
                                            const bool v3054 = (((((input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_gate) >> v3039) & 1u) != 0) == true);
                                            std::int64_t v3119;
                                            std::int64_t v3120;
                                            if (v3054)
                                            {
                                                v3119 = v3042;
                                                v3120 = v3053;
                                            }
                                            else
                                            {
                                                const size_t v3055 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_size));
                                                const size_t v3056 = CodegenInteger::NatDiv(v2943, 3);
                                                const bool v3057 = (std::get<0>(v2916[v2902[v3056]]) == 0);
                                                bool v3058;
                                                if (v3057)
                                                {
                                                    v3058 = true;
                                                }
                                                else
                                                {
                                                    v3058 = false;
                                                }

                                                const bool v3059 = (v3058 == true);
                                                size_t v3064;
                                                if (v3059)
                                                {
                                                    v3064 = input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_size;
                                                }
                                                else
                                                {
                                                    const size_t v3060 = CodegenInteger::NatDiv(v2943, 3);
                                                    const bool v3061 = (v3055 <= std::get<0>(v2916[v2902[v3060]]));
                                                    size_t v3063;
                                                    if (v3061)
                                                    {
                                                        v3063 = v3055;
                                                    }
                                                    else
                                                    {
                                                        const size_t v3062 = CodegenInteger::NatDiv(v2943, 3);
                                                        v3063 = std::get<0>(v2916[v2902[v3062]]);
                                                    }

                                                    v3064 = v3063;
                                                }

                                                const std::int64_t v3065 = CodegenInteger::FromIndex(0);
                                                const std::int64_t v3066 = CodegenInteger::FromIndex(0);
                                                struct loop_v3067_Type
                                                {
                                                    size_t m_rhythmSlot;
                                                    std::int64_t m_motivePosition;
                                                    std::int64_t m_noteIndex;
                                                };

                                                [[maybe_unused]] loop_v3067_Type loop_v3067;
                                                loop_v3067.m_rhythmSlot = v3039;
                                                loop_v3067.m_motivePosition = v3065;
                                                loop_v3067.m_noteIndex = v3066;
                                                for (std::size_t v3068 = 0; v3068 < 15; ++v3068)
                                                {
                                                    const size_t v3069 = (15 < v3068 ? 0 : 15 - v3068);
                                                    const bool v3070 = (v3069 < v3064);
                                                    size_t v3115;
                                                    std::int64_t v3116;
                                                    std::int64_t v3117;
                                                    if (v3070)
                                                    {
                                                        const std::int64_t v3071 = static_cast<std::int64_t>(v3069);
                                                        const size_t v3072 = CodegenInteger::NatDiv(v2943, 3);
                                                        const std::int64_t v3073 = (std::get<1>(v2916[v2902[v3072]]) - v3071);
                                                        const size_t v3074 = CodegenInteger::NatDiv(v2943, 3);
                                                        const bool v3075 = (0 < std::get<0>(v2916[v2902[v3074]]));
                                                        std::int64_t v3082;
                                                        if (v3075)
                                                        {
                                                            const std::int64_t v3076 = CodegenInteger::FromIndex(0);
                                                            const bool v3077 = (v3073 < v3076);
                                                            std::int64_t v3081;
                                                            if (v3077)
                                                            {
                                                                const size_t v3078 = CodegenInteger::NatDiv(v2943, 3);
                                                                const std::int64_t v3079 = static_cast<std::int64_t>(std::get<0>(v2916[v2902[v3078]]));
                                                                const std::int64_t v3080 = (v3073 + v3079);
                                                                v3081 = v3080;
                                                            }
                                                            else
                                                            {
                                                                v3081 = v3073;
                                                            }

                                                            v3082 = v3081;
                                                        }
                                                        else
                                                        {
                                                            v3082 = v3073;
                                                        }

                                                        const std::int64_t v3083 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_size);
                                                        const std::int64_t v3084 = CodegenInteger::EuclideanMod(v3082, v3083);
                                                        const size_t v3085 = static_cast<size_t>(v3084);
                                                        const std::int64_t v3086 = static_cast<std::int64_t>(v3069);
                                                        const size_t v3087 = CodegenInteger::NatDiv(v2943, 3);
                                                        const std::int64_t v3088 = (std::get<1>(v2916[v2902[v3087]]) - v3086);
                                                        const size_t v3089 = CodegenInteger::NatDiv(v2943, 3);
                                                        const bool v3090 = (0 < std::get<0>(v2916[v2902[v3089]]));
                                                        std::int64_t v3097;
                                                        if (v3090)
                                                        {
                                                            const std::int64_t v3091 = CodegenInteger::FromIndex(0);
                                                            const bool v3092 = (v3088 < v3091);
                                                            std::int64_t v3096;
                                                            if (v3092)
                                                            {
                                                                const size_t v3093 = CodegenInteger::NatDiv(v2943, 3);
                                                                const std::int64_t v3094 = static_cast<std::int64_t>(std::get<0>(v2916[v2902[v3093]]));
                                                                const std::int64_t v3095 = (v3088 + v3094);
                                                                v3096 = v3095;
                                                            }
                                                            else
                                                            {
                                                                v3096 = v3088;
                                                            }

                                                            v3097 = v3096;
                                                        }
                                                        else
                                                        {
                                                            v3097 = v3088;
                                                        }

                                                        const std::int64_t v3098 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_size);
                                                        const std::int64_t v3099 = CodegenInteger::EuclideanDiv(v3097, v3098);
                                                        [[maybe_unused]] size_t loop_v3100;
                                                        loop_v3100 = 0;
                                                        for (std::size_t v3101 = 0; v3101 < 8; ++v3101)
                                                        {
                                                            const bool v3102 = (v3101 <= v3085);
                                                            bool v3103;
                                                            if (v3102)
                                                            {
                                                                v3103 = true;
                                                            }
                                                            else
                                                            {
                                                                v3103 = false;
                                                            }

                                                            bool v3104;
                                                            if (v3103)
                                                            {
                                                                v3104 = ((((input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_gate) >> v3101) & 1u) != 0);
                                                            }
                                                            else
                                                            {
                                                                v3104 = false;
                                                            }

                                                            const bool v3105 = (v3104 == true);
                                                            size_t v3107;
                                                            if (v3105)
                                                            {
                                                                const size_t v3106 = CodegenInteger::Add<size_t>(loop_v3100, 1);
                                                                v3107 = v3106;
                                                            }
                                                            else
                                                            {
                                                                v3107 = loop_v3100;
                                                            }

                                                            loop_v3100 = v3107;
                                                        }

                                                        const std::int64_t v3108 = CodegenInteger::FromIndex(loop_v3100);
                                                        const std::int64_t v3109 = CodegenInteger::FromIndex(1);
                                                        const std::int64_t v3110 = CodegenInteger::Subtract(v3108, v3109);
                                                        const bool v3111 = (((((input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_gate) >> v3085) & 1u) != 0) == true);
                                                        size_t v3112;
                                                        std::int64_t v3113;
                                                        std::int64_t v3114;
                                                        if (v3111)
                                                        {
                                                            v3112 = v3085;
                                                            v3113 = v3099;
                                                            v3114 = v3110;
                                                        }
                                                        else
                                                        {
                                                            v3112 = loop_v3067.m_rhythmSlot;
                                                            v3113 = loop_v3067.m_motivePosition;
                                                            v3114 = loop_v3067.m_noteIndex;
                                                        }

                                                        v3115 = v3112;
                                                        v3116 = v3113;
                                                        v3117 = v3114;
                                                    }
                                                    else
                                                    {
                                                        v3115 = loop_v3067.m_rhythmSlot;
                                                        v3116 = loop_v3067.m_motivePosition;
                                                        v3117 = loop_v3067.m_noteIndex;
                                                    }

                                                    loop_v3067.m_rhythmSlot = v3115;
                                                    loop_v3067.m_motivePosition = v3116;
                                                    loop_v3067.m_noteIndex = v3117;
                                                }

                                                v3119 = loop_v3067.m_motivePosition;
                                                v3120 = loop_v3067.m_noteIndex;
                                            }

                                            const bool v3121 = (input.m_settings.m_arp.m_settings[v2943].m_cycle == true);
                                            double v3191;
                                            if (v3121)
                                            {
                                                [[maybe_unused]] size_t loop_v3122;
                                                loop_v3122 = 0;
                                                for (std::size_t v3123 = 0; v3123 < 8; ++v3123)
                                                {
                                                    const bool v3124 = (((((input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_gate) >> v3123) & 1u) != 0) == true);
                                                    size_t v3126;
                                                    if (v3124)
                                                    {
                                                        const size_t v3125 = CodegenInteger::Add<size_t>(loop_v3122, 1);
                                                        v3126 = v3125;
                                                    }
                                                    else
                                                    {
                                                        v3126 = loop_v3122;
                                                    }

                                                    loop_v3122 = v3126;
                                                }

                                                const bool v3127 = (input.m_settings.m_arp.m_settings[v2943].m_retro == true);
                                                std::int64_t v3130;
                                                if (v3127)
                                                {
                                                    const std::int64_t v3128 = CodegenInteger::FromIndex(loop_v3122);
                                                    const std::int64_t v3129 = CodegenInteger::Subtract(v3128, v3120);
                                                    v3130 = v3129;
                                                }
                                                else
                                                {
                                                    v3130 = v3120;
                                                }

                                                const double v3131 = static_cast<double>(v3130);
                                                const double v3132 = (v3131 * input.m_settings.m_arp.m_settings[v2943].m_interval);
                                                const double v3133 = (input.m_settings.m_arp.m_settings[v2943].m_offset + v3132);
                                                const double v3134 = static_cast<double>(v3119);
                                                const double v3135 = (v3134 * input.m_settings.m_arp.m_settings[v2943].m_pageInterval);
                                                const double v3136 = (v3133 + v3135);
                                                [[maybe_unused]] size_t loop_v3137;
                                                loop_v3137 = 0;
                                                for (std::size_t v3138 = 0; v3138 < 8; ++v3138)
                                                {
                                                    const bool v3139 = (((((input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_gate) >> v3138) & 1u) != 0) == true);
                                                    size_t v3141;
                                                    if (v3139)
                                                    {
                                                        const size_t v3140 = CodegenInteger::Add<size_t>(loop_v3137, 1);
                                                        v3141 = v3140;
                                                    }
                                                    else
                                                    {
                                                        v3141 = loop_v3137;
                                                    }

                                                    loop_v3137 = v3141;
                                                }

                                                const bool v3142 = (input.m_settings.m_arp.m_settings[v2943].m_retro == true);
                                                std::int64_t v3145;
                                                if (v3142)
                                                {
                                                    const std::int64_t v3143 = CodegenInteger::FromIndex(loop_v3137);
                                                    const std::int64_t v3144 = CodegenInteger::Subtract(v3143, v3120);
                                                    v3145 = v3144;
                                                }
                                                else
                                                {
                                                    v3145 = v3120;
                                                }

                                                const double v3146 = static_cast<double>(v3145);
                                                const double v3147 = (v3146 * input.m_settings.m_arp.m_settings[v2943].m_interval);
                                                const double v3148 = (input.m_settings.m_arp.m_settings[v2943].m_offset + v3147);
                                                const double v3149 = static_cast<double>(v3119);
                                                const double v3150 = (v3149 * input.m_settings.m_arp.m_settings[v2943].m_pageInterval);
                                                const double v3151 = (v3148 + v3150);
                                                const double v3152 = (v3151 / 0x10000000000000p-51);
                                                const double v3153 = std::floor(v3152);
                                                const double v3154 = (0x10000000000000p-51 * v3153);
                                                const double v3155 = (v3136 - v3154);
                                                const bool v3156 = (1.0 < v3155);
                                                double v3158;
                                                if (v3156)
                                                {
                                                    const double v3157 = (0x10000000000000p-51 - v3155);
                                                    v3158 = v3157;
                                                }
                                                else
                                                {
                                                    v3158 = v3155;
                                                }

                                                v3191 = v3158;
                                            }
                                            else
                                            {
                                                [[maybe_unused]] size_t loop_v3159;
                                                loop_v3159 = 0;
                                                for (std::size_t v3160 = 0; v3160 < 8; ++v3160)
                                                {
                                                    const bool v3161 = (((((input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_gate) >> v3160) & 1u) != 0) == true);
                                                    size_t v3163;
                                                    if (v3161)
                                                    {
                                                        const size_t v3162 = CodegenInteger::Add<size_t>(loop_v3159, 1);
                                                        v3163 = v3162;
                                                    }
                                                    else
                                                    {
                                                        v3163 = loop_v3159;
                                                    }

                                                    loop_v3159 = v3163;
                                                }

                                                const bool v3164 = (input.m_settings.m_arp.m_settings[v2943].m_retro == true);
                                                std::int64_t v3167;
                                                if (v3164)
                                                {
                                                    const std::int64_t v3165 = CodegenInteger::FromIndex(loop_v3159);
                                                    const std::int64_t v3166 = CodegenInteger::Subtract(v3165, v3120);
                                                    v3167 = v3166;
                                                }
                                                else
                                                {
                                                    v3167 = v3120;
                                                }

                                                const double v3168 = static_cast<double>(v3167);
                                                const double v3169 = (v3168 * input.m_settings.m_arp.m_settings[v2943].m_interval);
                                                const double v3170 = (input.m_settings.m_arp.m_settings[v2943].m_offset + v3169);
                                                const double v3171 = static_cast<double>(v3119);
                                                const double v3172 = (v3171 * input.m_settings.m_arp.m_settings[v2943].m_pageInterval);
                                                const double v3173 = (v3170 + v3172);
                                                [[maybe_unused]] size_t loop_v3174;
                                                loop_v3174 = 0;
                                                for (std::size_t v3175 = 0; v3175 < 8; ++v3175)
                                                {
                                                    const bool v3176 = (((((input.m_settings.m_arp.m_settings[v2943].m_rhythm.m_gate) >> v3175) & 1u) != 0) == true);
                                                    size_t v3178;
                                                    if (v3176)
                                                    {
                                                        const size_t v3177 = CodegenInteger::Add<size_t>(loop_v3174, 1);
                                                        v3178 = v3177;
                                                    }
                                                    else
                                                    {
                                                        v3178 = loop_v3174;
                                                    }

                                                    loop_v3174 = v3178;
                                                }

                                                const bool v3179 = (input.m_settings.m_arp.m_settings[v2943].m_retro == true);
                                                std::int64_t v3182;
                                                if (v3179)
                                                {
                                                    const std::int64_t v3180 = CodegenInteger::FromIndex(loop_v3174);
                                                    const std::int64_t v3181 = CodegenInteger::Subtract(v3180, v3120);
                                                    v3182 = v3181;
                                                }
                                                else
                                                {
                                                    v3182 = v3120;
                                                }

                                                const double v3183 = static_cast<double>(v3182);
                                                const double v3184 = (v3183 * input.m_settings.m_arp.m_settings[v2943].m_interval);
                                                const double v3185 = (input.m_settings.m_arp.m_settings[v2943].m_offset + v3184);
                                                const double v3186 = static_cast<double>(v3119);
                                                const double v3187 = (v3186 * input.m_settings.m_arp.m_settings[v2943].m_pageInterval);
                                                const double v3188 = (v3185 + v3187);
                                                const double v3189 = std::floor(v3188);
                                                const double v3190 = (v3173 - v3189);
                                                v3191 = v3190;
                                            }

                                            const bool v3192 = (input.m_settings.m_arp.m_settings[v2943].m_invert == true);
                                            double v3194;
                                            if (v3192)
                                            {
                                                const double v3193 = (1.0 - v3191);
                                                v3194 = v3193;
                                            }
                                            else
                                            {
                                                v3194 = v3191;
                                            }

                                            const double v3195 = (input.m_settings.m_arp.m_settings[v2943].m_max - input.m_settings.m_arp.m_settings[v2943].m_min);
                                            const double v3196 = (v3194 * v3195);
                                            const double v3197 = (input.m_settings.m_arp.m_settings[v2943].m_min + v3196);
                                            v3198 = v3197;
                                        }

                                        const size_t v3199 = CodegenInteger::NatDiv(v2943, 3);
                                        [[maybe_unused]] const auto v3200 = SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd, v2943, loop_v2870, v3198);
                                        std::get<0>(std::get<0>(v2942[v2943])) = std::get<1>(v2840[v2866]);
                                        std::get<1>(std::get<0>(v2942[v2943])) = loop_v2870;
                                        std::get<0>(std::get<2>(std::get<0>(v2942[v2943]))) = std::get<0>(v2916[v2902[v3199]]);
                                        std::get<1>(std::get<2>(std::get<0>(v2942[v2943]))) = std::get<1>(v2916[v2902[v3199]]);
                                        std::get<1>(v2942[v2943]) = v3198;
                                        std::get<0>(std::get<0>(std::get<2>(v2942[v2943])))[0] = v3200.m_selectedSection.m_high[0];
                                        std::get<0>(std::get<0>(std::get<2>(v2942[v2943])))[1] = v3200.m_selectedSection.m_high[1];
                                        std::get<0>(std::get<0>(std::get<2>(v2942[v2943])))[2] = v3200.m_selectedSection.m_high[2];
                                        std::get<1>(std::get<0>(std::get<2>(v2942[v2943])))[0] = v3200.m_selectedSection.m_total[0];
                                        std::get<1>(std::get<0>(std::get<2>(v2942[v2943])))[1] = v3200.m_selectedSection.m_total[1];
                                        std::get<1>(std::get<0>(std::get<2>(v2942[v2943])))[2] = v3200.m_selectedSection.m_total[2];
                                        std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2942[v2943])))) = v3200.m_value.m_fraction.m_numerator;
                                        std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2942[v2943])))) = v3200.m_value.m_fraction.m_denominator;
                                        std::get<1>(std::get<1>(std::get<2>(v2942[v2943]))) = v3200.m_value.m_octave;
                                        std::get<2>(std::get<1>(std::get<2>(v2942[v2943]))) = v3200.m_value.m_fractionOctaves;
                                    }

                                    v3201 = true;
                                    v3202 = v2942;
                                }
                                else
                                {
                                    v3201 = false;
                                    v3202 = std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9>{};
                                }

                                v3203 = v3201;
                                v3204 = v3202;
                            }
                            else
                            {
                                v3203 = false;
                                v3204 = std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9>{};
                            }

                            std::get<0>(v2865[v2866]) = v3203;
                            std::get<1>(v2865[v2866]) = v3204;
                        }

                        std::array<size_t, 6> v3205;
                        for (std::size_t v3206 = 0; v3206 < 6; ++v3206)
                        {
                            size_t v3217;
                            if (std::get<0>(v2825[v3206]))
                            {
                                [[maybe_unused]] size_t loop_v3207;
                                loop_v3207 = v3206;
                                for (std::size_t v3208 = 0; v3208 < 6; ++v3208)
                                {
                                    const bool v3209 = (v3208 < loop_v3207);
                                    bool v3210;
                                    if (v3209)
                                    {
                                        v3210 = true;
                                    }
                                    else
                                    {
                                        v3210 = false;
                                    }

                                    bool v3214;
                                    if (v3210)
                                    {
                                        bool v3213;
                                        if (std::get<0>(v2825[v3208]))
                                        {
                                            const bool v3211 = (std::get<1>(v2825[v3208]) == std::get<1>(v2825[v3206]));
                                            bool v3212;
                                            if (v3211)
                                            {
                                                v3212 = true;
                                            }
                                            else
                                            {
                                                v3212 = false;
                                            }

                                            v3213 = v3212;
                                        }
                                        else
                                        {
                                            v3213 = false;
                                        }

                                        v3214 = v3213;
                                    }
                                    else
                                    {
                                        v3214 = false;
                                    }

                                    const bool v3215 = (v3214 == true);
                                    size_t v3216;
                                    if (v3215)
                                    {
                                        v3216 = v3208;
                                    }
                                    else
                                    {
                                        v3216 = loop_v3207;
                                    }

                                    loop_v3207 = v3216;
                                }

                                v3217 = loop_v3207;
                            }
                            else
                            {
                                v3217 = v3206;
                            }

                            v3205[v3206] = v3217;
                        }

                        std::array<std::tuple<bool, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>, 6> v3218;
                        for (std::size_t v3219 = 0; v3219 < 6; ++v3219)
                        {
                            const bool v3220 = (v3205[v3219] == v3219);
                            bool v3221;
                            if (v3220)
                            {
                                v3221 = true;
                            }
                            else
                            {
                                v3221 = false;
                            }

                            const bool v3222 = (v3221 == true);
                            bool v3521;
                            unsigned short v3522;
                            bool v3523;
                            unsigned short v3524;
                            size_t v3525;
                            size_t v3526;
                            size_t v3527;
                            size_t v3528;
                            size_t v3529;
                            size_t v3530;
                            size_t v3531;
                            size_t v3532;
                            size_t v3533;
                            if (v3222)
                            {
                                bool v3508;
                                unsigned short v3509;
                                bool v3510;
                                unsigned short v3511;
                                size_t v3512;
                                size_t v3513;
                                size_t v3514;
                                size_t v3515;
                                size_t v3516;
                                size_t v3517;
                                size_t v3518;
                                size_t v3519;
                                size_t v3520;
                                if (std::get<0>(v2825[v3219]))
                                {
                                    const size_t v3223 = (static_cast<size_t>(2) * static_cast<size_t>(v3219));
                                    const size_t v3224 = (v3223 + 0);
                                    bool v3495;
                                    unsigned short v3496;
                                    bool v3497;
                                    unsigned short v3498;
                                    size_t v3499;
                                    size_t v3500;
                                    size_t v3501;
                                    size_t v3502;
                                    size_t v3503;
                                    size_t v3504;
                                    size_t v3505;
                                    size_t v3506;
                                    size_t v3507;
                                    if (std::get<0>(v2865[v2852[v3224]]))
                                    {
                                        const size_t v3225 = (static_cast<size_t>(2) * static_cast<size_t>(v3219));
                                        const size_t v3226 = (v3225 + 1);
                                        bool v3482;
                                        unsigned short v3483;
                                        bool v3484;
                                        unsigned short v3485;
                                        size_t v3486;
                                        size_t v3487;
                                        size_t v3488;
                                        size_t v3489;
                                        size_t v3490;
                                        size_t v3491;
                                        size_t v3492;
                                        size_t v3493;
                                        size_t v3494;
                                        if (std::get<0>(v2865[v2852[v3226]]))
                                        {
                                            std::array<std::tuple<bool, bool>, 9> v3227;
                                            for (std::size_t v3228 = 0; v3228 < 9; ++v3228)
                                            {
                                                const unsigned char v3229 = state.m_logic.m_snd.m_chooser[v3228].m_lens;
                                                const bool v3232 = (((static_cast<unsigned long long>(v3229) >> 0) & 1u) != 0);
                                                bool v3238;
                                                if (v3232)
                                                {
                                                    const std::int64_t v3233 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                                                    const std::int64_t v3234 = CodegenInteger::EuclideanMod(std::get<1>(v2825[v3219]), v3233);
                                                    const std::int64_t v3235 = CodegenInteger::FromIndex(0);
                                                    const bool v3236 = (v3234 == v3235);
                                                    bool v3237;
                                                    if (v3236)
                                                    {
                                                        v3237 = true;
                                                    }
                                                    else
                                                    {
                                                        v3237 = false;
                                                    }

                                                    v3238 = v3237;
                                                }
                                                else
                                                {
                                                    v3238 = false;
                                                }

                                                bool v3279;
                                                if (v3238)
                                                {
                                                    v3279 = true;
                                                }
                                                else
                                                {
                                                    const bool v3239 = (((static_cast<unsigned long long>(v3229) >> 1) & 1u) != 0);
                                                    bool v3245;
                                                    if (v3239)
                                                    {
                                                        const std::int64_t v3240 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                                                        const std::int64_t v3241 = CodegenInteger::EuclideanMod(std::get<1>(v2825[v3219]), v3240);
                                                        const std::int64_t v3242 = CodegenInteger::FromIndex(0);
                                                        const bool v3243 = (v3241 == v3242);
                                                        bool v3244;
                                                        if (v3243)
                                                        {
                                                            v3244 = true;
                                                        }
                                                        else
                                                        {
                                                            v3244 = false;
                                                        }

                                                        v3245 = v3244;
                                                    }
                                                    else
                                                    {
                                                        v3245 = false;
                                                    }

                                                    bool v3278;
                                                    if (v3245)
                                                    {
                                                        v3278 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v3246 = (((static_cast<unsigned long long>(v3229) >> 2) & 1u) != 0);
                                                        bool v3252;
                                                        if (v3246)
                                                        {
                                                            const std::int64_t v3247 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                                            const std::int64_t v3248 = CodegenInteger::EuclideanMod(std::get<1>(v2825[v3219]), v3247);
                                                            const std::int64_t v3249 = CodegenInteger::FromIndex(0);
                                                            const bool v3250 = (v3248 == v3249);
                                                            bool v3251;
                                                            if (v3250)
                                                            {
                                                                v3251 = true;
                                                            }
                                                            else
                                                            {
                                                                v3251 = false;
                                                            }

                                                            v3252 = v3251;
                                                        }
                                                        else
                                                        {
                                                            v3252 = false;
                                                        }

                                                        bool v3277;
                                                        if (v3252)
                                                        {
                                                            v3277 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v3253 = (((static_cast<unsigned long long>(v3229) >> 3) & 1u) != 0);
                                                            bool v3259;
                                                            if (v3253)
                                                            {
                                                                const std::int64_t v3254 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                                                const std::int64_t v3255 = CodegenInteger::EuclideanMod(std::get<1>(v2825[v3219]), v3254);
                                                                const std::int64_t v3256 = CodegenInteger::FromIndex(0);
                                                                const bool v3257 = (v3255 == v3256);
                                                                bool v3258;
                                                                if (v3257)
                                                                {
                                                                    v3258 = true;
                                                                }
                                                                else
                                                                {
                                                                    v3258 = false;
                                                                }

                                                                v3259 = v3258;
                                                            }
                                                            else
                                                            {
                                                                v3259 = false;
                                                            }

                                                            bool v3276;
                                                            if (v3259)
                                                            {
                                                                v3276 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v3260 = (((static_cast<unsigned long long>(v3229) >> 4) & 1u) != 0);
                                                                bool v3266;
                                                                if (v3260)
                                                                {
                                                                    const std::int64_t v3261 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                                                    const std::int64_t v3262 = CodegenInteger::EuclideanMod(std::get<1>(v2825[v3219]), v3261);
                                                                    const std::int64_t v3263 = CodegenInteger::FromIndex(0);
                                                                    const bool v3264 = (v3262 == v3263);
                                                                    bool v3265;
                                                                    if (v3264)
                                                                    {
                                                                        v3265 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3265 = false;
                                                                    }

                                                                    v3266 = v3265;
                                                                }
                                                                else
                                                                {
                                                                    v3266 = false;
                                                                }

                                                                bool v3275;
                                                                if (v3266)
                                                                {
                                                                    v3275 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v3267 = (((static_cast<unsigned long long>(v3229) >> 5) & 1u) != 0);
                                                                    bool v3273;
                                                                    if (v3267)
                                                                    {
                                                                        const std::int64_t v3268 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                                                        const std::int64_t v3269 = CodegenInteger::EuclideanMod(std::get<1>(v2825[v3219]), v3268);
                                                                        const std::int64_t v3270 = CodegenInteger::FromIndex(0);
                                                                        const bool v3271 = (v3269 == v3270);
                                                                        bool v3272;
                                                                        if (v3271)
                                                                        {
                                                                            v3272 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3272 = false;
                                                                        }

                                                                        v3273 = v3272;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3273 = false;
                                                                    }

                                                                    bool v3274;
                                                                    if (v3273)
                                                                    {
                                                                        v3274 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3274 = false;
                                                                    }

                                                                    v3275 = v3274;
                                                                }

                                                                v3276 = v3275;
                                                            }

                                                            v3277 = v3276;
                                                        }

                                                        v3278 = v3277;
                                                    }

                                                    v3279 = v3278;
                                                }

                                                const size_t v3280 = CodegenInteger::NatDiv(v3228, 3);
                                                bool v3286;
                                                if (input.m_settings.m_arp.m_clock[v3280].m_present)
                                                {
                                                    const std::int64_t v3281 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v3280].m_value]);
                                                    const std::int64_t v3282 = CodegenInteger::EuclideanMod(std::get<1>(v2825[v3219]), v3281);
                                                    const std::int64_t v3283 = CodegenInteger::FromIndex(0);
                                                    const bool v3284 = (v3282 == v3283);
                                                    bool v3285;
                                                    if (v3284)
                                                    {
                                                        v3285 = true;
                                                    }
                                                    else
                                                    {
                                                        v3285 = false;
                                                    }

                                                    v3286 = v3285;
                                                }
                                                else
                                                {
                                                    v3286 = false;
                                                }

                                                bool v3287;
                                                if (v3279)
                                                {
                                                    v3287 = true;
                                                }
                                                else
                                                {
                                                    v3287 = v3286;
                                                }

                                                bool v3296;
                                                if (v3287)
                                                {
                                                    const bool v3288 = (std::get<1>(std::get<1>(std::get<2>(std::get<1>(v2865[v2852[v3224]])[v3228]))) == std::get<1>(std::get<1>(std::get<2>(std::get<1>(v2865[v2852[v3226]])[v3228]))));
                                                    bool v3289;
                                                    if (v3288)
                                                    {
                                                        v3289 = true;
                                                    }
                                                    else
                                                    {
                                                        v3289 = false;
                                                    }

                                                    bool v3294;
                                                    if (v3289)
                                                    {
                                                        const size_t v3290 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2865[v2852[v3224]])[v3228]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2865[v2852[v3226]])[v3228]))))));
                                                        const size_t v3291 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2865[v2852[v3226]])[v3228]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2865[v2852[v3224]])[v3228]))))));
                                                        const bool v3292 = (v3290 == v3291);
                                                        bool v3293;
                                                        if (v3292)
                                                        {
                                                            v3293 = true;
                                                        }
                                                        else
                                                        {
                                                            v3293 = false;
                                                        }

                                                        v3294 = v3293;
                                                    }
                                                    else
                                                    {
                                                        v3294 = false;
                                                    }

                                                    const bool v3295 = !v3294;
                                                    v3296 = v3295;
                                                }
                                                else
                                                {
                                                    v3296 = false;
                                                }

                                                bool v3300;
                                                if (v3286)
                                                {
                                                    const std::int64_t v3297 = CodegenInteger::FromIndex(input.m_settings.m_arp.m_settings[v3228].m_rhythm.m_size);
                                                    const std::int64_t v3298 = CodegenInteger::EuclideanMod(std::get<1>(std::get<2>(std::get<0>(std::get<1>(v2865[v2852[v3226]])[v3228]))), v3297);
                                                    const size_t v3299 = static_cast<size_t>(v3298);
                                                    v3300 = ((((input.m_settings.m_arp.m_settings[v3228].m_rhythm.m_gate) >> v3299) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v3300 = false;
                                                }

                                                std::get<0>(v3227[v3228]) = v3296;
                                                std::get<1>(v3227[v3228]) = v3300;
                                            }

                                            std::array<bool, 9> v3301;
                                            for (std::size_t v3302 = 0; v3302 < 9; ++v3302)
                                            {
                                                v3301[v3302] = false;
                                            }

                                            [[maybe_unused]] std::array<bool, 9> loop_v3303;
                                            loop_v3303 = v3301;
                                            for (std::size_t v3304 = 0; v3304 < 9; ++v3304)
                                            {
                                                const size_t v3305 = CodegenInteger::NatDiv(v3304, 3);
                                                const bool v3306 = (0 < v3304);
                                                bool v3307;
                                                if (v3306)
                                                {
                                                    v3307 = true;
                                                }
                                                else
                                                {
                                                    v3307 = false;
                                                }

                                                bool v3313;
                                                if (v3307)
                                                {
                                                    const bool v3308 = (0 == v3305);
                                                    bool v3309;
                                                    if (v3308)
                                                    {
                                                        v3309 = true;
                                                    }
                                                    else
                                                    {
                                                        v3309 = false;
                                                    }

                                                    const bool v3310 = !v3309;
                                                    bool v3312;
                                                    if (v3310)
                                                    {
                                                        v3312 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v3311 = !input.m_settings.m_routing.m_unisonMaster[v3305].m_present;
                                                        v3312 = v3311;
                                                    }

                                                    v3313 = v3312;
                                                }
                                                else
                                                {
                                                    v3313 = false;
                                                }

                                                bool v3314;
                                                if (v3313)
                                                {
                                                    v3314 = ((((input.m_settings.m_routing.m_interrupts[v3305]) >> 0) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v3314 = false;
                                                }

                                                bool v3315;
                                                if (v3314)
                                                {
                                                    v3315 = loop_v3303[0];
                                                }
                                                else
                                                {
                                                    v3315 = false;
                                                }

                                                bool v3317;
                                                if (v3315)
                                                {
                                                    const bool v3316 = !((((input.m_settings.m_routing.m_muted) >> 0) & 1u) != 0);
                                                    v3317 = v3316;
                                                }
                                                else
                                                {
                                                    v3317 = false;
                                                }

                                                bool v3422;
                                                if (v3317)
                                                {
                                                    v3422 = true;
                                                }
                                                else
                                                {
                                                    const bool v3318 = (1 < v3304);
                                                    bool v3319;
                                                    if (v3318)
                                                    {
                                                        v3319 = true;
                                                    }
                                                    else
                                                    {
                                                        v3319 = false;
                                                    }

                                                    bool v3325;
                                                    if (v3319)
                                                    {
                                                        const bool v3320 = (0 == v3305);
                                                        bool v3321;
                                                        if (v3320)
                                                        {
                                                            v3321 = true;
                                                        }
                                                        else
                                                        {
                                                            v3321 = false;
                                                        }

                                                        const bool v3322 = !v3321;
                                                        bool v3324;
                                                        if (v3322)
                                                        {
                                                            v3324 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v3323 = !input.m_settings.m_routing.m_unisonMaster[v3305].m_present;
                                                            v3324 = v3323;
                                                        }

                                                        v3325 = v3324;
                                                    }
                                                    else
                                                    {
                                                        v3325 = false;
                                                    }

                                                    bool v3326;
                                                    if (v3325)
                                                    {
                                                        v3326 = ((((input.m_settings.m_routing.m_interrupts[v3305]) >> 0) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v3326 = false;
                                                    }

                                                    bool v3327;
                                                    if (v3326)
                                                    {
                                                        v3327 = loop_v3303[1];
                                                    }
                                                    else
                                                    {
                                                        v3327 = false;
                                                    }

                                                    bool v3329;
                                                    if (v3327)
                                                    {
                                                        const bool v3328 = !((((input.m_settings.m_routing.m_muted) >> 1) & 1u) != 0);
                                                        v3329 = v3328;
                                                    }
                                                    else
                                                    {
                                                        v3329 = false;
                                                    }

                                                    bool v3421;
                                                    if (v3329)
                                                    {
                                                        v3421 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v3330 = (2 < v3304);
                                                        bool v3331;
                                                        if (v3330)
                                                        {
                                                            v3331 = true;
                                                        }
                                                        else
                                                        {
                                                            v3331 = false;
                                                        }

                                                        bool v3337;
                                                        if (v3331)
                                                        {
                                                            const bool v3332 = (0 == v3305);
                                                            bool v3333;
                                                            if (v3332)
                                                            {
                                                                v3333 = true;
                                                            }
                                                            else
                                                            {
                                                                v3333 = false;
                                                            }

                                                            const bool v3334 = !v3333;
                                                            bool v3336;
                                                            if (v3334)
                                                            {
                                                                v3336 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v3335 = !input.m_settings.m_routing.m_unisonMaster[v3305].m_present;
                                                                v3336 = v3335;
                                                            }

                                                            v3337 = v3336;
                                                        }
                                                        else
                                                        {
                                                            v3337 = false;
                                                        }

                                                        bool v3338;
                                                        if (v3337)
                                                        {
                                                            v3338 = ((((input.m_settings.m_routing.m_interrupts[v3305]) >> 0) & 1u) != 0);
                                                        }
                                                        else
                                                        {
                                                            v3338 = false;
                                                        }

                                                        bool v3339;
                                                        if (v3338)
                                                        {
                                                            v3339 = loop_v3303[2];
                                                        }
                                                        else
                                                        {
                                                            v3339 = false;
                                                        }

                                                        bool v3341;
                                                        if (v3339)
                                                        {
                                                            const bool v3340 = !((((input.m_settings.m_routing.m_muted) >> 2) & 1u) != 0);
                                                            v3341 = v3340;
                                                        }
                                                        else
                                                        {
                                                            v3341 = false;
                                                        }

                                                        bool v3420;
                                                        if (v3341)
                                                        {
                                                            v3420 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v3342 = (3 < v3304);
                                                            bool v3343;
                                                            if (v3342)
                                                            {
                                                                v3343 = true;
                                                            }
                                                            else
                                                            {
                                                                v3343 = false;
                                                            }

                                                            bool v3349;
                                                            if (v3343)
                                                            {
                                                                const bool v3344 = (1 == v3305);
                                                                bool v3345;
                                                                if (v3344)
                                                                {
                                                                    v3345 = true;
                                                                }
                                                                else
                                                                {
                                                                    v3345 = false;
                                                                }

                                                                const bool v3346 = !v3345;
                                                                bool v3348;
                                                                if (v3346)
                                                                {
                                                                    v3348 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v3347 = !input.m_settings.m_routing.m_unisonMaster[v3305].m_present;
                                                                    v3348 = v3347;
                                                                }

                                                                v3349 = v3348;
                                                            }
                                                            else
                                                            {
                                                                v3349 = false;
                                                            }

                                                            bool v3350;
                                                            if (v3349)
                                                            {
                                                                v3350 = ((((input.m_settings.m_routing.m_interrupts[v3305]) >> 1) & 1u) != 0);
                                                            }
                                                            else
                                                            {
                                                                v3350 = false;
                                                            }

                                                            bool v3351;
                                                            if (v3350)
                                                            {
                                                                v3351 = loop_v3303[3];
                                                            }
                                                            else
                                                            {
                                                                v3351 = false;
                                                            }

                                                            bool v3353;
                                                            if (v3351)
                                                            {
                                                                const bool v3352 = !((((input.m_settings.m_routing.m_muted) >> 3) & 1u) != 0);
                                                                v3353 = v3352;
                                                            }
                                                            else
                                                            {
                                                                v3353 = false;
                                                            }

                                                            bool v3419;
                                                            if (v3353)
                                                            {
                                                                v3419 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v3354 = (4 < v3304);
                                                                bool v3355;
                                                                if (v3354)
                                                                {
                                                                    v3355 = true;
                                                                }
                                                                else
                                                                {
                                                                    v3355 = false;
                                                                }

                                                                bool v3361;
                                                                if (v3355)
                                                                {
                                                                    const bool v3356 = (1 == v3305);
                                                                    bool v3357;
                                                                    if (v3356)
                                                                    {
                                                                        v3357 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3357 = false;
                                                                    }

                                                                    const bool v3358 = !v3357;
                                                                    bool v3360;
                                                                    if (v3358)
                                                                    {
                                                                        v3360 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        const bool v3359 = !input.m_settings.m_routing.m_unisonMaster[v3305].m_present;
                                                                        v3360 = v3359;
                                                                    }

                                                                    v3361 = v3360;
                                                                }
                                                                else
                                                                {
                                                                    v3361 = false;
                                                                }

                                                                bool v3362;
                                                                if (v3361)
                                                                {
                                                                    v3362 = ((((input.m_settings.m_routing.m_interrupts[v3305]) >> 1) & 1u) != 0);
                                                                }
                                                                else
                                                                {
                                                                    v3362 = false;
                                                                }

                                                                bool v3363;
                                                                if (v3362)
                                                                {
                                                                    v3363 = loop_v3303[4];
                                                                }
                                                                else
                                                                {
                                                                    v3363 = false;
                                                                }

                                                                bool v3365;
                                                                if (v3363)
                                                                {
                                                                    const bool v3364 = !((((input.m_settings.m_routing.m_muted) >> 4) & 1u) != 0);
                                                                    v3365 = v3364;
                                                                }
                                                                else
                                                                {
                                                                    v3365 = false;
                                                                }

                                                                bool v3418;
                                                                if (v3365)
                                                                {
                                                                    v3418 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v3366 = (5 < v3304);
                                                                    bool v3367;
                                                                    if (v3366)
                                                                    {
                                                                        v3367 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3367 = false;
                                                                    }

                                                                    bool v3373;
                                                                    if (v3367)
                                                                    {
                                                                        const bool v3368 = (1 == v3305);
                                                                        bool v3369;
                                                                        if (v3368)
                                                                        {
                                                                            v3369 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3369 = false;
                                                                        }

                                                                        const bool v3370 = !v3369;
                                                                        bool v3372;
                                                                        if (v3370)
                                                                        {
                                                                            v3372 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            const bool v3371 = !input.m_settings.m_routing.m_unisonMaster[v3305].m_present;
                                                                            v3372 = v3371;
                                                                        }

                                                                        v3373 = v3372;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3373 = false;
                                                                    }

                                                                    bool v3374;
                                                                    if (v3373)
                                                                    {
                                                                        v3374 = ((((input.m_settings.m_routing.m_interrupts[v3305]) >> 1) & 1u) != 0);
                                                                    }
                                                                    else
                                                                    {
                                                                        v3374 = false;
                                                                    }

                                                                    bool v3375;
                                                                    if (v3374)
                                                                    {
                                                                        v3375 = loop_v3303[5];
                                                                    }
                                                                    else
                                                                    {
                                                                        v3375 = false;
                                                                    }

                                                                    bool v3377;
                                                                    if (v3375)
                                                                    {
                                                                        const bool v3376 = !((((input.m_settings.m_routing.m_muted) >> 5) & 1u) != 0);
                                                                        v3377 = v3376;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3377 = false;
                                                                    }

                                                                    bool v3417;
                                                                    if (v3377)
                                                                    {
                                                                        v3417 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        const bool v3378 = (6 < v3304);
                                                                        bool v3379;
                                                                        if (v3378)
                                                                        {
                                                                            v3379 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3379 = false;
                                                                        }

                                                                        bool v3385;
                                                                        if (v3379)
                                                                        {
                                                                            const bool v3380 = (2 == v3305);
                                                                            bool v3381;
                                                                            if (v3380)
                                                                            {
                                                                                v3381 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3381 = false;
                                                                            }

                                                                            const bool v3382 = !v3381;
                                                                            bool v3384;
                                                                            if (v3382)
                                                                            {
                                                                                v3384 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                const bool v3383 = !input.m_settings.m_routing.m_unisonMaster[v3305].m_present;
                                                                                v3384 = v3383;
                                                                            }

                                                                            v3385 = v3384;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3385 = false;
                                                                        }

                                                                        bool v3386;
                                                                        if (v3385)
                                                                        {
                                                                            v3386 = ((((input.m_settings.m_routing.m_interrupts[v3305]) >> 2) & 1u) != 0);
                                                                        }
                                                                        else
                                                                        {
                                                                            v3386 = false;
                                                                        }

                                                                        bool v3387;
                                                                        if (v3386)
                                                                        {
                                                                            v3387 = loop_v3303[6];
                                                                        }
                                                                        else
                                                                        {
                                                                            v3387 = false;
                                                                        }

                                                                        bool v3389;
                                                                        if (v3387)
                                                                        {
                                                                            const bool v3388 = !((((input.m_settings.m_routing.m_muted) >> 6) & 1u) != 0);
                                                                            v3389 = v3388;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3389 = false;
                                                                        }

                                                                        bool v3416;
                                                                        if (v3389)
                                                                        {
                                                                            v3416 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            const bool v3390 = (7 < v3304);
                                                                            bool v3391;
                                                                            if (v3390)
                                                                            {
                                                                                v3391 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3391 = false;
                                                                            }

                                                                            bool v3397;
                                                                            if (v3391)
                                                                            {
                                                                                const bool v3392 = (2 == v3305);
                                                                                bool v3393;
                                                                                if (v3392)
                                                                                {
                                                                                    v3393 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3393 = false;
                                                                                }

                                                                                const bool v3394 = !v3393;
                                                                                bool v3396;
                                                                                if (v3394)
                                                                                {
                                                                                    v3396 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const bool v3395 = !input.m_settings.m_routing.m_unisonMaster[v3305].m_present;
                                                                                    v3396 = v3395;
                                                                                }

                                                                                v3397 = v3396;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3397 = false;
                                                                            }

                                                                            bool v3398;
                                                                            if (v3397)
                                                                            {
                                                                                v3398 = ((((input.m_settings.m_routing.m_interrupts[v3305]) >> 2) & 1u) != 0);
                                                                            }
                                                                            else
                                                                            {
                                                                                v3398 = false;
                                                                            }

                                                                            bool v3399;
                                                                            if (v3398)
                                                                            {
                                                                                v3399 = loop_v3303[7];
                                                                            }
                                                                            else
                                                                            {
                                                                                v3399 = false;
                                                                            }

                                                                            bool v3401;
                                                                            if (v3399)
                                                                            {
                                                                                const bool v3400 = !((((input.m_settings.m_routing.m_muted) >> 7) & 1u) != 0);
                                                                                v3401 = v3400;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3401 = false;
                                                                            }

                                                                            bool v3415;
                                                                            if (v3401)
                                                                            {
                                                                                v3415 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                const bool v3402 = (8 < v3304);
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
                                                                                    const bool v3404 = (2 == v3305);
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
                                                                                        const bool v3407 = !input.m_settings.m_routing.m_unisonMaster[v3305].m_present;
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
                                                                                    v3410 = ((((input.m_settings.m_routing.m_interrupts[v3305]) >> 2) & 1u) != 0);
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3410 = false;
                                                                                }

                                                                                bool v3411;
                                                                                if (v3410)
                                                                                {
                                                                                    v3411 = loop_v3303[8];
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3411 = false;
                                                                                }

                                                                                bool v3413;
                                                                                if (v3411)
                                                                                {
                                                                                    const bool v3412 = !((((input.m_settings.m_routing.m_muted) >> 8) & 1u) != 0);
                                                                                    v3413 = v3412;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3413 = false;
                                                                                }

                                                                                bool v3414;
                                                                                if (v3413)
                                                                                {
                                                                                    v3414 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3414 = false;
                                                                                }

                                                                                v3415 = v3414;
                                                                            }

                                                                            v3416 = v3415;
                                                                        }

                                                                        v3417 = v3416;
                                                                    }

                                                                    v3418 = v3417;
                                                                }

                                                                v3419 = v3418;
                                                            }

                                                            v3420 = v3419;
                                                        }

                                                        v3421 = v3420;
                                                    }

                                                    v3422 = v3421;
                                                }

                                                const size_t v3423 = CodegenInteger::NatDiv(v3304, 3);
                                                const size_t v3424 = CodegenInteger::NatDiv(v3304, 3);
                                                bool v3427;
                                                size_t v3428;
                                                if (input.m_settings.m_routing.m_unisonMaster[v3424].m_present)
                                                {
                                                    const size_t v3425 = (static_cast<size_t>(3) * static_cast<size_t>(v3424));
                                                    const size_t v3426 = (v3425 + input.m_settings.m_routing.m_unisonMaster[v3424].m_value);
                                                    v3427 = true;
                                                    v3428 = v3426;
                                                }
                                                else
                                                {
                                                    v3427 = false;
                                                    v3428 = size_t{};
                                                }

                                                size_t v3429;
                                                if (v3427)
                                                {
                                                    v3429 = v3428;
                                                }
                                                else
                                                {
                                                    v3429 = v3304;
                                                }

                                                bool v3430;
                                                if (((((input.m_settings.m_routing.m_onPitchChange) >> v3423) & 1u) != 0))
                                                {
                                                    v3430 = std::get<0>(v3227[v3429]);
                                                }
                                                else
                                                {
                                                    v3430 = false;
                                                }

                                                bool v3432;
                                                if (v3430)
                                                {
                                                    v3432 = true;
                                                }
                                                else
                                                {
                                                    bool v3431;
                                                    if (((((input.m_settings.m_routing.m_onSubTrigger) >> v3423) & 1u) != 0))
                                                    {
                                                        v3431 = std::get<1>(v3227[v3429]);
                                                    }
                                                    else
                                                    {
                                                        v3431 = false;
                                                    }

                                                    v3432 = v3431;
                                                }

                                                bool v3434;
                                                if (v3432)
                                                {
                                                    const bool v3433 = !v3422;
                                                    v3434 = v3433;
                                                }
                                                else
                                                {
                                                    v3434 = false;
                                                }

                                                loop_v3303[v3304] = v3434;
                                            }

                                            unsigned short v3435{};
                                            for (std::size_t v3436 = 0; v3436 < 9; ++v3436)
                                            {
                                                v3435 |= static_cast<unsigned short>(static_cast<unsigned long long>(loop_v3303[v3436]) << v3436);
                                            }

                                            bool v3439;
                                            size_t v3440;
                                            if (input.m_settings.m_routing.m_unisonMaster[0].m_present)
                                            {
                                                const size_t v3437 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                                                const size_t v3438 = (v3437 + input.m_settings.m_routing.m_unisonMaster[0].m_value);
                                                v3439 = true;
                                                v3440 = v3438;
                                            }
                                            else
                                            {
                                                v3439 = false;
                                                v3440 = size_t{};
                                            }

                                            size_t v3441;
                                            if (v3439)
                                            {
                                                v3441 = v3440;
                                            }
                                            else
                                            {
                                                v3441 = 0;
                                            }

                                            bool v3444;
                                            size_t v3445;
                                            if (input.m_settings.m_routing.m_unisonMaster[0].m_present)
                                            {
                                                const size_t v3442 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                                                const size_t v3443 = (v3442 + input.m_settings.m_routing.m_unisonMaster[0].m_value);
                                                v3444 = true;
                                                v3445 = v3443;
                                            }
                                            else
                                            {
                                                v3444 = false;
                                                v3445 = size_t{};
                                            }

                                            size_t v3446;
                                            if (v3444)
                                            {
                                                v3446 = v3445;
                                            }
                                            else
                                            {
                                                v3446 = 1;
                                            }

                                            bool v3449;
                                            size_t v3450;
                                            if (input.m_settings.m_routing.m_unisonMaster[0].m_present)
                                            {
                                                const size_t v3447 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                                                const size_t v3448 = (v3447 + input.m_settings.m_routing.m_unisonMaster[0].m_value);
                                                v3449 = true;
                                                v3450 = v3448;
                                            }
                                            else
                                            {
                                                v3449 = false;
                                                v3450 = size_t{};
                                            }

                                            size_t v3451;
                                            if (v3449)
                                            {
                                                v3451 = v3450;
                                            }
                                            else
                                            {
                                                v3451 = 2;
                                            }

                                            bool v3454;
                                            size_t v3455;
                                            if (input.m_settings.m_routing.m_unisonMaster[1].m_present)
                                            {
                                                const size_t v3452 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                                                const size_t v3453 = (v3452 + input.m_settings.m_routing.m_unisonMaster[1].m_value);
                                                v3454 = true;
                                                v3455 = v3453;
                                            }
                                            else
                                            {
                                                v3454 = false;
                                                v3455 = size_t{};
                                            }

                                            size_t v3456;
                                            if (v3454)
                                            {
                                                v3456 = v3455;
                                            }
                                            else
                                            {
                                                v3456 = 3;
                                            }

                                            bool v3459;
                                            size_t v3460;
                                            if (input.m_settings.m_routing.m_unisonMaster[1].m_present)
                                            {
                                                const size_t v3457 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                                                const size_t v3458 = (v3457 + input.m_settings.m_routing.m_unisonMaster[1].m_value);
                                                v3459 = true;
                                                v3460 = v3458;
                                            }
                                            else
                                            {
                                                v3459 = false;
                                                v3460 = size_t{};
                                            }

                                            size_t v3461;
                                            if (v3459)
                                            {
                                                v3461 = v3460;
                                            }
                                            else
                                            {
                                                v3461 = 4;
                                            }

                                            bool v3464;
                                            size_t v3465;
                                            if (input.m_settings.m_routing.m_unisonMaster[1].m_present)
                                            {
                                                const size_t v3462 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                                                const size_t v3463 = (v3462 + input.m_settings.m_routing.m_unisonMaster[1].m_value);
                                                v3464 = true;
                                                v3465 = v3463;
                                            }
                                            else
                                            {
                                                v3464 = false;
                                                v3465 = size_t{};
                                            }

                                            size_t v3466;
                                            if (v3464)
                                            {
                                                v3466 = v3465;
                                            }
                                            else
                                            {
                                                v3466 = 5;
                                            }

                                            bool v3469;
                                            size_t v3470;
                                            if (input.m_settings.m_routing.m_unisonMaster[2].m_present)
                                            {
                                                const size_t v3467 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                                                const size_t v3468 = (v3467 + input.m_settings.m_routing.m_unisonMaster[2].m_value);
                                                v3469 = true;
                                                v3470 = v3468;
                                            }
                                            else
                                            {
                                                v3469 = false;
                                                v3470 = size_t{};
                                            }

                                            size_t v3471;
                                            if (v3469)
                                            {
                                                v3471 = v3470;
                                            }
                                            else
                                            {
                                                v3471 = 6;
                                            }

                                            bool v3474;
                                            size_t v3475;
                                            if (input.m_settings.m_routing.m_unisonMaster[2].m_present)
                                            {
                                                const size_t v3472 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                                                const size_t v3473 = (v3472 + input.m_settings.m_routing.m_unisonMaster[2].m_value);
                                                v3474 = true;
                                                v3475 = v3473;
                                            }
                                            else
                                            {
                                                v3474 = false;
                                                v3475 = size_t{};
                                            }

                                            size_t v3476;
                                            if (v3474)
                                            {
                                                v3476 = v3475;
                                            }
                                            else
                                            {
                                                v3476 = 7;
                                            }

                                            bool v3479;
                                            size_t v3480;
                                            if (input.m_settings.m_routing.m_unisonMaster[2].m_present)
                                            {
                                                const size_t v3477 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                                                const size_t v3478 = (v3477 + input.m_settings.m_routing.m_unisonMaster[2].m_value);
                                                v3479 = true;
                                                v3480 = v3478;
                                            }
                                            else
                                            {
                                                v3479 = false;
                                                v3480 = size_t{};
                                            }

                                            size_t v3481;
                                            if (v3479)
                                            {
                                                v3481 = v3480;
                                            }
                                            else
                                            {
                                                v3481 = 8;
                                            }

                                            v3482 = true;
                                            v3483 = v3435;
                                            v3484 = true;
                                            v3485 = input.m_settings.m_routing.m_muted;
                                            v3486 = v3441;
                                            v3487 = v3446;
                                            v3488 = v3451;
                                            v3489 = v3456;
                                            v3490 = v3461;
                                            v3491 = v3466;
                                            v3492 = v3471;
                                            v3493 = v3476;
                                            v3494 = v3481;
                                        }
                                        else
                                        {
                                            v3482 = false;
                                            v3483 = static_cast<unsigned short>(0);
                                            v3484 = bool{};
                                            v3485 = static_cast<unsigned short>(0);
                                            v3486 = size_t{};
                                            v3487 = size_t{};
                                            v3488 = size_t{};
                                            v3489 = size_t{};
                                            v3490 = size_t{};
                                            v3491 = size_t{};
                                            v3492 = size_t{};
                                            v3493 = size_t{};
                                            v3494 = size_t{};
                                        }

                                        v3495 = v3482;
                                        v3496 = v3483;
                                        v3497 = v3484;
                                        v3498 = v3485;
                                        v3499 = v3486;
                                        v3500 = v3487;
                                        v3501 = v3488;
                                        v3502 = v3489;
                                        v3503 = v3490;
                                        v3504 = v3491;
                                        v3505 = v3492;
                                        v3506 = v3493;
                                        v3507 = v3494;
                                    }
                                    else
                                    {
                                        v3495 = false;
                                        v3496 = static_cast<unsigned short>(0);
                                        v3497 = bool{};
                                        v3498 = static_cast<unsigned short>(0);
                                        v3499 = size_t{};
                                        v3500 = size_t{};
                                        v3501 = size_t{};
                                        v3502 = size_t{};
                                        v3503 = size_t{};
                                        v3504 = size_t{};
                                        v3505 = size_t{};
                                        v3506 = size_t{};
                                        v3507 = size_t{};
                                    }

                                    v3508 = v3495;
                                    v3509 = v3496;
                                    v3510 = v3497;
                                    v3511 = v3498;
                                    v3512 = v3499;
                                    v3513 = v3500;
                                    v3514 = v3501;
                                    v3515 = v3502;
                                    v3516 = v3503;
                                    v3517 = v3504;
                                    v3518 = v3505;
                                    v3519 = v3506;
                                    v3520 = v3507;
                                }
                                else
                                {
                                    v3508 = false;
                                    v3509 = static_cast<unsigned short>(0);
                                    v3510 = bool{};
                                    v3511 = static_cast<unsigned short>(0);
                                    v3512 = size_t{};
                                    v3513 = size_t{};
                                    v3514 = size_t{};
                                    v3515 = size_t{};
                                    v3516 = size_t{};
                                    v3517 = size_t{};
                                    v3518 = size_t{};
                                    v3519 = size_t{};
                                    v3520 = size_t{};
                                }

                                v3521 = v3508;
                                v3522 = v3509;
                                v3523 = v3510;
                                v3524 = v3511;
                                v3525 = v3512;
                                v3526 = v3513;
                                v3527 = v3514;
                                v3528 = v3515;
                                v3529 = v3516;
                                v3530 = v3517;
                                v3531 = v3518;
                                v3532 = v3519;
                                v3533 = v3520;
                            }
                            else
                            {
                                v3521 = false;
                                v3522 = static_cast<unsigned short>(0);
                                v3523 = bool{};
                                v3524 = static_cast<unsigned short>(0);
                                v3525 = size_t{};
                                v3526 = size_t{};
                                v3527 = size_t{};
                                v3528 = size_t{};
                                v3529 = size_t{};
                                v3530 = size_t{};
                                v3531 = size_t{};
                                v3532 = size_t{};
                                v3533 = size_t{};
                            }

                            std::get<0>(v3218[v3219]) = v3521;
                            std::get<0>(std::get<1>(v3218[v3219])) = v3522;
                            std::get<1>(std::get<1>(v3218[v3219])) = v3523;
                            std::get<2>(std::get<1>(v3218[v3219])) = v3524;
                            std::get<3>(std::get<1>(v3218[v3219]))[0] = v3525;
                            std::get<3>(std::get<1>(v3218[v3219]))[1] = v3526;
                            std::get<3>(std::get<1>(v3218[v3219]))[2] = v3527;
                            std::get<3>(std::get<1>(v3218[v3219]))[3] = v3528;
                            std::get<3>(std::get<1>(v3218[v3219]))[4] = v3529;
                            std::get<3>(std::get<1>(v3218[v3219]))[5] = v3530;
                            std::get<3>(std::get<1>(v3218[v3219]))[6] = v3531;
                            std::get<3>(std::get<1>(v3218[v3219]))[7] = v3532;
                            std::get<3>(std::get<1>(v3218[v3219]))[8] = v3533;
                        }

                        std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>>, 9> v3534;
                        for (std::size_t v3535 = 0; v3535 < 9; ++v3535)
                        {
                            const size_t v3536 = CodegenInteger::NatDiv(v3535, 3);
                            const size_t v3537 = (0 + v3536);
                            bool v3570;
                            std::uint8_t v3571;
                            std::uint8_t v3572;
                            std::uint8_t v3573;
                            std::uint8_t v3574;
                            std::uint8_t v3575;
                            std::uint8_t v3576;
                            size_t v3577;
                            size_t v3578;
                            std::int64_t v3579;
                            double v3580;
                            std::int64_t v3581;
                            size_t v3582;
                            if (std::get<0>(v3218[v3205[v3537]]))
                            {
                                bool v3538;
                                if (((((std::get<0>(std::get<1>(v3218[v3205[v3537]]))) >> v3535) & 1u) != 0))
                                {
                                    v3538 = std::get<1>(std::get<1>(v3218[v3205[v3537]]));
                                }
                                else
                                {
                                    v3538 = false;
                                }

                                bool v3540;
                                if (v3538)
                                {
                                    const bool v3539 = !((((std::get<2>(std::get<1>(v3218[v3205[v3537]]))) >> v3535) & 1u) != 0);
                                    v3540 = v3539;
                                }
                                else
                                {
                                    v3540 = false;
                                }

                                const bool v3541 = (v3540 == true);
                                bool v3557;
                                std::uint8_t v3558;
                                std::uint8_t v3559;
                                std::uint8_t v3560;
                                std::uint8_t v3561;
                                std::uint8_t v3562;
                                std::uint8_t v3563;
                                size_t v3564;
                                size_t v3565;
                                std::int64_t v3566;
                                double v3567;
                                std::int64_t v3568;
                                size_t v3569;
                                if (v3541)
                                {
                                    const size_t v3542 = (static_cast<size_t>(2) * static_cast<size_t>(v3537));
                                    const size_t v3543 = (v3542 + 0);
                                    bool v3544;
                                    std::uint8_t v3545;
                                    std::uint8_t v3546;
                                    std::uint8_t v3547;
                                    std::uint8_t v3548;
                                    std::uint8_t v3549;
                                    std::uint8_t v3550;
                                    size_t v3551;
                                    size_t v3552;
                                    std::int64_t v3553;
                                    double v3554;
                                    std::int64_t v3555;
                                    size_t v3556;
                                    if (std::get<0>(v2865[v2852[v3543]]))
                                    {
                                        v3544 = true;
                                        v3545 = std::get<0>(std::get<0>(std::get<2>(std::get<1>(v2865[v2852[v3543]])[std::get<3>(std::get<1>(v3218[v3205[v3537]]))[v3535]])))[0];
                                        v3546 = std::get<0>(std::get<0>(std::get<2>(std::get<1>(v2865[v2852[v3543]])[std::get<3>(std::get<1>(v3218[v3205[v3537]]))[v3535]])))[1];
                                        v3547 = std::get<0>(std::get<0>(std::get<2>(std::get<1>(v2865[v2852[v3543]])[std::get<3>(std::get<1>(v3218[v3205[v3537]]))[v3535]])))[2];
                                        v3548 = std::get<1>(std::get<0>(std::get<2>(std::get<1>(v2865[v2852[v3543]])[std::get<3>(std::get<1>(v3218[v3205[v3537]]))[v3535]])))[0];
                                        v3549 = std::get<1>(std::get<0>(std::get<2>(std::get<1>(v2865[v2852[v3543]])[std::get<3>(std::get<1>(v3218[v3205[v3537]]))[v3535]])))[1];
                                        v3550 = std::get<1>(std::get<0>(std::get<2>(std::get<1>(v2865[v2852[v3543]])[std::get<3>(std::get<1>(v3218[v3205[v3537]]))[v3535]])))[2];
                                        v3551 = std::get<0>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2865[v2852[v3543]])[std::get<3>(std::get<1>(v3218[v3205[v3537]]))[v3535]]))));
                                        v3552 = std::get<1>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2865[v2852[v3543]])[std::get<3>(std::get<1>(v3218[v3205[v3537]]))[v3535]]))));
                                        v3553 = std::get<1>(std::get<1>(std::get<2>(std::get<1>(v2865[v2852[v3543]])[std::get<3>(std::get<1>(v3218[v3205[v3537]]))[v3535]])));
                                        v3554 = std::get<2>(std::get<1>(std::get<2>(std::get<1>(v2865[v2852[v3543]])[std::get<3>(std::get<1>(v3218[v3205[v3537]]))[v3535]])));
                                        v3555 = input.m_settings.m_octaveOffset[v3535];
                                        v3556 = std::get<3>(std::get<1>(v3218[v3205[v3537]]))[v3535];
                                    }
                                    else
                                    {
                                        v3544 = false;
                                        v3545 = std::uint8_t{};
                                        v3546 = std::uint8_t{};
                                        v3547 = std::uint8_t{};
                                        v3548 = std::uint8_t{};
                                        v3549 = std::uint8_t{};
                                        v3550 = std::uint8_t{};
                                        v3551 = size_t{};
                                        v3552 = size_t{};
                                        v3553 = std::int64_t{};
                                        v3554 = double{};
                                        v3555 = std::int64_t{};
                                        v3556 = size_t{};
                                    }

                                    v3557 = v3544;
                                    v3558 = v3545;
                                    v3559 = v3546;
                                    v3560 = v3547;
                                    v3561 = v3548;
                                    v3562 = v3549;
                                    v3563 = v3550;
                                    v3564 = v3551;
                                    v3565 = v3552;
                                    v3566 = v3553;
                                    v3567 = v3554;
                                    v3568 = v3555;
                                    v3569 = v3556;
                                }
                                else
                                {
                                    v3557 = false;
                                    v3558 = std::uint8_t{};
                                    v3559 = std::uint8_t{};
                                    v3560 = std::uint8_t{};
                                    v3561 = std::uint8_t{};
                                    v3562 = std::uint8_t{};
                                    v3563 = std::uint8_t{};
                                    v3564 = size_t{};
                                    v3565 = size_t{};
                                    v3566 = std::int64_t{};
                                    v3567 = double{};
                                    v3568 = std::int64_t{};
                                    v3569 = size_t{};
                                }

                                v3570 = v3557;
                                v3571 = v3558;
                                v3572 = v3559;
                                v3573 = v3560;
                                v3574 = v3561;
                                v3575 = v3562;
                                v3576 = v3563;
                                v3577 = v3564;
                                v3578 = v3565;
                                v3579 = v3566;
                                v3580 = v3567;
                                v3581 = v3568;
                                v3582 = v3569;
                            }
                            else
                            {
                                v3570 = false;
                                v3571 = std::uint8_t{};
                                v3572 = std::uint8_t{};
                                v3573 = std::uint8_t{};
                                v3574 = std::uint8_t{};
                                v3575 = std::uint8_t{};
                                v3576 = std::uint8_t{};
                                v3577 = size_t{};
                                v3578 = size_t{};
                                v3579 = std::int64_t{};
                                v3580 = double{};
                                v3581 = std::int64_t{};
                                v3582 = size_t{};
                            }

                            std::get<0>(v3534[v3535]) = v3570;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3534[v3535]))))[0] = v3571;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3534[v3535]))))[1] = v3572;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3534[v3535]))))[2] = v3573;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3534[v3535]))))[0] = v3574;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3534[v3535]))))[1] = v3575;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3534[v3535]))))[2] = v3576;
                            std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3534[v3535]))))) = v3577;
                            std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3534[v3535]))))) = v3578;
                            std::get<1>(std::get<1>(std::get<0>(std::get<1>(v3534[v3535])))) = v3579;
                            std::get<2>(std::get<1>(std::get<0>(std::get<1>(v3534[v3535])))) = v3580;
                            std::get<1>(std::get<1>(v3534[v3535])) = v3581;
                            std::get<2>(std::get<1>(v3534[v3535])) = v3582;
                        }

                        std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3583;
                        for (std::size_t v3584 = 0; v3584 < 3; ++v3584)
                        {
                            const size_t v3585 = (3 + v3584);
                            bool v3600;
                            std::int64_t v3601;
                            unsigned short v3602;
                            bool v3603;
                            unsigned short v3604;
                            size_t v3605;
                            size_t v3606;
                            size_t v3607;
                            size_t v3608;
                            size_t v3609;
                            size_t v3610;
                            size_t v3611;
                            size_t v3612;
                            size_t v3613;
                            if (std::get<0>(v2825[v3585]))
                            {
                                bool v3586;
                                std::int64_t v3587;
                                unsigned short v3588;
                                bool v3589;
                                unsigned short v3590;
                                size_t v3591;
                                size_t v3592;
                                size_t v3593;
                                size_t v3594;
                                size_t v3595;
                                size_t v3596;
                                size_t v3597;
                                size_t v3598;
                                size_t v3599;
                                if (std::get<0>(v3218[v3205[v3585]]))
                                {
                                    v3586 = true;
                                    v3587 = std::get<1>(v2825[v3585]);
                                    v3588 = std::get<0>(std::get<1>(v3218[v3205[v3585]]));
                                    v3589 = std::get<1>(std::get<1>(v3218[v3205[v3585]]));
                                    v3590 = std::get<2>(std::get<1>(v3218[v3205[v3585]]));
                                    v3591 = std::get<3>(std::get<1>(v3218[v3205[v3585]]))[0];
                                    v3592 = std::get<3>(std::get<1>(v3218[v3205[v3585]]))[1];
                                    v3593 = std::get<3>(std::get<1>(v3218[v3205[v3585]]))[2];
                                    v3594 = std::get<3>(std::get<1>(v3218[v3205[v3585]]))[3];
                                    v3595 = std::get<3>(std::get<1>(v3218[v3205[v3585]]))[4];
                                    v3596 = std::get<3>(std::get<1>(v3218[v3205[v3585]]))[5];
                                    v3597 = std::get<3>(std::get<1>(v3218[v3205[v3585]]))[6];
                                    v3598 = std::get<3>(std::get<1>(v3218[v3205[v3585]]))[7];
                                    v3599 = std::get<3>(std::get<1>(v3218[v3205[v3585]]))[8];
                                }
                                else
                                {
                                    v3586 = false;
                                    v3587 = std::int64_t{};
                                    v3588 = static_cast<unsigned short>(0);
                                    v3589 = bool{};
                                    v3590 = static_cast<unsigned short>(0);
                                    v3591 = size_t{};
                                    v3592 = size_t{};
                                    v3593 = size_t{};
                                    v3594 = size_t{};
                                    v3595 = size_t{};
                                    v3596 = size_t{};
                                    v3597 = size_t{};
                                    v3598 = size_t{};
                                    v3599 = size_t{};
                                }

                                v3600 = v3586;
                                v3601 = v3587;
                                v3602 = v3588;
                                v3603 = v3589;
                                v3604 = v3590;
                                v3605 = v3591;
                                v3606 = v3592;
                                v3607 = v3593;
                                v3608 = v3594;
                                v3609 = v3595;
                                v3610 = v3596;
                                v3611 = v3597;
                                v3612 = v3598;
                                v3613 = v3599;
                            }
                            else
                            {
                                v3600 = false;
                                v3601 = std::int64_t{};
                                v3602 = static_cast<unsigned short>(0);
                                v3603 = bool{};
                                v3604 = static_cast<unsigned short>(0);
                                v3605 = size_t{};
                                v3606 = size_t{};
                                v3607 = size_t{};
                                v3608 = size_t{};
                                v3609 = size_t{};
                                v3610 = size_t{};
                                v3611 = size_t{};
                                v3612 = size_t{};
                                v3613 = size_t{};
                            }

                            std::get<0>(v3583[v3584]) = v3600;
                            std::get<0>(std::get<1>(v3583[v3584])) = v3601;
                            std::get<0>(std::get<1>(std::get<1>(v3583[v3584]))) = v3602;
                            std::get<1>(std::get<1>(std::get<1>(v3583[v3584]))) = v3603;
                            std::get<2>(std::get<1>(std::get<1>(v3583[v3584]))) = v3604;
                            std::get<3>(std::get<1>(std::get<1>(v3583[v3584])))[0] = v3605;
                            std::get<3>(std::get<1>(std::get<1>(v3583[v3584])))[1] = v3606;
                            std::get<3>(std::get<1>(std::get<1>(v3583[v3584])))[2] = v3607;
                            std::get<3>(std::get<1>(std::get<1>(v3583[v3584])))[3] = v3608;
                            std::get<3>(std::get<1>(std::get<1>(v3583[v3584])))[4] = v3609;
                            std::get<3>(std::get<1>(std::get<1>(v3583[v3584])))[5] = v3610;
                            std::get<3>(std::get<1>(std::get<1>(v3583[v3584])))[6] = v3611;
                            std::get<3>(std::get<1>(std::get<1>(v3583[v3584])))[7] = v3612;
                            std::get<3>(std::get<1>(std::get<1>(v3583[v3584])))[8] = v3613;
                        }

                        v3614 = v3534;
                        v3615 = v3583;
                    }

                    v3616 = v3614;
                    v3617 = v3615;
                }
                else
                {
                    v3616 = v1855;
                    v3617 = v1857;
                }

                v3618 = v3616;
                v3619 = v3617;
            }
            else
            {
                v3618 = v1855;
                v3619 = v1857;
            }

            std::array<std::tuple<bool, std::tuple<double, double>>, 9> v3620;
            for (std::size_t v3621 = 0; v3621 < 9; ++v3621)
            {
                const size_t v3622 = CodegenInteger::NatDiv(v3621, 3);
                const bool v3623 = !input.m_sample.m_clockRunning;
                const bool v3624 = (v3623 == true);
                bool v3664;
                double v3665;
                double v3666;
                if (v3624)
                {
                    v3664 = false;
                    v3665 = double{};
                    v3666 = double{};
                }
                else
                {
                    bool v3661;
                    double v3662;
                    double v3663;
                    if (std::get<0>(v3619[v3622]))
                    {
                        bool v3625;
                        if (((((std::get<0>(std::get<1>(std::get<1>(v3619[v3622])))) >> v3621) & 1u) != 0))
                        {
                            v3625 = std::get<1>(std::get<1>(std::get<1>(v3619[v3622])));
                        }
                        else
                        {
                            v3625 = false;
                        }

                        bool v3627;
                        if (v3625)
                        {
                            const bool v3626 = !((((std::get<2>(std::get<1>(std::get<1>(v3619[v3622])))) >> v3621) & 1u) != 0);
                            v3627 = v3626;
                        }
                        else
                        {
                            v3627 = false;
                        }

                        const bool v3628 = (v3627 == true);
                        bool v3638;
                        double v3639;
                        double v3640;
                        if (v3628)
                        {
                            const double v3629 = static_cast<double>(std::get<0>(std::get<1>(v3619[v3622])));
                            const double v3630 = static_cast<double>(input.m_change.m_time.m_period[5]);
                            const double v3631 = (v3629 / v3630);
                            const std::int64_t v3632 = CodegenInteger::FromIndex(v1790[v3622]);
                            const double v3633 = static_cast<double>(v3632);
                            const double v3634 = static_cast<double>(input.m_change.m_time.m_period[5]);
                            const double v3635 = (v3633 / v3634);
                            const double v3636 = (v3635 / 0x10000000000000p-51);
                            const double v3637 = (v3631 + v3636);
                            v3638 = true;
                            v3639 = v3631;
                            v3640 = v3637;
                        }
                        else
                        {
                            v3638 = false;
                            v3639 = double{};
                            v3640 = double{};
                        }

                        v3661 = v3638;
                        v3662 = v3639;
                        v3663 = v3640;
                    }
                    else
                    {
                        bool v3641;
                        if (v1854)
                        {
                            v3641 = std::get<0>(v3618[v3621]);
                        }
                        else
                        {
                            v3641 = false;
                        }

                        const bool v3642 = (v3641 == true);
                        bool v3658;
                        double v3659;
                        double v3660;
                        if (v3642)
                        {
                            bool v3652;
                            double v3653;
                            double v3654;
                            if (std::get<0>(v1822[v3622]))
                            {
                                const double v3643 = static_cast<double>(std::get<0>(std::get<1>(v1822[v3622])));
                                const double v3644 = static_cast<double>(input.m_change.m_time.m_period[5]);
                                const double v3645 = (v3643 / v3644);
                                const std::int64_t v3646 = CodegenInteger::FromIndex(v1790[v3622]);
                                const double v3647 = static_cast<double>(v3646);
                                const double v3648 = static_cast<double>(input.m_change.m_time.m_period[5]);
                                const double v3649 = (v3647 / v3648);
                                const double v3650 = (v3649 / 0x10000000000000p-51);
                                const double v3651 = (v3645 + v3650);
                                v3652 = true;
                                v3653 = v3645;
                                v3654 = v3651;
                            }
                            else
                            {
                                v3652 = false;
                                v3653 = double{};
                                v3654 = double{};
                            }

                            v3658 = v3652;
                            v3659 = v3653;
                            v3660 = v3654;
                        }
                        else
                        {
                            const bool v3655 = state.m_gateBounds[v3621].m_present;
                            const double v3656 = state.m_gateBounds[v3621].m_value.m_start;
                            const double v3657 = state.m_gateBounds[v3621].m_value.m_endExclusive;
                            v3658 = v3655;
                            v3659 = v3656;
                            v3660 = v3657;
                        }

                        v3661 = v3658;
                        v3662 = v3659;
                        v3663 = v3660;
                    }

                    v3664 = v3661;
                    v3665 = v3662;
                    v3666 = v3663;
                }

                std::get<0>(v3620[v3621]) = v3664;
                std::get<0>(std::get<1>(v3620[v3621])) = v3665;
                std::get<1>(std::get<1>(v3620[v3621])) = v3666;
            }

            std::array<std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t, size_t>, 9> v3667;
            for (std::size_t v3668 = 0; v3668 < 9; ++v3668)
            {
                std::uint8_t v3681;
                std::uint8_t v3682;
                std::uint8_t v3683;
                std::uint8_t v3684;
                std::uint8_t v3685;
                std::uint8_t v3686;
                size_t v3687;
                size_t v3688;
                std::int64_t v3689;
                double v3690;
                std::int64_t v3691;
                size_t v3692;
                if (std::get<0>(v3618[v3668]))
                {
                    v3681 = std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3618[v3668]))))[0];
                    v3682 = std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3618[v3668]))))[1];
                    v3683 = std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3618[v3668]))))[2];
                    v3684 = std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3618[v3668]))))[0];
                    v3685 = std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3618[v3668]))))[1];
                    v3686 = std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3618[v3668]))))[2];
                    v3687 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3618[v3668])))));
                    v3688 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3618[v3668])))));
                    v3689 = std::get<1>(std::get<1>(std::get<0>(std::get<1>(v3618[v3668]))));
                    v3690 = std::get<2>(std::get<1>(std::get<0>(std::get<1>(v3618[v3668]))));
                    v3691 = std::get<1>(std::get<1>(v3618[v3668]));
                    v3692 = std::get<2>(std::get<1>(v3618[v3668]));
                }
                else
                {
                    const std::uint8_t v3669 = state.m_heldNote[v3668].m_pitch.m_selectedSection.m_high[0];
                    const std::uint8_t v3670 = state.m_heldNote[v3668].m_pitch.m_selectedSection.m_high[1];
                    const std::uint8_t v3671 = state.m_heldNote[v3668].m_pitch.m_selectedSection.m_high[2];
                    const std::uint8_t v3672 = state.m_heldNote[v3668].m_pitch.m_selectedSection.m_total[0];
                    const std::uint8_t v3673 = state.m_heldNote[v3668].m_pitch.m_selectedSection.m_total[1];
                    const std::uint8_t v3674 = state.m_heldNote[v3668].m_pitch.m_selectedSection.m_total[2];
                    const size_t v3675 = state.m_heldNote[v3668].m_pitch.m_value.m_fraction.m_numerator;
                    const size_t v3676 = state.m_heldNote[v3668].m_pitch.m_value.m_fraction.m_denominator;
                    const std::int64_t v3677 = state.m_heldNote[v3668].m_pitch.m_value.m_octave;
                    const double v3678 = state.m_heldNote[v3668].m_pitch.m_value.m_fractionOctaves;
                    const std::int64_t v3679 = state.m_heldNote[v3668].m_octave;
                    const size_t v3680 = state.m_heldNote[v3668].m_sourceVoice;
                    v3681 = v3669;
                    v3682 = v3670;
                    v3683 = v3671;
                    v3684 = v3672;
                    v3685 = v3673;
                    v3686 = v3674;
                    v3687 = v3675;
                    v3688 = v3676;
                    v3689 = v3677;
                    v3690 = v3678;
                    v3691 = v3679;
                    v3692 = v3680;
                }

                std::get<0>(std::get<0>(std::get<0>(v3667[v3668])))[0] = v3681;
                std::get<0>(std::get<0>(std::get<0>(v3667[v3668])))[1] = v3682;
                std::get<0>(std::get<0>(std::get<0>(v3667[v3668])))[2] = v3683;
                std::get<1>(std::get<0>(std::get<0>(v3667[v3668])))[0] = v3684;
                std::get<1>(std::get<0>(std::get<0>(v3667[v3668])))[1] = v3685;
                std::get<1>(std::get<0>(std::get<0>(v3667[v3668])))[2] = v3686;
                std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3667[v3668])))) = v3687;
                std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3667[v3668])))) = v3688;
                std::get<1>(std::get<1>(std::get<0>(v3667[v3668]))) = v3689;
                std::get<2>(std::get<1>(std::get<0>(v3667[v3668]))) = v3690;
                std::get<1>(v3667[v3668]) = v3691;
                std::get<2>(v3667[v3668]) = v3692;
            }

            const std::uint8_t v3693 = std::get<0>(std::get<0>(std::get<0>(v3667[0])))[0];
            const std::uint8_t v3694 = std::get<0>(std::get<0>(std::get<0>(v3667[0])))[1];
            const std::uint8_t v3695 = std::get<0>(std::get<0>(std::get<0>(v3667[0])))[2];
            const std::uint8_t v3696 = std::get<1>(std::get<0>(std::get<0>(v3667[0])))[0];
            const std::uint8_t v3697 = std::get<1>(std::get<0>(std::get<0>(v3667[0])))[1];
            const std::uint8_t v3698 = std::get<1>(std::get<0>(std::get<0>(v3667[0])))[2];
            const size_t v3699 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3667[0]))));
            const size_t v3700 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3667[0]))));
            const std::int64_t v3701 = std::get<1>(std::get<1>(std::get<0>(v3667[0])));
            const double v3702 = std::get<2>(std::get<1>(std::get<0>(v3667[0])));
            const std::int64_t v3703 = std::get<1>(v3667[0]);
            const size_t v3704 = std::get<2>(v3667[0]);
            const std::uint8_t v3705 = std::get<0>(std::get<0>(std::get<0>(v3667[1])))[0];
            const std::uint8_t v3706 = std::get<0>(std::get<0>(std::get<0>(v3667[1])))[1];
            const std::uint8_t v3707 = std::get<0>(std::get<0>(std::get<0>(v3667[1])))[2];
            const std::uint8_t v3708 = std::get<1>(std::get<0>(std::get<0>(v3667[1])))[0];
            const std::uint8_t v3709 = std::get<1>(std::get<0>(std::get<0>(v3667[1])))[1];
            const std::uint8_t v3710 = std::get<1>(std::get<0>(std::get<0>(v3667[1])))[2];
            const size_t v3711 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3667[1]))));
            const size_t v3712 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3667[1]))));
            const std::int64_t v3713 = std::get<1>(std::get<1>(std::get<0>(v3667[1])));
            const double v3714 = std::get<2>(std::get<1>(std::get<0>(v3667[1])));
            const std::int64_t v3715 = std::get<1>(v3667[1]);
            const size_t v3716 = std::get<2>(v3667[1]);
            const std::uint8_t v3717 = std::get<0>(std::get<0>(std::get<0>(v3667[2])))[0];
            const std::uint8_t v3718 = std::get<0>(std::get<0>(std::get<0>(v3667[2])))[1];
            const std::uint8_t v3719 = std::get<0>(std::get<0>(std::get<0>(v3667[2])))[2];
            const std::uint8_t v3720 = std::get<1>(std::get<0>(std::get<0>(v3667[2])))[0];
            const std::uint8_t v3721 = std::get<1>(std::get<0>(std::get<0>(v3667[2])))[1];
            const std::uint8_t v3722 = std::get<1>(std::get<0>(std::get<0>(v3667[2])))[2];
            const size_t v3723 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3667[2]))));
            const size_t v3724 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3667[2]))));
            const std::int64_t v3725 = std::get<1>(std::get<1>(std::get<0>(v3667[2])));
            const double v3726 = std::get<2>(std::get<1>(std::get<0>(v3667[2])));
            const std::int64_t v3727 = std::get<1>(v3667[2]);
            const size_t v3728 = std::get<2>(v3667[2]);
            const std::uint8_t v3729 = std::get<0>(std::get<0>(std::get<0>(v3667[3])))[0];
            const std::uint8_t v3730 = std::get<0>(std::get<0>(std::get<0>(v3667[3])))[1];
            const std::uint8_t v3731 = std::get<0>(std::get<0>(std::get<0>(v3667[3])))[2];
            const std::uint8_t v3732 = std::get<1>(std::get<0>(std::get<0>(v3667[3])))[0];
            const std::uint8_t v3733 = std::get<1>(std::get<0>(std::get<0>(v3667[3])))[1];
            const std::uint8_t v3734 = std::get<1>(std::get<0>(std::get<0>(v3667[3])))[2];
            const size_t v3735 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3667[3]))));
            const size_t v3736 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3667[3]))));
            const std::int64_t v3737 = std::get<1>(std::get<1>(std::get<0>(v3667[3])));
            const double v3738 = std::get<2>(std::get<1>(std::get<0>(v3667[3])));
            const std::int64_t v3739 = std::get<1>(v3667[3]);
            const size_t v3740 = std::get<2>(v3667[3]);
            const std::uint8_t v3741 = std::get<0>(std::get<0>(std::get<0>(v3667[4])))[0];
            const std::uint8_t v3742 = std::get<0>(std::get<0>(std::get<0>(v3667[4])))[1];
            const std::uint8_t v3743 = std::get<0>(std::get<0>(std::get<0>(v3667[4])))[2];
            const std::uint8_t v3744 = std::get<1>(std::get<0>(std::get<0>(v3667[4])))[0];
            const std::uint8_t v3745 = std::get<1>(std::get<0>(std::get<0>(v3667[4])))[1];
            const std::uint8_t v3746 = std::get<1>(std::get<0>(std::get<0>(v3667[4])))[2];
            const size_t v3747 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3667[4]))));
            const size_t v3748 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3667[4]))));
            const std::int64_t v3749 = std::get<1>(std::get<1>(std::get<0>(v3667[4])));
            const double v3750 = std::get<2>(std::get<1>(std::get<0>(v3667[4])));
            const std::int64_t v3751 = std::get<1>(v3667[4]);
            const size_t v3752 = std::get<2>(v3667[4]);
            const std::uint8_t v3753 = std::get<0>(std::get<0>(std::get<0>(v3667[5])))[0];
            const std::uint8_t v3754 = std::get<0>(std::get<0>(std::get<0>(v3667[5])))[1];
            const std::uint8_t v3755 = std::get<0>(std::get<0>(std::get<0>(v3667[5])))[2];
            const std::uint8_t v3756 = std::get<1>(std::get<0>(std::get<0>(v3667[5])))[0];
            const std::uint8_t v3757 = std::get<1>(std::get<0>(std::get<0>(v3667[5])))[1];
            const std::uint8_t v3758 = std::get<1>(std::get<0>(std::get<0>(v3667[5])))[2];
            const size_t v3759 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3667[5]))));
            const size_t v3760 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3667[5]))));
            const std::int64_t v3761 = std::get<1>(std::get<1>(std::get<0>(v3667[5])));
            const double v3762 = std::get<2>(std::get<1>(std::get<0>(v3667[5])));
            const std::int64_t v3763 = std::get<1>(v3667[5]);
            const size_t v3764 = std::get<2>(v3667[5]);
            const std::uint8_t v3765 = std::get<0>(std::get<0>(std::get<0>(v3667[6])))[0];
            const std::uint8_t v3766 = std::get<0>(std::get<0>(std::get<0>(v3667[6])))[1];
            const std::uint8_t v3767 = std::get<0>(std::get<0>(std::get<0>(v3667[6])))[2];
            const std::uint8_t v3768 = std::get<1>(std::get<0>(std::get<0>(v3667[6])))[0];
            const std::uint8_t v3769 = std::get<1>(std::get<0>(std::get<0>(v3667[6])))[1];
            const std::uint8_t v3770 = std::get<1>(std::get<0>(std::get<0>(v3667[6])))[2];
            const size_t v3771 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3667[6]))));
            const size_t v3772 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3667[6]))));
            const std::int64_t v3773 = std::get<1>(std::get<1>(std::get<0>(v3667[6])));
            const double v3774 = std::get<2>(std::get<1>(std::get<0>(v3667[6])));
            const std::int64_t v3775 = std::get<1>(v3667[6]);
            const size_t v3776 = std::get<2>(v3667[6]);
            const std::uint8_t v3777 = std::get<0>(std::get<0>(std::get<0>(v3667[7])))[0];
            const std::uint8_t v3778 = std::get<0>(std::get<0>(std::get<0>(v3667[7])))[1];
            const std::uint8_t v3779 = std::get<0>(std::get<0>(std::get<0>(v3667[7])))[2];
            const std::uint8_t v3780 = std::get<1>(std::get<0>(std::get<0>(v3667[7])))[0];
            const std::uint8_t v3781 = std::get<1>(std::get<0>(std::get<0>(v3667[7])))[1];
            const std::uint8_t v3782 = std::get<1>(std::get<0>(std::get<0>(v3667[7])))[2];
            const size_t v3783 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3667[7]))));
            const size_t v3784 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3667[7]))));
            const std::int64_t v3785 = std::get<1>(std::get<1>(std::get<0>(v3667[7])));
            const double v3786 = std::get<2>(std::get<1>(std::get<0>(v3667[7])));
            const std::int64_t v3787 = std::get<1>(v3667[7]);
            const size_t v3788 = std::get<2>(v3667[7]);
            const std::uint8_t v3789 = std::get<0>(std::get<0>(std::get<0>(v3667[8])))[0];
            const std::uint8_t v3790 = std::get<0>(std::get<0>(std::get<0>(v3667[8])))[1];
            const std::uint8_t v3791 = std::get<0>(std::get<0>(std::get<0>(v3667[8])))[2];
            const std::uint8_t v3792 = std::get<1>(std::get<0>(std::get<0>(v3667[8])))[0];
            const std::uint8_t v3793 = std::get<1>(std::get<0>(std::get<0>(v3667[8])))[1];
            const std::uint8_t v3794 = std::get<1>(std::get<0>(std::get<0>(v3667[8])))[2];
            const size_t v3795 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3667[8]))));
            const size_t v3796 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3667[8]))));
            const std::int64_t v3797 = std::get<1>(std::get<1>(std::get<0>(v3667[8])));
            const double v3798 = std::get<2>(std::get<1>(std::get<0>(v3667[8])));
            const std::int64_t v3799 = std::get<1>(v3667[8]);
            const size_t v3800 = std::get<2>(v3667[8]);
            const bool v3801 = std::get<0>(v3620[0]);
            const double v3802 = std::get<0>(std::get<1>(v3620[0]));
            const double v3803 = std::get<1>(std::get<1>(v3620[0]));
            const bool v3804 = std::get<0>(v3620[1]);
            const double v3805 = std::get<0>(std::get<1>(v3620[1]));
            const double v3806 = std::get<1>(std::get<1>(v3620[1]));
            const bool v3807 = std::get<0>(v3620[2]);
            const double v3808 = std::get<0>(std::get<1>(v3620[2]));
            const double v3809 = std::get<1>(std::get<1>(v3620[2]));
            const bool v3810 = std::get<0>(v3620[3]);
            const double v3811 = std::get<0>(std::get<1>(v3620[3]));
            const double v3812 = std::get<1>(std::get<1>(v3620[3]));
            const bool v3813 = std::get<0>(v3620[4]);
            const double v3814 = std::get<0>(std::get<1>(v3620[4]));
            const double v3815 = std::get<1>(std::get<1>(v3620[4]));
            const bool v3816 = std::get<0>(v3620[5]);
            const double v3817 = std::get<0>(std::get<1>(v3620[5]));
            const double v3818 = std::get<1>(std::get<1>(v3620[5]));
            const bool v3819 = std::get<0>(v3620[6]);
            const double v3820 = std::get<0>(std::get<1>(v3620[6]));
            const double v3821 = std::get<1>(std::get<1>(v3620[6]));
            const bool v3822 = std::get<0>(v3620[7]);
            const double v3823 = std::get<0>(std::get<1>(v3620[7]));
            const double v3824 = std::get<1>(std::get<1>(v3620[7]));
            const bool v3825 = std::get<0>(v3620[8]);
            const double v3826 = std::get<0>(std::get<1>(v3620[8]));
            const double v3827 = std::get<1>(std::get<1>(v3620[8]));
            state.m_heldNote[0].m_pitch.m_selectedSection.m_high[0] = v3693;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_high[1] = v3694;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_high[2] = v3695;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_total[0] = v3696;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_total[1] = v3697;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_total[2] = v3698;
            state.m_heldNote[0].m_pitch.m_value.m_fraction.m_numerator = v3699;
            state.m_heldNote[0].m_pitch.m_value.m_fraction.m_denominator = v3700;
            state.m_heldNote[0].m_pitch.m_value.m_octave = v3701;
            state.m_heldNote[0].m_pitch.m_value.m_fractionOctaves = v3702;
            state.m_heldNote[0].m_octave = v3703;
            state.m_heldNote[0].m_sourceVoice = v3704;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_high[0] = v3705;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_high[1] = v3706;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_high[2] = v3707;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_total[0] = v3708;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_total[1] = v3709;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_total[2] = v3710;
            state.m_heldNote[1].m_pitch.m_value.m_fraction.m_numerator = v3711;
            state.m_heldNote[1].m_pitch.m_value.m_fraction.m_denominator = v3712;
            state.m_heldNote[1].m_pitch.m_value.m_octave = v3713;
            state.m_heldNote[1].m_pitch.m_value.m_fractionOctaves = v3714;
            state.m_heldNote[1].m_octave = v3715;
            state.m_heldNote[1].m_sourceVoice = v3716;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_high[0] = v3717;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_high[1] = v3718;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_high[2] = v3719;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_total[0] = v3720;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_total[1] = v3721;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_total[2] = v3722;
            state.m_heldNote[2].m_pitch.m_value.m_fraction.m_numerator = v3723;
            state.m_heldNote[2].m_pitch.m_value.m_fraction.m_denominator = v3724;
            state.m_heldNote[2].m_pitch.m_value.m_octave = v3725;
            state.m_heldNote[2].m_pitch.m_value.m_fractionOctaves = v3726;
            state.m_heldNote[2].m_octave = v3727;
            state.m_heldNote[2].m_sourceVoice = v3728;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_high[0] = v3729;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_high[1] = v3730;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_high[2] = v3731;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_total[0] = v3732;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_total[1] = v3733;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_total[2] = v3734;
            state.m_heldNote[3].m_pitch.m_value.m_fraction.m_numerator = v3735;
            state.m_heldNote[3].m_pitch.m_value.m_fraction.m_denominator = v3736;
            state.m_heldNote[3].m_pitch.m_value.m_octave = v3737;
            state.m_heldNote[3].m_pitch.m_value.m_fractionOctaves = v3738;
            state.m_heldNote[3].m_octave = v3739;
            state.m_heldNote[3].m_sourceVoice = v3740;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_high[0] = v3741;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_high[1] = v3742;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_high[2] = v3743;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_total[0] = v3744;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_total[1] = v3745;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_total[2] = v3746;
            state.m_heldNote[4].m_pitch.m_value.m_fraction.m_numerator = v3747;
            state.m_heldNote[4].m_pitch.m_value.m_fraction.m_denominator = v3748;
            state.m_heldNote[4].m_pitch.m_value.m_octave = v3749;
            state.m_heldNote[4].m_pitch.m_value.m_fractionOctaves = v3750;
            state.m_heldNote[4].m_octave = v3751;
            state.m_heldNote[4].m_sourceVoice = v3752;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_high[0] = v3753;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_high[1] = v3754;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_high[2] = v3755;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_total[0] = v3756;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_total[1] = v3757;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_total[2] = v3758;
            state.m_heldNote[5].m_pitch.m_value.m_fraction.m_numerator = v3759;
            state.m_heldNote[5].m_pitch.m_value.m_fraction.m_denominator = v3760;
            state.m_heldNote[5].m_pitch.m_value.m_octave = v3761;
            state.m_heldNote[5].m_pitch.m_value.m_fractionOctaves = v3762;
            state.m_heldNote[5].m_octave = v3763;
            state.m_heldNote[5].m_sourceVoice = v3764;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_high[0] = v3765;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_high[1] = v3766;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_high[2] = v3767;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_total[0] = v3768;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_total[1] = v3769;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_total[2] = v3770;
            state.m_heldNote[6].m_pitch.m_value.m_fraction.m_numerator = v3771;
            state.m_heldNote[6].m_pitch.m_value.m_fraction.m_denominator = v3772;
            state.m_heldNote[6].m_pitch.m_value.m_octave = v3773;
            state.m_heldNote[6].m_pitch.m_value.m_fractionOctaves = v3774;
            state.m_heldNote[6].m_octave = v3775;
            state.m_heldNote[6].m_sourceVoice = v3776;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_high[0] = v3777;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_high[1] = v3778;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_high[2] = v3779;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_total[0] = v3780;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_total[1] = v3781;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_total[2] = v3782;
            state.m_heldNote[7].m_pitch.m_value.m_fraction.m_numerator = v3783;
            state.m_heldNote[7].m_pitch.m_value.m_fraction.m_denominator = v3784;
            state.m_heldNote[7].m_pitch.m_value.m_octave = v3785;
            state.m_heldNote[7].m_pitch.m_value.m_fractionOctaves = v3786;
            state.m_heldNote[7].m_octave = v3787;
            state.m_heldNote[7].m_sourceVoice = v3788;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_high[0] = v3789;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_high[1] = v3790;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_high[2] = v3791;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_total[0] = v3792;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_total[1] = v3793;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_total[2] = v3794;
            state.m_heldNote[8].m_pitch.m_value.m_fraction.m_numerator = v3795;
            state.m_heldNote[8].m_pitch.m_value.m_fraction.m_denominator = v3796;
            state.m_heldNote[8].m_pitch.m_value.m_octave = v3797;
            state.m_heldNote[8].m_pitch.m_value.m_fractionOctaves = v3798;
            state.m_heldNote[8].m_octave = v3799;
            state.m_heldNote[8].m_sourceVoice = v3800;
            state.m_gateBounds[0].m_present = v3801;
            state.m_gateBounds[0].m_value.m_start = v3802;
            state.m_gateBounds[0].m_value.m_endExclusive = v3803;
            state.m_gateBounds[1].m_present = v3804;
            state.m_gateBounds[1].m_value.m_start = v3805;
            state.m_gateBounds[1].m_value.m_endExclusive = v3806;
            state.m_gateBounds[2].m_present = v3807;
            state.m_gateBounds[2].m_value.m_start = v3808;
            state.m_gateBounds[2].m_value.m_endExclusive = v3809;
            state.m_gateBounds[3].m_present = v3810;
            state.m_gateBounds[3].m_value.m_start = v3811;
            state.m_gateBounds[3].m_value.m_endExclusive = v3812;
            state.m_gateBounds[4].m_present = v3813;
            state.m_gateBounds[4].m_value.m_start = v3814;
            state.m_gateBounds[4].m_value.m_endExclusive = v3815;
            state.m_gateBounds[5].m_present = v3816;
            state.m_gateBounds[5].m_value.m_start = v3817;
            state.m_gateBounds[5].m_value.m_endExclusive = v3818;
            state.m_gateBounds[6].m_present = v3819;
            state.m_gateBounds[6].m_value.m_start = v3820;
            state.m_gateBounds[6].m_value.m_endExclusive = v3821;
            state.m_gateBounds[7].m_present = v3822;
            state.m_gateBounds[7].m_value.m_start = v3823;
            state.m_gateBounds[7].m_value.m_endExclusive = v3824;
            state.m_gateBounds[8].m_present = v3825;
            state.m_gateBounds[8].m_value.m_start = v3826;
            state.m_gateBounds[8].m_value.m_endExclusive = v3827;
            [[maybe_unused]] unsigned char loop_v3828;
            loop_v3828 = static_cast<unsigned char>(0ULL);
            for (std::size_t v3829 = 0; v3829 < 6; ++v3829)
            {
                const std::int64_t v3830 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v3829]);
                const std::int64_t v3831 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v3830);
                bool v3832;
                size_t v3833;
                if (input.m_change.m_time.m_rhythm[v3829].m_reset.m_present)
                {
                    v3832 = true;
                    v3833 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v3829].m_reset.m_value];
                }
                else
                {
                    v3832 = false;
                    v3833 = size_t{};
                }

                size_t v3840;
                if (v3832)
                {
                    const size_t v3834 = CodegenInteger::NatMod(v3833, input.m_change.m_time.m_period[v3829]);
                    const bool v3835 = (v3834 == 0);
                    bool v3836;
                    if (v3835)
                    {
                        v3836 = true;
                    }
                    else
                    {
                        v3836 = false;
                    }

                    const bool v3837 = (v3836 == true);
                    size_t v3839;
                    if (v3837)
                    {
                        const size_t v3838 = CodegenInteger::NatDiv(v3833, input.m_change.m_time.m_period[v3829]);
                        v3839 = v3838;
                    }
                    else
                    {
                        v3839 = 0;
                    }

                    v3840 = v3839;
                }
                else
                {
                    v3840 = 0;
                }

                const bool v3841 = (0 < v3840);
                std::int64_t v3844;
                if (v3841)
                {
                    const std::int64_t v3842 = static_cast<std::int64_t>(v3840);
                    const std::int64_t v3843 = CodegenInteger::EuclideanMod(v3831, v3842);
                    v3844 = v3843;
                }
                else
                {
                    v3844 = v3831;
                }

                const std::int64_t v3845 = CodegenInteger::FromIndex(input.m_change.m_time.m_rhythm[v3829].m_gates.m_size);
                const std::int64_t v3846 = CodegenInteger::EuclideanMod(v3844, v3845);
                const size_t v3847 = static_cast<size_t>(v3846);
                const bool v3848 = (((((input.m_change.m_time.m_rhythm[v3829].m_gates.m_gate) >> v3847) & 1u) != 0) == true);
                unsigned char v3851;
                if (v3848)
                {
                    const unsigned char v3849 = static_cast<unsigned char>((v3829 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v3829 : 0ULL) & 63ULL);
                    const unsigned char v3850 = (loop_v3828 | v3849);
                    v3851 = v3850;
                }
                else
                {
                    v3851 = loop_v3828;
                }

                loop_v3828 = v3851;
            }

            unsigned char v3852{};
            for (std::size_t v3853 = 0; v3853 < 3; ++v3853)
            {
                bool v3856;
                if (v1854)
                {
                    const size_t v3854 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v3855 = (v3854 + v3853);
                    v3856 = std::get<0>(v3618[v3855]);
                }
                else
                {
                    v3856 = false;
                }

                v3852 |= static_cast<unsigned char>(static_cast<unsigned long long>(v3856) << v3853);
            }

            unsigned char v3857{};
            for (std::size_t v3858 = 0; v3858 < 3; ++v3858)
            {
                v3857 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v3858);
            }

            bool v3861;
            if (v1854)
            {
                const size_t v3859 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                const size_t v3860 = (v3859 + 0);
                v3861 = std::get<0>(v3618[v3860]);
            }
            else
            {
                v3861 = false;
            }

            bool v3870;
            if (v3861)
            {
                v3870 = true;
            }
            else
            {
                bool v3864;
                if (v1854)
                {
                    const size_t v3862 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v3863 = (v3862 + 1);
                    v3864 = std::get<0>(v3618[v3863]);
                }
                else
                {
                    v3864 = false;
                }

                bool v3869;
                if (v3864)
                {
                    v3869 = true;
                }
                else
                {
                    bool v3867;
                    if (v1854)
                    {
                        const size_t v3865 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                        const size_t v3866 = (v3865 + 2);
                        v3867 = std::get<0>(v3618[v3866]);
                    }
                    else
                    {
                        v3867 = false;
                    }

                    bool v3868;
                    if (v3867)
                    {
                        v3868 = true;
                    }
                    else
                    {
                        v3868 = false;
                    }

                    v3869 = v3868;
                }

                v3870 = v3869;
            }

            const bool v3871 = (v3870 == true);
            double v3876;
            if (v3871)
            {
                const std::int64_t v3872 = CodegenInteger::FromIndex(v1790[0]);
                const double v3873 = static_cast<double>(v3872);
                const double v3874 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v3875 = (v3873 / v3874);
                v3876 = v3875;
            }
            else
            {
                v3876 = 1.0;
            }

            bool v3881;
            double v3882;
            if (std::get<0>(v1822[0]))
            {
                const double v3877 = static_cast<double>(std::get<0>(std::get<1>(v1822[0])));
                const double v3878 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v3879 = (v3877 / v3878);
                const double v3880 = (input.m_sample.m_modulatedPhase - v3879);
                v3881 = true;
                v3882 = v3880;
            }
            else
            {
                v3881 = false;
                v3882 = double{};
            }

            double v3883;
            if (v3881)
            {
                v3883 = v3882;
            }
            else
            {
                v3883 = 0.0;
            }

            unsigned char v3884{};
            for (std::size_t v3885 = 0; v3885 < 3; ++v3885)
            {
                bool v3888;
                if (v1854)
                {
                    const size_t v3886 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v3887 = (v3886 + v3885);
                    v3888 = std::get<0>(v3618[v3887]);
                }
                else
                {
                    v3888 = false;
                }

                v3884 |= static_cast<unsigned char>(static_cast<unsigned long long>(v3888) << v3885);
            }

            unsigned char v3889{};
            for (std::size_t v3890 = 0; v3890 < 3; ++v3890)
            {
                v3889 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v3890);
            }

            bool v3893;
            if (v1854)
            {
                const size_t v3891 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                const size_t v3892 = (v3891 + 0);
                v3893 = std::get<0>(v3618[v3892]);
            }
            else
            {
                v3893 = false;
            }

            bool v3902;
            if (v3893)
            {
                v3902 = true;
            }
            else
            {
                bool v3896;
                if (v1854)
                {
                    const size_t v3894 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v3895 = (v3894 + 1);
                    v3896 = std::get<0>(v3618[v3895]);
                }
                else
                {
                    v3896 = false;
                }

                bool v3901;
                if (v3896)
                {
                    v3901 = true;
                }
                else
                {
                    bool v3899;
                    if (v1854)
                    {
                        const size_t v3897 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                        const size_t v3898 = (v3897 + 2);
                        v3899 = std::get<0>(v3618[v3898]);
                    }
                    else
                    {
                        v3899 = false;
                    }

                    bool v3900;
                    if (v3899)
                    {
                        v3900 = true;
                    }
                    else
                    {
                        v3900 = false;
                    }

                    v3901 = v3900;
                }

                v3902 = v3901;
            }

            const bool v3903 = (v3902 == true);
            double v3908;
            if (v3903)
            {
                const std::int64_t v3904 = CodegenInteger::FromIndex(v1790[1]);
                const double v3905 = static_cast<double>(v3904);
                const double v3906 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v3907 = (v3905 / v3906);
                v3908 = v3907;
            }
            else
            {
                v3908 = 1.0;
            }

            bool v3913;
            double v3914;
            if (std::get<0>(v1822[1]))
            {
                const double v3909 = static_cast<double>(std::get<0>(std::get<1>(v1822[1])));
                const double v3910 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v3911 = (v3909 / v3910);
                const double v3912 = (input.m_sample.m_modulatedPhase - v3911);
                v3913 = true;
                v3914 = v3912;
            }
            else
            {
                v3913 = false;
                v3914 = double{};
            }

            double v3915;
            if (v3913)
            {
                v3915 = v3914;
            }
            else
            {
                v3915 = 0.0;
            }

            unsigned char v3916{};
            for (std::size_t v3917 = 0; v3917 < 3; ++v3917)
            {
                bool v3920;
                if (v1854)
                {
                    const size_t v3918 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v3919 = (v3918 + v3917);
                    v3920 = std::get<0>(v3618[v3919]);
                }
                else
                {
                    v3920 = false;
                }

                v3916 |= static_cast<unsigned char>(static_cast<unsigned long long>(v3920) << v3917);
            }

            unsigned char v3921{};
            for (std::size_t v3922 = 0; v3922 < 3; ++v3922)
            {
                v3921 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v3922);
            }

            bool v3925;
            if (v1854)
            {
                const size_t v3923 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                const size_t v3924 = (v3923 + 0);
                v3925 = std::get<0>(v3618[v3924]);
            }
            else
            {
                v3925 = false;
            }

            bool v3934;
            if (v3925)
            {
                v3934 = true;
            }
            else
            {
                bool v3928;
                if (v1854)
                {
                    const size_t v3926 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v3927 = (v3926 + 1);
                    v3928 = std::get<0>(v3618[v3927]);
                }
                else
                {
                    v3928 = false;
                }

                bool v3933;
                if (v3928)
                {
                    v3933 = true;
                }
                else
                {
                    bool v3931;
                    if (v1854)
                    {
                        const size_t v3929 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                        const size_t v3930 = (v3929 + 2);
                        v3931 = std::get<0>(v3618[v3930]);
                    }
                    else
                    {
                        v3931 = false;
                    }

                    bool v3932;
                    if (v3931)
                    {
                        v3932 = true;
                    }
                    else
                    {
                        v3932 = false;
                    }

                    v3933 = v3932;
                }

                v3934 = v3933;
            }

            const bool v3935 = (v3934 == true);
            double v3940;
            if (v3935)
            {
                const std::int64_t v3936 = CodegenInteger::FromIndex(v1790[2]);
                const double v3937 = static_cast<double>(v3936);
                const double v3938 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v3939 = (v3937 / v3938);
                v3940 = v3939;
            }
            else
            {
                v3940 = 1.0;
            }

            bool v3945;
            double v3946;
            if (std::get<0>(v1822[2]))
            {
                const double v3941 = static_cast<double>(std::get<0>(std::get<1>(v1822[2])));
                const double v3942 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v3943 = (v3941 / v3942);
                const double v3944 = (input.m_sample.m_modulatedPhase - v3943);
                v3945 = true;
                v3946 = v3944;
            }
            else
            {
                v3945 = false;
                v3946 = double{};
            }

            double v3947;
            if (v3945)
            {
                v3947 = v3946;
            }
            else
            {
                v3947 = 0.0;
            }

            unsigned short v3948{};
            for (std::size_t v3949 = 0; v3949 < 9; ++v3949)
            {
                v3948 |= static_cast<unsigned short>(static_cast<unsigned long long>(std::get<0>(v3618[v3949])) << v3949);
            }

            bool v3950;
            std::int64_t v3951;
            unsigned v3952;
            if (std::get<0>(v1822[0]))
            {
                v3950 = true;
                v3951 = std::get<0>(std::get<1>(v1822[0]));
                v3952 = std::get<1>(std::get<1>(v1822[0]));
            }
            else
            {
                v3950 = false;
                v3951 = std::int64_t{};
                v3952 = unsigned{};
            }

            bool v3953;
            std::int64_t v3954;
            unsigned v3955;
            if (std::get<0>(v1822[1]))
            {
                v3953 = true;
                v3954 = std::get<0>(std::get<1>(v1822[1]));
                v3955 = std::get<1>(std::get<1>(v1822[1]));
            }
            else
            {
                v3953 = false;
                v3954 = std::int64_t{};
                v3955 = unsigned{};
            }

            bool v3956;
            std::int64_t v3957;
            unsigned v3958;
            if (std::get<0>(v1822[2]))
            {
                v3956 = true;
                v3957 = std::get<0>(std::get<1>(v1822[2]));
                v3958 = std::get<1>(std::get<1>(v1822[2]));
            }
            else
            {
                v3956 = false;
                v3957 = std::int64_t{};
                v3958 = unsigned{};
            }

            bool v3968;
            unsigned char v3969;
            if (std::get<0>(v3619[0]))
            {
                unsigned char v3959{};
                for (std::size_t v3960 = 0; v3960 < 3; ++v3960)
                {
                    const size_t v3961 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v3962 = (v3961 + v3960);
                    bool v3963;
                    if (((((std::get<0>(std::get<1>(std::get<1>(v3619[0])))) >> v3962) & 1u) != 0))
                    {
                        v3963 = std::get<1>(std::get<1>(std::get<1>(v3619[0])));
                    }
                    else
                    {
                        v3963 = false;
                    }

                    bool v3967;
                    if (v3963)
                    {
                        const size_t v3964 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                        const size_t v3965 = (v3964 + v3960);
                        const bool v3966 = !((((std::get<2>(std::get<1>(std::get<1>(v3619[0])))) >> v3965) & 1u) != 0);
                        v3967 = v3966;
                    }
                    else
                    {
                        v3967 = false;
                    }

                    v3959 |= static_cast<unsigned char>(static_cast<unsigned long long>(v3967) << v3960);
                }

                v3968 = true;
                v3969 = v3959;
            }
            else
            {
                v3968 = false;
                v3969 = static_cast<unsigned char>(0);
            }

            bool v3979;
            unsigned char v3980;
            if (std::get<0>(v3619[1]))
            {
                unsigned char v3970{};
                for (std::size_t v3971 = 0; v3971 < 3; ++v3971)
                {
                    const size_t v3972 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v3973 = (v3972 + v3971);
                    bool v3974;
                    if (((((std::get<0>(std::get<1>(std::get<1>(v3619[1])))) >> v3973) & 1u) != 0))
                    {
                        v3974 = std::get<1>(std::get<1>(std::get<1>(v3619[1])));
                    }
                    else
                    {
                        v3974 = false;
                    }

                    bool v3978;
                    if (v3974)
                    {
                        const size_t v3975 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                        const size_t v3976 = (v3975 + v3971);
                        const bool v3977 = !((((std::get<2>(std::get<1>(std::get<1>(v3619[1])))) >> v3976) & 1u) != 0);
                        v3978 = v3977;
                    }
                    else
                    {
                        v3978 = false;
                    }

                    v3970 |= static_cast<unsigned char>(static_cast<unsigned long long>(v3978) << v3971);
                }

                v3979 = true;
                v3980 = v3970;
            }
            else
            {
                v3979 = false;
                v3980 = static_cast<unsigned char>(0);
            }

            bool v3990;
            unsigned char v3991;
            if (std::get<0>(v3619[2]))
            {
                unsigned char v3981{};
                for (std::size_t v3982 = 0; v3982 < 3; ++v3982)
                {
                    const size_t v3983 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v3984 = (v3983 + v3982);
                    bool v3985;
                    if (((((std::get<0>(std::get<1>(std::get<1>(v3619[2])))) >> v3984) & 1u) != 0))
                    {
                        v3985 = std::get<1>(std::get<1>(std::get<1>(v3619[2])));
                    }
                    else
                    {
                        v3985 = false;
                    }

                    bool v3989;
                    if (v3985)
                    {
                        const size_t v3986 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                        const size_t v3987 = (v3986 + v3982);
                        const bool v3988 = !((((std::get<2>(std::get<1>(std::get<1>(v3619[2])))) >> v3987) & 1u) != 0);
                        v3989 = v3988;
                    }
                    else
                    {
                        v3989 = false;
                    }

                    v3981 |= static_cast<unsigned char>(static_cast<unsigned long long>(v3989) << v3982);
                }

                v3990 = true;
                v3991 = v3981;
            }
            else
            {
                v3990 = false;
                v3991 = static_cast<unsigned char>(0);
            }

            unsigned char v3992{};
            for (std::size_t v3993 = 0; v3993 < 6; ++v3993)
            {
                std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v3994;
                std::get<0>(v3994[0])[0] = v1566;
                std::get<0>(v3994[0])[1] = v1567;
                std::get<0>(v3994[0])[2] = v1568;
                std::get<0>(v3994[0])[3] = v1569;
                std::get<0>(v3994[0])[4] = v1570;
                std::get<0>(v3994[0])[5] = v1571;
                std::get<1>(v3994[0]) = v1572;
                std::get<2>(v3994[0]) = v1573;
                std::get<0>(v3994[1])[0] = v1574;
                std::get<0>(v3994[1])[1] = v1575;
                std::get<0>(v3994[1])[2] = v1576;
                std::get<0>(v3994[1])[3] = v1577;
                std::get<0>(v3994[1])[4] = v1578;
                std::get<0>(v3994[1])[5] = v1579;
                std::get<1>(v3994[1]) = v1580;
                std::get<2>(v3994[1]) = v1581;
                std::get<0>(v3994[2])[0] = v1582;
                std::get<0>(v3994[2])[1] = v1583;
                std::get<0>(v3994[2])[2] = v1584;
                std::get<0>(v3994[2])[3] = v1585;
                std::get<0>(v3994[2])[4] = v1586;
                std::get<0>(v3994[2])[5] = v1587;
                std::get<1>(v3994[2]) = v1588;
                std::get<2>(v3994[2]) = v1589;
                std::get<0>(v3994[3])[0] = v1590;
                std::get<0>(v3994[3])[1] = v1591;
                std::get<0>(v3994[3])[2] = v1592;
                std::get<0>(v3994[3])[3] = v1593;
                std::get<0>(v3994[3])[4] = v1594;
                std::get<0>(v3994[3])[5] = v1595;
                std::get<1>(v3994[3]) = v1596;
                std::get<2>(v3994[3]) = v1597;
                std::get<0>(v3994[4])[0] = v1598;
                std::get<0>(v3994[4])[1] = v1599;
                std::get<0>(v3994[4])[2] = v1600;
                std::get<0>(v3994[4])[3] = v1601;
                std::get<0>(v3994[4])[4] = v1602;
                std::get<0>(v3994[4])[5] = v1603;
                std::get<1>(v3994[4]) = v1604;
                std::get<2>(v3994[4]) = v1605;
                std::get<0>(v3994[5])[0] = v1606;
                std::get<0>(v3994[5])[1] = v1607;
                std::get<0>(v3994[5])[2] = v1608;
                std::get<0>(v3994[5])[3] = v1609;
                std::get<0>(v3994[5])[4] = v1610;
                std::get<0>(v3994[5])[5] = v1611;
                std::get<1>(v3994[5]) = v1612;
                std::get<2>(v3994[5]) = v1613;
                const bool v3995 = (std::get<0>(v3994[v3993])[0] == 1u);
                bool v3996;
                if (v3995)
                {
                    v3996 = true;
                }
                else
                {
                    v3996 = false;
                }

                const bool v3997 = !v3996;
                bool v4023;
                if (v3997)
                {
                    v4023 = true;
                }
                else
                {
                    std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v3998;
                    std::get<0>(v3998[0])[0] = v1566;
                    std::get<0>(v3998[0])[1] = v1567;
                    std::get<0>(v3998[0])[2] = v1568;
                    std::get<0>(v3998[0])[3] = v1569;
                    std::get<0>(v3998[0])[4] = v1570;
                    std::get<0>(v3998[0])[5] = v1571;
                    std::get<1>(v3998[0]) = v1572;
                    std::get<2>(v3998[0]) = v1573;
                    std::get<0>(v3998[1])[0] = v1574;
                    std::get<0>(v3998[1])[1] = v1575;
                    std::get<0>(v3998[1])[2] = v1576;
                    std::get<0>(v3998[1])[3] = v1577;
                    std::get<0>(v3998[1])[4] = v1578;
                    std::get<0>(v3998[1])[5] = v1579;
                    std::get<1>(v3998[1]) = v1580;
                    std::get<2>(v3998[1]) = v1581;
                    std::get<0>(v3998[2])[0] = v1582;
                    std::get<0>(v3998[2])[1] = v1583;
                    std::get<0>(v3998[2])[2] = v1584;
                    std::get<0>(v3998[2])[3] = v1585;
                    std::get<0>(v3998[2])[4] = v1586;
                    std::get<0>(v3998[2])[5] = v1587;
                    std::get<1>(v3998[2]) = v1588;
                    std::get<2>(v3998[2]) = v1589;
                    std::get<0>(v3998[3])[0] = v1590;
                    std::get<0>(v3998[3])[1] = v1591;
                    std::get<0>(v3998[3])[2] = v1592;
                    std::get<0>(v3998[3])[3] = v1593;
                    std::get<0>(v3998[3])[4] = v1594;
                    std::get<0>(v3998[3])[5] = v1595;
                    std::get<1>(v3998[3]) = v1596;
                    std::get<2>(v3998[3]) = v1597;
                    std::get<0>(v3998[4])[0] = v1598;
                    std::get<0>(v3998[4])[1] = v1599;
                    std::get<0>(v3998[4])[2] = v1600;
                    std::get<0>(v3998[4])[3] = v1601;
                    std::get<0>(v3998[4])[4] = v1602;
                    std::get<0>(v3998[4])[5] = v1603;
                    std::get<1>(v3998[4]) = v1604;
                    std::get<2>(v3998[4]) = v1605;
                    std::get<0>(v3998[5])[0] = v1606;
                    std::get<0>(v3998[5])[1] = v1607;
                    std::get<0>(v3998[5])[2] = v1608;
                    std::get<0>(v3998[5])[3] = v1609;
                    std::get<0>(v3998[5])[4] = v1610;
                    std::get<0>(v3998[5])[5] = v1611;
                    std::get<1>(v3998[5]) = v1612;
                    std::get<2>(v3998[5]) = v1613;
                    const bool v3999 = (std::get<0>(v3998[v3993])[1] == 1u);
                    bool v4000;
                    if (v3999)
                    {
                        v4000 = true;
                    }
                    else
                    {
                        v4000 = false;
                    }

                    const bool v4001 = !v4000;
                    bool v4022;
                    if (v4001)
                    {
                        v4022 = true;
                    }
                    else
                    {
                        std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4002;
                        std::get<0>(v4002[0])[0] = v1566;
                        std::get<0>(v4002[0])[1] = v1567;
                        std::get<0>(v4002[0])[2] = v1568;
                        std::get<0>(v4002[0])[3] = v1569;
                        std::get<0>(v4002[0])[4] = v1570;
                        std::get<0>(v4002[0])[5] = v1571;
                        std::get<1>(v4002[0]) = v1572;
                        std::get<2>(v4002[0]) = v1573;
                        std::get<0>(v4002[1])[0] = v1574;
                        std::get<0>(v4002[1])[1] = v1575;
                        std::get<0>(v4002[1])[2] = v1576;
                        std::get<0>(v4002[1])[3] = v1577;
                        std::get<0>(v4002[1])[4] = v1578;
                        std::get<0>(v4002[1])[5] = v1579;
                        std::get<1>(v4002[1]) = v1580;
                        std::get<2>(v4002[1]) = v1581;
                        std::get<0>(v4002[2])[0] = v1582;
                        std::get<0>(v4002[2])[1] = v1583;
                        std::get<0>(v4002[2])[2] = v1584;
                        std::get<0>(v4002[2])[3] = v1585;
                        std::get<0>(v4002[2])[4] = v1586;
                        std::get<0>(v4002[2])[5] = v1587;
                        std::get<1>(v4002[2]) = v1588;
                        std::get<2>(v4002[2]) = v1589;
                        std::get<0>(v4002[3])[0] = v1590;
                        std::get<0>(v4002[3])[1] = v1591;
                        std::get<0>(v4002[3])[2] = v1592;
                        std::get<0>(v4002[3])[3] = v1593;
                        std::get<0>(v4002[3])[4] = v1594;
                        std::get<0>(v4002[3])[5] = v1595;
                        std::get<1>(v4002[3]) = v1596;
                        std::get<2>(v4002[3]) = v1597;
                        std::get<0>(v4002[4])[0] = v1598;
                        std::get<0>(v4002[4])[1] = v1599;
                        std::get<0>(v4002[4])[2] = v1600;
                        std::get<0>(v4002[4])[3] = v1601;
                        std::get<0>(v4002[4])[4] = v1602;
                        std::get<0>(v4002[4])[5] = v1603;
                        std::get<1>(v4002[4]) = v1604;
                        std::get<2>(v4002[4]) = v1605;
                        std::get<0>(v4002[5])[0] = v1606;
                        std::get<0>(v4002[5])[1] = v1607;
                        std::get<0>(v4002[5])[2] = v1608;
                        std::get<0>(v4002[5])[3] = v1609;
                        std::get<0>(v4002[5])[4] = v1610;
                        std::get<0>(v4002[5])[5] = v1611;
                        std::get<1>(v4002[5]) = v1612;
                        std::get<2>(v4002[5]) = v1613;
                        const bool v4003 = (std::get<0>(v4002[v3993])[2] == 1u);
                        bool v4004;
                        if (v4003)
                        {
                            v4004 = true;
                        }
                        else
                        {
                            v4004 = false;
                        }

                        const bool v4005 = !v4004;
                        bool v4021;
                        if (v4005)
                        {
                            v4021 = true;
                        }
                        else
                        {
                            std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4006;
                            std::get<0>(v4006[0])[0] = v1566;
                            std::get<0>(v4006[0])[1] = v1567;
                            std::get<0>(v4006[0])[2] = v1568;
                            std::get<0>(v4006[0])[3] = v1569;
                            std::get<0>(v4006[0])[4] = v1570;
                            std::get<0>(v4006[0])[5] = v1571;
                            std::get<1>(v4006[0]) = v1572;
                            std::get<2>(v4006[0]) = v1573;
                            std::get<0>(v4006[1])[0] = v1574;
                            std::get<0>(v4006[1])[1] = v1575;
                            std::get<0>(v4006[1])[2] = v1576;
                            std::get<0>(v4006[1])[3] = v1577;
                            std::get<0>(v4006[1])[4] = v1578;
                            std::get<0>(v4006[1])[5] = v1579;
                            std::get<1>(v4006[1]) = v1580;
                            std::get<2>(v4006[1]) = v1581;
                            std::get<0>(v4006[2])[0] = v1582;
                            std::get<0>(v4006[2])[1] = v1583;
                            std::get<0>(v4006[2])[2] = v1584;
                            std::get<0>(v4006[2])[3] = v1585;
                            std::get<0>(v4006[2])[4] = v1586;
                            std::get<0>(v4006[2])[5] = v1587;
                            std::get<1>(v4006[2]) = v1588;
                            std::get<2>(v4006[2]) = v1589;
                            std::get<0>(v4006[3])[0] = v1590;
                            std::get<0>(v4006[3])[1] = v1591;
                            std::get<0>(v4006[3])[2] = v1592;
                            std::get<0>(v4006[3])[3] = v1593;
                            std::get<0>(v4006[3])[4] = v1594;
                            std::get<0>(v4006[3])[5] = v1595;
                            std::get<1>(v4006[3]) = v1596;
                            std::get<2>(v4006[3]) = v1597;
                            std::get<0>(v4006[4])[0] = v1598;
                            std::get<0>(v4006[4])[1] = v1599;
                            std::get<0>(v4006[4])[2] = v1600;
                            std::get<0>(v4006[4])[3] = v1601;
                            std::get<0>(v4006[4])[4] = v1602;
                            std::get<0>(v4006[4])[5] = v1603;
                            std::get<1>(v4006[4]) = v1604;
                            std::get<2>(v4006[4]) = v1605;
                            std::get<0>(v4006[5])[0] = v1606;
                            std::get<0>(v4006[5])[1] = v1607;
                            std::get<0>(v4006[5])[2] = v1608;
                            std::get<0>(v4006[5])[3] = v1609;
                            std::get<0>(v4006[5])[4] = v1610;
                            std::get<0>(v4006[5])[5] = v1611;
                            std::get<1>(v4006[5]) = v1612;
                            std::get<2>(v4006[5]) = v1613;
                            const bool v4007 = (std::get<0>(v4006[v3993])[3] == 1u);
                            bool v4008;
                            if (v4007)
                            {
                                v4008 = true;
                            }
                            else
                            {
                                v4008 = false;
                            }

                            const bool v4009 = !v4008;
                            bool v4020;
                            if (v4009)
                            {
                                v4020 = true;
                            }
                            else
                            {
                                std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4010;
                                std::get<0>(v4010[0])[0] = v1566;
                                std::get<0>(v4010[0])[1] = v1567;
                                std::get<0>(v4010[0])[2] = v1568;
                                std::get<0>(v4010[0])[3] = v1569;
                                std::get<0>(v4010[0])[4] = v1570;
                                std::get<0>(v4010[0])[5] = v1571;
                                std::get<1>(v4010[0]) = v1572;
                                std::get<2>(v4010[0]) = v1573;
                                std::get<0>(v4010[1])[0] = v1574;
                                std::get<0>(v4010[1])[1] = v1575;
                                std::get<0>(v4010[1])[2] = v1576;
                                std::get<0>(v4010[1])[3] = v1577;
                                std::get<0>(v4010[1])[4] = v1578;
                                std::get<0>(v4010[1])[5] = v1579;
                                std::get<1>(v4010[1]) = v1580;
                                std::get<2>(v4010[1]) = v1581;
                                std::get<0>(v4010[2])[0] = v1582;
                                std::get<0>(v4010[2])[1] = v1583;
                                std::get<0>(v4010[2])[2] = v1584;
                                std::get<0>(v4010[2])[3] = v1585;
                                std::get<0>(v4010[2])[4] = v1586;
                                std::get<0>(v4010[2])[5] = v1587;
                                std::get<1>(v4010[2]) = v1588;
                                std::get<2>(v4010[2]) = v1589;
                                std::get<0>(v4010[3])[0] = v1590;
                                std::get<0>(v4010[3])[1] = v1591;
                                std::get<0>(v4010[3])[2] = v1592;
                                std::get<0>(v4010[3])[3] = v1593;
                                std::get<0>(v4010[3])[4] = v1594;
                                std::get<0>(v4010[3])[5] = v1595;
                                std::get<1>(v4010[3]) = v1596;
                                std::get<2>(v4010[3]) = v1597;
                                std::get<0>(v4010[4])[0] = v1598;
                                std::get<0>(v4010[4])[1] = v1599;
                                std::get<0>(v4010[4])[2] = v1600;
                                std::get<0>(v4010[4])[3] = v1601;
                                std::get<0>(v4010[4])[4] = v1602;
                                std::get<0>(v4010[4])[5] = v1603;
                                std::get<1>(v4010[4]) = v1604;
                                std::get<2>(v4010[4]) = v1605;
                                std::get<0>(v4010[5])[0] = v1606;
                                std::get<0>(v4010[5])[1] = v1607;
                                std::get<0>(v4010[5])[2] = v1608;
                                std::get<0>(v4010[5])[3] = v1609;
                                std::get<0>(v4010[5])[4] = v1610;
                                std::get<0>(v4010[5])[5] = v1611;
                                std::get<1>(v4010[5]) = v1612;
                                std::get<2>(v4010[5]) = v1613;
                                const bool v4011 = (std::get<0>(v4010[v3993])[4] == 1u);
                                bool v4012;
                                if (v4011)
                                {
                                    v4012 = true;
                                }
                                else
                                {
                                    v4012 = false;
                                }

                                const bool v4013 = !v4012;
                                bool v4019;
                                if (v4013)
                                {
                                    v4019 = true;
                                }
                                else
                                {
                                    std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4014;
                                    std::get<0>(v4014[0])[0] = v1566;
                                    std::get<0>(v4014[0])[1] = v1567;
                                    std::get<0>(v4014[0])[2] = v1568;
                                    std::get<0>(v4014[0])[3] = v1569;
                                    std::get<0>(v4014[0])[4] = v1570;
                                    std::get<0>(v4014[0])[5] = v1571;
                                    std::get<1>(v4014[0]) = v1572;
                                    std::get<2>(v4014[0]) = v1573;
                                    std::get<0>(v4014[1])[0] = v1574;
                                    std::get<0>(v4014[1])[1] = v1575;
                                    std::get<0>(v4014[1])[2] = v1576;
                                    std::get<0>(v4014[1])[3] = v1577;
                                    std::get<0>(v4014[1])[4] = v1578;
                                    std::get<0>(v4014[1])[5] = v1579;
                                    std::get<1>(v4014[1]) = v1580;
                                    std::get<2>(v4014[1]) = v1581;
                                    std::get<0>(v4014[2])[0] = v1582;
                                    std::get<0>(v4014[2])[1] = v1583;
                                    std::get<0>(v4014[2])[2] = v1584;
                                    std::get<0>(v4014[2])[3] = v1585;
                                    std::get<0>(v4014[2])[4] = v1586;
                                    std::get<0>(v4014[2])[5] = v1587;
                                    std::get<1>(v4014[2]) = v1588;
                                    std::get<2>(v4014[2]) = v1589;
                                    std::get<0>(v4014[3])[0] = v1590;
                                    std::get<0>(v4014[3])[1] = v1591;
                                    std::get<0>(v4014[3])[2] = v1592;
                                    std::get<0>(v4014[3])[3] = v1593;
                                    std::get<0>(v4014[3])[4] = v1594;
                                    std::get<0>(v4014[3])[5] = v1595;
                                    std::get<1>(v4014[3]) = v1596;
                                    std::get<2>(v4014[3]) = v1597;
                                    std::get<0>(v4014[4])[0] = v1598;
                                    std::get<0>(v4014[4])[1] = v1599;
                                    std::get<0>(v4014[4])[2] = v1600;
                                    std::get<0>(v4014[4])[3] = v1601;
                                    std::get<0>(v4014[4])[4] = v1602;
                                    std::get<0>(v4014[4])[5] = v1603;
                                    std::get<1>(v4014[4]) = v1604;
                                    std::get<2>(v4014[4]) = v1605;
                                    std::get<0>(v4014[5])[0] = v1606;
                                    std::get<0>(v4014[5])[1] = v1607;
                                    std::get<0>(v4014[5])[2] = v1608;
                                    std::get<0>(v4014[5])[3] = v1609;
                                    std::get<0>(v4014[5])[4] = v1610;
                                    std::get<0>(v4014[5])[5] = v1611;
                                    std::get<1>(v4014[5]) = v1612;
                                    std::get<2>(v4014[5]) = v1613;
                                    const bool v4015 = (std::get<0>(v4014[v3993])[5] == 1u);
                                    bool v4016;
                                    if (v4015)
                                    {
                                        v4016 = true;
                                    }
                                    else
                                    {
                                        v4016 = false;
                                    }

                                    const bool v4017 = !v4016;
                                    bool v4018;
                                    if (v4017)
                                    {
                                        v4018 = true;
                                    }
                                    else
                                    {
                                        v4018 = false;
                                    }

                                    v4019 = v4018;
                                }

                                v4020 = v4019;
                            }

                            v4021 = v4020;
                        }

                        v4022 = v4021;
                    }

                    v4023 = v4022;
                }

                const bool v4024 = (v4023 == true);
                bool v4038;
                bool v4040;
                if (v4024)
                {
                    std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4025;
                    std::get<0>(v4025[0])[0] = v1566;
                    std::get<0>(v4025[0])[1] = v1567;
                    std::get<0>(v4025[0])[2] = v1568;
                    std::get<0>(v4025[0])[3] = v1569;
                    std::get<0>(v4025[0])[4] = v1570;
                    std::get<0>(v4025[0])[5] = v1571;
                    std::get<1>(v4025[0]) = v1572;
                    std::get<2>(v4025[0]) = v1573;
                    std::get<0>(v4025[1])[0] = v1574;
                    std::get<0>(v4025[1])[1] = v1575;
                    std::get<0>(v4025[1])[2] = v1576;
                    std::get<0>(v4025[1])[3] = v1577;
                    std::get<0>(v4025[1])[4] = v1578;
                    std::get<0>(v4025[1])[5] = v1579;
                    std::get<1>(v4025[1]) = v1580;
                    std::get<2>(v4025[1]) = v1581;
                    std::get<0>(v4025[2])[0] = v1582;
                    std::get<0>(v4025[2])[1] = v1583;
                    std::get<0>(v4025[2])[2] = v1584;
                    std::get<0>(v4025[2])[3] = v1585;
                    std::get<0>(v4025[2])[4] = v1586;
                    std::get<0>(v4025[2])[5] = v1587;
                    std::get<1>(v4025[2]) = v1588;
                    std::get<2>(v4025[2]) = v1589;
                    std::get<0>(v4025[3])[0] = v1590;
                    std::get<0>(v4025[3])[1] = v1591;
                    std::get<0>(v4025[3])[2] = v1592;
                    std::get<0>(v4025[3])[3] = v1593;
                    std::get<0>(v4025[3])[4] = v1594;
                    std::get<0>(v4025[3])[5] = v1595;
                    std::get<1>(v4025[3]) = v1596;
                    std::get<2>(v4025[3]) = v1597;
                    std::get<0>(v4025[4])[0] = v1598;
                    std::get<0>(v4025[4])[1] = v1599;
                    std::get<0>(v4025[4])[2] = v1600;
                    std::get<0>(v4025[4])[3] = v1601;
                    std::get<0>(v4025[4])[4] = v1602;
                    std::get<0>(v4025[4])[5] = v1603;
                    std::get<1>(v4025[4]) = v1604;
                    std::get<2>(v4025[4]) = v1605;
                    std::get<0>(v4025[5])[0] = v1606;
                    std::get<0>(v4025[5])[1] = v1607;
                    std::get<0>(v4025[5])[2] = v1608;
                    std::get<0>(v4025[5])[3] = v1609;
                    std::get<0>(v4025[5])[4] = v1610;
                    std::get<0>(v4025[5])[5] = v1611;
                    std::get<1>(v4025[5]) = v1612;
                    std::get<2>(v4025[5]) = v1613;
                    std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4026;
                    std::get<0>(v4026[0])[0] = v1566;
                    std::get<0>(v4026[0])[1] = v1567;
                    std::get<0>(v4026[0])[2] = v1568;
                    std::get<0>(v4026[0])[3] = v1569;
                    std::get<0>(v4026[0])[4] = v1570;
                    std::get<0>(v4026[0])[5] = v1571;
                    std::get<1>(v4026[0]) = v1572;
                    std::get<2>(v4026[0]) = v1573;
                    std::get<0>(v4026[1])[0] = v1574;
                    std::get<0>(v4026[1])[1] = v1575;
                    std::get<0>(v4026[1])[2] = v1576;
                    std::get<0>(v4026[1])[3] = v1577;
                    std::get<0>(v4026[1])[4] = v1578;
                    std::get<0>(v4026[1])[5] = v1579;
                    std::get<1>(v4026[1]) = v1580;
                    std::get<2>(v4026[1]) = v1581;
                    std::get<0>(v4026[2])[0] = v1582;
                    std::get<0>(v4026[2])[1] = v1583;
                    std::get<0>(v4026[2])[2] = v1584;
                    std::get<0>(v4026[2])[3] = v1585;
                    std::get<0>(v4026[2])[4] = v1586;
                    std::get<0>(v4026[2])[5] = v1587;
                    std::get<1>(v4026[2]) = v1588;
                    std::get<2>(v4026[2]) = v1589;
                    std::get<0>(v4026[3])[0] = v1590;
                    std::get<0>(v4026[3])[1] = v1591;
                    std::get<0>(v4026[3])[2] = v1592;
                    std::get<0>(v4026[3])[3] = v1593;
                    std::get<0>(v4026[3])[4] = v1594;
                    std::get<0>(v4026[3])[5] = v1595;
                    std::get<1>(v4026[3]) = v1596;
                    std::get<2>(v4026[3]) = v1597;
                    std::get<0>(v4026[4])[0] = v1598;
                    std::get<0>(v4026[4])[1] = v1599;
                    std::get<0>(v4026[4])[2] = v1600;
                    std::get<0>(v4026[4])[3] = v1601;
                    std::get<0>(v4026[4])[4] = v1602;
                    std::get<0>(v4026[4])[5] = v1603;
                    std::get<1>(v4026[4]) = v1604;
                    std::get<2>(v4026[4]) = v1605;
                    std::get<0>(v4026[5])[0] = v1606;
                    std::get<0>(v4026[5])[1] = v1607;
                    std::get<0>(v4026[5])[2] = v1608;
                    std::get<0>(v4026[5])[3] = v1609;
                    std::get<0>(v4026[5])[4] = v1610;
                    std::get<0>(v4026[5])[5] = v1611;
                    std::get<1>(v4026[5]) = v1612;
                    std::get<2>(v4026[5]) = v1613;
                    [[maybe_unused]] size_t loop_v4027;
                    loop_v4027 = 0;
                    for (std::size_t v4028 = 0; v4028 < 6; ++v4028)
                    {
                        std::array<std::tuple<std::array<unsigned, 6>, unsigned char, size_t>, 6> v4029;
                        std::get<0>(v4029[0])[0] = v1566;
                        std::get<0>(v4029[0])[1] = v1567;
                        std::get<0>(v4029[0])[2] = v1568;
                        std::get<0>(v4029[0])[3] = v1569;
                        std::get<0>(v4029[0])[4] = v1570;
                        std::get<0>(v4029[0])[5] = v1571;
                        std::get<1>(v4029[0]) = v1572;
                        std::get<2>(v4029[0]) = v1573;
                        std::get<0>(v4029[1])[0] = v1574;
                        std::get<0>(v4029[1])[1] = v1575;
                        std::get<0>(v4029[1])[2] = v1576;
                        std::get<0>(v4029[1])[3] = v1577;
                        std::get<0>(v4029[1])[4] = v1578;
                        std::get<0>(v4029[1])[5] = v1579;
                        std::get<1>(v4029[1]) = v1580;
                        std::get<2>(v4029[1]) = v1581;
                        std::get<0>(v4029[2])[0] = v1582;
                        std::get<0>(v4029[2])[1] = v1583;
                        std::get<0>(v4029[2])[2] = v1584;
                        std::get<0>(v4029[2])[3] = v1585;
                        std::get<0>(v4029[2])[4] = v1586;
                        std::get<0>(v4029[2])[5] = v1587;
                        std::get<1>(v4029[2]) = v1588;
                        std::get<2>(v4029[2]) = v1589;
                        std::get<0>(v4029[3])[0] = v1590;
                        std::get<0>(v4029[3])[1] = v1591;
                        std::get<0>(v4029[3])[2] = v1592;
                        std::get<0>(v4029[3])[3] = v1593;
                        std::get<0>(v4029[3])[4] = v1594;
                        std::get<0>(v4029[3])[5] = v1595;
                        std::get<1>(v4029[3]) = v1596;
                        std::get<2>(v4029[3]) = v1597;
                        std::get<0>(v4029[4])[0] = v1598;
                        std::get<0>(v4029[4])[1] = v1599;
                        std::get<0>(v4029[4])[2] = v1600;
                        std::get<0>(v4029[4])[3] = v1601;
                        std::get<0>(v4029[4])[4] = v1602;
                        std::get<0>(v4029[4])[5] = v1603;
                        std::get<1>(v4029[4]) = v1604;
                        std::get<2>(v4029[4]) = v1605;
                        std::get<0>(v4029[5])[0] = v1606;
                        std::get<0>(v4029[5])[1] = v1607;
                        std::get<0>(v4029[5])[2] = v1608;
                        std::get<0>(v4029[5])[3] = v1609;
                        std::get<0>(v4029[5])[4] = v1610;
                        std::get<0>(v4029[5])[5] = v1611;
                        std::get<1>(v4029[5]) = v1612;
                        std::get<2>(v4029[5]) = v1613;
                        bool v4034;
                        if (std::get<0>(v4029[v3993])[v4028] == 0u)
                        {
                            const bool v4030 = (((static_cast<unsigned long long>(loop_v3828) >> v4028) & 1u) != 0);
                            const bool v4031 = !v4030;
                            v4034 = v4031;
                        }
                        else
                        {
                            bool v4033;
                            if (std::get<0>(v4029[v3993])[v4028] == 1u)
                            {
                                v4033 = false;
                            }
                            else
                            {
                                const bool v4032 = (((static_cast<unsigned long long>(loop_v3828) >> v4028) & 1u) != 0);
                                v4033 = v4032;
                            }

                            v4034 = v4033;
                        }

                        const bool v4035 = (v4034 == true);
                        size_t v4037;
                        if (v4035)
                        {
                            const size_t v4036 = CodegenInteger::Add<size_t>(loop_v4027, 1);
                            v4037 = v4036;
                        }
                        else
                        {
                            v4037 = loop_v4027;
                        }

                        loop_v4027 = v4037;
                    }

                    v4038 = true;
                    v4040 = ((((std::get<1>(v4026[v3993])) >> loop_v4027) & 1u) != 0);
                }
                else
                {
                    v4038 = false;
                    v4040 = bool{};
                }

                bool v4041;
                if (v4038)
                {
                    v4041 = v4040;
                }
                else
                {
                    v4041 = false;
                }

                v3992 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4041) << v3993);
            }

            std::array<bool, 9> v4266;
            for (std::size_t v4267 = 0; v4267 < 9; ++v4267)
            {
                bool v4276;
                if (input.m_sample.m_clockRunning)
                {
                    const bool v4268 = state.m_gateBounds[v4267].m_present;
                    const double v4269 = state.m_gateBounds[v4267].m_value.m_start;
                    const double v4270 = state.m_gateBounds[v4267].m_value.m_endExclusive;
                    bool v4275;
                    if (v4268)
                    {
                        const bool v4271 = (v4269 <= input.m_sample.m_modulatedPhase);
                        bool v4274;
                        if (v4271)
                        {
                            const bool v4272 = (input.m_sample.m_modulatedPhase < v4270);
                            bool v4273;
                            if (v4272)
                            {
                                v4273 = true;
                            }
                            else
                            {
                                v4273 = false;
                            }

                            v4274 = v4273;
                        }
                        else
                        {
                            v4274 = false;
                        }

                        v4275 = v4274;
                    }
                    else
                    {
                        v4275 = false;
                    }

                    v4276 = v4275;
                }
                else
                {
                    v4276 = false;
                }

                v4266[v4267] = v4276;
            }

            unsigned short v4277{};
            for (std::size_t v4278 = 0; v4278 < 9; ++v4278)
            {
                v4277 |= static_cast<unsigned short>(static_cast<unsigned long long>(v4266[v4278]) << v4278);
            }

            unsigned char v4279{};
            for (std::size_t v4280 = 0; v4280 < 3; ++v4280)
            {
                bool v4289;
                if (((((v3857) >> v4280) & 1u) != 0))
                {
                    v4289 = true;
                }
                else
                {
                    const size_t v4281 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v4282 = (v4281 + v4280);
                    const bool v4283 = !input.m_sample.m_clockRunning;
                    bool v4288;
                    if (v4283)
                    {
                        v4288 = true;
                    }
                    else
                    {
                        const bool v4284 = !v4266[v4282];
                        bool v4287;
                        if (v4284)
                        {
                            const bool v4285 = !input.m_sample.m_transportRunning;
                            bool v4286;
                            if (v4285)
                            {
                                v4286 = true;
                            }
                            else
                            {
                                v4286 = ((((input.m_settings.m_routing.m_muted) >> v4282) & 1u) != 0);
                            }

                            v4287 = v4286;
                        }
                        else
                        {
                            v4287 = false;
                        }

                        v4288 = v4287;
                    }

                    v4289 = v4288;
                }

                v4279 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4289) << v4280);
            }

            unsigned char v4290{};
            for (std::size_t v4291 = 0; v4291 < 3; ++v4291)
            {
                bool v4300;
                if (((((v3889) >> v4291) & 1u) != 0))
                {
                    v4300 = true;
                }
                else
                {
                    const size_t v4292 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4293 = (v4292 + v4291);
                    const bool v4294 = !input.m_sample.m_clockRunning;
                    bool v4299;
                    if (v4294)
                    {
                        v4299 = true;
                    }
                    else
                    {
                        const bool v4295 = !v4266[v4293];
                        bool v4298;
                        if (v4295)
                        {
                            const bool v4296 = !input.m_sample.m_transportRunning;
                            bool v4297;
                            if (v4296)
                            {
                                v4297 = true;
                            }
                            else
                            {
                                v4297 = ((((input.m_settings.m_routing.m_muted) >> v4293) & 1u) != 0);
                            }

                            v4298 = v4297;
                        }
                        else
                        {
                            v4298 = false;
                        }

                        v4299 = v4298;
                    }

                    v4300 = v4299;
                }

                v4290 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4300) << v4291);
            }

            unsigned char v4301{};
            for (std::size_t v4302 = 0; v4302 < 3; ++v4302)
            {
                bool v4311;
                if (((((v3921) >> v4302) & 1u) != 0))
                {
                    v4311 = true;
                }
                else
                {
                    const size_t v4303 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4304 = (v4303 + v4302);
                    const bool v4305 = !input.m_sample.m_clockRunning;
                    bool v4310;
                    if (v4305)
                    {
                        v4310 = true;
                    }
                    else
                    {
                        const bool v4306 = !v4266[v4304];
                        bool v4309;
                        if (v4306)
                        {
                            const bool v4307 = !input.m_sample.m_transportRunning;
                            bool v4308;
                            if (v4307)
                            {
                                v4308 = true;
                            }
                            else
                            {
                                v4308 = ((((input.m_settings.m_routing.m_muted) >> v4304) & 1u) != 0);
                            }

                            v4309 = v4308;
                        }
                        else
                        {
                            v4309 = false;
                        }

                        v4310 = v4309;
                    }

                    v4311 = v4310;
                }

                v4301 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4311) << v4302);
            }

            v4594 = true;
            v4595 = v3852;
            v4596 = v3857;
            v4597 = v3876;
            v4598 = std::get<0>(v1822[0]);
            v4599 = v3883;
            v4600 = v3884;
            v4601 = v3889;
            v4602 = v3908;
            v4603 = std::get<0>(v1822[1]);
            v4604 = v3915;
            v4605 = v3916;
            v4606 = v3921;
            v4607 = v3940;
            v4608 = std::get<0>(v1822[2]);
            v4609 = v3947;
            v4610 = v3948;
            v4611 = v3950;
            v4612 = v3951;
            v4613 = v3952;
            v4614 = v3953;
            v4615 = v3954;
            v4616 = v3955;
            v4617 = v3956;
            v4618 = v3957;
            v4619 = v3958;
            v4620 = v3968;
            v4621 = v3969;
            v4622 = v3979;
            v4623 = v3980;
            v4624 = v3990;
            v4625 = v3991;
            v4626 = v3992;
            v4627 = input.m_change.m_rebased;
            v4628 = v4277;
            v4629 = v3852;
            v4630 = v4279;
            v4631 = v3876;
            v4632 = std::get<0>(v1822[0]);
            v4633 = v3883;
            v4634 = v3884;
            v4635 = v4290;
            v4636 = v3908;
            v4637 = std::get<0>(v1822[1]);
            v4638 = v3915;
            v4639 = v3916;
            v4640 = v4301;
            v4641 = v3940;
            v4642 = std::get<0>(v1822[2]);
            v4643 = v3947;
        }
        else
        {
            std::array<bool, 9> v4536;
            for (std::size_t v4537 = 0; v4537 < 9; ++v4537)
            {
                bool v4546;
                if (input.m_sample.m_clockRunning)
                {
                    const bool v4538 = state.m_gateBounds[v4537].m_present;
                    const double v4539 = state.m_gateBounds[v4537].m_value.m_start;
                    const double v4540 = state.m_gateBounds[v4537].m_value.m_endExclusive;
                    bool v4545;
                    if (v4538)
                    {
                        const bool v4541 = (v4539 <= input.m_sample.m_modulatedPhase);
                        bool v4544;
                        if (v4541)
                        {
                            const bool v4542 = (input.m_sample.m_modulatedPhase < v4540);
                            bool v4543;
                            if (v4542)
                            {
                                v4543 = true;
                            }
                            else
                            {
                                v4543 = false;
                            }

                            v4544 = v4543;
                        }
                        else
                        {
                            v4544 = false;
                        }

                        v4545 = v4544;
                    }
                    else
                    {
                        v4545 = false;
                    }

                    v4546 = v4545;
                }
                else
                {
                    v4546 = false;
                }

                v4536[v4537] = v4546;
            }

            unsigned short v4547{};
            for (std::size_t v4548 = 0; v4548 < 9; ++v4548)
            {
                v4547 |= static_cast<unsigned short>(static_cast<unsigned long long>(v4536[v4548]) << v4548);
            }

            unsigned char v4549{};
            for (std::size_t v4550 = 0; v4550 < 3; ++v4550)
            {
                v4549 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4550);
            }

            unsigned char v4551{};
            for (std::size_t v4552 = 0; v4552 < 3; ++v4552)
            {
                v4551 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4552);
            }

            unsigned char v4553{};
            for (std::size_t v4554 = 0; v4554 < 3; ++v4554)
            {
                bool v4563;
                if (((((v4551) >> v4554) & 1u) != 0))
                {
                    v4563 = true;
                }
                else
                {
                    const size_t v4555 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v4556 = (v4555 + v4554);
                    const bool v4557 = !input.m_sample.m_clockRunning;
                    bool v4562;
                    if (v4557)
                    {
                        v4562 = true;
                    }
                    else
                    {
                        const bool v4558 = !v4536[v4556];
                        bool v4561;
                        if (v4558)
                        {
                            const bool v4559 = !input.m_sample.m_transportRunning;
                            bool v4560;
                            if (v4559)
                            {
                                v4560 = true;
                            }
                            else
                            {
                                v4560 = ((((input.m_settings.m_routing.m_muted) >> v4556) & 1u) != 0);
                            }

                            v4561 = v4560;
                        }
                        else
                        {
                            v4561 = false;
                        }

                        v4562 = v4561;
                    }

                    v4563 = v4562;
                }

                v4553 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4563) << v4554);
            }

            unsigned char v4564{};
            for (std::size_t v4565 = 0; v4565 < 3; ++v4565)
            {
                v4564 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4565);
            }

            unsigned char v4566{};
            for (std::size_t v4567 = 0; v4567 < 3; ++v4567)
            {
                v4566 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4567);
            }

            unsigned char v4568{};
            for (std::size_t v4569 = 0; v4569 < 3; ++v4569)
            {
                bool v4578;
                if (((((v4566) >> v4569) & 1u) != 0))
                {
                    v4578 = true;
                }
                else
                {
                    const size_t v4570 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4571 = (v4570 + v4569);
                    const bool v4572 = !input.m_sample.m_clockRunning;
                    bool v4577;
                    if (v4572)
                    {
                        v4577 = true;
                    }
                    else
                    {
                        const bool v4573 = !v4536[v4571];
                        bool v4576;
                        if (v4573)
                        {
                            const bool v4574 = !input.m_sample.m_transportRunning;
                            bool v4575;
                            if (v4574)
                            {
                                v4575 = true;
                            }
                            else
                            {
                                v4575 = ((((input.m_settings.m_routing.m_muted) >> v4571) & 1u) != 0);
                            }

                            v4576 = v4575;
                        }
                        else
                        {
                            v4576 = false;
                        }

                        v4577 = v4576;
                    }

                    v4578 = v4577;
                }

                v4568 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4578) << v4569);
            }

            unsigned char v4579{};
            for (std::size_t v4580 = 0; v4580 < 3; ++v4580)
            {
                v4579 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4580);
            }

            unsigned char v4581{};
            for (std::size_t v4582 = 0; v4582 < 3; ++v4582)
            {
                v4581 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4582);
            }

            unsigned char v4583{};
            for (std::size_t v4584 = 0; v4584 < 3; ++v4584)
            {
                bool v4593;
                if (((((v4581) >> v4584) & 1u) != 0))
                {
                    v4593 = true;
                }
                else
                {
                    const size_t v4585 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4586 = (v4585 + v4584);
                    const bool v4587 = !input.m_sample.m_clockRunning;
                    bool v4592;
                    if (v4587)
                    {
                        v4592 = true;
                    }
                    else
                    {
                        const bool v4588 = !v4536[v4586];
                        bool v4591;
                        if (v4588)
                        {
                            const bool v4589 = !input.m_sample.m_transportRunning;
                            bool v4590;
                            if (v4589)
                            {
                                v4590 = true;
                            }
                            else
                            {
                                v4590 = ((((input.m_settings.m_routing.m_muted) >> v4586) & 1u) != 0);
                            }

                            v4591 = v4590;
                        }
                        else
                        {
                            v4591 = false;
                        }

                        v4592 = v4591;
                    }

                    v4593 = v4592;
                }

                v4583 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4593) << v4584);
            }

            v4594 = false;
            v4595 = static_cast<unsigned char>(0);
            v4596 = static_cast<unsigned char>(0);
            v4597 = double{};
            v4598 = bool{};
            v4599 = double{};
            v4600 = static_cast<unsigned char>(0);
            v4601 = static_cast<unsigned char>(0);
            v4602 = double{};
            v4603 = bool{};
            v4604 = double{};
            v4605 = static_cast<unsigned char>(0);
            v4606 = static_cast<unsigned char>(0);
            v4607 = double{};
            v4608 = bool{};
            v4609 = double{};
            v4610 = static_cast<unsigned short>(0);
            v4611 = false;
            v4612 = std::int64_t{};
            v4613 = unsigned{};
            v4614 = false;
            v4615 = std::int64_t{};
            v4616 = unsigned{};
            v4617 = false;
            v4618 = std::int64_t{};
            v4619 = unsigned{};
            v4620 = false;
            v4621 = static_cast<unsigned char>(0);
            v4622 = false;
            v4623 = static_cast<unsigned char>(0);
            v4624 = false;
            v4625 = static_cast<unsigned char>(0);
            v4626 = static_cast<unsigned char>(0);
            v4627 = bool{};
            v4628 = v4547;
            v4629 = v4549;
            v4630 = v4553;
            v4631 = 1.0;
            v4632 = false;
            v4633 = 0.0;
            v4634 = v4564;
            v4635 = v4568;
            v4636 = 1.0;
            v4637 = false;
            v4638 = 0.0;
            v4639 = v4579;
            v4640 = v4583;
            v4641 = 1.0;
            v4642 = false;
            v4643 = 0.0;
        }

        Output output;
        output.m_change.m_present = v4594;
        output.m_change.m_value.m_events[0].m_trigger = v4595;
        output.m_change.m_value.m_events[0].m_release = v4596;
        output.m_change.m_value.m_events[0].m_holdFactor = v4597;
        output.m_change.m_value.m_events[0].m_voiceCellCrossed = v4598;
        output.m_change.m_value.m_events[0].m_subsampleTrigger = v4599;
        output.m_change.m_value.m_events[1].m_trigger = v4600;
        output.m_change.m_value.m_events[1].m_release = v4601;
        output.m_change.m_value.m_events[1].m_holdFactor = v4602;
        output.m_change.m_value.m_events[1].m_voiceCellCrossed = v4603;
        output.m_change.m_value.m_events[1].m_subsampleTrigger = v4604;
        output.m_change.m_value.m_events[2].m_trigger = v4605;
        output.m_change.m_value.m_events[2].m_release = v4606;
        output.m_change.m_value.m_events[2].m_holdFactor = v4607;
        output.m_change.m_value.m_events[2].m_voiceCellCrossed = v4608;
        output.m_change.m_value.m_events[2].m_subsampleTrigger = v4609;
        output.m_change.m_value.m_noteStarted = v4610;
        output.m_change.m_value.m_crossings[0].m_present = v4611;
        output.m_change.m_value.m_crossings[0].m_value.m_tick = v4612;
        output.m_change.m_value.m_crossings[0].m_value.m_direction = v4613;
        output.m_change.m_value.m_crossings[1].m_present = v4614;
        output.m_change.m_value.m_crossings[1].m_value.m_tick = v4615;
        output.m_change.m_value.m_crossings[1].m_value.m_direction = v4616;
        output.m_change.m_value.m_crossings[2].m_present = v4617;
        output.m_change.m_value.m_crossings[2].m_value.m_tick = v4618;
        output.m_change.m_value.m_crossings[2].m_value.m_direction = v4619;
        output.m_change.m_value.m_enteredCellTrigger[0].m_present = v4620;
        output.m_change.m_value.m_enteredCellTrigger[0].m_value = v4621;
        output.m_change.m_value.m_enteredCellTrigger[1].m_present = v4622;
        output.m_change.m_value.m_enteredCellTrigger[1].m_value = v4623;
        output.m_change.m_value.m_enteredCellTrigger[2].m_present = v4624;
        output.m_change.m_value.m_enteredCellTrigger[2].m_value = v4625;
        output.m_change.m_value.m_rowGates = v4626;
        output.m_change.m_value.m_rebased = v4627;
        output.m_controls.m_gate = v4628;
        output.m_controls.m_ahd[0].m_events.m_trigger = v4629;
        output.m_controls.m_ahd[0].m_events.m_release = v4630;
        output.m_controls.m_ahd[0].m_events.m_holdFactor = v4631;
        output.m_controls.m_ahd[0].m_events.m_voiceCellCrossed = v4632;
        output.m_controls.m_ahd[0].m_events.m_subsampleTrigger = v4633;
        output.m_controls.m_ahd[0].m_deltas.m_deltaPhase = input.m_sample.m_deltas.m_deltaPhase;
        output.m_controls.m_ahd[0].m_deltas.m_releaseDelta = input.m_sample.m_deltas.m_releaseDelta;
        output.m_controls.m_ahd[1].m_events.m_trigger = v4634;
        output.m_controls.m_ahd[1].m_events.m_release = v4635;
        output.m_controls.m_ahd[1].m_events.m_holdFactor = v4636;
        output.m_controls.m_ahd[1].m_events.m_voiceCellCrossed = v4637;
        output.m_controls.m_ahd[1].m_events.m_subsampleTrigger = v4638;
        output.m_controls.m_ahd[1].m_deltas.m_deltaPhase = input.m_sample.m_deltas.m_deltaPhase;
        output.m_controls.m_ahd[1].m_deltas.m_releaseDelta = input.m_sample.m_deltas.m_releaseDelta;
        output.m_controls.m_ahd[2].m_events.m_trigger = v4639;
        output.m_controls.m_ahd[2].m_events.m_release = v4640;
        output.m_controls.m_ahd[2].m_events.m_holdFactor = v4641;
        output.m_controls.m_ahd[2].m_events.m_voiceCellCrossed = v4642;
        output.m_controls.m_ahd[2].m_events.m_subsampleTrigger = v4643;
        output.m_controls.m_ahd[2].m_deltas.m_deltaPhase = input.m_sample.m_deltas.m_deltaPhase;
        output.m_controls.m_ahd[2].m_deltas.m_releaseDelta = input.m_sample.m_deltas.m_releaseDelta;
        return output;
    }

};
