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
        bool v4591;
        unsigned char v4592;
        unsigned char v4593;
        double v4594;
        bool v4595;
        double v4596;
        unsigned char v4597;
        unsigned char v4598;
        double v4599;
        bool v4600;
        double v4601;
        unsigned char v4602;
        unsigned char v4603;
        double v4604;
        bool v4605;
        double v4606;
        unsigned short v4607;
        bool v4608;
        std::int64_t v4609;
        unsigned v4610;
        bool v4611;
        std::int64_t v4612;
        unsigned v4613;
        bool v4614;
        std::int64_t v4615;
        unsigned v4616;
        bool v4617;
        unsigned char v4618;
        bool v4619;
        unsigned char v4620;
        bool v4621;
        unsigned char v4622;
        bool v4623;
        unsigned short v4624;
        unsigned char v4625;
        unsigned char v4626;
        double v4627;
        bool v4628;
        double v4629;
        unsigned char v4630;
        unsigned char v4631;
        double v4632;
        bool v4633;
        double v4634;
        unsigned char v4635;
        unsigned char v4636;
        double v4637;
        bool v4638;
        double v4639;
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

            std::array<size_t, 3> v1835;
            for (std::size_t v1836 = 0; v1836 < 3; ++v1836)
            {
                [[maybe_unused]] size_t loop_v1837;
                loop_v1837 = input.m_change.m_time.m_period[5];
                for (std::size_t v1838 = 0; v1838 < 6; ++v1838)
                {
                    const size_t v1839 = (static_cast<size_t>(3) * static_cast<size_t>(v1836));
                    const size_t v1840 = (static_cast<size_t>(v1839) + static_cast<size_t>(0));
                    const unsigned char v1841 = state.m_logic.m_snd.m_chooser[v1840].m_lens;
                    const bool v1844 = (((static_cast<unsigned long long>(v1841) >> v1838) & 1u) != 0);
                    bool v1859;
                    if (v1844)
                    {
                        v1859 = true;
                    }
                    else
                    {
                        const size_t v1845 = (static_cast<size_t>(3) * static_cast<size_t>(v1836));
                        const size_t v1846 = (static_cast<size_t>(v1845) + static_cast<size_t>(1));
                        const unsigned char v1847 = state.m_logic.m_snd.m_chooser[v1846].m_lens;
                        const bool v1850 = (((static_cast<unsigned long long>(v1847) >> v1838) & 1u) != 0);
                        bool v1858;
                        if (v1850)
                        {
                            v1858 = true;
                        }
                        else
                        {
                            const size_t v1851 = (static_cast<size_t>(3) * static_cast<size_t>(v1836));
                            const size_t v1852 = (static_cast<size_t>(v1851) + static_cast<size_t>(2));
                            const unsigned char v1853 = state.m_logic.m_snd.m_chooser[v1852].m_lens;
                            const bool v1856 = (((static_cast<unsigned long long>(v1853) >> v1838) & 1u) != 0);
                            bool v1857;
                            if (v1856)
                            {
                                v1857 = true;
                            }
                            else
                            {
                                v1857 = false;
                            }

                            v1858 = v1857;
                        }

                        v1859 = v1858;
                    }

                    bool v1862;
                    if (input.m_settings.m_arp.m_clock[v1836].m_present)
                    {
                        const bool v1860 = (input.m_settings.m_arp.m_clock[v1836].m_value == v1838);
                        bool v1861;
                        if (v1860)
                        {
                            v1861 = true;
                        }
                        else
                        {
                            v1861 = false;
                        }

                        v1862 = v1861;
                    }
                    else
                    {
                        v1862 = false;
                    }

                    bool v1863;
                    if (v1862)
                    {
                        v1863 = true;
                    }
                    else
                    {
                        v1863 = v1859;
                    }

                    const bool v1864 = (v1863 == true);
                    size_t v1866;
                    if (v1864)
                    {
                        const size_t v1865 = std::gcd<size_t, size_t>(loop_v1837, input.m_change.m_time.m_period[v1838]);
                        v1866 = v1865;
                    }
                    else
                    {
                        v1866 = loop_v1837;
                    }

                    loop_v1837 = v1866;
                }

                v1835[v1836] = loop_v1837;
            }

            std::array<std::tuple<bool, std::tuple<std::int64_t, unsigned>>, 3> v1867;
            for (std::size_t v1868 = 0; v1868 < 3; ++v1868)
            {
                const bool v1869 = (input.m_sample.m_clockRunning == true);
                bool v1891;
                std::int64_t v1892;
                unsigned v1893;
                if (v1869)
                {
                    bool v1870;
                    std::int64_t v1871;
                    std::int64_t v1872;
                    if (input.m_change.m_previousTick.m_present)
                    {
                        v1870 = true;
                        v1871 = input.m_change.m_previousTick.m_value;
                        v1872 = input.m_change.m_currentTick;
                    }
                    else
                    {
                        v1870 = false;
                        v1871 = std::int64_t{};
                        v1872 = std::int64_t{};
                    }

                    bool v1888;
                    std::int64_t v1889;
                    unsigned v1890;
                    if (v1870)
                    {
                        const std::int64_t v1873 = static_cast<std::int64_t>(v1835[v1868]);
                        const std::int64_t v1874 = CodegenInteger::FloorDiv(v1871, v1873);
                        const std::int64_t v1875 = CodegenInteger::FloorDiv(v1872, v1873);
                        const bool v1876 = (v1874 < v1875);
                        bool v1885;
                        std::int64_t v1886;
                        unsigned v1887;
                        if (v1876)
                        {
                            const std::int64_t v1877 = (static_cast<std::int64_t>(v1875) * static_cast<std::int64_t>(v1873));
                            v1885 = true;
                            v1886 = v1877;
                            v1887 = 0u;
                        }
                        else
                        {
                            const bool v1878 = (v1875 < v1874);
                            bool v1882;
                            std::int64_t v1883;
                            unsigned v1884;
                            if (v1878)
                            {
                                const std::int64_t v1879 = static_cast<std::int64_t>(1);
                                const std::int64_t v1880 = (static_cast<std::int64_t>(v1875) + static_cast<std::int64_t>(v1879));
                                const std::int64_t v1881 = (static_cast<std::int64_t>(v1880) * static_cast<std::int64_t>(v1873));
                                v1882 = true;
                                v1883 = v1881;
                                v1884 = 1u;
                            }
                            else
                            {
                                v1882 = false;
                                v1883 = std::int64_t{};
                                v1884 = unsigned{};
                            }

                            v1885 = v1882;
                            v1886 = v1883;
                            v1887 = v1884;
                        }

                        v1888 = v1885;
                        v1889 = v1886;
                        v1890 = v1887;
                    }
                    else
                    {
                        v1888 = false;
                        v1889 = std::int64_t{};
                        v1890 = unsigned{};
                    }

                    v1891 = v1888;
                    v1892 = v1889;
                    v1893 = v1890;
                }
                else
                {
                    v1891 = false;
                    v1892 = std::int64_t{};
                    v1893 = unsigned{};
                }

                std::get<0>(v1867[v1868]) = v1891;
                std::get<0>(std::get<1>(v1867[v1868])) = v1892;
                std::get<1>(std::get<1>(v1867[v1868])) = v1893;
            }

            bool v1894;
            std::int64_t v1895;
            std::int64_t v1896;
            if (input.m_change.m_previousTick.m_present)
            {
                v1894 = true;
                v1895 = input.m_change.m_previousTick.m_value;
                v1896 = input.m_change.m_currentTick;
            }
            else
            {
                v1894 = false;
                v1895 = std::int64_t{};
                v1896 = std::int64_t{};
            }

            bool v1899;
            if (v1894)
            {
                const bool v1897 = (v1895 < v1896);
                bool v1898;
                if (v1897)
                {
                    v1898 = true;
                }
                else
                {
                    v1898 = false;
                }

                v1899 = v1898;
            }
            else
            {
                v1899 = false;
            }

            std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>>, 9> v1900;
            for (std::size_t v1901 = 0; v1901 < 9; ++v1901)
            {
                std::get<0>(v1900[v1901]) = false;
                std::get<0>(std::get<0>(std::get<0>(std::get<1>(v1900[v1901]))))[0] = std::uint8_t{};
                std::get<0>(std::get<0>(std::get<0>(std::get<1>(v1900[v1901]))))[1] = std::uint8_t{};
                std::get<0>(std::get<0>(std::get<0>(std::get<1>(v1900[v1901]))))[2] = std::uint8_t{};
                std::get<1>(std::get<0>(std::get<0>(std::get<1>(v1900[v1901]))))[0] = std::uint8_t{};
                std::get<1>(std::get<0>(std::get<0>(std::get<1>(v1900[v1901]))))[1] = std::uint8_t{};
                std::get<1>(std::get<0>(std::get<0>(std::get<1>(v1900[v1901]))))[2] = std::uint8_t{};
                std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v1900[v1901]))))) = size_t{};
                std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v1900[v1901]))))) = size_t{};
                std::get<1>(std::get<1>(std::get<0>(std::get<1>(v1900[v1901])))) = std::int64_t{};
                std::get<2>(std::get<1>(std::get<0>(std::get<1>(v1900[v1901])))) = double{};
                std::get<1>(std::get<1>(v1900[v1901])) = std::int64_t{};
            }

            std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v1902;
            for (std::size_t v1903 = 0; v1903 < 3; ++v1903)
            {
                std::get<0>(v1902[v1903]) = false;
                std::get<0>(std::get<1>(v1902[v1903])) = std::int64_t{};
                std::get<0>(std::get<1>(std::get<1>(v1902[v1903]))) = static_cast<unsigned short>(0);
                std::get<1>(std::get<1>(std::get<1>(v1902[v1903]))) = bool{};
                std::get<2>(std::get<1>(std::get<1>(v1902[v1903]))) = static_cast<unsigned short>(0);
                std::get<3>(std::get<1>(std::get<1>(v1902[v1903])))[0] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1902[v1903])))[1] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1902[v1903])))[2] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1902[v1903])))[3] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1902[v1903])))[4] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1902[v1903])))[5] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1902[v1903])))[6] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1902[v1903])))[7] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1902[v1903])))[8] = size_t{};
            }

            bool v1904;
            if (input.m_sample.m_transportRunning)
            {
                v1904 = input.m_sample.m_clockRunning;
            }
            else
            {
                v1904 = false;
            }

            const bool v1905 = (v1904 == true);
            std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>>, 9> v3718;
            std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3719;
            if (v1905)
            {
                bool v1906;
                std::int64_t v1907;
                std::int64_t v1908;
                if (input.m_change.m_previousTick.m_present)
                {
                    v1906 = true;
                    v1907 = input.m_change.m_previousTick.m_value;
                    v1908 = input.m_change.m_currentTick;
                }
                else
                {
                    v1906 = false;
                    v1907 = std::int64_t{};
                    v1908 = std::int64_t{};
                }

                std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>>, 9> v3716;
                std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3717;
                if (v1906)
                {
                    const bool v1909 = (v1899 == true);
                    std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>>, 9> v3714;
                    std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3715;
                    if (v1909)
                    {
                        [[maybe_unused]] unsigned char loop_v1910;
                        loop_v1910 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v1911 = 0; v1911 < 6; ++v1911)
                        {
                            const std::int64_t v1912 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v1911]);
                            const std::int64_t v1913 = CodegenInteger::FloorDiv(v1907, v1912);
                            bool v1914;
                            size_t v1915;
                            if (input.m_change.m_time.m_rhythm[v1911].m_reset.m_present)
                            {
                                v1914 = true;
                                v1915 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v1911].m_reset.m_value];
                            }
                            else
                            {
                                v1914 = false;
                                v1915 = size_t{};
                            }

                            size_t v1922;
                            if (v1914)
                            {
                                const size_t v1916 = (static_cast<size_t>(v1915) % static_cast<size_t>(input.m_change.m_time.m_period[v1911]));
                                const bool v1917 = (v1916 == 0);
                                bool v1918;
                                if (v1917)
                                {
                                    v1918 = true;
                                }
                                else
                                {
                                    v1918 = false;
                                }

                                const bool v1919 = (v1918 == true);
                                size_t v1921;
                                if (v1919)
                                {
                                    const size_t v1920 = (static_cast<size_t>(v1915) / static_cast<size_t>(input.m_change.m_time.m_period[v1911]));
                                    v1921 = v1920;
                                }
                                else
                                {
                                    v1921 = 0;
                                }

                                v1922 = v1921;
                            }
                            else
                            {
                                v1922 = 0;
                            }

                            const bool v1923 = (0 < v1922);
                            std::int64_t v1926;
                            if (v1923)
                            {
                                const std::int64_t v1924 = static_cast<std::int64_t>(v1922);
                                const std::int64_t v1925 = CodegenInteger::FloorMod(v1913, v1924);
                                v1926 = v1925;
                            }
                            else
                            {
                                v1926 = v1913;
                            }

                            const std::int64_t v1927 = static_cast<std::int64_t>(input.m_change.m_time.m_rhythm[v1911].m_gates.m_size);
                            const std::int64_t v1928 = CodegenInteger::FloorMod(v1926, v1927);
                            const size_t v1929 = static_cast<size_t>(v1928);
                            const bool v1930 = (((((input.m_change.m_time.m_rhythm[v1911].m_gates.m_gate) >> v1929) & 1u) != 0) == true);
                            unsigned char v1933;
                            if (v1930)
                            {
                                const unsigned char v1931 = static_cast<unsigned char>((v1911 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v1911 : 0ULL) & 63ULL);
                                const unsigned char v1932 = (loop_v1910 | v1931);
                                v1933 = v1932;
                            }
                            else
                            {
                                v1933 = loop_v1910;
                            }

                            loop_v1910 = v1933;
                        }

                        std::array<std::tuple<size_t, size_t>, 3> v1934;
                        for (std::size_t v1935 = 0; v1935 < 3; ++v1935)
                        {
                            bool v1936;
                            size_t v1937;
                            if (input.m_settings.m_arp.m_clock[v1935].m_present)
                            {
                                v1936 = true;
                                v1937 = input.m_settings.m_arp.m_clock[v1935].m_value;
                            }
                            else
                            {
                                v1936 = false;
                                v1937 = size_t{};
                            }

                            size_t v1938;
                            if (v1936)
                            {
                                v1938 = v1937;
                            }
                            else
                            {
                                v1938 = 6;
                            }

                            bool v1939;
                            size_t v1940;
                            if (input.m_settings.m_arp.m_reset[v1935].m_present)
                            {
                                v1939 = true;
                                v1940 = input.m_settings.m_arp.m_reset[v1935].m_value;
                            }
                            else
                            {
                                v1939 = false;
                                v1940 = size_t{};
                            }

                            size_t v1941;
                            if (v1939)
                            {
                                v1941 = v1940;
                            }
                            else
                            {
                                v1941 = 6;
                            }

                            std::get<0>(v1934[v1935]) = v1938;
                            std::get<1>(v1934[v1935]) = v1941;
                        }

                        std::array<size_t, 3> v1942;
                        for (std::size_t v1943 = 0; v1943 < 3; ++v1943)
                        {
                            [[maybe_unused]] size_t loop_v1944;
                            loop_v1944 = v1943;
                            for (std::size_t v1945 = 0; v1945 < 3; ++v1945)
                            {
                                const bool v1946 = (v1945 < loop_v1944);
                                bool v1947;
                                if (v1946)
                                {
                                    v1947 = true;
                                }
                                else
                                {
                                    v1947 = false;
                                }

                                bool v1950;
                                if (v1947)
                                {
                                    const bool v1948 = (std::get<0>(v1934[v1945]) == std::get<0>(v1934[v1943]));
                                    bool v1949;
                                    if (v1948)
                                    {
                                        v1949 = true;
                                    }
                                    else
                                    {
                                        v1949 = false;
                                    }

                                    v1950 = v1949;
                                }
                                else
                                {
                                    v1950 = false;
                                }

                                bool v1953;
                                if (v1950)
                                {
                                    const bool v1951 = (std::get<1>(v1934[v1945]) == std::get<1>(v1934[v1943]));
                                    bool v1952;
                                    if (v1951)
                                    {
                                        v1952 = true;
                                    }
                                    else
                                    {
                                        v1952 = false;
                                    }

                                    v1953 = v1952;
                                }
                                else
                                {
                                    v1953 = false;
                                }

                                const bool v1954 = (v1953 == true);
                                size_t v1955;
                                if (v1954)
                                {
                                    v1955 = v1945;
                                }
                                else
                                {
                                    v1955 = loop_v1944;
                                }

                                loop_v1944 = v1955;
                            }

                            v1942[v1943] = loop_v1944;
                        }

                        std::array<std::tuple<size_t, std::int64_t>, 3> v1956;
                        for (std::size_t v1957 = 0; v1957 < 3; ++v1957)
                        {
                            const bool v1958 = (v1942[v1957] == v1957);
                            bool v1959;
                            if (v1958)
                            {
                                v1959 = true;
                            }
                            else
                            {
                                v1959 = false;
                            }

                            const bool v1960 = (v1959 == true);
                            size_t v1978;
                            std::int64_t v1979;
                            if (v1960)
                            {
                                size_t v1976;
                                std::int64_t v1977;
                                if (input.m_settings.m_arp.m_clock[v1957].m_present)
                                {
                                    const std::int64_t v1961 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v1957].m_value]);
                                    const std::int64_t v1962 = CodegenInteger::FloorDiv(v1907, v1961);
                                    bool v1963;
                                    size_t v1964;
                                    if (input.m_settings.m_arp.m_reset[v1957].m_present)
                                    {
                                        v1963 = true;
                                        v1964 = input.m_change.m_time.m_period[input.m_settings.m_arp.m_reset[v1957].m_value];
                                    }
                                    else
                                    {
                                        v1963 = false;
                                        v1964 = size_t{};
                                    }

                                    size_t v1971;
                                    if (v1963)
                                    {
                                        const size_t v1965 = (static_cast<size_t>(v1964) % static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v1957].m_value]));
                                        const bool v1966 = (v1965 == 0);
                                        bool v1967;
                                        if (v1966)
                                        {
                                            v1967 = true;
                                        }
                                        else
                                        {
                                            v1967 = false;
                                        }

                                        const bool v1968 = (v1967 == true);
                                        size_t v1970;
                                        if (v1968)
                                        {
                                            const size_t v1969 = (static_cast<size_t>(v1964) / static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v1957].m_value]));
                                            v1970 = v1969;
                                        }
                                        else
                                        {
                                            v1970 = 0;
                                        }

                                        v1971 = v1970;
                                    }
                                    else
                                    {
                                        v1971 = 0;
                                    }

                                    const bool v1972 = (0 < v1971);
                                    std::int64_t v1975;
                                    if (v1972)
                                    {
                                        const std::int64_t v1973 = static_cast<std::int64_t>(v1971);
                                        const std::int64_t v1974 = CodegenInteger::FloorMod(v1962, v1973);
                                        v1975 = v1974;
                                    }
                                    else
                                    {
                                        v1975 = v1962;
                                    }

                                    v1976 = v1971;
                                    v1977 = v1975;
                                }
                                else
                                {
                                    v1976 = 0;
                                    v1977 = static_cast<std::int64_t>(0LL);
                                }

                                v1978 = v1976;
                                v1979 = v1977;
                            }
                            else
                            {
                                v1978 = 0;
                                v1979 = static_cast<std::int64_t>(0LL);
                            }

                            std::get<0>(v1956[v1957]) = v1978;
                            std::get<1>(v1956[v1957]) = v1979;
                        }

                        std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v1980;
                        for (std::size_t v1981 = 0; v1981 < 9; ++v1981)
                        {
                            const size_t v1982 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                            const bool v1983 = !input.m_settings.m_arp.m_clock[v1982].m_present;
                            const bool v1984 = (v1983 == true);
                            double v2248;
                            if (v1984)
                            {
                                const bool v1985 = (input.m_settings.m_arp.m_settings[v1981].m_cycle == true);
                                double v2067;
                                if (v1985)
                                {
                                    [[maybe_unused]] unsigned char loop_v1986;
                                    loop_v1986 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v1987 = 0; v1987 < 8; ++v1987)
                                    {
                                        const bool v1988 = (((((input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_gate) >> v1987) & 1u) != 0) == true);
                                        unsigned char v1992;
                                        if (v1988)
                                        {
                                            const size_t v1989 = static_cast<size_t>(loop_v1986);
                                            const size_t v1990 = (static_cast<size_t>(v1989) + static_cast<size_t>(1));
                                            const unsigned char v1991 = static_cast<unsigned char>((static_cast<unsigned long long>(v1990)) & 127ULL);
                                            v1992 = v1991;
                                        }
                                        else
                                        {
                                            v1992 = loop_v1986;
                                        }

                                        loop_v1986 = v1992;
                                    }

                                    const size_t v1993 = static_cast<size_t>(loop_v1986);
                                    const bool v1994 = (input.m_settings.m_arp.m_settings[v1981].m_retro == true);
                                    std::int64_t v1997;
                                    if (v1994)
                                    {
                                        const std::int64_t v1995 = static_cast<std::int64_t>(v1993);
                                        const std::int64_t v1996 = (static_cast<std::int64_t>(v1995) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v1997 = v1996;
                                    }
                                    else
                                    {
                                        v1997 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v1998 = static_cast<double>(v1997);
                                    const double v1999 = (v1998 * input.m_settings.m_arp.m_settings[v1981].m_interval);
                                    const double v2000 = (input.m_settings.m_arp.m_settings[v1981].m_offset + v1999);
                                    const double v2001 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2002 = (v2001 * input.m_settings.m_arp.m_settings[v1981].m_pageInterval);
                                    const double v2003 = (v2000 + v2002);
                                    [[maybe_unused]] unsigned char loop_v2004;
                                    loop_v2004 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2005 = 0; v2005 < 8; ++v2005)
                                    {
                                        const bool v2006 = (((((input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_gate) >> v2005) & 1u) != 0) == true);
                                        unsigned char v2010;
                                        if (v2006)
                                        {
                                            const size_t v2007 = static_cast<size_t>(loop_v2004);
                                            const size_t v2008 = (static_cast<size_t>(v2007) + static_cast<size_t>(1));
                                            const unsigned char v2009 = static_cast<unsigned char>((static_cast<unsigned long long>(v2008)) & 127ULL);
                                            v2010 = v2009;
                                        }
                                        else
                                        {
                                            v2010 = loop_v2004;
                                        }

                                        loop_v2004 = v2010;
                                    }

                                    const size_t v2011 = static_cast<size_t>(loop_v2004);
                                    const bool v2012 = (input.m_settings.m_arp.m_settings[v1981].m_retro == true);
                                    std::int64_t v2015;
                                    if (v2012)
                                    {
                                        const std::int64_t v2013 = static_cast<std::int64_t>(v2011);
                                        const std::int64_t v2014 = (static_cast<std::int64_t>(v2013) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2015 = v2014;
                                    }
                                    else
                                    {
                                        v2015 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2016 = static_cast<double>(v2015);
                                    const double v2017 = (v2016 * input.m_settings.m_arp.m_settings[v1981].m_interval);
                                    const double v2018 = (input.m_settings.m_arp.m_settings[v1981].m_offset + v2017);
                                    const double v2019 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2020 = (v2019 * input.m_settings.m_arp.m_settings[v1981].m_pageInterval);
                                    const double v2021 = (v2018 + v2020);
                                    const double v2022 = (v2021 / 0x10000000000000p-51);
                                    const double v2023 = std::floor(v2022);
                                    const double v2024 = (0x10000000000000p-51 * v2023);
                                    const double v2025 = (v2003 - v2024);
                                    const bool v2026 = (1.0 < v2025);
                                    double v2028;
                                    if (v2026)
                                    {
                                        const double v2027 = (0x10000000000000p-51 - v2025);
                                        v2028 = v2027;
                                    }
                                    else
                                    {
                                        v2028 = v2025;
                                    }

                                    v2067 = v2028;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v2029;
                                    loop_v2029 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2030 = 0; v2030 < 8; ++v2030)
                                    {
                                        const bool v2031 = (((((input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_gate) >> v2030) & 1u) != 0) == true);
                                        unsigned char v2035;
                                        if (v2031)
                                        {
                                            const size_t v2032 = static_cast<size_t>(loop_v2029);
                                            const size_t v2033 = (static_cast<size_t>(v2032) + static_cast<size_t>(1));
                                            const unsigned char v2034 = static_cast<unsigned char>((static_cast<unsigned long long>(v2033)) & 127ULL);
                                            v2035 = v2034;
                                        }
                                        else
                                        {
                                            v2035 = loop_v2029;
                                        }

                                        loop_v2029 = v2035;
                                    }

                                    const size_t v2036 = static_cast<size_t>(loop_v2029);
                                    const bool v2037 = (input.m_settings.m_arp.m_settings[v1981].m_retro == true);
                                    std::int64_t v2040;
                                    if (v2037)
                                    {
                                        const std::int64_t v2038 = static_cast<std::int64_t>(v2036);
                                        const std::int64_t v2039 = (static_cast<std::int64_t>(v2038) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2040 = v2039;
                                    }
                                    else
                                    {
                                        v2040 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2041 = static_cast<double>(v2040);
                                    const double v2042 = (v2041 * input.m_settings.m_arp.m_settings[v1981].m_interval);
                                    const double v2043 = (input.m_settings.m_arp.m_settings[v1981].m_offset + v2042);
                                    const double v2044 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2045 = (v2044 * input.m_settings.m_arp.m_settings[v1981].m_pageInterval);
                                    const double v2046 = (v2043 + v2045);
                                    [[maybe_unused]] unsigned char loop_v2047;
                                    loop_v2047 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2048 = 0; v2048 < 8; ++v2048)
                                    {
                                        const bool v2049 = (((((input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_gate) >> v2048) & 1u) != 0) == true);
                                        unsigned char v2053;
                                        if (v2049)
                                        {
                                            const size_t v2050 = static_cast<size_t>(loop_v2047);
                                            const size_t v2051 = (static_cast<size_t>(v2050) + static_cast<size_t>(1));
                                            const unsigned char v2052 = static_cast<unsigned char>((static_cast<unsigned long long>(v2051)) & 127ULL);
                                            v2053 = v2052;
                                        }
                                        else
                                        {
                                            v2053 = loop_v2047;
                                        }

                                        loop_v2047 = v2053;
                                    }

                                    const size_t v2054 = static_cast<size_t>(loop_v2047);
                                    const bool v2055 = (input.m_settings.m_arp.m_settings[v1981].m_retro == true);
                                    std::int64_t v2058;
                                    if (v2055)
                                    {
                                        const std::int64_t v2056 = static_cast<std::int64_t>(v2054);
                                        const std::int64_t v2057 = (static_cast<std::int64_t>(v2056) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2058 = v2057;
                                    }
                                    else
                                    {
                                        v2058 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2059 = static_cast<double>(v2058);
                                    const double v2060 = (v2059 * input.m_settings.m_arp.m_settings[v1981].m_interval);
                                    const double v2061 = (input.m_settings.m_arp.m_settings[v1981].m_offset + v2060);
                                    const double v2062 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2063 = (v2062 * input.m_settings.m_arp.m_settings[v1981].m_pageInterval);
                                    const double v2064 = (v2061 + v2063);
                                    const double v2065 = std::floor(v2064);
                                    const double v2066 = (v2046 - v2065);
                                    v2067 = v2066;
                                }

                                const bool v2068 = (input.m_settings.m_arp.m_settings[v1981].m_invert == true);
                                double v2070;
                                if (v2068)
                                {
                                    const double v2069 = (1.0 - v2067);
                                    v2070 = v2069;
                                }
                                else
                                {
                                    v2070 = v2067;
                                }

                                const double v2071 = (input.m_settings.m_arp.m_settings[v1981].m_max - input.m_settings.m_arp.m_settings[v1981].m_min);
                                const double v2072 = (v2070 * v2071);
                                const double v2073 = (input.m_settings.m_arp.m_settings[v1981].m_min + v2072);
                                v2248 = v2073;
                            }
                            else
                            {
                                const std::int64_t v2074 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_size);
                                const size_t v2075 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                                const std::int64_t v2076 = CodegenInteger::FloorMod(std::get<1>(v1956[v1942[v2075]]), v2074);
                                const size_t v2077 = static_cast<size_t>(v2076);
                                const std::int64_t v2078 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_size);
                                const size_t v2079 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                                const std::int64_t v2080 = CodegenInteger::FloorDiv(std::get<1>(v1956[v1942[v2079]]), v2078);
                                [[maybe_unused]] unsigned char loop_v2081;
                                loop_v2081 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v2082 = 0; v2082 < 8; ++v2082)
                                {
                                    const bool v2083 = (v2082 <= v2077);
                                    bool v2084;
                                    if (v2083)
                                    {
                                        v2084 = true;
                                    }
                                    else
                                    {
                                        v2084 = false;
                                    }

                                    bool v2085;
                                    if (v2084)
                                    {
                                        v2085 = ((((input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_gate) >> v2082) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v2085 = false;
                                    }

                                    const bool v2086 = (v2085 == true);
                                    unsigned char v2090;
                                    if (v2086)
                                    {
                                        const size_t v2087 = static_cast<size_t>(loop_v2081);
                                        const size_t v2088 = (static_cast<size_t>(v2087) + static_cast<size_t>(1));
                                        const unsigned char v2089 = static_cast<unsigned char>((static_cast<unsigned long long>(v2088)) & 127ULL);
                                        v2090 = v2089;
                                    }
                                    else
                                    {
                                        v2090 = loop_v2081;
                                    }

                                    loop_v2081 = v2090;
                                }

                                const size_t v2091 = static_cast<size_t>(loop_v2081);
                                const std::int64_t v2092 = static_cast<std::int64_t>(v2091);
                                const std::int64_t v2093 = (static_cast<std::int64_t>(v2092) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const bool v2094 = (((((input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_gate) >> v2077) & 1u) != 0) == true);
                                std::int64_t v2157;
                                std::int64_t v2158;
                                if (v2094)
                                {
                                    v2157 = v2080;
                                    v2158 = v2093;
                                }
                                else
                                {
                                    const size_t v2095 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_size));
                                    const size_t v2096 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                                    const bool v2097 = (std::get<0>(v1956[v1942[v2096]]) == 0);
                                    bool v2098;
                                    if (v2097)
                                    {
                                        v2098 = true;
                                    }
                                    else
                                    {
                                        v2098 = false;
                                    }

                                    const bool v2099 = (v2098 == true);
                                    size_t v2104;
                                    if (v2099)
                                    {
                                        v2104 = input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_size;
                                    }
                                    else
                                    {
                                        const size_t v2100 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                                        const bool v2101 = (v2095 <= std::get<0>(v1956[v1942[v2100]]));
                                        size_t v2103;
                                        if (v2101)
                                        {
                                            v2103 = v2095;
                                        }
                                        else
                                        {
                                            const size_t v2102 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                                            v2103 = std::get<0>(v1956[v1942[v2102]]);
                                        }

                                        v2104 = v2103;
                                    }

                                    struct loop_v2105_Type
                                    {
                                        size_t m_rhythmSlot;
                                        std::int64_t m_motivePosition;
                                        std::int64_t m_noteIndex;
                                    };

                                    [[maybe_unused]] loop_v2105_Type loop_v2105;
                                    loop_v2105.m_rhythmSlot = v2077;
                                    loop_v2105.m_motivePosition = static_cast<std::int64_t>(0LL);
                                    loop_v2105.m_noteIndex = static_cast<std::int64_t>(0LL);
                                    for (std::size_t v2106 = 0; v2106 < 15; ++v2106)
                                    {
                                        const size_t v2107 = (static_cast<size_t>(15) - static_cast<size_t>(v2106));
                                        const bool v2108 = (v2107 < v2104);
                                        size_t v2153;
                                        std::int64_t v2154;
                                        std::int64_t v2155;
                                        if (v2108)
                                        {
                                            const std::int64_t v2109 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_size);
                                            const std::int64_t v2110 = static_cast<std::int64_t>(v2107);
                                            const size_t v2111 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                                            const std::int64_t v2112 = (static_cast<std::int64_t>(std::get<1>(v1956[v1942[v2111]])) - static_cast<std::int64_t>(v2110));
                                            const size_t v2113 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                                            const bool v2114 = (0 < std::get<0>(v1956[v1942[v2113]]));
                                            std::int64_t v2120;
                                            if (v2114)
                                            {
                                                const bool v2115 = (v2112 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v2119;
                                                if (v2115)
                                                {
                                                    const size_t v2116 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                                                    const std::int64_t v2117 = static_cast<std::int64_t>(std::get<0>(v1956[v1942[v2116]]));
                                                    const std::int64_t v2118 = (static_cast<std::int64_t>(v2112) + static_cast<std::int64_t>(v2117));
                                                    v2119 = v2118;
                                                }
                                                else
                                                {
                                                    v2119 = v2112;
                                                }

                                                v2120 = v2119;
                                            }
                                            else
                                            {
                                                v2120 = v2112;
                                            }

                                            const std::int64_t v2121 = CodegenInteger::FloorMod(v2120, v2109);
                                            const size_t v2122 = static_cast<size_t>(v2121);
                                            const std::int64_t v2123 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_size);
                                            const std::int64_t v2124 = static_cast<std::int64_t>(v2107);
                                            const size_t v2125 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                                            const std::int64_t v2126 = (static_cast<std::int64_t>(std::get<1>(v1956[v1942[v2125]])) - static_cast<std::int64_t>(v2124));
                                            const size_t v2127 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                                            const bool v2128 = (0 < std::get<0>(v1956[v1942[v2127]]));
                                            std::int64_t v2134;
                                            if (v2128)
                                            {
                                                const bool v2129 = (v2126 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v2133;
                                                if (v2129)
                                                {
                                                    const size_t v2130 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                                                    const std::int64_t v2131 = static_cast<std::int64_t>(std::get<0>(v1956[v1942[v2130]]));
                                                    const std::int64_t v2132 = (static_cast<std::int64_t>(v2126) + static_cast<std::int64_t>(v2131));
                                                    v2133 = v2132;
                                                }
                                                else
                                                {
                                                    v2133 = v2126;
                                                }

                                                v2134 = v2133;
                                            }
                                            else
                                            {
                                                v2134 = v2126;
                                            }

                                            const std::int64_t v2135 = CodegenInteger::FloorDiv(v2134, v2123);
                                            [[maybe_unused]] unsigned char loop_v2136;
                                            loop_v2136 = static_cast<unsigned char>(0ULL);
                                            for (std::size_t v2137 = 0; v2137 < 8; ++v2137)
                                            {
                                                const bool v2138 = (v2137 <= v2122);
                                                bool v2139;
                                                if (v2138)
                                                {
                                                    v2139 = true;
                                                }
                                                else
                                                {
                                                    v2139 = false;
                                                }

                                                bool v2140;
                                                if (v2139)
                                                {
                                                    v2140 = ((((input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_gate) >> v2137) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v2140 = false;
                                                }

                                                const bool v2141 = (v2140 == true);
                                                unsigned char v2145;
                                                if (v2141)
                                                {
                                                    const size_t v2142 = static_cast<size_t>(loop_v2136);
                                                    const size_t v2143 = (static_cast<size_t>(v2142) + static_cast<size_t>(1));
                                                    const unsigned char v2144 = static_cast<unsigned char>((static_cast<unsigned long long>(v2143)) & 127ULL);
                                                    v2145 = v2144;
                                                }
                                                else
                                                {
                                                    v2145 = loop_v2136;
                                                }

                                                loop_v2136 = v2145;
                                            }

                                            const size_t v2146 = static_cast<size_t>(loop_v2136);
                                            const std::int64_t v2147 = static_cast<std::int64_t>(v2146);
                                            const std::int64_t v2148 = (static_cast<std::int64_t>(v2147) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const bool v2149 = (((((input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_gate) >> v2122) & 1u) != 0) == true);
                                            size_t v2150;
                                            std::int64_t v2151;
                                            std::int64_t v2152;
                                            if (v2149)
                                            {
                                                v2150 = v2122;
                                                v2151 = v2135;
                                                v2152 = v2148;
                                            }
                                            else
                                            {
                                                v2150 = loop_v2105.m_rhythmSlot;
                                                v2151 = loop_v2105.m_motivePosition;
                                                v2152 = loop_v2105.m_noteIndex;
                                            }

                                            v2153 = v2150;
                                            v2154 = v2151;
                                            v2155 = v2152;
                                        }
                                        else
                                        {
                                            v2153 = loop_v2105.m_rhythmSlot;
                                            v2154 = loop_v2105.m_motivePosition;
                                            v2155 = loop_v2105.m_noteIndex;
                                        }

                                        loop_v2105.m_rhythmSlot = v2153;
                                        loop_v2105.m_motivePosition = v2154;
                                        loop_v2105.m_noteIndex = v2155;
                                    }

                                    v2157 = loop_v2105.m_motivePosition;
                                    v2158 = loop_v2105.m_noteIndex;
                                }

                                const bool v2159 = (input.m_settings.m_arp.m_settings[v1981].m_cycle == true);
                                double v2241;
                                if (v2159)
                                {
                                    [[maybe_unused]] unsigned char loop_v2160;
                                    loop_v2160 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2161 = 0; v2161 < 8; ++v2161)
                                    {
                                        const bool v2162 = (((((input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_gate) >> v2161) & 1u) != 0) == true);
                                        unsigned char v2166;
                                        if (v2162)
                                        {
                                            const size_t v2163 = static_cast<size_t>(loop_v2160);
                                            const size_t v2164 = (static_cast<size_t>(v2163) + static_cast<size_t>(1));
                                            const unsigned char v2165 = static_cast<unsigned char>((static_cast<unsigned long long>(v2164)) & 127ULL);
                                            v2166 = v2165;
                                        }
                                        else
                                        {
                                            v2166 = loop_v2160;
                                        }

                                        loop_v2160 = v2166;
                                    }

                                    const size_t v2167 = static_cast<size_t>(loop_v2160);
                                    const bool v2168 = (input.m_settings.m_arp.m_settings[v1981].m_retro == true);
                                    std::int64_t v2171;
                                    if (v2168)
                                    {
                                        const std::int64_t v2169 = static_cast<std::int64_t>(v2167);
                                        const std::int64_t v2170 = (static_cast<std::int64_t>(v2169) - static_cast<std::int64_t>(v2158));
                                        v2171 = v2170;
                                    }
                                    else
                                    {
                                        v2171 = v2158;
                                    }

                                    const double v2172 = static_cast<double>(v2171);
                                    const double v2173 = (v2172 * input.m_settings.m_arp.m_settings[v1981].m_interval);
                                    const double v2174 = (input.m_settings.m_arp.m_settings[v1981].m_offset + v2173);
                                    const double v2175 = static_cast<double>(v2157);
                                    const double v2176 = (v2175 * input.m_settings.m_arp.m_settings[v1981].m_pageInterval);
                                    const double v2177 = (v2174 + v2176);
                                    [[maybe_unused]] unsigned char loop_v2178;
                                    loop_v2178 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2179 = 0; v2179 < 8; ++v2179)
                                    {
                                        const bool v2180 = (((((input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_gate) >> v2179) & 1u) != 0) == true);
                                        unsigned char v2184;
                                        if (v2180)
                                        {
                                            const size_t v2181 = static_cast<size_t>(loop_v2178);
                                            const size_t v2182 = (static_cast<size_t>(v2181) + static_cast<size_t>(1));
                                            const unsigned char v2183 = static_cast<unsigned char>((static_cast<unsigned long long>(v2182)) & 127ULL);
                                            v2184 = v2183;
                                        }
                                        else
                                        {
                                            v2184 = loop_v2178;
                                        }

                                        loop_v2178 = v2184;
                                    }

                                    const size_t v2185 = static_cast<size_t>(loop_v2178);
                                    const bool v2186 = (input.m_settings.m_arp.m_settings[v1981].m_retro == true);
                                    std::int64_t v2189;
                                    if (v2186)
                                    {
                                        const std::int64_t v2187 = static_cast<std::int64_t>(v2185);
                                        const std::int64_t v2188 = (static_cast<std::int64_t>(v2187) - static_cast<std::int64_t>(v2158));
                                        v2189 = v2188;
                                    }
                                    else
                                    {
                                        v2189 = v2158;
                                    }

                                    const double v2190 = static_cast<double>(v2189);
                                    const double v2191 = (v2190 * input.m_settings.m_arp.m_settings[v1981].m_interval);
                                    const double v2192 = (input.m_settings.m_arp.m_settings[v1981].m_offset + v2191);
                                    const double v2193 = static_cast<double>(v2157);
                                    const double v2194 = (v2193 * input.m_settings.m_arp.m_settings[v1981].m_pageInterval);
                                    const double v2195 = (v2192 + v2194);
                                    const double v2196 = (v2195 / 0x10000000000000p-51);
                                    const double v2197 = std::floor(v2196);
                                    const double v2198 = (0x10000000000000p-51 * v2197);
                                    const double v2199 = (v2177 - v2198);
                                    const bool v2200 = (1.0 < v2199);
                                    double v2202;
                                    if (v2200)
                                    {
                                        const double v2201 = (0x10000000000000p-51 - v2199);
                                        v2202 = v2201;
                                    }
                                    else
                                    {
                                        v2202 = v2199;
                                    }

                                    v2241 = v2202;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v2203;
                                    loop_v2203 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2204 = 0; v2204 < 8; ++v2204)
                                    {
                                        const bool v2205 = (((((input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_gate) >> v2204) & 1u) != 0) == true);
                                        unsigned char v2209;
                                        if (v2205)
                                        {
                                            const size_t v2206 = static_cast<size_t>(loop_v2203);
                                            const size_t v2207 = (static_cast<size_t>(v2206) + static_cast<size_t>(1));
                                            const unsigned char v2208 = static_cast<unsigned char>((static_cast<unsigned long long>(v2207)) & 127ULL);
                                            v2209 = v2208;
                                        }
                                        else
                                        {
                                            v2209 = loop_v2203;
                                        }

                                        loop_v2203 = v2209;
                                    }

                                    const size_t v2210 = static_cast<size_t>(loop_v2203);
                                    const bool v2211 = (input.m_settings.m_arp.m_settings[v1981].m_retro == true);
                                    std::int64_t v2214;
                                    if (v2211)
                                    {
                                        const std::int64_t v2212 = static_cast<std::int64_t>(v2210);
                                        const std::int64_t v2213 = (static_cast<std::int64_t>(v2212) - static_cast<std::int64_t>(v2158));
                                        v2214 = v2213;
                                    }
                                    else
                                    {
                                        v2214 = v2158;
                                    }

                                    const double v2215 = static_cast<double>(v2214);
                                    const double v2216 = (v2215 * input.m_settings.m_arp.m_settings[v1981].m_interval);
                                    const double v2217 = (input.m_settings.m_arp.m_settings[v1981].m_offset + v2216);
                                    const double v2218 = static_cast<double>(v2157);
                                    const double v2219 = (v2218 * input.m_settings.m_arp.m_settings[v1981].m_pageInterval);
                                    const double v2220 = (v2217 + v2219);
                                    [[maybe_unused]] unsigned char loop_v2221;
                                    loop_v2221 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2222 = 0; v2222 < 8; ++v2222)
                                    {
                                        const bool v2223 = (((((input.m_settings.m_arp.m_settings[v1981].m_rhythm.m_gate) >> v2222) & 1u) != 0) == true);
                                        unsigned char v2227;
                                        if (v2223)
                                        {
                                            const size_t v2224 = static_cast<size_t>(loop_v2221);
                                            const size_t v2225 = (static_cast<size_t>(v2224) + static_cast<size_t>(1));
                                            const unsigned char v2226 = static_cast<unsigned char>((static_cast<unsigned long long>(v2225)) & 127ULL);
                                            v2227 = v2226;
                                        }
                                        else
                                        {
                                            v2227 = loop_v2221;
                                        }

                                        loop_v2221 = v2227;
                                    }

                                    const size_t v2228 = static_cast<size_t>(loop_v2221);
                                    const bool v2229 = (input.m_settings.m_arp.m_settings[v1981].m_retro == true);
                                    std::int64_t v2232;
                                    if (v2229)
                                    {
                                        const std::int64_t v2230 = static_cast<std::int64_t>(v2228);
                                        const std::int64_t v2231 = (static_cast<std::int64_t>(v2230) - static_cast<std::int64_t>(v2158));
                                        v2232 = v2231;
                                    }
                                    else
                                    {
                                        v2232 = v2158;
                                    }

                                    const double v2233 = static_cast<double>(v2232);
                                    const double v2234 = (v2233 * input.m_settings.m_arp.m_settings[v1981].m_interval);
                                    const double v2235 = (input.m_settings.m_arp.m_settings[v1981].m_offset + v2234);
                                    const double v2236 = static_cast<double>(v2157);
                                    const double v2237 = (v2236 * input.m_settings.m_arp.m_settings[v1981].m_pageInterval);
                                    const double v2238 = (v2235 + v2237);
                                    const double v2239 = std::floor(v2238);
                                    const double v2240 = (v2220 - v2239);
                                    v2241 = v2240;
                                }

                                const bool v2242 = (input.m_settings.m_arp.m_settings[v1981].m_invert == true);
                                double v2244;
                                if (v2242)
                                {
                                    const double v2243 = (1.0 - v2241);
                                    v2244 = v2243;
                                }
                                else
                                {
                                    v2244 = v2241;
                                }

                                const double v2245 = (input.m_settings.m_arp.m_settings[v1981].m_max - input.m_settings.m_arp.m_settings[v1981].m_min);
                                const double v2246 = (v2244 * v2245);
                                const double v2247 = (input.m_settings.m_arp.m_settings[v1981].m_min + v2246);
                                v2248 = v2247;
                            }

                            const size_t v2249 = (static_cast<size_t>(v1981) / static_cast<size_t>(3));
                            [[maybe_unused]] const auto v2250 = SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd, v1981, loop_v1910, v2248);
                            std::get<0>(std::get<0>(v1980[v1981])) = v1907;
                            std::get<1>(std::get<0>(v1980[v1981])) = loop_v1910;
                            std::get<0>(std::get<2>(std::get<0>(v1980[v1981]))) = std::get<0>(v1956[v1942[v2249]]);
                            std::get<1>(std::get<2>(std::get<0>(v1980[v1981]))) = std::get<1>(v1956[v1942[v2249]]);
                            std::get<1>(v1980[v1981]) = v2248;
                            std::get<0>(std::get<0>(std::get<2>(v1980[v1981])))[0] = v2250.m_selectedSection.m_high[0];
                            std::get<0>(std::get<0>(std::get<2>(v1980[v1981])))[1] = v2250.m_selectedSection.m_high[1];
                            std::get<0>(std::get<0>(std::get<2>(v1980[v1981])))[2] = v2250.m_selectedSection.m_high[2];
                            std::get<1>(std::get<0>(std::get<2>(v1980[v1981])))[0] = v2250.m_selectedSection.m_total[0];
                            std::get<1>(std::get<0>(std::get<2>(v1980[v1981])))[1] = v2250.m_selectedSection.m_total[1];
                            std::get<1>(std::get<0>(std::get<2>(v1980[v1981])))[2] = v2250.m_selectedSection.m_total[2];
                            std::get<0>(std::get<0>(std::get<1>(std::get<2>(v1980[v1981])))) = v2250.m_value.m_fraction.m_numerator;
                            std::get<1>(std::get<0>(std::get<1>(std::get<2>(v1980[v1981])))) = v2250.m_value.m_fraction.m_denominator;
                            std::get<1>(std::get<1>(std::get<2>(v1980[v1981]))) = v2250.m_value.m_octave;
                            std::get<2>(std::get<1>(std::get<2>(v1980[v1981]))) = v2250.m_value.m_fractionOctaves;
                        }

                        [[maybe_unused]] unsigned char loop_v2251;
                        loop_v2251 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v2252 = 0; v2252 < 6; ++v2252)
                        {
                            const std::int64_t v2253 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v2252]);
                            const std::int64_t v2254 = CodegenInteger::FloorDiv(v1908, v2253);
                            bool v2255;
                            size_t v2256;
                            if (input.m_change.m_time.m_rhythm[v2252].m_reset.m_present)
                            {
                                v2255 = true;
                                v2256 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v2252].m_reset.m_value];
                            }
                            else
                            {
                                v2255 = false;
                                v2256 = size_t{};
                            }

                            size_t v2263;
                            if (v2255)
                            {
                                const size_t v2257 = (static_cast<size_t>(v2256) % static_cast<size_t>(input.m_change.m_time.m_period[v2252]));
                                const bool v2258 = (v2257 == 0);
                                bool v2259;
                                if (v2258)
                                {
                                    v2259 = true;
                                }
                                else
                                {
                                    v2259 = false;
                                }

                                const bool v2260 = (v2259 == true);
                                size_t v2262;
                                if (v2260)
                                {
                                    const size_t v2261 = (static_cast<size_t>(v2256) / static_cast<size_t>(input.m_change.m_time.m_period[v2252]));
                                    v2262 = v2261;
                                }
                                else
                                {
                                    v2262 = 0;
                                }

                                v2263 = v2262;
                            }
                            else
                            {
                                v2263 = 0;
                            }

                            const bool v2264 = (0 < v2263);
                            std::int64_t v2267;
                            if (v2264)
                            {
                                const std::int64_t v2265 = static_cast<std::int64_t>(v2263);
                                const std::int64_t v2266 = CodegenInteger::FloorMod(v2254, v2265);
                                v2267 = v2266;
                            }
                            else
                            {
                                v2267 = v2254;
                            }

                            const std::int64_t v2268 = static_cast<std::int64_t>(input.m_change.m_time.m_rhythm[v2252].m_gates.m_size);
                            const std::int64_t v2269 = CodegenInteger::FloorMod(v2267, v2268);
                            const size_t v2270 = static_cast<size_t>(v2269);
                            const bool v2271 = (((((input.m_change.m_time.m_rhythm[v2252].m_gates.m_gate) >> v2270) & 1u) != 0) == true);
                            unsigned char v2274;
                            if (v2271)
                            {
                                const unsigned char v2272 = static_cast<unsigned char>((v2252 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v2252 : 0ULL) & 63ULL);
                                const unsigned char v2273 = (loop_v2251 | v2272);
                                v2274 = v2273;
                            }
                            else
                            {
                                v2274 = loop_v2251;
                            }

                            loop_v2251 = v2274;
                        }

                        std::array<std::tuple<size_t, size_t>, 3> v2275;
                        for (std::size_t v2276 = 0; v2276 < 3; ++v2276)
                        {
                            bool v2277;
                            size_t v2278;
                            if (input.m_settings.m_arp.m_clock[v2276].m_present)
                            {
                                v2277 = true;
                                v2278 = input.m_settings.m_arp.m_clock[v2276].m_value;
                            }
                            else
                            {
                                v2277 = false;
                                v2278 = size_t{};
                            }

                            size_t v2279;
                            if (v2277)
                            {
                                v2279 = v2278;
                            }
                            else
                            {
                                v2279 = 6;
                            }

                            bool v2280;
                            size_t v2281;
                            if (input.m_settings.m_arp.m_reset[v2276].m_present)
                            {
                                v2280 = true;
                                v2281 = input.m_settings.m_arp.m_reset[v2276].m_value;
                            }
                            else
                            {
                                v2280 = false;
                                v2281 = size_t{};
                            }

                            size_t v2282;
                            if (v2280)
                            {
                                v2282 = v2281;
                            }
                            else
                            {
                                v2282 = 6;
                            }

                            std::get<0>(v2275[v2276]) = v2279;
                            std::get<1>(v2275[v2276]) = v2282;
                        }

                        std::array<size_t, 3> v2283;
                        for (std::size_t v2284 = 0; v2284 < 3; ++v2284)
                        {
                            [[maybe_unused]] size_t loop_v2285;
                            loop_v2285 = v2284;
                            for (std::size_t v2286 = 0; v2286 < 3; ++v2286)
                            {
                                const bool v2287 = (v2286 < loop_v2285);
                                bool v2288;
                                if (v2287)
                                {
                                    v2288 = true;
                                }
                                else
                                {
                                    v2288 = false;
                                }

                                bool v2291;
                                if (v2288)
                                {
                                    const bool v2289 = (std::get<0>(v2275[v2286]) == std::get<0>(v2275[v2284]));
                                    bool v2290;
                                    if (v2289)
                                    {
                                        v2290 = true;
                                    }
                                    else
                                    {
                                        v2290 = false;
                                    }

                                    v2291 = v2290;
                                }
                                else
                                {
                                    v2291 = false;
                                }

                                bool v2294;
                                if (v2291)
                                {
                                    const bool v2292 = (std::get<1>(v2275[v2286]) == std::get<1>(v2275[v2284]));
                                    bool v2293;
                                    if (v2292)
                                    {
                                        v2293 = true;
                                    }
                                    else
                                    {
                                        v2293 = false;
                                    }

                                    v2294 = v2293;
                                }
                                else
                                {
                                    v2294 = false;
                                }

                                const bool v2295 = (v2294 == true);
                                size_t v2296;
                                if (v2295)
                                {
                                    v2296 = v2286;
                                }
                                else
                                {
                                    v2296 = loop_v2285;
                                }

                                loop_v2285 = v2296;
                            }

                            v2283[v2284] = loop_v2285;
                        }

                        std::array<std::tuple<size_t, std::int64_t>, 3> v2297;
                        for (std::size_t v2298 = 0; v2298 < 3; ++v2298)
                        {
                            const bool v2299 = (v2283[v2298] == v2298);
                            bool v2300;
                            if (v2299)
                            {
                                v2300 = true;
                            }
                            else
                            {
                                v2300 = false;
                            }

                            const bool v2301 = (v2300 == true);
                            size_t v2319;
                            std::int64_t v2320;
                            if (v2301)
                            {
                                size_t v2317;
                                std::int64_t v2318;
                                if (input.m_settings.m_arp.m_clock[v2298].m_present)
                                {
                                    const std::int64_t v2302 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2298].m_value]);
                                    const std::int64_t v2303 = CodegenInteger::FloorDiv(v1908, v2302);
                                    bool v2304;
                                    size_t v2305;
                                    if (input.m_settings.m_arp.m_reset[v2298].m_present)
                                    {
                                        v2304 = true;
                                        v2305 = input.m_change.m_time.m_period[input.m_settings.m_arp.m_reset[v2298].m_value];
                                    }
                                    else
                                    {
                                        v2304 = false;
                                        v2305 = size_t{};
                                    }

                                    size_t v2312;
                                    if (v2304)
                                    {
                                        const size_t v2306 = (static_cast<size_t>(v2305) % static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2298].m_value]));
                                        const bool v2307 = (v2306 == 0);
                                        bool v2308;
                                        if (v2307)
                                        {
                                            v2308 = true;
                                        }
                                        else
                                        {
                                            v2308 = false;
                                        }

                                        const bool v2309 = (v2308 == true);
                                        size_t v2311;
                                        if (v2309)
                                        {
                                            const size_t v2310 = (static_cast<size_t>(v2305) / static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2298].m_value]));
                                            v2311 = v2310;
                                        }
                                        else
                                        {
                                            v2311 = 0;
                                        }

                                        v2312 = v2311;
                                    }
                                    else
                                    {
                                        v2312 = 0;
                                    }

                                    const bool v2313 = (0 < v2312);
                                    std::int64_t v2316;
                                    if (v2313)
                                    {
                                        const std::int64_t v2314 = static_cast<std::int64_t>(v2312);
                                        const std::int64_t v2315 = CodegenInteger::FloorMod(v2303, v2314);
                                        v2316 = v2315;
                                    }
                                    else
                                    {
                                        v2316 = v2303;
                                    }

                                    v2317 = v2312;
                                    v2318 = v2316;
                                }
                                else
                                {
                                    v2317 = 0;
                                    v2318 = static_cast<std::int64_t>(0LL);
                                }

                                v2319 = v2317;
                                v2320 = v2318;
                            }
                            else
                            {
                                v2319 = 0;
                                v2320 = static_cast<std::int64_t>(0LL);
                            }

                            std::get<0>(v2297[v2298]) = v2319;
                            std::get<1>(v2297[v2298]) = v2320;
                        }

                        std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v2321;
                        for (std::size_t v2322 = 0; v2322 < 9; ++v2322)
                        {
                            const size_t v2323 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                            const bool v2324 = !input.m_settings.m_arp.m_clock[v2323].m_present;
                            const bool v2325 = (v2324 == true);
                            double v2589;
                            if (v2325)
                            {
                                const bool v2326 = (input.m_settings.m_arp.m_settings[v2322].m_cycle == true);
                                double v2408;
                                if (v2326)
                                {
                                    [[maybe_unused]] unsigned char loop_v2327;
                                    loop_v2327 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2328 = 0; v2328 < 8; ++v2328)
                                    {
                                        const bool v2329 = (((((input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_gate) >> v2328) & 1u) != 0) == true);
                                        unsigned char v2333;
                                        if (v2329)
                                        {
                                            const size_t v2330 = static_cast<size_t>(loop_v2327);
                                            const size_t v2331 = (static_cast<size_t>(v2330) + static_cast<size_t>(1));
                                            const unsigned char v2332 = static_cast<unsigned char>((static_cast<unsigned long long>(v2331)) & 127ULL);
                                            v2333 = v2332;
                                        }
                                        else
                                        {
                                            v2333 = loop_v2327;
                                        }

                                        loop_v2327 = v2333;
                                    }

                                    const size_t v2334 = static_cast<size_t>(loop_v2327);
                                    const bool v2335 = (input.m_settings.m_arp.m_settings[v2322].m_retro == true);
                                    std::int64_t v2338;
                                    if (v2335)
                                    {
                                        const std::int64_t v2336 = static_cast<std::int64_t>(v2334);
                                        const std::int64_t v2337 = (static_cast<std::int64_t>(v2336) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2338 = v2337;
                                    }
                                    else
                                    {
                                        v2338 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2339 = static_cast<double>(v2338);
                                    const double v2340 = (v2339 * input.m_settings.m_arp.m_settings[v2322].m_interval);
                                    const double v2341 = (input.m_settings.m_arp.m_settings[v2322].m_offset + v2340);
                                    const double v2342 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2343 = (v2342 * input.m_settings.m_arp.m_settings[v2322].m_pageInterval);
                                    const double v2344 = (v2341 + v2343);
                                    [[maybe_unused]] unsigned char loop_v2345;
                                    loop_v2345 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2346 = 0; v2346 < 8; ++v2346)
                                    {
                                        const bool v2347 = (((((input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_gate) >> v2346) & 1u) != 0) == true);
                                        unsigned char v2351;
                                        if (v2347)
                                        {
                                            const size_t v2348 = static_cast<size_t>(loop_v2345);
                                            const size_t v2349 = (static_cast<size_t>(v2348) + static_cast<size_t>(1));
                                            const unsigned char v2350 = static_cast<unsigned char>((static_cast<unsigned long long>(v2349)) & 127ULL);
                                            v2351 = v2350;
                                        }
                                        else
                                        {
                                            v2351 = loop_v2345;
                                        }

                                        loop_v2345 = v2351;
                                    }

                                    const size_t v2352 = static_cast<size_t>(loop_v2345);
                                    const bool v2353 = (input.m_settings.m_arp.m_settings[v2322].m_retro == true);
                                    std::int64_t v2356;
                                    if (v2353)
                                    {
                                        const std::int64_t v2354 = static_cast<std::int64_t>(v2352);
                                        const std::int64_t v2355 = (static_cast<std::int64_t>(v2354) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2356 = v2355;
                                    }
                                    else
                                    {
                                        v2356 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2357 = static_cast<double>(v2356);
                                    const double v2358 = (v2357 * input.m_settings.m_arp.m_settings[v2322].m_interval);
                                    const double v2359 = (input.m_settings.m_arp.m_settings[v2322].m_offset + v2358);
                                    const double v2360 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2361 = (v2360 * input.m_settings.m_arp.m_settings[v2322].m_pageInterval);
                                    const double v2362 = (v2359 + v2361);
                                    const double v2363 = (v2362 / 0x10000000000000p-51);
                                    const double v2364 = std::floor(v2363);
                                    const double v2365 = (0x10000000000000p-51 * v2364);
                                    const double v2366 = (v2344 - v2365);
                                    const bool v2367 = (1.0 < v2366);
                                    double v2369;
                                    if (v2367)
                                    {
                                        const double v2368 = (0x10000000000000p-51 - v2366);
                                        v2369 = v2368;
                                    }
                                    else
                                    {
                                        v2369 = v2366;
                                    }

                                    v2408 = v2369;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v2370;
                                    loop_v2370 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2371 = 0; v2371 < 8; ++v2371)
                                    {
                                        const bool v2372 = (((((input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_gate) >> v2371) & 1u) != 0) == true);
                                        unsigned char v2376;
                                        if (v2372)
                                        {
                                            const size_t v2373 = static_cast<size_t>(loop_v2370);
                                            const size_t v2374 = (static_cast<size_t>(v2373) + static_cast<size_t>(1));
                                            const unsigned char v2375 = static_cast<unsigned char>((static_cast<unsigned long long>(v2374)) & 127ULL);
                                            v2376 = v2375;
                                        }
                                        else
                                        {
                                            v2376 = loop_v2370;
                                        }

                                        loop_v2370 = v2376;
                                    }

                                    const size_t v2377 = static_cast<size_t>(loop_v2370);
                                    const bool v2378 = (input.m_settings.m_arp.m_settings[v2322].m_retro == true);
                                    std::int64_t v2381;
                                    if (v2378)
                                    {
                                        const std::int64_t v2379 = static_cast<std::int64_t>(v2377);
                                        const std::int64_t v2380 = (static_cast<std::int64_t>(v2379) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2381 = v2380;
                                    }
                                    else
                                    {
                                        v2381 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2382 = static_cast<double>(v2381);
                                    const double v2383 = (v2382 * input.m_settings.m_arp.m_settings[v2322].m_interval);
                                    const double v2384 = (input.m_settings.m_arp.m_settings[v2322].m_offset + v2383);
                                    const double v2385 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2386 = (v2385 * input.m_settings.m_arp.m_settings[v2322].m_pageInterval);
                                    const double v2387 = (v2384 + v2386);
                                    [[maybe_unused]] unsigned char loop_v2388;
                                    loop_v2388 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2389 = 0; v2389 < 8; ++v2389)
                                    {
                                        const bool v2390 = (((((input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_gate) >> v2389) & 1u) != 0) == true);
                                        unsigned char v2394;
                                        if (v2390)
                                        {
                                            const size_t v2391 = static_cast<size_t>(loop_v2388);
                                            const size_t v2392 = (static_cast<size_t>(v2391) + static_cast<size_t>(1));
                                            const unsigned char v2393 = static_cast<unsigned char>((static_cast<unsigned long long>(v2392)) & 127ULL);
                                            v2394 = v2393;
                                        }
                                        else
                                        {
                                            v2394 = loop_v2388;
                                        }

                                        loop_v2388 = v2394;
                                    }

                                    const size_t v2395 = static_cast<size_t>(loop_v2388);
                                    const bool v2396 = (input.m_settings.m_arp.m_settings[v2322].m_retro == true);
                                    std::int64_t v2399;
                                    if (v2396)
                                    {
                                        const std::int64_t v2397 = static_cast<std::int64_t>(v2395);
                                        const std::int64_t v2398 = (static_cast<std::int64_t>(v2397) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2399 = v2398;
                                    }
                                    else
                                    {
                                        v2399 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2400 = static_cast<double>(v2399);
                                    const double v2401 = (v2400 * input.m_settings.m_arp.m_settings[v2322].m_interval);
                                    const double v2402 = (input.m_settings.m_arp.m_settings[v2322].m_offset + v2401);
                                    const double v2403 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2404 = (v2403 * input.m_settings.m_arp.m_settings[v2322].m_pageInterval);
                                    const double v2405 = (v2402 + v2404);
                                    const double v2406 = std::floor(v2405);
                                    const double v2407 = (v2387 - v2406);
                                    v2408 = v2407;
                                }

                                const bool v2409 = (input.m_settings.m_arp.m_settings[v2322].m_invert == true);
                                double v2411;
                                if (v2409)
                                {
                                    const double v2410 = (1.0 - v2408);
                                    v2411 = v2410;
                                }
                                else
                                {
                                    v2411 = v2408;
                                }

                                const double v2412 = (input.m_settings.m_arp.m_settings[v2322].m_max - input.m_settings.m_arp.m_settings[v2322].m_min);
                                const double v2413 = (v2411 * v2412);
                                const double v2414 = (input.m_settings.m_arp.m_settings[v2322].m_min + v2413);
                                v2589 = v2414;
                            }
                            else
                            {
                                const std::int64_t v2415 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_size);
                                const size_t v2416 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                                const std::int64_t v2417 = CodegenInteger::FloorMod(std::get<1>(v2297[v2283[v2416]]), v2415);
                                const size_t v2418 = static_cast<size_t>(v2417);
                                const std::int64_t v2419 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_size);
                                const size_t v2420 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                                const std::int64_t v2421 = CodegenInteger::FloorDiv(std::get<1>(v2297[v2283[v2420]]), v2419);
                                [[maybe_unused]] unsigned char loop_v2422;
                                loop_v2422 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v2423 = 0; v2423 < 8; ++v2423)
                                {
                                    const bool v2424 = (v2423 <= v2418);
                                    bool v2425;
                                    if (v2424)
                                    {
                                        v2425 = true;
                                    }
                                    else
                                    {
                                        v2425 = false;
                                    }

                                    bool v2426;
                                    if (v2425)
                                    {
                                        v2426 = ((((input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_gate) >> v2423) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v2426 = false;
                                    }

                                    const bool v2427 = (v2426 == true);
                                    unsigned char v2431;
                                    if (v2427)
                                    {
                                        const size_t v2428 = static_cast<size_t>(loop_v2422);
                                        const size_t v2429 = (static_cast<size_t>(v2428) + static_cast<size_t>(1));
                                        const unsigned char v2430 = static_cast<unsigned char>((static_cast<unsigned long long>(v2429)) & 127ULL);
                                        v2431 = v2430;
                                    }
                                    else
                                    {
                                        v2431 = loop_v2422;
                                    }

                                    loop_v2422 = v2431;
                                }

                                const size_t v2432 = static_cast<size_t>(loop_v2422);
                                const std::int64_t v2433 = static_cast<std::int64_t>(v2432);
                                const std::int64_t v2434 = (static_cast<std::int64_t>(v2433) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const bool v2435 = (((((input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_gate) >> v2418) & 1u) != 0) == true);
                                std::int64_t v2498;
                                std::int64_t v2499;
                                if (v2435)
                                {
                                    v2498 = v2421;
                                    v2499 = v2434;
                                }
                                else
                                {
                                    const size_t v2436 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_size));
                                    const size_t v2437 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                                    const bool v2438 = (std::get<0>(v2297[v2283[v2437]]) == 0);
                                    bool v2439;
                                    if (v2438)
                                    {
                                        v2439 = true;
                                    }
                                    else
                                    {
                                        v2439 = false;
                                    }

                                    const bool v2440 = (v2439 == true);
                                    size_t v2445;
                                    if (v2440)
                                    {
                                        v2445 = input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_size;
                                    }
                                    else
                                    {
                                        const size_t v2441 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                                        const bool v2442 = (v2436 <= std::get<0>(v2297[v2283[v2441]]));
                                        size_t v2444;
                                        if (v2442)
                                        {
                                            v2444 = v2436;
                                        }
                                        else
                                        {
                                            const size_t v2443 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                                            v2444 = std::get<0>(v2297[v2283[v2443]]);
                                        }

                                        v2445 = v2444;
                                    }

                                    struct loop_v2446_Type
                                    {
                                        size_t m_rhythmSlot;
                                        std::int64_t m_motivePosition;
                                        std::int64_t m_noteIndex;
                                    };

                                    [[maybe_unused]] loop_v2446_Type loop_v2446;
                                    loop_v2446.m_rhythmSlot = v2418;
                                    loop_v2446.m_motivePosition = static_cast<std::int64_t>(0LL);
                                    loop_v2446.m_noteIndex = static_cast<std::int64_t>(0LL);
                                    for (std::size_t v2447 = 0; v2447 < 15; ++v2447)
                                    {
                                        const size_t v2448 = (static_cast<size_t>(15) - static_cast<size_t>(v2447));
                                        const bool v2449 = (v2448 < v2445);
                                        size_t v2494;
                                        std::int64_t v2495;
                                        std::int64_t v2496;
                                        if (v2449)
                                        {
                                            const std::int64_t v2450 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_size);
                                            const std::int64_t v2451 = static_cast<std::int64_t>(v2448);
                                            const size_t v2452 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                                            const std::int64_t v2453 = (static_cast<std::int64_t>(std::get<1>(v2297[v2283[v2452]])) - static_cast<std::int64_t>(v2451));
                                            const size_t v2454 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                                            const bool v2455 = (0 < std::get<0>(v2297[v2283[v2454]]));
                                            std::int64_t v2461;
                                            if (v2455)
                                            {
                                                const bool v2456 = (v2453 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v2460;
                                                if (v2456)
                                                {
                                                    const size_t v2457 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                                                    const std::int64_t v2458 = static_cast<std::int64_t>(std::get<0>(v2297[v2283[v2457]]));
                                                    const std::int64_t v2459 = (static_cast<std::int64_t>(v2453) + static_cast<std::int64_t>(v2458));
                                                    v2460 = v2459;
                                                }
                                                else
                                                {
                                                    v2460 = v2453;
                                                }

                                                v2461 = v2460;
                                            }
                                            else
                                            {
                                                v2461 = v2453;
                                            }

                                            const std::int64_t v2462 = CodegenInteger::FloorMod(v2461, v2450);
                                            const size_t v2463 = static_cast<size_t>(v2462);
                                            const std::int64_t v2464 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_size);
                                            const std::int64_t v2465 = static_cast<std::int64_t>(v2448);
                                            const size_t v2466 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                                            const std::int64_t v2467 = (static_cast<std::int64_t>(std::get<1>(v2297[v2283[v2466]])) - static_cast<std::int64_t>(v2465));
                                            const size_t v2468 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                                            const bool v2469 = (0 < std::get<0>(v2297[v2283[v2468]]));
                                            std::int64_t v2475;
                                            if (v2469)
                                            {
                                                const bool v2470 = (v2467 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v2474;
                                                if (v2470)
                                                {
                                                    const size_t v2471 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                                                    const std::int64_t v2472 = static_cast<std::int64_t>(std::get<0>(v2297[v2283[v2471]]));
                                                    const std::int64_t v2473 = (static_cast<std::int64_t>(v2467) + static_cast<std::int64_t>(v2472));
                                                    v2474 = v2473;
                                                }
                                                else
                                                {
                                                    v2474 = v2467;
                                                }

                                                v2475 = v2474;
                                            }
                                            else
                                            {
                                                v2475 = v2467;
                                            }

                                            const std::int64_t v2476 = CodegenInteger::FloorDiv(v2475, v2464);
                                            [[maybe_unused]] unsigned char loop_v2477;
                                            loop_v2477 = static_cast<unsigned char>(0ULL);
                                            for (std::size_t v2478 = 0; v2478 < 8; ++v2478)
                                            {
                                                const bool v2479 = (v2478 <= v2463);
                                                bool v2480;
                                                if (v2479)
                                                {
                                                    v2480 = true;
                                                }
                                                else
                                                {
                                                    v2480 = false;
                                                }

                                                bool v2481;
                                                if (v2480)
                                                {
                                                    v2481 = ((((input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_gate) >> v2478) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v2481 = false;
                                                }

                                                const bool v2482 = (v2481 == true);
                                                unsigned char v2486;
                                                if (v2482)
                                                {
                                                    const size_t v2483 = static_cast<size_t>(loop_v2477);
                                                    const size_t v2484 = (static_cast<size_t>(v2483) + static_cast<size_t>(1));
                                                    const unsigned char v2485 = static_cast<unsigned char>((static_cast<unsigned long long>(v2484)) & 127ULL);
                                                    v2486 = v2485;
                                                }
                                                else
                                                {
                                                    v2486 = loop_v2477;
                                                }

                                                loop_v2477 = v2486;
                                            }

                                            const size_t v2487 = static_cast<size_t>(loop_v2477);
                                            const std::int64_t v2488 = static_cast<std::int64_t>(v2487);
                                            const std::int64_t v2489 = (static_cast<std::int64_t>(v2488) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const bool v2490 = (((((input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_gate) >> v2463) & 1u) != 0) == true);
                                            size_t v2491;
                                            std::int64_t v2492;
                                            std::int64_t v2493;
                                            if (v2490)
                                            {
                                                v2491 = v2463;
                                                v2492 = v2476;
                                                v2493 = v2489;
                                            }
                                            else
                                            {
                                                v2491 = loop_v2446.m_rhythmSlot;
                                                v2492 = loop_v2446.m_motivePosition;
                                                v2493 = loop_v2446.m_noteIndex;
                                            }

                                            v2494 = v2491;
                                            v2495 = v2492;
                                            v2496 = v2493;
                                        }
                                        else
                                        {
                                            v2494 = loop_v2446.m_rhythmSlot;
                                            v2495 = loop_v2446.m_motivePosition;
                                            v2496 = loop_v2446.m_noteIndex;
                                        }

                                        loop_v2446.m_rhythmSlot = v2494;
                                        loop_v2446.m_motivePosition = v2495;
                                        loop_v2446.m_noteIndex = v2496;
                                    }

                                    v2498 = loop_v2446.m_motivePosition;
                                    v2499 = loop_v2446.m_noteIndex;
                                }

                                const bool v2500 = (input.m_settings.m_arp.m_settings[v2322].m_cycle == true);
                                double v2582;
                                if (v2500)
                                {
                                    [[maybe_unused]] unsigned char loop_v2501;
                                    loop_v2501 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2502 = 0; v2502 < 8; ++v2502)
                                    {
                                        const bool v2503 = (((((input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_gate) >> v2502) & 1u) != 0) == true);
                                        unsigned char v2507;
                                        if (v2503)
                                        {
                                            const size_t v2504 = static_cast<size_t>(loop_v2501);
                                            const size_t v2505 = (static_cast<size_t>(v2504) + static_cast<size_t>(1));
                                            const unsigned char v2506 = static_cast<unsigned char>((static_cast<unsigned long long>(v2505)) & 127ULL);
                                            v2507 = v2506;
                                        }
                                        else
                                        {
                                            v2507 = loop_v2501;
                                        }

                                        loop_v2501 = v2507;
                                    }

                                    const size_t v2508 = static_cast<size_t>(loop_v2501);
                                    const bool v2509 = (input.m_settings.m_arp.m_settings[v2322].m_retro == true);
                                    std::int64_t v2512;
                                    if (v2509)
                                    {
                                        const std::int64_t v2510 = static_cast<std::int64_t>(v2508);
                                        const std::int64_t v2511 = (static_cast<std::int64_t>(v2510) - static_cast<std::int64_t>(v2499));
                                        v2512 = v2511;
                                    }
                                    else
                                    {
                                        v2512 = v2499;
                                    }

                                    const double v2513 = static_cast<double>(v2512);
                                    const double v2514 = (v2513 * input.m_settings.m_arp.m_settings[v2322].m_interval);
                                    const double v2515 = (input.m_settings.m_arp.m_settings[v2322].m_offset + v2514);
                                    const double v2516 = static_cast<double>(v2498);
                                    const double v2517 = (v2516 * input.m_settings.m_arp.m_settings[v2322].m_pageInterval);
                                    const double v2518 = (v2515 + v2517);
                                    [[maybe_unused]] unsigned char loop_v2519;
                                    loop_v2519 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2520 = 0; v2520 < 8; ++v2520)
                                    {
                                        const bool v2521 = (((((input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_gate) >> v2520) & 1u) != 0) == true);
                                        unsigned char v2525;
                                        if (v2521)
                                        {
                                            const size_t v2522 = static_cast<size_t>(loop_v2519);
                                            const size_t v2523 = (static_cast<size_t>(v2522) + static_cast<size_t>(1));
                                            const unsigned char v2524 = static_cast<unsigned char>((static_cast<unsigned long long>(v2523)) & 127ULL);
                                            v2525 = v2524;
                                        }
                                        else
                                        {
                                            v2525 = loop_v2519;
                                        }

                                        loop_v2519 = v2525;
                                    }

                                    const size_t v2526 = static_cast<size_t>(loop_v2519);
                                    const bool v2527 = (input.m_settings.m_arp.m_settings[v2322].m_retro == true);
                                    std::int64_t v2530;
                                    if (v2527)
                                    {
                                        const std::int64_t v2528 = static_cast<std::int64_t>(v2526);
                                        const std::int64_t v2529 = (static_cast<std::int64_t>(v2528) - static_cast<std::int64_t>(v2499));
                                        v2530 = v2529;
                                    }
                                    else
                                    {
                                        v2530 = v2499;
                                    }

                                    const double v2531 = static_cast<double>(v2530);
                                    const double v2532 = (v2531 * input.m_settings.m_arp.m_settings[v2322].m_interval);
                                    const double v2533 = (input.m_settings.m_arp.m_settings[v2322].m_offset + v2532);
                                    const double v2534 = static_cast<double>(v2498);
                                    const double v2535 = (v2534 * input.m_settings.m_arp.m_settings[v2322].m_pageInterval);
                                    const double v2536 = (v2533 + v2535);
                                    const double v2537 = (v2536 / 0x10000000000000p-51);
                                    const double v2538 = std::floor(v2537);
                                    const double v2539 = (0x10000000000000p-51 * v2538);
                                    const double v2540 = (v2518 - v2539);
                                    const bool v2541 = (1.0 < v2540);
                                    double v2543;
                                    if (v2541)
                                    {
                                        const double v2542 = (0x10000000000000p-51 - v2540);
                                        v2543 = v2542;
                                    }
                                    else
                                    {
                                        v2543 = v2540;
                                    }

                                    v2582 = v2543;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v2544;
                                    loop_v2544 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2545 = 0; v2545 < 8; ++v2545)
                                    {
                                        const bool v2546 = (((((input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_gate) >> v2545) & 1u) != 0) == true);
                                        unsigned char v2550;
                                        if (v2546)
                                        {
                                            const size_t v2547 = static_cast<size_t>(loop_v2544);
                                            const size_t v2548 = (static_cast<size_t>(v2547) + static_cast<size_t>(1));
                                            const unsigned char v2549 = static_cast<unsigned char>((static_cast<unsigned long long>(v2548)) & 127ULL);
                                            v2550 = v2549;
                                        }
                                        else
                                        {
                                            v2550 = loop_v2544;
                                        }

                                        loop_v2544 = v2550;
                                    }

                                    const size_t v2551 = static_cast<size_t>(loop_v2544);
                                    const bool v2552 = (input.m_settings.m_arp.m_settings[v2322].m_retro == true);
                                    std::int64_t v2555;
                                    if (v2552)
                                    {
                                        const std::int64_t v2553 = static_cast<std::int64_t>(v2551);
                                        const std::int64_t v2554 = (static_cast<std::int64_t>(v2553) - static_cast<std::int64_t>(v2499));
                                        v2555 = v2554;
                                    }
                                    else
                                    {
                                        v2555 = v2499;
                                    }

                                    const double v2556 = static_cast<double>(v2555);
                                    const double v2557 = (v2556 * input.m_settings.m_arp.m_settings[v2322].m_interval);
                                    const double v2558 = (input.m_settings.m_arp.m_settings[v2322].m_offset + v2557);
                                    const double v2559 = static_cast<double>(v2498);
                                    const double v2560 = (v2559 * input.m_settings.m_arp.m_settings[v2322].m_pageInterval);
                                    const double v2561 = (v2558 + v2560);
                                    [[maybe_unused]] unsigned char loop_v2562;
                                    loop_v2562 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2563 = 0; v2563 < 8; ++v2563)
                                    {
                                        const bool v2564 = (((((input.m_settings.m_arp.m_settings[v2322].m_rhythm.m_gate) >> v2563) & 1u) != 0) == true);
                                        unsigned char v2568;
                                        if (v2564)
                                        {
                                            const size_t v2565 = static_cast<size_t>(loop_v2562);
                                            const size_t v2566 = (static_cast<size_t>(v2565) + static_cast<size_t>(1));
                                            const unsigned char v2567 = static_cast<unsigned char>((static_cast<unsigned long long>(v2566)) & 127ULL);
                                            v2568 = v2567;
                                        }
                                        else
                                        {
                                            v2568 = loop_v2562;
                                        }

                                        loop_v2562 = v2568;
                                    }

                                    const size_t v2569 = static_cast<size_t>(loop_v2562);
                                    const bool v2570 = (input.m_settings.m_arp.m_settings[v2322].m_retro == true);
                                    std::int64_t v2573;
                                    if (v2570)
                                    {
                                        const std::int64_t v2571 = static_cast<std::int64_t>(v2569);
                                        const std::int64_t v2572 = (static_cast<std::int64_t>(v2571) - static_cast<std::int64_t>(v2499));
                                        v2573 = v2572;
                                    }
                                    else
                                    {
                                        v2573 = v2499;
                                    }

                                    const double v2574 = static_cast<double>(v2573);
                                    const double v2575 = (v2574 * input.m_settings.m_arp.m_settings[v2322].m_interval);
                                    const double v2576 = (input.m_settings.m_arp.m_settings[v2322].m_offset + v2575);
                                    const double v2577 = static_cast<double>(v2498);
                                    const double v2578 = (v2577 * input.m_settings.m_arp.m_settings[v2322].m_pageInterval);
                                    const double v2579 = (v2576 + v2578);
                                    const double v2580 = std::floor(v2579);
                                    const double v2581 = (v2561 - v2580);
                                    v2582 = v2581;
                                }

                                const bool v2583 = (input.m_settings.m_arp.m_settings[v2322].m_invert == true);
                                double v2585;
                                if (v2583)
                                {
                                    const double v2584 = (1.0 - v2582);
                                    v2585 = v2584;
                                }
                                else
                                {
                                    v2585 = v2582;
                                }

                                const double v2586 = (input.m_settings.m_arp.m_settings[v2322].m_max - input.m_settings.m_arp.m_settings[v2322].m_min);
                                const double v2587 = (v2585 * v2586);
                                const double v2588 = (input.m_settings.m_arp.m_settings[v2322].m_min + v2587);
                                v2589 = v2588;
                            }

                            const size_t v2590 = (static_cast<size_t>(v2322) / static_cast<size_t>(3));
                            [[maybe_unused]] const auto v2591 = SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd, v2322, loop_v2251, v2589);
                            std::get<0>(std::get<0>(v2321[v2322])) = v1908;
                            std::get<1>(std::get<0>(v2321[v2322])) = loop_v2251;
                            std::get<0>(std::get<2>(std::get<0>(v2321[v2322]))) = std::get<0>(v2297[v2283[v2590]]);
                            std::get<1>(std::get<2>(std::get<0>(v2321[v2322]))) = std::get<1>(v2297[v2283[v2590]]);
                            std::get<1>(v2321[v2322]) = v2589;
                            std::get<0>(std::get<0>(std::get<2>(v2321[v2322])))[0] = v2591.m_selectedSection.m_high[0];
                            std::get<0>(std::get<0>(std::get<2>(v2321[v2322])))[1] = v2591.m_selectedSection.m_high[1];
                            std::get<0>(std::get<0>(std::get<2>(v2321[v2322])))[2] = v2591.m_selectedSection.m_high[2];
                            std::get<1>(std::get<0>(std::get<2>(v2321[v2322])))[0] = v2591.m_selectedSection.m_total[0];
                            std::get<1>(std::get<0>(std::get<2>(v2321[v2322])))[1] = v2591.m_selectedSection.m_total[1];
                            std::get<1>(std::get<0>(std::get<2>(v2321[v2322])))[2] = v2591.m_selectedSection.m_total[2];
                            std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2321[v2322])))) = v2591.m_value.m_fraction.m_numerator;
                            std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2321[v2322])))) = v2591.m_value.m_fraction.m_denominator;
                            std::get<1>(std::get<1>(std::get<2>(v2321[v2322]))) = v2591.m_value.m_octave;
                            std::get<2>(std::get<1>(std::get<2>(v2321[v2322]))) = v2591.m_value.m_fractionOctaves;
                        }

                        std::array<std::tuple<bool, bool>, 9> v2592;
                        for (std::size_t v2593 = 0; v2593 < 9; ++v2593)
                        {
                            const unsigned char v2594 = state.m_logic.m_snd.m_chooser[v2593].m_lens;
                            const bool v2597 = (((static_cast<unsigned long long>(v2594) >> 0) & 1u) != 0);
                            bool v2606;
                            if (v2597)
                            {
                                bool v2605;
                                if (input.m_change.m_previousTick.m_present)
                                {
                                    const std::int64_t v2598 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                                    const std::int64_t v2599 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2598);
                                    const std::int64_t v2600 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                                    const std::int64_t v2601 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2600);
                                    const bool v2602 = (v2599 == v2601);
                                    bool v2603;
                                    if (v2602)
                                    {
                                        v2603 = true;
                                    }
                                    else
                                    {
                                        v2603 = false;
                                    }

                                    const bool v2604 = !v2603;
                                    v2605 = v2604;
                                }
                                else
                                {
                                    v2605 = false;
                                }

                                v2606 = v2605;
                            }
                            else
                            {
                                v2606 = false;
                            }

                            bool v2662;
                            if (v2606)
                            {
                                v2662 = true;
                            }
                            else
                            {
                                const bool v2607 = (((static_cast<unsigned long long>(v2594) >> 1) & 1u) != 0);
                                bool v2616;
                                if (v2607)
                                {
                                    bool v2615;
                                    if (input.m_change.m_previousTick.m_present)
                                    {
                                        const std::int64_t v2608 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                                        const std::int64_t v2609 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2608);
                                        const std::int64_t v2610 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                                        const std::int64_t v2611 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2610);
                                        const bool v2612 = (v2609 == v2611);
                                        bool v2613;
                                        if (v2612)
                                        {
                                            v2613 = true;
                                        }
                                        else
                                        {
                                            v2613 = false;
                                        }

                                        const bool v2614 = !v2613;
                                        v2615 = v2614;
                                    }
                                    else
                                    {
                                        v2615 = false;
                                    }

                                    v2616 = v2615;
                                }
                                else
                                {
                                    v2616 = false;
                                }

                                bool v2661;
                                if (v2616)
                                {
                                    v2661 = true;
                                }
                                else
                                {
                                    const bool v2617 = (((static_cast<unsigned long long>(v2594) >> 2) & 1u) != 0);
                                    bool v2626;
                                    if (v2617)
                                    {
                                        bool v2625;
                                        if (input.m_change.m_previousTick.m_present)
                                        {
                                            const std::int64_t v2618 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                            const std::int64_t v2619 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2618);
                                            const std::int64_t v2620 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                            const std::int64_t v2621 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2620);
                                            const bool v2622 = (v2619 == v2621);
                                            bool v2623;
                                            if (v2622)
                                            {
                                                v2623 = true;
                                            }
                                            else
                                            {
                                                v2623 = false;
                                            }

                                            const bool v2624 = !v2623;
                                            v2625 = v2624;
                                        }
                                        else
                                        {
                                            v2625 = false;
                                        }

                                        v2626 = v2625;
                                    }
                                    else
                                    {
                                        v2626 = false;
                                    }

                                    bool v2660;
                                    if (v2626)
                                    {
                                        v2660 = true;
                                    }
                                    else
                                    {
                                        const bool v2627 = (((static_cast<unsigned long long>(v2594) >> 3) & 1u) != 0);
                                        bool v2636;
                                        if (v2627)
                                        {
                                            bool v2635;
                                            if (input.m_change.m_previousTick.m_present)
                                            {
                                                const std::int64_t v2628 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                                const std::int64_t v2629 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2628);
                                                const std::int64_t v2630 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                                const std::int64_t v2631 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2630);
                                                const bool v2632 = (v2629 == v2631);
                                                bool v2633;
                                                if (v2632)
                                                {
                                                    v2633 = true;
                                                }
                                                else
                                                {
                                                    v2633 = false;
                                                }

                                                const bool v2634 = !v2633;
                                                v2635 = v2634;
                                            }
                                            else
                                            {
                                                v2635 = false;
                                            }

                                            v2636 = v2635;
                                        }
                                        else
                                        {
                                            v2636 = false;
                                        }

                                        bool v2659;
                                        if (v2636)
                                        {
                                            v2659 = true;
                                        }
                                        else
                                        {
                                            const bool v2637 = (((static_cast<unsigned long long>(v2594) >> 4) & 1u) != 0);
                                            bool v2646;
                                            if (v2637)
                                            {
                                                bool v2645;
                                                if (input.m_change.m_previousTick.m_present)
                                                {
                                                    const std::int64_t v2638 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                                    const std::int64_t v2639 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2638);
                                                    const std::int64_t v2640 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                                    const std::int64_t v2641 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2640);
                                                    const bool v2642 = (v2639 == v2641);
                                                    bool v2643;
                                                    if (v2642)
                                                    {
                                                        v2643 = true;
                                                    }
                                                    else
                                                    {
                                                        v2643 = false;
                                                    }

                                                    const bool v2644 = !v2643;
                                                    v2645 = v2644;
                                                }
                                                else
                                                {
                                                    v2645 = false;
                                                }

                                                v2646 = v2645;
                                            }
                                            else
                                            {
                                                v2646 = false;
                                            }

                                            bool v2658;
                                            if (v2646)
                                            {
                                                v2658 = true;
                                            }
                                            else
                                            {
                                                const bool v2647 = (((static_cast<unsigned long long>(v2594) >> 5) & 1u) != 0);
                                                bool v2656;
                                                if (v2647)
                                                {
                                                    bool v2655;
                                                    if (input.m_change.m_previousTick.m_present)
                                                    {
                                                        const std::int64_t v2648 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                                        const std::int64_t v2649 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2648);
                                                        const std::int64_t v2650 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                                        const std::int64_t v2651 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2650);
                                                        const bool v2652 = (v2649 == v2651);
                                                        bool v2653;
                                                        if (v2652)
                                                        {
                                                            v2653 = true;
                                                        }
                                                        else
                                                        {
                                                            v2653 = false;
                                                        }

                                                        const bool v2654 = !v2653;
                                                        v2655 = v2654;
                                                    }
                                                    else
                                                    {
                                                        v2655 = false;
                                                    }

                                                    v2656 = v2655;
                                                }
                                                else
                                                {
                                                    v2656 = false;
                                                }

                                                bool v2657;
                                                if (v2656)
                                                {
                                                    v2657 = true;
                                                }
                                                else
                                                {
                                                    v2657 = false;
                                                }

                                                v2658 = v2657;
                                            }

                                            v2659 = v2658;
                                        }

                                        v2660 = v2659;
                                    }

                                    v2661 = v2660;
                                }

                                v2662 = v2661;
                            }

                            const size_t v2663 = (static_cast<size_t>(v2593) / static_cast<size_t>(3));
                            bool v2672;
                            if (input.m_settings.m_arp.m_clock[v2663].m_present)
                            {
                                bool v2671;
                                if (input.m_change.m_previousTick.m_present)
                                {
                                    const std::int64_t v2664 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2663].m_value]);
                                    const std::int64_t v2665 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2664);
                                    const std::int64_t v2666 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2663].m_value]);
                                    const std::int64_t v2667 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2666);
                                    const bool v2668 = (v2665 == v2667);
                                    bool v2669;
                                    if (v2668)
                                    {
                                        v2669 = true;
                                    }
                                    else
                                    {
                                        v2669 = false;
                                    }

                                    const bool v2670 = !v2669;
                                    v2671 = v2670;
                                }
                                else
                                {
                                    v2671 = false;
                                }

                                v2672 = v2671;
                            }
                            else
                            {
                                v2672 = false;
                            }

                            bool v2673;
                            if (v2662)
                            {
                                v2673 = true;
                            }
                            else
                            {
                                v2673 = v2672;
                            }

                            bool v2682;
                            if (v2673)
                            {
                                const bool v2674 = (std::get<1>(std::get<1>(std::get<2>(v1980[v2593]))) == std::get<1>(std::get<1>(std::get<2>(v2321[v2593]))));
                                bool v2675;
                                if (v2674)
                                {
                                    v2675 = true;
                                }
                                else
                                {
                                    v2675 = false;
                                }

                                bool v2680;
                                if (v2675)
                                {
                                    const size_t v2676 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(v1980[v2593]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2321[v2593]))))));
                                    const size_t v2677 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2321[v2593]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(v1980[v2593]))))));
                                    const bool v2678 = (v2676 == v2677);
                                    bool v2679;
                                    if (v2678)
                                    {
                                        v2679 = true;
                                    }
                                    else
                                    {
                                        v2679 = false;
                                    }

                                    v2680 = v2679;
                                }
                                else
                                {
                                    v2680 = false;
                                }

                                const bool v2681 = !v2680;
                                v2682 = v2681;
                            }
                            else
                            {
                                v2682 = false;
                            }

                            bool v2686;
                            if (v2672)
                            {
                                const std::int64_t v2683 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2593].m_rhythm.m_size);
                                const std::int64_t v2684 = CodegenInteger::FloorMod(std::get<1>(std::get<2>(std::get<0>(v2321[v2593]))), v2683);
                                const size_t v2685 = static_cast<size_t>(v2684);
                                v2686 = ((((input.m_settings.m_arp.m_settings[v2593].m_rhythm.m_gate) >> v2685) & 1u) != 0);
                            }
                            else
                            {
                                v2686 = false;
                            }

                            std::get<0>(v2592[v2593]) = v2682;
                            std::get<1>(v2592[v2593]) = v2686;
                        }

                        std::array<bool, 9> v2687;
                        for (std::size_t v2688 = 0; v2688 < 9; ++v2688)
                        {
                            v2687[v2688] = false;
                        }

                        [[maybe_unused]] std::array<bool, 9> loop_v2689;
                        loop_v2689 = v2687;
                        for (std::size_t v2690 = 0; v2690 < 9; ++v2690)
                        {
                            const size_t v2691 = (static_cast<size_t>(v2690) / static_cast<size_t>(3));
                            const size_t v2692 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                            const bool v2693 = (0 < v2690);
                            bool v2694;
                            if (v2693)
                            {
                                v2694 = true;
                            }
                            else
                            {
                                v2694 = false;
                            }

                            bool v2700;
                            if (v2694)
                            {
                                const bool v2695 = (v2692 == v2691);
                                bool v2696;
                                if (v2695)
                                {
                                    v2696 = true;
                                }
                                else
                                {
                                    v2696 = false;
                                }

                                const bool v2697 = !v2696;
                                bool v2699;
                                if (v2697)
                                {
                                    v2699 = true;
                                }
                                else
                                {
                                    const bool v2698 = !input.m_settings.m_routing.m_unisonMaster[v2691].m_present;
                                    v2699 = v2698;
                                }

                                v2700 = v2699;
                            }
                            else
                            {
                                v2700 = false;
                            }

                            bool v2701;
                            if (v2700)
                            {
                                v2701 = ((((input.m_settings.m_routing.m_interrupts[v2691]) >> v2692) & 1u) != 0);
                            }
                            else
                            {
                                v2701 = false;
                            }

                            bool v2702;
                            if (v2701)
                            {
                                v2702 = loop_v2689[0];
                            }
                            else
                            {
                                v2702 = false;
                            }

                            bool v2704;
                            if (v2702)
                            {
                                const bool v2703 = !((((input.m_settings.m_routing.m_muted) >> 0) & 1u) != 0);
                                v2704 = v2703;
                            }
                            else
                            {
                                v2704 = false;
                            }

                            bool v2817;
                            if (v2704)
                            {
                                v2817 = true;
                            }
                            else
                            {
                                const size_t v2705 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                                const bool v2706 = (1 < v2690);
                                bool v2707;
                                if (v2706)
                                {
                                    v2707 = true;
                                }
                                else
                                {
                                    v2707 = false;
                                }

                                bool v2713;
                                if (v2707)
                                {
                                    const bool v2708 = (v2705 == v2691);
                                    bool v2709;
                                    if (v2708)
                                    {
                                        v2709 = true;
                                    }
                                    else
                                    {
                                        v2709 = false;
                                    }

                                    const bool v2710 = !v2709;
                                    bool v2712;
                                    if (v2710)
                                    {
                                        v2712 = true;
                                    }
                                    else
                                    {
                                        const bool v2711 = !input.m_settings.m_routing.m_unisonMaster[v2691].m_present;
                                        v2712 = v2711;
                                    }

                                    v2713 = v2712;
                                }
                                else
                                {
                                    v2713 = false;
                                }

                                bool v2714;
                                if (v2713)
                                {
                                    v2714 = ((((input.m_settings.m_routing.m_interrupts[v2691]) >> v2705) & 1u) != 0);
                                }
                                else
                                {
                                    v2714 = false;
                                }

                                bool v2715;
                                if (v2714)
                                {
                                    v2715 = loop_v2689[1];
                                }
                                else
                                {
                                    v2715 = false;
                                }

                                bool v2717;
                                if (v2715)
                                {
                                    const bool v2716 = !((((input.m_settings.m_routing.m_muted) >> 1) & 1u) != 0);
                                    v2717 = v2716;
                                }
                                else
                                {
                                    v2717 = false;
                                }

                                bool v2816;
                                if (v2717)
                                {
                                    v2816 = true;
                                }
                                else
                                {
                                    const size_t v2718 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                                    const bool v2719 = (2 < v2690);
                                    bool v2720;
                                    if (v2719)
                                    {
                                        v2720 = true;
                                    }
                                    else
                                    {
                                        v2720 = false;
                                    }

                                    bool v2726;
                                    if (v2720)
                                    {
                                        const bool v2721 = (v2718 == v2691);
                                        bool v2722;
                                        if (v2721)
                                        {
                                            v2722 = true;
                                        }
                                        else
                                        {
                                            v2722 = false;
                                        }

                                        const bool v2723 = !v2722;
                                        bool v2725;
                                        if (v2723)
                                        {
                                            v2725 = true;
                                        }
                                        else
                                        {
                                            const bool v2724 = !input.m_settings.m_routing.m_unisonMaster[v2691].m_present;
                                            v2725 = v2724;
                                        }

                                        v2726 = v2725;
                                    }
                                    else
                                    {
                                        v2726 = false;
                                    }

                                    bool v2727;
                                    if (v2726)
                                    {
                                        v2727 = ((((input.m_settings.m_routing.m_interrupts[v2691]) >> v2718) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v2727 = false;
                                    }

                                    bool v2728;
                                    if (v2727)
                                    {
                                        v2728 = loop_v2689[2];
                                    }
                                    else
                                    {
                                        v2728 = false;
                                    }

                                    bool v2730;
                                    if (v2728)
                                    {
                                        const bool v2729 = !((((input.m_settings.m_routing.m_muted) >> 2) & 1u) != 0);
                                        v2730 = v2729;
                                    }
                                    else
                                    {
                                        v2730 = false;
                                    }

                                    bool v2815;
                                    if (v2730)
                                    {
                                        v2815 = true;
                                    }
                                    else
                                    {
                                        const size_t v2731 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                                        const bool v2732 = (3 < v2690);
                                        bool v2733;
                                        if (v2732)
                                        {
                                            v2733 = true;
                                        }
                                        else
                                        {
                                            v2733 = false;
                                        }

                                        bool v2739;
                                        if (v2733)
                                        {
                                            const bool v2734 = (v2731 == v2691);
                                            bool v2735;
                                            if (v2734)
                                            {
                                                v2735 = true;
                                            }
                                            else
                                            {
                                                v2735 = false;
                                            }

                                            const bool v2736 = !v2735;
                                            bool v2738;
                                            if (v2736)
                                            {
                                                v2738 = true;
                                            }
                                            else
                                            {
                                                const bool v2737 = !input.m_settings.m_routing.m_unisonMaster[v2691].m_present;
                                                v2738 = v2737;
                                            }

                                            v2739 = v2738;
                                        }
                                        else
                                        {
                                            v2739 = false;
                                        }

                                        bool v2740;
                                        if (v2739)
                                        {
                                            v2740 = ((((input.m_settings.m_routing.m_interrupts[v2691]) >> v2731) & 1u) != 0);
                                        }
                                        else
                                        {
                                            v2740 = false;
                                        }

                                        bool v2741;
                                        if (v2740)
                                        {
                                            v2741 = loop_v2689[3];
                                        }
                                        else
                                        {
                                            v2741 = false;
                                        }

                                        bool v2743;
                                        if (v2741)
                                        {
                                            const bool v2742 = !((((input.m_settings.m_routing.m_muted) >> 3) & 1u) != 0);
                                            v2743 = v2742;
                                        }
                                        else
                                        {
                                            v2743 = false;
                                        }

                                        bool v2814;
                                        if (v2743)
                                        {
                                            v2814 = true;
                                        }
                                        else
                                        {
                                            const size_t v2744 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                                            const bool v2745 = (4 < v2690);
                                            bool v2746;
                                            if (v2745)
                                            {
                                                v2746 = true;
                                            }
                                            else
                                            {
                                                v2746 = false;
                                            }

                                            bool v2752;
                                            if (v2746)
                                            {
                                                const bool v2747 = (v2744 == v2691);
                                                bool v2748;
                                                if (v2747)
                                                {
                                                    v2748 = true;
                                                }
                                                else
                                                {
                                                    v2748 = false;
                                                }

                                                const bool v2749 = !v2748;
                                                bool v2751;
                                                if (v2749)
                                                {
                                                    v2751 = true;
                                                }
                                                else
                                                {
                                                    const bool v2750 = !input.m_settings.m_routing.m_unisonMaster[v2691].m_present;
                                                    v2751 = v2750;
                                                }

                                                v2752 = v2751;
                                            }
                                            else
                                            {
                                                v2752 = false;
                                            }

                                            bool v2753;
                                            if (v2752)
                                            {
                                                v2753 = ((((input.m_settings.m_routing.m_interrupts[v2691]) >> v2744) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v2753 = false;
                                            }

                                            bool v2754;
                                            if (v2753)
                                            {
                                                v2754 = loop_v2689[4];
                                            }
                                            else
                                            {
                                                v2754 = false;
                                            }

                                            bool v2756;
                                            if (v2754)
                                            {
                                                const bool v2755 = !((((input.m_settings.m_routing.m_muted) >> 4) & 1u) != 0);
                                                v2756 = v2755;
                                            }
                                            else
                                            {
                                                v2756 = false;
                                            }

                                            bool v2813;
                                            if (v2756)
                                            {
                                                v2813 = true;
                                            }
                                            else
                                            {
                                                const size_t v2757 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                                                const bool v2758 = (5 < v2690);
                                                bool v2759;
                                                if (v2758)
                                                {
                                                    v2759 = true;
                                                }
                                                else
                                                {
                                                    v2759 = false;
                                                }

                                                bool v2765;
                                                if (v2759)
                                                {
                                                    const bool v2760 = (v2757 == v2691);
                                                    bool v2761;
                                                    if (v2760)
                                                    {
                                                        v2761 = true;
                                                    }
                                                    else
                                                    {
                                                        v2761 = false;
                                                    }

                                                    const bool v2762 = !v2761;
                                                    bool v2764;
                                                    if (v2762)
                                                    {
                                                        v2764 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v2763 = !input.m_settings.m_routing.m_unisonMaster[v2691].m_present;
                                                        v2764 = v2763;
                                                    }

                                                    v2765 = v2764;
                                                }
                                                else
                                                {
                                                    v2765 = false;
                                                }

                                                bool v2766;
                                                if (v2765)
                                                {
                                                    v2766 = ((((input.m_settings.m_routing.m_interrupts[v2691]) >> v2757) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v2766 = false;
                                                }

                                                bool v2767;
                                                if (v2766)
                                                {
                                                    v2767 = loop_v2689[5];
                                                }
                                                else
                                                {
                                                    v2767 = false;
                                                }

                                                bool v2769;
                                                if (v2767)
                                                {
                                                    const bool v2768 = !((((input.m_settings.m_routing.m_muted) >> 5) & 1u) != 0);
                                                    v2769 = v2768;
                                                }
                                                else
                                                {
                                                    v2769 = false;
                                                }

                                                bool v2812;
                                                if (v2769)
                                                {
                                                    v2812 = true;
                                                }
                                                else
                                                {
                                                    const size_t v2770 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                                                    const bool v2771 = (6 < v2690);
                                                    bool v2772;
                                                    if (v2771)
                                                    {
                                                        v2772 = true;
                                                    }
                                                    else
                                                    {
                                                        v2772 = false;
                                                    }

                                                    bool v2778;
                                                    if (v2772)
                                                    {
                                                        const bool v2773 = (v2770 == v2691);
                                                        bool v2774;
                                                        if (v2773)
                                                        {
                                                            v2774 = true;
                                                        }
                                                        else
                                                        {
                                                            v2774 = false;
                                                        }

                                                        const bool v2775 = !v2774;
                                                        bool v2777;
                                                        if (v2775)
                                                        {
                                                            v2777 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v2776 = !input.m_settings.m_routing.m_unisonMaster[v2691].m_present;
                                                            v2777 = v2776;
                                                        }

                                                        v2778 = v2777;
                                                    }
                                                    else
                                                    {
                                                        v2778 = false;
                                                    }

                                                    bool v2779;
                                                    if (v2778)
                                                    {
                                                        v2779 = ((((input.m_settings.m_routing.m_interrupts[v2691]) >> v2770) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v2779 = false;
                                                    }

                                                    bool v2780;
                                                    if (v2779)
                                                    {
                                                        v2780 = loop_v2689[6];
                                                    }
                                                    else
                                                    {
                                                        v2780 = false;
                                                    }

                                                    bool v2782;
                                                    if (v2780)
                                                    {
                                                        const bool v2781 = !((((input.m_settings.m_routing.m_muted) >> 6) & 1u) != 0);
                                                        v2782 = v2781;
                                                    }
                                                    else
                                                    {
                                                        v2782 = false;
                                                    }

                                                    bool v2811;
                                                    if (v2782)
                                                    {
                                                        v2811 = true;
                                                    }
                                                    else
                                                    {
                                                        const size_t v2783 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                                                        const bool v2784 = (7 < v2690);
                                                        bool v2785;
                                                        if (v2784)
                                                        {
                                                            v2785 = true;
                                                        }
                                                        else
                                                        {
                                                            v2785 = false;
                                                        }

                                                        bool v2791;
                                                        if (v2785)
                                                        {
                                                            const bool v2786 = (v2783 == v2691);
                                                            bool v2787;
                                                            if (v2786)
                                                            {
                                                                v2787 = true;
                                                            }
                                                            else
                                                            {
                                                                v2787 = false;
                                                            }

                                                            const bool v2788 = !v2787;
                                                            bool v2790;
                                                            if (v2788)
                                                            {
                                                                v2790 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v2789 = !input.m_settings.m_routing.m_unisonMaster[v2691].m_present;
                                                                v2790 = v2789;
                                                            }

                                                            v2791 = v2790;
                                                        }
                                                        else
                                                        {
                                                            v2791 = false;
                                                        }

                                                        bool v2792;
                                                        if (v2791)
                                                        {
                                                            v2792 = ((((input.m_settings.m_routing.m_interrupts[v2691]) >> v2783) & 1u) != 0);
                                                        }
                                                        else
                                                        {
                                                            v2792 = false;
                                                        }

                                                        bool v2793;
                                                        if (v2792)
                                                        {
                                                            v2793 = loop_v2689[7];
                                                        }
                                                        else
                                                        {
                                                            v2793 = false;
                                                        }

                                                        bool v2795;
                                                        if (v2793)
                                                        {
                                                            const bool v2794 = !((((input.m_settings.m_routing.m_muted) >> 7) & 1u) != 0);
                                                            v2795 = v2794;
                                                        }
                                                        else
                                                        {
                                                            v2795 = false;
                                                        }

                                                        bool v2810;
                                                        if (v2795)
                                                        {
                                                            v2810 = true;
                                                        }
                                                        else
                                                        {
                                                            const size_t v2796 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                                                            const bool v2797 = (8 < v2690);
                                                            bool v2798;
                                                            if (v2797)
                                                            {
                                                                v2798 = true;
                                                            }
                                                            else
                                                            {
                                                                v2798 = false;
                                                            }

                                                            bool v2804;
                                                            if (v2798)
                                                            {
                                                                const bool v2799 = (v2796 == v2691);
                                                                bool v2800;
                                                                if (v2799)
                                                                {
                                                                    v2800 = true;
                                                                }
                                                                else
                                                                {
                                                                    v2800 = false;
                                                                }

                                                                const bool v2801 = !v2800;
                                                                bool v2803;
                                                                if (v2801)
                                                                {
                                                                    v2803 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v2802 = !input.m_settings.m_routing.m_unisonMaster[v2691].m_present;
                                                                    v2803 = v2802;
                                                                }

                                                                v2804 = v2803;
                                                            }
                                                            else
                                                            {
                                                                v2804 = false;
                                                            }

                                                            bool v2805;
                                                            if (v2804)
                                                            {
                                                                v2805 = ((((input.m_settings.m_routing.m_interrupts[v2691]) >> v2796) & 1u) != 0);
                                                            }
                                                            else
                                                            {
                                                                v2805 = false;
                                                            }

                                                            bool v2806;
                                                            if (v2805)
                                                            {
                                                                v2806 = loop_v2689[8];
                                                            }
                                                            else
                                                            {
                                                                v2806 = false;
                                                            }

                                                            bool v2808;
                                                            if (v2806)
                                                            {
                                                                const bool v2807 = !((((input.m_settings.m_routing.m_muted) >> 8) & 1u) != 0);
                                                                v2808 = v2807;
                                                            }
                                                            else
                                                            {
                                                                v2808 = false;
                                                            }

                                                            bool v2809;
                                                            if (v2808)
                                                            {
                                                                v2809 = true;
                                                            }
                                                            else
                                                            {
                                                                v2809 = false;
                                                            }

                                                            v2810 = v2809;
                                                        }

                                                        v2811 = v2810;
                                                    }

                                                    v2812 = v2811;
                                                }

                                                v2813 = v2812;
                                            }

                                            v2814 = v2813;
                                        }

                                        v2815 = v2814;
                                    }

                                    v2816 = v2815;
                                }

                                v2817 = v2816;
                            }

                            const size_t v2818 = (static_cast<size_t>(v2690) / static_cast<size_t>(3));
                            const size_t v2819 = (static_cast<size_t>(v2690) / static_cast<size_t>(3));
                            bool v2822;
                            size_t v2823;
                            if (input.m_settings.m_routing.m_unisonMaster[v2819].m_present)
                            {
                                const size_t v2820 = (static_cast<size_t>(3) * static_cast<size_t>(v2819));
                                const size_t v2821 = (static_cast<size_t>(v2820) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2819].m_value));
                                v2822 = true;
                                v2823 = v2821;
                            }
                            else
                            {
                                v2822 = false;
                                v2823 = size_t{};
                            }

                            size_t v2824;
                            if (v2822)
                            {
                                v2824 = v2823;
                            }
                            else
                            {
                                v2824 = v2690;
                            }

                            bool v2825;
                            if (((((input.m_settings.m_routing.m_onPitchChange) >> v2818) & 1u) != 0))
                            {
                                v2825 = std::get<0>(v2592[v2824]);
                            }
                            else
                            {
                                v2825 = false;
                            }

                            bool v2827;
                            if (v2825)
                            {
                                v2827 = true;
                            }
                            else
                            {
                                bool v2826;
                                if (((((input.m_settings.m_routing.m_onSubTrigger) >> v2818) & 1u) != 0))
                                {
                                    v2826 = std::get<1>(v2592[v2824]);
                                }
                                else
                                {
                                    v2826 = false;
                                }

                                v2827 = v2826;
                            }

                            bool v2829;
                            if (v2827)
                            {
                                const bool v2828 = !v2817;
                                v2829 = v2828;
                            }
                            else
                            {
                                v2829 = false;
                            }

                            loop_v2689[v2690] = v2829;
                        }

                        unsigned short v2830{};
                        for (std::size_t v2831 = 0; v2831 < 9; ++v2831)
                        {
                            v2830 |= static_cast<unsigned short>(static_cast<unsigned long long>(loop_v2689[v2831]) << v2831);
                        }

                        const size_t v2832 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                        bool v2835;
                        size_t v2836;
                        if (input.m_settings.m_routing.m_unisonMaster[v2832].m_present)
                        {
                            const size_t v2833 = (static_cast<size_t>(3) * static_cast<size_t>(v2832));
                            const size_t v2834 = (static_cast<size_t>(v2833) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2832].m_value));
                            v2835 = true;
                            v2836 = v2834;
                        }
                        else
                        {
                            v2835 = false;
                            v2836 = size_t{};
                        }

                        size_t v2837;
                        if (v2835)
                        {
                            v2837 = v2836;
                        }
                        else
                        {
                            v2837 = 0;
                        }

                        const size_t v2838 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                        bool v2841;
                        size_t v2842;
                        if (input.m_settings.m_routing.m_unisonMaster[v2838].m_present)
                        {
                            const size_t v2839 = (static_cast<size_t>(3) * static_cast<size_t>(v2838));
                            const size_t v2840 = (static_cast<size_t>(v2839) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2838].m_value));
                            v2841 = true;
                            v2842 = v2840;
                        }
                        else
                        {
                            v2841 = false;
                            v2842 = size_t{};
                        }

                        size_t v2843;
                        if (v2841)
                        {
                            v2843 = v2842;
                        }
                        else
                        {
                            v2843 = 1;
                        }

                        const size_t v2844 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                        bool v2847;
                        size_t v2848;
                        if (input.m_settings.m_routing.m_unisonMaster[v2844].m_present)
                        {
                            const size_t v2845 = (static_cast<size_t>(3) * static_cast<size_t>(v2844));
                            const size_t v2846 = (static_cast<size_t>(v2845) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2844].m_value));
                            v2847 = true;
                            v2848 = v2846;
                        }
                        else
                        {
                            v2847 = false;
                            v2848 = size_t{};
                        }

                        size_t v2849;
                        if (v2847)
                        {
                            v2849 = v2848;
                        }
                        else
                        {
                            v2849 = 2;
                        }

                        const size_t v2850 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                        bool v2853;
                        size_t v2854;
                        if (input.m_settings.m_routing.m_unisonMaster[v2850].m_present)
                        {
                            const size_t v2851 = (static_cast<size_t>(3) * static_cast<size_t>(v2850));
                            const size_t v2852 = (static_cast<size_t>(v2851) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2850].m_value));
                            v2853 = true;
                            v2854 = v2852;
                        }
                        else
                        {
                            v2853 = false;
                            v2854 = size_t{};
                        }

                        size_t v2855;
                        if (v2853)
                        {
                            v2855 = v2854;
                        }
                        else
                        {
                            v2855 = 3;
                        }

                        const size_t v2856 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                        bool v2859;
                        size_t v2860;
                        if (input.m_settings.m_routing.m_unisonMaster[v2856].m_present)
                        {
                            const size_t v2857 = (static_cast<size_t>(3) * static_cast<size_t>(v2856));
                            const size_t v2858 = (static_cast<size_t>(v2857) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2856].m_value));
                            v2859 = true;
                            v2860 = v2858;
                        }
                        else
                        {
                            v2859 = false;
                            v2860 = size_t{};
                        }

                        size_t v2861;
                        if (v2859)
                        {
                            v2861 = v2860;
                        }
                        else
                        {
                            v2861 = 4;
                        }

                        const size_t v2862 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                        bool v2865;
                        size_t v2866;
                        if (input.m_settings.m_routing.m_unisonMaster[v2862].m_present)
                        {
                            const size_t v2863 = (static_cast<size_t>(3) * static_cast<size_t>(v2862));
                            const size_t v2864 = (static_cast<size_t>(v2863) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2862].m_value));
                            v2865 = true;
                            v2866 = v2864;
                        }
                        else
                        {
                            v2865 = false;
                            v2866 = size_t{};
                        }

                        size_t v2867;
                        if (v2865)
                        {
                            v2867 = v2866;
                        }
                        else
                        {
                            v2867 = 5;
                        }

                        const size_t v2868 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                        bool v2871;
                        size_t v2872;
                        if (input.m_settings.m_routing.m_unisonMaster[v2868].m_present)
                        {
                            const size_t v2869 = (static_cast<size_t>(3) * static_cast<size_t>(v2868));
                            const size_t v2870 = (static_cast<size_t>(v2869) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2868].m_value));
                            v2871 = true;
                            v2872 = v2870;
                        }
                        else
                        {
                            v2871 = false;
                            v2872 = size_t{};
                        }

                        size_t v2873;
                        if (v2871)
                        {
                            v2873 = v2872;
                        }
                        else
                        {
                            v2873 = 6;
                        }

                        const size_t v2874 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                        bool v2877;
                        size_t v2878;
                        if (input.m_settings.m_routing.m_unisonMaster[v2874].m_present)
                        {
                            const size_t v2875 = (static_cast<size_t>(3) * static_cast<size_t>(v2874));
                            const size_t v2876 = (static_cast<size_t>(v2875) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2874].m_value));
                            v2877 = true;
                            v2878 = v2876;
                        }
                        else
                        {
                            v2877 = false;
                            v2878 = size_t{};
                        }

                        size_t v2879;
                        if (v2877)
                        {
                            v2879 = v2878;
                        }
                        else
                        {
                            v2879 = 7;
                        }

                        const size_t v2880 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                        bool v2883;
                        size_t v2884;
                        if (input.m_settings.m_routing.m_unisonMaster[v2880].m_present)
                        {
                            const size_t v2881 = (static_cast<size_t>(3) * static_cast<size_t>(v2880));
                            const size_t v2882 = (static_cast<size_t>(v2881) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2880].m_value));
                            v2883 = true;
                            v2884 = v2882;
                        }
                        else
                        {
                            v2883 = false;
                            v2884 = size_t{};
                        }

                        size_t v2885;
                        if (v2883)
                        {
                            v2885 = v2884;
                        }
                        else
                        {
                            v2885 = 8;
                        }

                        std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>>, 9> v2886;
                        for (std::size_t v2887 = 0; v2887 < 9; ++v2887)
                        {
                            bool v2888;
                            if (((((v2830) >> v2887) & 1u) != 0))
                            {
                                v2888 = true;
                            }
                            else
                            {
                                v2888 = false;
                            }

                            bool v2890;
                            if (v2888)
                            {
                                const bool v2889 = !((((input.m_settings.m_routing.m_muted) >> v2887) & 1u) != 0);
                                v2890 = v2889;
                            }
                            else
                            {
                                v2890 = false;
                            }

                            bool v2892;
                            if (v2890)
                            {
                                const size_t v2891 = (static_cast<size_t>(v2887) / static_cast<size_t>(3));
                                v2892 = std::get<0>(v1867[v2891]);
                            }
                            else
                            {
                                v2892 = false;
                            }

                            const bool v2893 = (v2892 == true);
                            bool v2895;
                            std::uint8_t v2896;
                            std::uint8_t v2897;
                            std::uint8_t v2898;
                            std::uint8_t v2899;
                            std::uint8_t v2900;
                            std::uint8_t v2901;
                            size_t v2902;
                            size_t v2903;
                            std::int64_t v2904;
                            double v2905;
                            std::int64_t v2906;
                            if (v2893)
                            {
                                std::array<size_t, 9> v2894;
                                v2894[0] = v2837;
                                v2894[1] = v2843;
                                v2894[2] = v2849;
                                v2894[3] = v2855;
                                v2894[4] = v2861;
                                v2894[5] = v2867;
                                v2894[6] = v2873;
                                v2894[7] = v2879;
                                v2894[8] = v2885;
                                v2895 = true;
                                v2896 = std::get<0>(std::get<0>(std::get<2>(v2321[v2894[v2887]])))[0];
                                v2897 = std::get<0>(std::get<0>(std::get<2>(v2321[v2894[v2887]])))[1];
                                v2898 = std::get<0>(std::get<0>(std::get<2>(v2321[v2894[v2887]])))[2];
                                v2899 = std::get<1>(std::get<0>(std::get<2>(v2321[v2894[v2887]])))[0];
                                v2900 = std::get<1>(std::get<0>(std::get<2>(v2321[v2894[v2887]])))[1];
                                v2901 = std::get<1>(std::get<0>(std::get<2>(v2321[v2894[v2887]])))[2];
                                v2902 = std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2321[v2894[v2887]]))));
                                v2903 = std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2321[v2894[v2887]]))));
                                v2904 = std::get<1>(std::get<1>(std::get<2>(v2321[v2894[v2887]])));
                                v2905 = std::get<2>(std::get<1>(std::get<2>(v2321[v2894[v2887]])));
                                v2906 = input.m_settings.m_octaveOffset[v2887];
                            }
                            else
                            {
                                v2895 = false;
                                v2896 = std::uint8_t{};
                                v2897 = std::uint8_t{};
                                v2898 = std::uint8_t{};
                                v2899 = std::uint8_t{};
                                v2900 = std::uint8_t{};
                                v2901 = std::uint8_t{};
                                v2902 = size_t{};
                                v2903 = size_t{};
                                v2904 = std::int64_t{};
                                v2905 = double{};
                                v2906 = std::int64_t{};
                            }

                            std::get<0>(v2886[v2887]) = v2895;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v2886[v2887]))))[0] = v2896;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v2886[v2887]))))[1] = v2897;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v2886[v2887]))))[2] = v2898;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v2886[v2887]))))[0] = v2899;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v2886[v2887]))))[1] = v2900;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v2886[v2887]))))[2] = v2901;
                            std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v2886[v2887]))))) = v2902;
                            std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v2886[v2887]))))) = v2903;
                            std::get<1>(std::get<1>(std::get<0>(std::get<1>(v2886[v2887])))) = v2904;
                            std::get<2>(std::get<1>(std::get<0>(std::get<1>(v2886[v2887])))) = v2905;
                            std::get<1>(std::get<1>(v2886[v2887])) = v2906;
                        }

                        v3714 = v2886;
                        v3715 = v1902;
                    }
                    else
                    {
                        std::array<std::tuple<bool, std::int64_t>, 6> v2907;
                        for (std::size_t v2908 = 0; v2908 < 6; ++v2908)
                        {
                            const size_t v2909 = (static_cast<size_t>(v2908) % static_cast<size_t>(3));
                            bool v2920;
                            std::int64_t v2921;
                            if (std::get<0>(v1867[v2909]))
                            {
                                const bool v2910 = (v2908 < 3);
                                bool v2918;
                                std::int64_t v2919;
                                if (v2910)
                                {
                                    v2918 = true;
                                    v2919 = std::get<0>(std::get<1>(v1867[v2909]));
                                }
                                else
                                {
                                    const bool v2911 = (std::get<1>(std::get<1>(v1867[v2909])) == 1u);
                                    bool v2912;
                                    if (v2911)
                                    {
                                        v2912 = true;
                                    }
                                    else
                                    {
                                        v2912 = false;
                                    }

                                    const bool v2913 = (v2912 == true);
                                    bool v2916;
                                    std::int64_t v2917;
                                    if (v2913)
                                    {
                                        const std::int64_t v2914 = static_cast<std::int64_t>(v1835[v2909]);
                                        const std::int64_t v2915 = (static_cast<std::int64_t>(std::get<0>(std::get<1>(v1867[v2909]))) - static_cast<std::int64_t>(v2914));
                                        v2916 = true;
                                        v2917 = v2915;
                                    }
                                    else
                                    {
                                        v2916 = false;
                                        v2917 = std::int64_t{};
                                    }

                                    v2918 = v2916;
                                    v2919 = v2917;
                                }

                                v2920 = v2918;
                                v2921 = v2919;
                            }
                            else
                            {
                                v2920 = false;
                                v2921 = std::int64_t{};
                            }

                            std::get<0>(v2907[v2908]) = v2920;
                            std::get<1>(v2907[v2908]) = v2921;
                        }

                        std::array<std::tuple<bool, std::int64_t>, 12> v2922;
                        for (std::size_t v2923 = 0; v2923 < 12; ++v2923)
                        {
                            const size_t v2924 = (static_cast<size_t>(v2923) / static_cast<size_t>(2));
                            bool v2932;
                            std::int64_t v2933;
                            if (std::get<0>(v2907[v2924]))
                            {
                                const size_t v2925 = (static_cast<size_t>(v2923) % static_cast<size_t>(2));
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
                                std::int64_t v2931;
                                if (v2928)
                                {
                                    const std::int64_t v2929 = static_cast<std::int64_t>(1);
                                    const std::int64_t v2930 = (static_cast<std::int64_t>(std::get<1>(v2907[v2924])) - static_cast<std::int64_t>(v2929));
                                    v2931 = v2930;
                                }
                                else
                                {
                                    v2931 = std::get<1>(v2907[v2924]);
                                }

                                v2932 = true;
                                v2933 = v2931;
                            }
                            else
                            {
                                v2932 = false;
                                v2933 = std::int64_t{};
                            }

                            std::get<0>(v2922[v2923]) = v2932;
                            std::get<1>(v2922[v2923]) = v2933;
                        }

                        std::array<size_t, 12> v2934;
                        for (std::size_t v2935 = 0; v2935 < 12; ++v2935)
                        {
                            size_t v2946;
                            if (std::get<0>(v2922[v2935]))
                            {
                                [[maybe_unused]] size_t loop_v2936;
                                loop_v2936 = v2935;
                                for (std::size_t v2937 = 0; v2937 < 12; ++v2937)
                                {
                                    const bool v2938 = (v2937 < loop_v2936);
                                    bool v2939;
                                    if (v2938)
                                    {
                                        v2939 = true;
                                    }
                                    else
                                    {
                                        v2939 = false;
                                    }

                                    bool v2943;
                                    if (v2939)
                                    {
                                        bool v2942;
                                        if (std::get<0>(v2922[v2937]))
                                        {
                                            const bool v2940 = (std::get<1>(v2922[v2937]) == std::get<1>(v2922[v2935]));
                                            bool v2941;
                                            if (v2940)
                                            {
                                                v2941 = true;
                                            }
                                            else
                                            {
                                                v2941 = false;
                                            }

                                            v2942 = v2941;
                                        }
                                        else
                                        {
                                            v2942 = false;
                                        }

                                        v2943 = v2942;
                                    }
                                    else
                                    {
                                        v2943 = false;
                                    }

                                    const bool v2944 = (v2943 == true);
                                    size_t v2945;
                                    if (v2944)
                                    {
                                        v2945 = v2937;
                                    }
                                    else
                                    {
                                        v2945 = loop_v2936;
                                    }

                                    loop_v2936 = v2945;
                                }

                                v2946 = loop_v2936;
                            }
                            else
                            {
                                v2946 = v2935;
                            }

                            v2934[v2935] = v2946;
                        }

                        std::array<std::tuple<bool, std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9>>, 12> v2947;
                        for (std::size_t v2948 = 0; v2948 < 12; ++v2948)
                        {
                            const bool v2949 = (v2934[v2948] == v2948);
                            bool v2950;
                            if (v2949)
                            {
                                v2950 = true;
                            }
                            else
                            {
                                v2950 = false;
                            }

                            const bool v2951 = (v2950 == true);
                            bool v3295;
                            std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v3296;
                            if (v2951)
                            {
                                bool v3293;
                                std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v3294;
                                if (std::get<0>(v2922[v2948]))
                                {
                                    [[maybe_unused]] unsigned char loop_v2952;
                                    loop_v2952 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2953 = 0; v2953 < 6; ++v2953)
                                    {
                                        const std::int64_t v2954 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v2953]);
                                        const std::int64_t v2955 = CodegenInteger::FloorDiv(std::get<1>(v2922[v2948]), v2954);
                                        bool v2956;
                                        size_t v2957;
                                        if (input.m_change.m_time.m_rhythm[v2953].m_reset.m_present)
                                        {
                                            v2956 = true;
                                            v2957 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v2953].m_reset.m_value];
                                        }
                                        else
                                        {
                                            v2956 = false;
                                            v2957 = size_t{};
                                        }

                                        size_t v2964;
                                        if (v2956)
                                        {
                                            const size_t v2958 = (static_cast<size_t>(v2957) % static_cast<size_t>(input.m_change.m_time.m_period[v2953]));
                                            const bool v2959 = (v2958 == 0);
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
                                            size_t v2963;
                                            if (v2961)
                                            {
                                                const size_t v2962 = (static_cast<size_t>(v2957) / static_cast<size_t>(input.m_change.m_time.m_period[v2953]));
                                                v2963 = v2962;
                                            }
                                            else
                                            {
                                                v2963 = 0;
                                            }

                                            v2964 = v2963;
                                        }
                                        else
                                        {
                                            v2964 = 0;
                                        }

                                        const bool v2965 = (0 < v2964);
                                        std::int64_t v2968;
                                        if (v2965)
                                        {
                                            const std::int64_t v2966 = static_cast<std::int64_t>(v2964);
                                            const std::int64_t v2967 = CodegenInteger::FloorMod(v2955, v2966);
                                            v2968 = v2967;
                                        }
                                        else
                                        {
                                            v2968 = v2955;
                                        }

                                        const std::int64_t v2969 = static_cast<std::int64_t>(input.m_change.m_time.m_rhythm[v2953].m_gates.m_size);
                                        const std::int64_t v2970 = CodegenInteger::FloorMod(v2968, v2969);
                                        const size_t v2971 = static_cast<size_t>(v2970);
                                        const bool v2972 = (((((input.m_change.m_time.m_rhythm[v2953].m_gates.m_gate) >> v2971) & 1u) != 0) == true);
                                        unsigned char v2975;
                                        if (v2972)
                                        {
                                            const unsigned char v2973 = static_cast<unsigned char>((v2953 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v2953 : 0ULL) & 63ULL);
                                            const unsigned char v2974 = (loop_v2952 | v2973);
                                            v2975 = v2974;
                                        }
                                        else
                                        {
                                            v2975 = loop_v2952;
                                        }

                                        loop_v2952 = v2975;
                                    }

                                    std::array<std::tuple<size_t, size_t>, 3> v2976;
                                    for (std::size_t v2977 = 0; v2977 < 3; ++v2977)
                                    {
                                        bool v2978;
                                        size_t v2979;
                                        if (input.m_settings.m_arp.m_clock[v2977].m_present)
                                        {
                                            v2978 = true;
                                            v2979 = input.m_settings.m_arp.m_clock[v2977].m_value;
                                        }
                                        else
                                        {
                                            v2978 = false;
                                            v2979 = size_t{};
                                        }

                                        size_t v2980;
                                        if (v2978)
                                        {
                                            v2980 = v2979;
                                        }
                                        else
                                        {
                                            v2980 = 6;
                                        }

                                        bool v2981;
                                        size_t v2982;
                                        if (input.m_settings.m_arp.m_reset[v2977].m_present)
                                        {
                                            v2981 = true;
                                            v2982 = input.m_settings.m_arp.m_reset[v2977].m_value;
                                        }
                                        else
                                        {
                                            v2981 = false;
                                            v2982 = size_t{};
                                        }

                                        size_t v2983;
                                        if (v2981)
                                        {
                                            v2983 = v2982;
                                        }
                                        else
                                        {
                                            v2983 = 6;
                                        }

                                        std::get<0>(v2976[v2977]) = v2980;
                                        std::get<1>(v2976[v2977]) = v2983;
                                    }

                                    std::array<size_t, 3> v2984;
                                    for (std::size_t v2985 = 0; v2985 < 3; ++v2985)
                                    {
                                        [[maybe_unused]] size_t loop_v2986;
                                        loop_v2986 = v2985;
                                        for (std::size_t v2987 = 0; v2987 < 3; ++v2987)
                                        {
                                            const bool v2988 = (v2987 < loop_v2986);
                                            bool v2989;
                                            if (v2988)
                                            {
                                                v2989 = true;
                                            }
                                            else
                                            {
                                                v2989 = false;
                                            }

                                            bool v2992;
                                            if (v2989)
                                            {
                                                const bool v2990 = (std::get<0>(v2976[v2987]) == std::get<0>(v2976[v2985]));
                                                bool v2991;
                                                if (v2990)
                                                {
                                                    v2991 = true;
                                                }
                                                else
                                                {
                                                    v2991 = false;
                                                }

                                                v2992 = v2991;
                                            }
                                            else
                                            {
                                                v2992 = false;
                                            }

                                            bool v2995;
                                            if (v2992)
                                            {
                                                const bool v2993 = (std::get<1>(v2976[v2987]) == std::get<1>(v2976[v2985]));
                                                bool v2994;
                                                if (v2993)
                                                {
                                                    v2994 = true;
                                                }
                                                else
                                                {
                                                    v2994 = false;
                                                }

                                                v2995 = v2994;
                                            }
                                            else
                                            {
                                                v2995 = false;
                                            }

                                            const bool v2996 = (v2995 == true);
                                            size_t v2997;
                                            if (v2996)
                                            {
                                                v2997 = v2987;
                                            }
                                            else
                                            {
                                                v2997 = loop_v2986;
                                            }

                                            loop_v2986 = v2997;
                                        }

                                        v2984[v2985] = loop_v2986;
                                    }

                                    std::array<std::tuple<size_t, std::int64_t>, 3> v2998;
                                    for (std::size_t v2999 = 0; v2999 < 3; ++v2999)
                                    {
                                        const bool v3000 = (v2984[v2999] == v2999);
                                        bool v3001;
                                        if (v3000)
                                        {
                                            v3001 = true;
                                        }
                                        else
                                        {
                                            v3001 = false;
                                        }

                                        const bool v3002 = (v3001 == true);
                                        size_t v3020;
                                        std::int64_t v3021;
                                        if (v3002)
                                        {
                                            size_t v3018;
                                            std::int64_t v3019;
                                            if (input.m_settings.m_arp.m_clock[v2999].m_present)
                                            {
                                                const std::int64_t v3003 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2999].m_value]);
                                                const std::int64_t v3004 = CodegenInteger::FloorDiv(std::get<1>(v2922[v2948]), v3003);
                                                bool v3005;
                                                size_t v3006;
                                                if (input.m_settings.m_arp.m_reset[v2999].m_present)
                                                {
                                                    v3005 = true;
                                                    v3006 = input.m_change.m_time.m_period[input.m_settings.m_arp.m_reset[v2999].m_value];
                                                }
                                                else
                                                {
                                                    v3005 = false;
                                                    v3006 = size_t{};
                                                }

                                                size_t v3013;
                                                if (v3005)
                                                {
                                                    const size_t v3007 = (static_cast<size_t>(v3006) % static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2999].m_value]));
                                                    const bool v3008 = (v3007 == 0);
                                                    bool v3009;
                                                    if (v3008)
                                                    {
                                                        v3009 = true;
                                                    }
                                                    else
                                                    {
                                                        v3009 = false;
                                                    }

                                                    const bool v3010 = (v3009 == true);
                                                    size_t v3012;
                                                    if (v3010)
                                                    {
                                                        const size_t v3011 = (static_cast<size_t>(v3006) / static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2999].m_value]));
                                                        v3012 = v3011;
                                                    }
                                                    else
                                                    {
                                                        v3012 = 0;
                                                    }

                                                    v3013 = v3012;
                                                }
                                                else
                                                {
                                                    v3013 = 0;
                                                }

                                                const bool v3014 = (0 < v3013);
                                                std::int64_t v3017;
                                                if (v3014)
                                                {
                                                    const std::int64_t v3015 = static_cast<std::int64_t>(v3013);
                                                    const std::int64_t v3016 = CodegenInteger::FloorMod(v3004, v3015);
                                                    v3017 = v3016;
                                                }
                                                else
                                                {
                                                    v3017 = v3004;
                                                }

                                                v3018 = v3013;
                                                v3019 = v3017;
                                            }
                                            else
                                            {
                                                v3018 = 0;
                                                v3019 = static_cast<std::int64_t>(0LL);
                                            }

                                            v3020 = v3018;
                                            v3021 = v3019;
                                        }
                                        else
                                        {
                                            v3020 = 0;
                                            v3021 = static_cast<std::int64_t>(0LL);
                                        }

                                        std::get<0>(v2998[v2999]) = v3020;
                                        std::get<1>(v2998[v2999]) = v3021;
                                    }

                                    std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v3022;
                                    for (std::size_t v3023 = 0; v3023 < 9; ++v3023)
                                    {
                                        const size_t v3024 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                        const bool v3025 = !input.m_settings.m_arp.m_clock[v3024].m_present;
                                        const bool v3026 = (v3025 == true);
                                        double v3290;
                                        if (v3026)
                                        {
                                            const bool v3027 = (input.m_settings.m_arp.m_settings[v3023].m_cycle == true);
                                            double v3109;
                                            if (v3027)
                                            {
                                                [[maybe_unused]] unsigned char loop_v3028;
                                                loop_v3028 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3029 = 0; v3029 < 8; ++v3029)
                                                {
                                                    const bool v3030 = (((((input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_gate) >> v3029) & 1u) != 0) == true);
                                                    unsigned char v3034;
                                                    if (v3030)
                                                    {
                                                        const size_t v3031 = static_cast<size_t>(loop_v3028);
                                                        const size_t v3032 = (static_cast<size_t>(v3031) + static_cast<size_t>(1));
                                                        const unsigned char v3033 = static_cast<unsigned char>((static_cast<unsigned long long>(v3032)) & 127ULL);
                                                        v3034 = v3033;
                                                    }
                                                    else
                                                    {
                                                        v3034 = loop_v3028;
                                                    }

                                                    loop_v3028 = v3034;
                                                }

                                                const size_t v3035 = static_cast<size_t>(loop_v3028);
                                                const bool v3036 = (input.m_settings.m_arp.m_settings[v3023].m_retro == true);
                                                std::int64_t v3039;
                                                if (v3036)
                                                {
                                                    const std::int64_t v3037 = static_cast<std::int64_t>(v3035);
                                                    const std::int64_t v3038 = (static_cast<std::int64_t>(v3037) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                                    v3039 = v3038;
                                                }
                                                else
                                                {
                                                    v3039 = static_cast<std::int64_t>(0LL);
                                                }

                                                const double v3040 = static_cast<double>(v3039);
                                                const double v3041 = (v3040 * input.m_settings.m_arp.m_settings[v3023].m_interval);
                                                const double v3042 = (input.m_settings.m_arp.m_settings[v3023].m_offset + v3041);
                                                const double v3043 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                                const double v3044 = (v3043 * input.m_settings.m_arp.m_settings[v3023].m_pageInterval);
                                                const double v3045 = (v3042 + v3044);
                                                [[maybe_unused]] unsigned char loop_v3046;
                                                loop_v3046 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3047 = 0; v3047 < 8; ++v3047)
                                                {
                                                    const bool v3048 = (((((input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_gate) >> v3047) & 1u) != 0) == true);
                                                    unsigned char v3052;
                                                    if (v3048)
                                                    {
                                                        const size_t v3049 = static_cast<size_t>(loop_v3046);
                                                        const size_t v3050 = (static_cast<size_t>(v3049) + static_cast<size_t>(1));
                                                        const unsigned char v3051 = static_cast<unsigned char>((static_cast<unsigned long long>(v3050)) & 127ULL);
                                                        v3052 = v3051;
                                                    }
                                                    else
                                                    {
                                                        v3052 = loop_v3046;
                                                    }

                                                    loop_v3046 = v3052;
                                                }

                                                const size_t v3053 = static_cast<size_t>(loop_v3046);
                                                const bool v3054 = (input.m_settings.m_arp.m_settings[v3023].m_retro == true);
                                                std::int64_t v3057;
                                                if (v3054)
                                                {
                                                    const std::int64_t v3055 = static_cast<std::int64_t>(v3053);
                                                    const std::int64_t v3056 = (static_cast<std::int64_t>(v3055) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                                    v3057 = v3056;
                                                }
                                                else
                                                {
                                                    v3057 = static_cast<std::int64_t>(0LL);
                                                }

                                                const double v3058 = static_cast<double>(v3057);
                                                const double v3059 = (v3058 * input.m_settings.m_arp.m_settings[v3023].m_interval);
                                                const double v3060 = (input.m_settings.m_arp.m_settings[v3023].m_offset + v3059);
                                                const double v3061 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                                const double v3062 = (v3061 * input.m_settings.m_arp.m_settings[v3023].m_pageInterval);
                                                const double v3063 = (v3060 + v3062);
                                                const double v3064 = (v3063 / 0x10000000000000p-51);
                                                const double v3065 = std::floor(v3064);
                                                const double v3066 = (0x10000000000000p-51 * v3065);
                                                const double v3067 = (v3045 - v3066);
                                                const bool v3068 = (1.0 < v3067);
                                                double v3070;
                                                if (v3068)
                                                {
                                                    const double v3069 = (0x10000000000000p-51 - v3067);
                                                    v3070 = v3069;
                                                }
                                                else
                                                {
                                                    v3070 = v3067;
                                                }

                                                v3109 = v3070;
                                            }
                                            else
                                            {
                                                [[maybe_unused]] unsigned char loop_v3071;
                                                loop_v3071 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3072 = 0; v3072 < 8; ++v3072)
                                                {
                                                    const bool v3073 = (((((input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_gate) >> v3072) & 1u) != 0) == true);
                                                    unsigned char v3077;
                                                    if (v3073)
                                                    {
                                                        const size_t v3074 = static_cast<size_t>(loop_v3071);
                                                        const size_t v3075 = (static_cast<size_t>(v3074) + static_cast<size_t>(1));
                                                        const unsigned char v3076 = static_cast<unsigned char>((static_cast<unsigned long long>(v3075)) & 127ULL);
                                                        v3077 = v3076;
                                                    }
                                                    else
                                                    {
                                                        v3077 = loop_v3071;
                                                    }

                                                    loop_v3071 = v3077;
                                                }

                                                const size_t v3078 = static_cast<size_t>(loop_v3071);
                                                const bool v3079 = (input.m_settings.m_arp.m_settings[v3023].m_retro == true);
                                                std::int64_t v3082;
                                                if (v3079)
                                                {
                                                    const std::int64_t v3080 = static_cast<std::int64_t>(v3078);
                                                    const std::int64_t v3081 = (static_cast<std::int64_t>(v3080) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                                    v3082 = v3081;
                                                }
                                                else
                                                {
                                                    v3082 = static_cast<std::int64_t>(0LL);
                                                }

                                                const double v3083 = static_cast<double>(v3082);
                                                const double v3084 = (v3083 * input.m_settings.m_arp.m_settings[v3023].m_interval);
                                                const double v3085 = (input.m_settings.m_arp.m_settings[v3023].m_offset + v3084);
                                                const double v3086 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                                const double v3087 = (v3086 * input.m_settings.m_arp.m_settings[v3023].m_pageInterval);
                                                const double v3088 = (v3085 + v3087);
                                                [[maybe_unused]] unsigned char loop_v3089;
                                                loop_v3089 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3090 = 0; v3090 < 8; ++v3090)
                                                {
                                                    const bool v3091 = (((((input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_gate) >> v3090) & 1u) != 0) == true);
                                                    unsigned char v3095;
                                                    if (v3091)
                                                    {
                                                        const size_t v3092 = static_cast<size_t>(loop_v3089);
                                                        const size_t v3093 = (static_cast<size_t>(v3092) + static_cast<size_t>(1));
                                                        const unsigned char v3094 = static_cast<unsigned char>((static_cast<unsigned long long>(v3093)) & 127ULL);
                                                        v3095 = v3094;
                                                    }
                                                    else
                                                    {
                                                        v3095 = loop_v3089;
                                                    }

                                                    loop_v3089 = v3095;
                                                }

                                                const size_t v3096 = static_cast<size_t>(loop_v3089);
                                                const bool v3097 = (input.m_settings.m_arp.m_settings[v3023].m_retro == true);
                                                std::int64_t v3100;
                                                if (v3097)
                                                {
                                                    const std::int64_t v3098 = static_cast<std::int64_t>(v3096);
                                                    const std::int64_t v3099 = (static_cast<std::int64_t>(v3098) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                                    v3100 = v3099;
                                                }
                                                else
                                                {
                                                    v3100 = static_cast<std::int64_t>(0LL);
                                                }

                                                const double v3101 = static_cast<double>(v3100);
                                                const double v3102 = (v3101 * input.m_settings.m_arp.m_settings[v3023].m_interval);
                                                const double v3103 = (input.m_settings.m_arp.m_settings[v3023].m_offset + v3102);
                                                const double v3104 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                                const double v3105 = (v3104 * input.m_settings.m_arp.m_settings[v3023].m_pageInterval);
                                                const double v3106 = (v3103 + v3105);
                                                const double v3107 = std::floor(v3106);
                                                const double v3108 = (v3088 - v3107);
                                                v3109 = v3108;
                                            }

                                            const bool v3110 = (input.m_settings.m_arp.m_settings[v3023].m_invert == true);
                                            double v3112;
                                            if (v3110)
                                            {
                                                const double v3111 = (1.0 - v3109);
                                                v3112 = v3111;
                                            }
                                            else
                                            {
                                                v3112 = v3109;
                                            }

                                            const double v3113 = (input.m_settings.m_arp.m_settings[v3023].m_max - input.m_settings.m_arp.m_settings[v3023].m_min);
                                            const double v3114 = (v3112 * v3113);
                                            const double v3115 = (input.m_settings.m_arp.m_settings[v3023].m_min + v3114);
                                            v3290 = v3115;
                                        }
                                        else
                                        {
                                            const std::int64_t v3116 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_size);
                                            const size_t v3117 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                            const std::int64_t v3118 = CodegenInteger::FloorMod(std::get<1>(v2998[v2984[v3117]]), v3116);
                                            const size_t v3119 = static_cast<size_t>(v3118);
                                            const std::int64_t v3120 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_size);
                                            const size_t v3121 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                            const std::int64_t v3122 = CodegenInteger::FloorDiv(std::get<1>(v2998[v2984[v3121]]), v3120);
                                            [[maybe_unused]] unsigned char loop_v3123;
                                            loop_v3123 = static_cast<unsigned char>(0ULL);
                                            for (std::size_t v3124 = 0; v3124 < 8; ++v3124)
                                            {
                                                const bool v3125 = (v3124 <= v3119);
                                                bool v3126;
                                                if (v3125)
                                                {
                                                    v3126 = true;
                                                }
                                                else
                                                {
                                                    v3126 = false;
                                                }

                                                bool v3127;
                                                if (v3126)
                                                {
                                                    v3127 = ((((input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_gate) >> v3124) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v3127 = false;
                                                }

                                                const bool v3128 = (v3127 == true);
                                                unsigned char v3132;
                                                if (v3128)
                                                {
                                                    const size_t v3129 = static_cast<size_t>(loop_v3123);
                                                    const size_t v3130 = (static_cast<size_t>(v3129) + static_cast<size_t>(1));
                                                    const unsigned char v3131 = static_cast<unsigned char>((static_cast<unsigned long long>(v3130)) & 127ULL);
                                                    v3132 = v3131;
                                                }
                                                else
                                                {
                                                    v3132 = loop_v3123;
                                                }

                                                loop_v3123 = v3132;
                                            }

                                            const size_t v3133 = static_cast<size_t>(loop_v3123);
                                            const std::int64_t v3134 = static_cast<std::int64_t>(v3133);
                                            const std::int64_t v3135 = (static_cast<std::int64_t>(v3134) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const bool v3136 = (((((input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_gate) >> v3119) & 1u) != 0) == true);
                                            std::int64_t v3199;
                                            std::int64_t v3200;
                                            if (v3136)
                                            {
                                                v3199 = v3122;
                                                v3200 = v3135;
                                            }
                                            else
                                            {
                                                const size_t v3137 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_size));
                                                const size_t v3138 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                                const bool v3139 = (std::get<0>(v2998[v2984[v3138]]) == 0);
                                                bool v3140;
                                                if (v3139)
                                                {
                                                    v3140 = true;
                                                }
                                                else
                                                {
                                                    v3140 = false;
                                                }

                                                const bool v3141 = (v3140 == true);
                                                size_t v3146;
                                                if (v3141)
                                                {
                                                    v3146 = input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_size;
                                                }
                                                else
                                                {
                                                    const size_t v3142 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                                    const bool v3143 = (v3137 <= std::get<0>(v2998[v2984[v3142]]));
                                                    size_t v3145;
                                                    if (v3143)
                                                    {
                                                        v3145 = v3137;
                                                    }
                                                    else
                                                    {
                                                        const size_t v3144 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                                        v3145 = std::get<0>(v2998[v2984[v3144]]);
                                                    }

                                                    v3146 = v3145;
                                                }

                                                struct loop_v3147_Type
                                                {
                                                    size_t m_rhythmSlot;
                                                    std::int64_t m_motivePosition;
                                                    std::int64_t m_noteIndex;
                                                };

                                                [[maybe_unused]] loop_v3147_Type loop_v3147;
                                                loop_v3147.m_rhythmSlot = v3119;
                                                loop_v3147.m_motivePosition = static_cast<std::int64_t>(0LL);
                                                loop_v3147.m_noteIndex = static_cast<std::int64_t>(0LL);
                                                for (std::size_t v3148 = 0; v3148 < 15; ++v3148)
                                                {
                                                    const size_t v3149 = (static_cast<size_t>(15) - static_cast<size_t>(v3148));
                                                    const bool v3150 = (v3149 < v3146);
                                                    size_t v3195;
                                                    std::int64_t v3196;
                                                    std::int64_t v3197;
                                                    if (v3150)
                                                    {
                                                        const std::int64_t v3151 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_size);
                                                        const std::int64_t v3152 = static_cast<std::int64_t>(v3149);
                                                        const size_t v3153 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                                        const std::int64_t v3154 = (static_cast<std::int64_t>(std::get<1>(v2998[v2984[v3153]])) - static_cast<std::int64_t>(v3152));
                                                        const size_t v3155 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                                        const bool v3156 = (0 < std::get<0>(v2998[v2984[v3155]]));
                                                        std::int64_t v3162;
                                                        if (v3156)
                                                        {
                                                            const bool v3157 = (v3154 < static_cast<std::int64_t>(0LL));
                                                            std::int64_t v3161;
                                                            if (v3157)
                                                            {
                                                                const size_t v3158 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                                                const std::int64_t v3159 = static_cast<std::int64_t>(std::get<0>(v2998[v2984[v3158]]));
                                                                const std::int64_t v3160 = (static_cast<std::int64_t>(v3154) + static_cast<std::int64_t>(v3159));
                                                                v3161 = v3160;
                                                            }
                                                            else
                                                            {
                                                                v3161 = v3154;
                                                            }

                                                            v3162 = v3161;
                                                        }
                                                        else
                                                        {
                                                            v3162 = v3154;
                                                        }

                                                        const std::int64_t v3163 = CodegenInteger::FloorMod(v3162, v3151);
                                                        const size_t v3164 = static_cast<size_t>(v3163);
                                                        const std::int64_t v3165 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_size);
                                                        const std::int64_t v3166 = static_cast<std::int64_t>(v3149);
                                                        const size_t v3167 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                                        const std::int64_t v3168 = (static_cast<std::int64_t>(std::get<1>(v2998[v2984[v3167]])) - static_cast<std::int64_t>(v3166));
                                                        const size_t v3169 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                                        const bool v3170 = (0 < std::get<0>(v2998[v2984[v3169]]));
                                                        std::int64_t v3176;
                                                        if (v3170)
                                                        {
                                                            const bool v3171 = (v3168 < static_cast<std::int64_t>(0LL));
                                                            std::int64_t v3175;
                                                            if (v3171)
                                                            {
                                                                const size_t v3172 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                                                const std::int64_t v3173 = static_cast<std::int64_t>(std::get<0>(v2998[v2984[v3172]]));
                                                                const std::int64_t v3174 = (static_cast<std::int64_t>(v3168) + static_cast<std::int64_t>(v3173));
                                                                v3175 = v3174;
                                                            }
                                                            else
                                                            {
                                                                v3175 = v3168;
                                                            }

                                                            v3176 = v3175;
                                                        }
                                                        else
                                                        {
                                                            v3176 = v3168;
                                                        }

                                                        const std::int64_t v3177 = CodegenInteger::FloorDiv(v3176, v3165);
                                                        [[maybe_unused]] unsigned char loop_v3178;
                                                        loop_v3178 = static_cast<unsigned char>(0ULL);
                                                        for (std::size_t v3179 = 0; v3179 < 8; ++v3179)
                                                        {
                                                            const bool v3180 = (v3179 <= v3164);
                                                            bool v3181;
                                                            if (v3180)
                                                            {
                                                                v3181 = true;
                                                            }
                                                            else
                                                            {
                                                                v3181 = false;
                                                            }

                                                            bool v3182;
                                                            if (v3181)
                                                            {
                                                                v3182 = ((((input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_gate) >> v3179) & 1u) != 0);
                                                            }
                                                            else
                                                            {
                                                                v3182 = false;
                                                            }

                                                            const bool v3183 = (v3182 == true);
                                                            unsigned char v3187;
                                                            if (v3183)
                                                            {
                                                                const size_t v3184 = static_cast<size_t>(loop_v3178);
                                                                const size_t v3185 = (static_cast<size_t>(v3184) + static_cast<size_t>(1));
                                                                const unsigned char v3186 = static_cast<unsigned char>((static_cast<unsigned long long>(v3185)) & 127ULL);
                                                                v3187 = v3186;
                                                            }
                                                            else
                                                            {
                                                                v3187 = loop_v3178;
                                                            }

                                                            loop_v3178 = v3187;
                                                        }

                                                        const size_t v3188 = static_cast<size_t>(loop_v3178);
                                                        const std::int64_t v3189 = static_cast<std::int64_t>(v3188);
                                                        const std::int64_t v3190 = (static_cast<std::int64_t>(v3189) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                                        const bool v3191 = (((((input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_gate) >> v3164) & 1u) != 0) == true);
                                                        size_t v3192;
                                                        std::int64_t v3193;
                                                        std::int64_t v3194;
                                                        if (v3191)
                                                        {
                                                            v3192 = v3164;
                                                            v3193 = v3177;
                                                            v3194 = v3190;
                                                        }
                                                        else
                                                        {
                                                            v3192 = loop_v3147.m_rhythmSlot;
                                                            v3193 = loop_v3147.m_motivePosition;
                                                            v3194 = loop_v3147.m_noteIndex;
                                                        }

                                                        v3195 = v3192;
                                                        v3196 = v3193;
                                                        v3197 = v3194;
                                                    }
                                                    else
                                                    {
                                                        v3195 = loop_v3147.m_rhythmSlot;
                                                        v3196 = loop_v3147.m_motivePosition;
                                                        v3197 = loop_v3147.m_noteIndex;
                                                    }

                                                    loop_v3147.m_rhythmSlot = v3195;
                                                    loop_v3147.m_motivePosition = v3196;
                                                    loop_v3147.m_noteIndex = v3197;
                                                }

                                                v3199 = loop_v3147.m_motivePosition;
                                                v3200 = loop_v3147.m_noteIndex;
                                            }

                                            const bool v3201 = (input.m_settings.m_arp.m_settings[v3023].m_cycle == true);
                                            double v3283;
                                            if (v3201)
                                            {
                                                [[maybe_unused]] unsigned char loop_v3202;
                                                loop_v3202 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3203 = 0; v3203 < 8; ++v3203)
                                                {
                                                    const bool v3204 = (((((input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_gate) >> v3203) & 1u) != 0) == true);
                                                    unsigned char v3208;
                                                    if (v3204)
                                                    {
                                                        const size_t v3205 = static_cast<size_t>(loop_v3202);
                                                        const size_t v3206 = (static_cast<size_t>(v3205) + static_cast<size_t>(1));
                                                        const unsigned char v3207 = static_cast<unsigned char>((static_cast<unsigned long long>(v3206)) & 127ULL);
                                                        v3208 = v3207;
                                                    }
                                                    else
                                                    {
                                                        v3208 = loop_v3202;
                                                    }

                                                    loop_v3202 = v3208;
                                                }

                                                const size_t v3209 = static_cast<size_t>(loop_v3202);
                                                const bool v3210 = (input.m_settings.m_arp.m_settings[v3023].m_retro == true);
                                                std::int64_t v3213;
                                                if (v3210)
                                                {
                                                    const std::int64_t v3211 = static_cast<std::int64_t>(v3209);
                                                    const std::int64_t v3212 = (static_cast<std::int64_t>(v3211) - static_cast<std::int64_t>(v3200));
                                                    v3213 = v3212;
                                                }
                                                else
                                                {
                                                    v3213 = v3200;
                                                }

                                                const double v3214 = static_cast<double>(v3213);
                                                const double v3215 = (v3214 * input.m_settings.m_arp.m_settings[v3023].m_interval);
                                                const double v3216 = (input.m_settings.m_arp.m_settings[v3023].m_offset + v3215);
                                                const double v3217 = static_cast<double>(v3199);
                                                const double v3218 = (v3217 * input.m_settings.m_arp.m_settings[v3023].m_pageInterval);
                                                const double v3219 = (v3216 + v3218);
                                                [[maybe_unused]] unsigned char loop_v3220;
                                                loop_v3220 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3221 = 0; v3221 < 8; ++v3221)
                                                {
                                                    const bool v3222 = (((((input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_gate) >> v3221) & 1u) != 0) == true);
                                                    unsigned char v3226;
                                                    if (v3222)
                                                    {
                                                        const size_t v3223 = static_cast<size_t>(loop_v3220);
                                                        const size_t v3224 = (static_cast<size_t>(v3223) + static_cast<size_t>(1));
                                                        const unsigned char v3225 = static_cast<unsigned char>((static_cast<unsigned long long>(v3224)) & 127ULL);
                                                        v3226 = v3225;
                                                    }
                                                    else
                                                    {
                                                        v3226 = loop_v3220;
                                                    }

                                                    loop_v3220 = v3226;
                                                }

                                                const size_t v3227 = static_cast<size_t>(loop_v3220);
                                                const bool v3228 = (input.m_settings.m_arp.m_settings[v3023].m_retro == true);
                                                std::int64_t v3231;
                                                if (v3228)
                                                {
                                                    const std::int64_t v3229 = static_cast<std::int64_t>(v3227);
                                                    const std::int64_t v3230 = (static_cast<std::int64_t>(v3229) - static_cast<std::int64_t>(v3200));
                                                    v3231 = v3230;
                                                }
                                                else
                                                {
                                                    v3231 = v3200;
                                                }

                                                const double v3232 = static_cast<double>(v3231);
                                                const double v3233 = (v3232 * input.m_settings.m_arp.m_settings[v3023].m_interval);
                                                const double v3234 = (input.m_settings.m_arp.m_settings[v3023].m_offset + v3233);
                                                const double v3235 = static_cast<double>(v3199);
                                                const double v3236 = (v3235 * input.m_settings.m_arp.m_settings[v3023].m_pageInterval);
                                                const double v3237 = (v3234 + v3236);
                                                const double v3238 = (v3237 / 0x10000000000000p-51);
                                                const double v3239 = std::floor(v3238);
                                                const double v3240 = (0x10000000000000p-51 * v3239);
                                                const double v3241 = (v3219 - v3240);
                                                const bool v3242 = (1.0 < v3241);
                                                double v3244;
                                                if (v3242)
                                                {
                                                    const double v3243 = (0x10000000000000p-51 - v3241);
                                                    v3244 = v3243;
                                                }
                                                else
                                                {
                                                    v3244 = v3241;
                                                }

                                                v3283 = v3244;
                                            }
                                            else
                                            {
                                                [[maybe_unused]] unsigned char loop_v3245;
                                                loop_v3245 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3246 = 0; v3246 < 8; ++v3246)
                                                {
                                                    const bool v3247 = (((((input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_gate) >> v3246) & 1u) != 0) == true);
                                                    unsigned char v3251;
                                                    if (v3247)
                                                    {
                                                        const size_t v3248 = static_cast<size_t>(loop_v3245);
                                                        const size_t v3249 = (static_cast<size_t>(v3248) + static_cast<size_t>(1));
                                                        const unsigned char v3250 = static_cast<unsigned char>((static_cast<unsigned long long>(v3249)) & 127ULL);
                                                        v3251 = v3250;
                                                    }
                                                    else
                                                    {
                                                        v3251 = loop_v3245;
                                                    }

                                                    loop_v3245 = v3251;
                                                }

                                                const size_t v3252 = static_cast<size_t>(loop_v3245);
                                                const bool v3253 = (input.m_settings.m_arp.m_settings[v3023].m_retro == true);
                                                std::int64_t v3256;
                                                if (v3253)
                                                {
                                                    const std::int64_t v3254 = static_cast<std::int64_t>(v3252);
                                                    const std::int64_t v3255 = (static_cast<std::int64_t>(v3254) - static_cast<std::int64_t>(v3200));
                                                    v3256 = v3255;
                                                }
                                                else
                                                {
                                                    v3256 = v3200;
                                                }

                                                const double v3257 = static_cast<double>(v3256);
                                                const double v3258 = (v3257 * input.m_settings.m_arp.m_settings[v3023].m_interval);
                                                const double v3259 = (input.m_settings.m_arp.m_settings[v3023].m_offset + v3258);
                                                const double v3260 = static_cast<double>(v3199);
                                                const double v3261 = (v3260 * input.m_settings.m_arp.m_settings[v3023].m_pageInterval);
                                                const double v3262 = (v3259 + v3261);
                                                [[maybe_unused]] unsigned char loop_v3263;
                                                loop_v3263 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3264 = 0; v3264 < 8; ++v3264)
                                                {
                                                    const bool v3265 = (((((input.m_settings.m_arp.m_settings[v3023].m_rhythm.m_gate) >> v3264) & 1u) != 0) == true);
                                                    unsigned char v3269;
                                                    if (v3265)
                                                    {
                                                        const size_t v3266 = static_cast<size_t>(loop_v3263);
                                                        const size_t v3267 = (static_cast<size_t>(v3266) + static_cast<size_t>(1));
                                                        const unsigned char v3268 = static_cast<unsigned char>((static_cast<unsigned long long>(v3267)) & 127ULL);
                                                        v3269 = v3268;
                                                    }
                                                    else
                                                    {
                                                        v3269 = loop_v3263;
                                                    }

                                                    loop_v3263 = v3269;
                                                }

                                                const size_t v3270 = static_cast<size_t>(loop_v3263);
                                                const bool v3271 = (input.m_settings.m_arp.m_settings[v3023].m_retro == true);
                                                std::int64_t v3274;
                                                if (v3271)
                                                {
                                                    const std::int64_t v3272 = static_cast<std::int64_t>(v3270);
                                                    const std::int64_t v3273 = (static_cast<std::int64_t>(v3272) - static_cast<std::int64_t>(v3200));
                                                    v3274 = v3273;
                                                }
                                                else
                                                {
                                                    v3274 = v3200;
                                                }

                                                const double v3275 = static_cast<double>(v3274);
                                                const double v3276 = (v3275 * input.m_settings.m_arp.m_settings[v3023].m_interval);
                                                const double v3277 = (input.m_settings.m_arp.m_settings[v3023].m_offset + v3276);
                                                const double v3278 = static_cast<double>(v3199);
                                                const double v3279 = (v3278 * input.m_settings.m_arp.m_settings[v3023].m_pageInterval);
                                                const double v3280 = (v3277 + v3279);
                                                const double v3281 = std::floor(v3280);
                                                const double v3282 = (v3262 - v3281);
                                                v3283 = v3282;
                                            }

                                            const bool v3284 = (input.m_settings.m_arp.m_settings[v3023].m_invert == true);
                                            double v3286;
                                            if (v3284)
                                            {
                                                const double v3285 = (1.0 - v3283);
                                                v3286 = v3285;
                                            }
                                            else
                                            {
                                                v3286 = v3283;
                                            }

                                            const double v3287 = (input.m_settings.m_arp.m_settings[v3023].m_max - input.m_settings.m_arp.m_settings[v3023].m_min);
                                            const double v3288 = (v3286 * v3287);
                                            const double v3289 = (input.m_settings.m_arp.m_settings[v3023].m_min + v3288);
                                            v3290 = v3289;
                                        }

                                        const size_t v3291 = (static_cast<size_t>(v3023) / static_cast<size_t>(3));
                                        [[maybe_unused]] const auto v3292 = SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd, v3023, loop_v2952, v3290);
                                        std::get<0>(std::get<0>(v3022[v3023])) = std::get<1>(v2922[v2948]);
                                        std::get<1>(std::get<0>(v3022[v3023])) = loop_v2952;
                                        std::get<0>(std::get<2>(std::get<0>(v3022[v3023]))) = std::get<0>(v2998[v2984[v3291]]);
                                        std::get<1>(std::get<2>(std::get<0>(v3022[v3023]))) = std::get<1>(v2998[v2984[v3291]]);
                                        std::get<1>(v3022[v3023]) = v3290;
                                        std::get<0>(std::get<0>(std::get<2>(v3022[v3023])))[0] = v3292.m_selectedSection.m_high[0];
                                        std::get<0>(std::get<0>(std::get<2>(v3022[v3023])))[1] = v3292.m_selectedSection.m_high[1];
                                        std::get<0>(std::get<0>(std::get<2>(v3022[v3023])))[2] = v3292.m_selectedSection.m_high[2];
                                        std::get<1>(std::get<0>(std::get<2>(v3022[v3023])))[0] = v3292.m_selectedSection.m_total[0];
                                        std::get<1>(std::get<0>(std::get<2>(v3022[v3023])))[1] = v3292.m_selectedSection.m_total[1];
                                        std::get<1>(std::get<0>(std::get<2>(v3022[v3023])))[2] = v3292.m_selectedSection.m_total[2];
                                        std::get<0>(std::get<0>(std::get<1>(std::get<2>(v3022[v3023])))) = v3292.m_value.m_fraction.m_numerator;
                                        std::get<1>(std::get<0>(std::get<1>(std::get<2>(v3022[v3023])))) = v3292.m_value.m_fraction.m_denominator;
                                        std::get<1>(std::get<1>(std::get<2>(v3022[v3023]))) = v3292.m_value.m_octave;
                                        std::get<2>(std::get<1>(std::get<2>(v3022[v3023]))) = v3292.m_value.m_fractionOctaves;
                                    }

                                    v3293 = true;
                                    v3294 = v3022;
                                }
                                else
                                {
                                    v3293 = false;
                                    v3294 = std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9>{};
                                }

                                v3295 = v3293;
                                v3296 = v3294;
                            }
                            else
                            {
                                v3295 = false;
                                v3296 = std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9>{};
                            }

                            std::get<0>(v2947[v2948]) = v3295;
                            std::get<1>(v2947[v2948]) = v3296;
                        }

                        std::array<size_t, 6> v3297;
                        for (std::size_t v3298 = 0; v3298 < 6; ++v3298)
                        {
                            size_t v3309;
                            if (std::get<0>(v2907[v3298]))
                            {
                                [[maybe_unused]] size_t loop_v3299;
                                loop_v3299 = v3298;
                                for (std::size_t v3300 = 0; v3300 < 6; ++v3300)
                                {
                                    const bool v3301 = (v3300 < loop_v3299);
                                    bool v3302;
                                    if (v3301)
                                    {
                                        v3302 = true;
                                    }
                                    else
                                    {
                                        v3302 = false;
                                    }

                                    bool v3306;
                                    if (v3302)
                                    {
                                        bool v3305;
                                        if (std::get<0>(v2907[v3300]))
                                        {
                                            const bool v3303 = (std::get<1>(v2907[v3300]) == std::get<1>(v2907[v3298]));
                                            bool v3304;
                                            if (v3303)
                                            {
                                                v3304 = true;
                                            }
                                            else
                                            {
                                                v3304 = false;
                                            }

                                            v3305 = v3304;
                                        }
                                        else
                                        {
                                            v3305 = false;
                                        }

                                        v3306 = v3305;
                                    }
                                    else
                                    {
                                        v3306 = false;
                                    }

                                    const bool v3307 = (v3306 == true);
                                    size_t v3308;
                                    if (v3307)
                                    {
                                        v3308 = v3300;
                                    }
                                    else
                                    {
                                        v3308 = loop_v3299;
                                    }

                                    loop_v3299 = v3308;
                                }

                                v3309 = loop_v3299;
                            }
                            else
                            {
                                v3309 = v3298;
                            }

                            v3297[v3298] = v3309;
                        }

                        std::array<std::tuple<bool, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>, 6> v3310;
                        for (std::size_t v3311 = 0; v3311 < 6; ++v3311)
                        {
                            const bool v3312 = (v3297[v3311] == v3311);
                            bool v3313;
                            if (v3312)
                            {
                                v3313 = true;
                            }
                            else
                            {
                                v3313 = false;
                            }

                            const bool v3314 = (v3313 == true);
                            bool v3624;
                            unsigned short v3625;
                            bool v3626;
                            unsigned short v3627;
                            size_t v3628;
                            size_t v3629;
                            size_t v3630;
                            size_t v3631;
                            size_t v3632;
                            size_t v3633;
                            size_t v3634;
                            size_t v3635;
                            size_t v3636;
                            if (v3314)
                            {
                                bool v3611;
                                unsigned short v3612;
                                bool v3613;
                                unsigned short v3614;
                                size_t v3615;
                                size_t v3616;
                                size_t v3617;
                                size_t v3618;
                                size_t v3619;
                                size_t v3620;
                                size_t v3621;
                                size_t v3622;
                                size_t v3623;
                                if (std::get<0>(v2907[v3311]))
                                {
                                    const size_t v3315 = (static_cast<size_t>(2) * static_cast<size_t>(v3311));
                                    const size_t v3316 = (static_cast<size_t>(v3315) + static_cast<size_t>(0));
                                    bool v3598;
                                    unsigned short v3599;
                                    bool v3600;
                                    unsigned short v3601;
                                    size_t v3602;
                                    size_t v3603;
                                    size_t v3604;
                                    size_t v3605;
                                    size_t v3606;
                                    size_t v3607;
                                    size_t v3608;
                                    size_t v3609;
                                    size_t v3610;
                                    if (std::get<0>(v2947[v2934[v3316]]))
                                    {
                                        const size_t v3317 = (static_cast<size_t>(2) * static_cast<size_t>(v3311));
                                        const size_t v3318 = (static_cast<size_t>(v3317) + static_cast<size_t>(1));
                                        bool v3585;
                                        unsigned short v3586;
                                        bool v3587;
                                        unsigned short v3588;
                                        size_t v3589;
                                        size_t v3590;
                                        size_t v3591;
                                        size_t v3592;
                                        size_t v3593;
                                        size_t v3594;
                                        size_t v3595;
                                        size_t v3596;
                                        size_t v3597;
                                        if (std::get<0>(v2947[v2934[v3318]]))
                                        {
                                            std::array<std::tuple<bool, bool>, 9> v3319;
                                            for (std::size_t v3320 = 0; v3320 < 9; ++v3320)
                                            {
                                                const unsigned char v3321 = state.m_logic.m_snd.m_chooser[v3320].m_lens;
                                                const bool v3324 = (((static_cast<unsigned long long>(v3321) >> 0) & 1u) != 0);
                                                bool v3329;
                                                if (v3324)
                                                {
                                                    const std::int64_t v3325 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                                                    const std::int64_t v3326 = CodegenInteger::FloorMod(std::get<1>(v2907[v3311]), v3325);
                                                    const bool v3327 = (v3326 == static_cast<std::int64_t>(0LL));
                                                    bool v3328;
                                                    if (v3327)
                                                    {
                                                        v3328 = true;
                                                    }
                                                    else
                                                    {
                                                        v3328 = false;
                                                    }

                                                    v3329 = v3328;
                                                }
                                                else
                                                {
                                                    v3329 = false;
                                                }

                                                bool v3365;
                                                if (v3329)
                                                {
                                                    v3365 = true;
                                                }
                                                else
                                                {
                                                    const bool v3330 = (((static_cast<unsigned long long>(v3321) >> 1) & 1u) != 0);
                                                    bool v3335;
                                                    if (v3330)
                                                    {
                                                        const std::int64_t v3331 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                                                        const std::int64_t v3332 = CodegenInteger::FloorMod(std::get<1>(v2907[v3311]), v3331);
                                                        const bool v3333 = (v3332 == static_cast<std::int64_t>(0LL));
                                                        bool v3334;
                                                        if (v3333)
                                                        {
                                                            v3334 = true;
                                                        }
                                                        else
                                                        {
                                                            v3334 = false;
                                                        }

                                                        v3335 = v3334;
                                                    }
                                                    else
                                                    {
                                                        v3335 = false;
                                                    }

                                                    bool v3364;
                                                    if (v3335)
                                                    {
                                                        v3364 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v3336 = (((static_cast<unsigned long long>(v3321) >> 2) & 1u) != 0);
                                                        bool v3341;
                                                        if (v3336)
                                                        {
                                                            const std::int64_t v3337 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                                            const std::int64_t v3338 = CodegenInteger::FloorMod(std::get<1>(v2907[v3311]), v3337);
                                                            const bool v3339 = (v3338 == static_cast<std::int64_t>(0LL));
                                                            bool v3340;
                                                            if (v3339)
                                                            {
                                                                v3340 = true;
                                                            }
                                                            else
                                                            {
                                                                v3340 = false;
                                                            }

                                                            v3341 = v3340;
                                                        }
                                                        else
                                                        {
                                                            v3341 = false;
                                                        }

                                                        bool v3363;
                                                        if (v3341)
                                                        {
                                                            v3363 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v3342 = (((static_cast<unsigned long long>(v3321) >> 3) & 1u) != 0);
                                                            bool v3347;
                                                            if (v3342)
                                                            {
                                                                const std::int64_t v3343 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                                                const std::int64_t v3344 = CodegenInteger::FloorMod(std::get<1>(v2907[v3311]), v3343);
                                                                const bool v3345 = (v3344 == static_cast<std::int64_t>(0LL));
                                                                bool v3346;
                                                                if (v3345)
                                                                {
                                                                    v3346 = true;
                                                                }
                                                                else
                                                                {
                                                                    v3346 = false;
                                                                }

                                                                v3347 = v3346;
                                                            }
                                                            else
                                                            {
                                                                v3347 = false;
                                                            }

                                                            bool v3362;
                                                            if (v3347)
                                                            {
                                                                v3362 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v3348 = (((static_cast<unsigned long long>(v3321) >> 4) & 1u) != 0);
                                                                bool v3353;
                                                                if (v3348)
                                                                {
                                                                    const std::int64_t v3349 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                                                    const std::int64_t v3350 = CodegenInteger::FloorMod(std::get<1>(v2907[v3311]), v3349);
                                                                    const bool v3351 = (v3350 == static_cast<std::int64_t>(0LL));
                                                                    bool v3352;
                                                                    if (v3351)
                                                                    {
                                                                        v3352 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3352 = false;
                                                                    }

                                                                    v3353 = v3352;
                                                                }
                                                                else
                                                                {
                                                                    v3353 = false;
                                                                }

                                                                bool v3361;
                                                                if (v3353)
                                                                {
                                                                    v3361 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v3354 = (((static_cast<unsigned long long>(v3321) >> 5) & 1u) != 0);
                                                                    bool v3359;
                                                                    if (v3354)
                                                                    {
                                                                        const std::int64_t v3355 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                                                        const std::int64_t v3356 = CodegenInteger::FloorMod(std::get<1>(v2907[v3311]), v3355);
                                                                        const bool v3357 = (v3356 == static_cast<std::int64_t>(0LL));
                                                                        bool v3358;
                                                                        if (v3357)
                                                                        {
                                                                            v3358 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3358 = false;
                                                                        }

                                                                        v3359 = v3358;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3359 = false;
                                                                    }

                                                                    bool v3360;
                                                                    if (v3359)
                                                                    {
                                                                        v3360 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3360 = false;
                                                                    }

                                                                    v3361 = v3360;
                                                                }

                                                                v3362 = v3361;
                                                            }

                                                            v3363 = v3362;
                                                        }

                                                        v3364 = v3363;
                                                    }

                                                    v3365 = v3364;
                                                }

                                                const size_t v3366 = (static_cast<size_t>(v3320) / static_cast<size_t>(3));
                                                bool v3371;
                                                if (input.m_settings.m_arp.m_clock[v3366].m_present)
                                                {
                                                    const std::int64_t v3367 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v3366].m_value]);
                                                    const std::int64_t v3368 = CodegenInteger::FloorMod(std::get<1>(v2907[v3311]), v3367);
                                                    const bool v3369 = (v3368 == static_cast<std::int64_t>(0LL));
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
                                                else
                                                {
                                                    v3371 = false;
                                                }

                                                bool v3372;
                                                if (v3365)
                                                {
                                                    v3372 = true;
                                                }
                                                else
                                                {
                                                    v3372 = v3371;
                                                }

                                                bool v3381;
                                                if (v3372)
                                                {
                                                    const bool v3373 = (std::get<1>(std::get<1>(std::get<2>(std::get<1>(v2947[v2934[v3316]])[v3320]))) == std::get<1>(std::get<1>(std::get<2>(std::get<1>(v2947[v2934[v3318]])[v3320]))));
                                                    bool v3374;
                                                    if (v3373)
                                                    {
                                                        v3374 = true;
                                                    }
                                                    else
                                                    {
                                                        v3374 = false;
                                                    }

                                                    bool v3379;
                                                    if (v3374)
                                                    {
                                                        const size_t v3375 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2947[v2934[v3316]])[v3320]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2947[v2934[v3318]])[v3320]))))));
                                                        const size_t v3376 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2947[v2934[v3318]])[v3320]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2947[v2934[v3316]])[v3320]))))));
                                                        const bool v3377 = (v3375 == v3376);
                                                        bool v3378;
                                                        if (v3377)
                                                        {
                                                            v3378 = true;
                                                        }
                                                        else
                                                        {
                                                            v3378 = false;
                                                        }

                                                        v3379 = v3378;
                                                    }
                                                    else
                                                    {
                                                        v3379 = false;
                                                    }

                                                    const bool v3380 = !v3379;
                                                    v3381 = v3380;
                                                }
                                                else
                                                {
                                                    v3381 = false;
                                                }

                                                bool v3385;
                                                if (v3371)
                                                {
                                                    const std::int64_t v3382 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3320].m_rhythm.m_size);
                                                    const std::int64_t v3383 = CodegenInteger::FloorMod(std::get<1>(std::get<2>(std::get<0>(std::get<1>(v2947[v2934[v3318]])[v3320]))), v3382);
                                                    const size_t v3384 = static_cast<size_t>(v3383);
                                                    v3385 = ((((input.m_settings.m_arp.m_settings[v3320].m_rhythm.m_gate) >> v3384) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v3385 = false;
                                                }

                                                std::get<0>(v3319[v3320]) = v3381;
                                                std::get<1>(v3319[v3320]) = v3385;
                                            }

                                            std::array<bool, 9> v3386;
                                            for (std::size_t v3387 = 0; v3387 < 9; ++v3387)
                                            {
                                                v3386[v3387] = false;
                                            }

                                            [[maybe_unused]] std::array<bool, 9> loop_v3388;
                                            loop_v3388 = v3386;
                                            for (std::size_t v3389 = 0; v3389 < 9; ++v3389)
                                            {
                                                const size_t v3390 = (static_cast<size_t>(v3389) / static_cast<size_t>(3));
                                                const size_t v3391 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                                                const bool v3392 = (0 < v3389);
                                                bool v3393;
                                                if (v3392)
                                                {
                                                    v3393 = true;
                                                }
                                                else
                                                {
                                                    v3393 = false;
                                                }

                                                bool v3399;
                                                if (v3393)
                                                {
                                                    const bool v3394 = (v3391 == v3390);
                                                    bool v3395;
                                                    if (v3394)
                                                    {
                                                        v3395 = true;
                                                    }
                                                    else
                                                    {
                                                        v3395 = false;
                                                    }

                                                    const bool v3396 = !v3395;
                                                    bool v3398;
                                                    if (v3396)
                                                    {
                                                        v3398 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v3397 = !input.m_settings.m_routing.m_unisonMaster[v3390].m_present;
                                                        v3398 = v3397;
                                                    }

                                                    v3399 = v3398;
                                                }
                                                else
                                                {
                                                    v3399 = false;
                                                }

                                                bool v3400;
                                                if (v3399)
                                                {
                                                    v3400 = ((((input.m_settings.m_routing.m_interrupts[v3390]) >> v3391) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v3400 = false;
                                                }

                                                bool v3401;
                                                if (v3400)
                                                {
                                                    v3401 = loop_v3388[0];
                                                }
                                                else
                                                {
                                                    v3401 = false;
                                                }

                                                bool v3403;
                                                if (v3401)
                                                {
                                                    const bool v3402 = !((((input.m_settings.m_routing.m_muted) >> 0) & 1u) != 0);
                                                    v3403 = v3402;
                                                }
                                                else
                                                {
                                                    v3403 = false;
                                                }

                                                bool v3516;
                                                if (v3403)
                                                {
                                                    v3516 = true;
                                                }
                                                else
                                                {
                                                    const size_t v3404 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                                                    const bool v3405 = (1 < v3389);
                                                    bool v3406;
                                                    if (v3405)
                                                    {
                                                        v3406 = true;
                                                    }
                                                    else
                                                    {
                                                        v3406 = false;
                                                    }

                                                    bool v3412;
                                                    if (v3406)
                                                    {
                                                        const bool v3407 = (v3404 == v3390);
                                                        bool v3408;
                                                        if (v3407)
                                                        {
                                                            v3408 = true;
                                                        }
                                                        else
                                                        {
                                                            v3408 = false;
                                                        }

                                                        const bool v3409 = !v3408;
                                                        bool v3411;
                                                        if (v3409)
                                                        {
                                                            v3411 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v3410 = !input.m_settings.m_routing.m_unisonMaster[v3390].m_present;
                                                            v3411 = v3410;
                                                        }

                                                        v3412 = v3411;
                                                    }
                                                    else
                                                    {
                                                        v3412 = false;
                                                    }

                                                    bool v3413;
                                                    if (v3412)
                                                    {
                                                        v3413 = ((((input.m_settings.m_routing.m_interrupts[v3390]) >> v3404) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v3413 = false;
                                                    }

                                                    bool v3414;
                                                    if (v3413)
                                                    {
                                                        v3414 = loop_v3388[1];
                                                    }
                                                    else
                                                    {
                                                        v3414 = false;
                                                    }

                                                    bool v3416;
                                                    if (v3414)
                                                    {
                                                        const bool v3415 = !((((input.m_settings.m_routing.m_muted) >> 1) & 1u) != 0);
                                                        v3416 = v3415;
                                                    }
                                                    else
                                                    {
                                                        v3416 = false;
                                                    }

                                                    bool v3515;
                                                    if (v3416)
                                                    {
                                                        v3515 = true;
                                                    }
                                                    else
                                                    {
                                                        const size_t v3417 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                                                        const bool v3418 = (2 < v3389);
                                                        bool v3419;
                                                        if (v3418)
                                                        {
                                                            v3419 = true;
                                                        }
                                                        else
                                                        {
                                                            v3419 = false;
                                                        }

                                                        bool v3425;
                                                        if (v3419)
                                                        {
                                                            const bool v3420 = (v3417 == v3390);
                                                            bool v3421;
                                                            if (v3420)
                                                            {
                                                                v3421 = true;
                                                            }
                                                            else
                                                            {
                                                                v3421 = false;
                                                            }

                                                            const bool v3422 = !v3421;
                                                            bool v3424;
                                                            if (v3422)
                                                            {
                                                                v3424 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v3423 = !input.m_settings.m_routing.m_unisonMaster[v3390].m_present;
                                                                v3424 = v3423;
                                                            }

                                                            v3425 = v3424;
                                                        }
                                                        else
                                                        {
                                                            v3425 = false;
                                                        }

                                                        bool v3426;
                                                        if (v3425)
                                                        {
                                                            v3426 = ((((input.m_settings.m_routing.m_interrupts[v3390]) >> v3417) & 1u) != 0);
                                                        }
                                                        else
                                                        {
                                                            v3426 = false;
                                                        }

                                                        bool v3427;
                                                        if (v3426)
                                                        {
                                                            v3427 = loop_v3388[2];
                                                        }
                                                        else
                                                        {
                                                            v3427 = false;
                                                        }

                                                        bool v3429;
                                                        if (v3427)
                                                        {
                                                            const bool v3428 = !((((input.m_settings.m_routing.m_muted) >> 2) & 1u) != 0);
                                                            v3429 = v3428;
                                                        }
                                                        else
                                                        {
                                                            v3429 = false;
                                                        }

                                                        bool v3514;
                                                        if (v3429)
                                                        {
                                                            v3514 = true;
                                                        }
                                                        else
                                                        {
                                                            const size_t v3430 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                                                            const bool v3431 = (3 < v3389);
                                                            bool v3432;
                                                            if (v3431)
                                                            {
                                                                v3432 = true;
                                                            }
                                                            else
                                                            {
                                                                v3432 = false;
                                                            }

                                                            bool v3438;
                                                            if (v3432)
                                                            {
                                                                const bool v3433 = (v3430 == v3390);
                                                                bool v3434;
                                                                if (v3433)
                                                                {
                                                                    v3434 = true;
                                                                }
                                                                else
                                                                {
                                                                    v3434 = false;
                                                                }

                                                                const bool v3435 = !v3434;
                                                                bool v3437;
                                                                if (v3435)
                                                                {
                                                                    v3437 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v3436 = !input.m_settings.m_routing.m_unisonMaster[v3390].m_present;
                                                                    v3437 = v3436;
                                                                }

                                                                v3438 = v3437;
                                                            }
                                                            else
                                                            {
                                                                v3438 = false;
                                                            }

                                                            bool v3439;
                                                            if (v3438)
                                                            {
                                                                v3439 = ((((input.m_settings.m_routing.m_interrupts[v3390]) >> v3430) & 1u) != 0);
                                                            }
                                                            else
                                                            {
                                                                v3439 = false;
                                                            }

                                                            bool v3440;
                                                            if (v3439)
                                                            {
                                                                v3440 = loop_v3388[3];
                                                            }
                                                            else
                                                            {
                                                                v3440 = false;
                                                            }

                                                            bool v3442;
                                                            if (v3440)
                                                            {
                                                                const bool v3441 = !((((input.m_settings.m_routing.m_muted) >> 3) & 1u) != 0);
                                                                v3442 = v3441;
                                                            }
                                                            else
                                                            {
                                                                v3442 = false;
                                                            }

                                                            bool v3513;
                                                            if (v3442)
                                                            {
                                                                v3513 = true;
                                                            }
                                                            else
                                                            {
                                                                const size_t v3443 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                                                                const bool v3444 = (4 < v3389);
                                                                bool v3445;
                                                                if (v3444)
                                                                {
                                                                    v3445 = true;
                                                                }
                                                                else
                                                                {
                                                                    v3445 = false;
                                                                }

                                                                bool v3451;
                                                                if (v3445)
                                                                {
                                                                    const bool v3446 = (v3443 == v3390);
                                                                    bool v3447;
                                                                    if (v3446)
                                                                    {
                                                                        v3447 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3447 = false;
                                                                    }

                                                                    const bool v3448 = !v3447;
                                                                    bool v3450;
                                                                    if (v3448)
                                                                    {
                                                                        v3450 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        const bool v3449 = !input.m_settings.m_routing.m_unisonMaster[v3390].m_present;
                                                                        v3450 = v3449;
                                                                    }

                                                                    v3451 = v3450;
                                                                }
                                                                else
                                                                {
                                                                    v3451 = false;
                                                                }

                                                                bool v3452;
                                                                if (v3451)
                                                                {
                                                                    v3452 = ((((input.m_settings.m_routing.m_interrupts[v3390]) >> v3443) & 1u) != 0);
                                                                }
                                                                else
                                                                {
                                                                    v3452 = false;
                                                                }

                                                                bool v3453;
                                                                if (v3452)
                                                                {
                                                                    v3453 = loop_v3388[4];
                                                                }
                                                                else
                                                                {
                                                                    v3453 = false;
                                                                }

                                                                bool v3455;
                                                                if (v3453)
                                                                {
                                                                    const bool v3454 = !((((input.m_settings.m_routing.m_muted) >> 4) & 1u) != 0);
                                                                    v3455 = v3454;
                                                                }
                                                                else
                                                                {
                                                                    v3455 = false;
                                                                }

                                                                bool v3512;
                                                                if (v3455)
                                                                {
                                                                    v3512 = true;
                                                                }
                                                                else
                                                                {
                                                                    const size_t v3456 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                                                                    const bool v3457 = (5 < v3389);
                                                                    bool v3458;
                                                                    if (v3457)
                                                                    {
                                                                        v3458 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3458 = false;
                                                                    }

                                                                    bool v3464;
                                                                    if (v3458)
                                                                    {
                                                                        const bool v3459 = (v3456 == v3390);
                                                                        bool v3460;
                                                                        if (v3459)
                                                                        {
                                                                            v3460 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3460 = false;
                                                                        }

                                                                        const bool v3461 = !v3460;
                                                                        bool v3463;
                                                                        if (v3461)
                                                                        {
                                                                            v3463 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            const bool v3462 = !input.m_settings.m_routing.m_unisonMaster[v3390].m_present;
                                                                            v3463 = v3462;
                                                                        }

                                                                        v3464 = v3463;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3464 = false;
                                                                    }

                                                                    bool v3465;
                                                                    if (v3464)
                                                                    {
                                                                        v3465 = ((((input.m_settings.m_routing.m_interrupts[v3390]) >> v3456) & 1u) != 0);
                                                                    }
                                                                    else
                                                                    {
                                                                        v3465 = false;
                                                                    }

                                                                    bool v3466;
                                                                    if (v3465)
                                                                    {
                                                                        v3466 = loop_v3388[5];
                                                                    }
                                                                    else
                                                                    {
                                                                        v3466 = false;
                                                                    }

                                                                    bool v3468;
                                                                    if (v3466)
                                                                    {
                                                                        const bool v3467 = !((((input.m_settings.m_routing.m_muted) >> 5) & 1u) != 0);
                                                                        v3468 = v3467;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3468 = false;
                                                                    }

                                                                    bool v3511;
                                                                    if (v3468)
                                                                    {
                                                                        v3511 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v3469 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                                                                        const bool v3470 = (6 < v3389);
                                                                        bool v3471;
                                                                        if (v3470)
                                                                        {
                                                                            v3471 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3471 = false;
                                                                        }

                                                                        bool v3477;
                                                                        if (v3471)
                                                                        {
                                                                            const bool v3472 = (v3469 == v3390);
                                                                            bool v3473;
                                                                            if (v3472)
                                                                            {
                                                                                v3473 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3473 = false;
                                                                            }

                                                                            const bool v3474 = !v3473;
                                                                            bool v3476;
                                                                            if (v3474)
                                                                            {
                                                                                v3476 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                const bool v3475 = !input.m_settings.m_routing.m_unisonMaster[v3390].m_present;
                                                                                v3476 = v3475;
                                                                            }

                                                                            v3477 = v3476;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3477 = false;
                                                                        }

                                                                        bool v3478;
                                                                        if (v3477)
                                                                        {
                                                                            v3478 = ((((input.m_settings.m_routing.m_interrupts[v3390]) >> v3469) & 1u) != 0);
                                                                        }
                                                                        else
                                                                        {
                                                                            v3478 = false;
                                                                        }

                                                                        bool v3479;
                                                                        if (v3478)
                                                                        {
                                                                            v3479 = loop_v3388[6];
                                                                        }
                                                                        else
                                                                        {
                                                                            v3479 = false;
                                                                        }

                                                                        bool v3481;
                                                                        if (v3479)
                                                                        {
                                                                            const bool v3480 = !((((input.m_settings.m_routing.m_muted) >> 6) & 1u) != 0);
                                                                            v3481 = v3480;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3481 = false;
                                                                        }

                                                                        bool v3510;
                                                                        if (v3481)
                                                                        {
                                                                            v3510 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v3482 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                                                                            const bool v3483 = (7 < v3389);
                                                                            bool v3484;
                                                                            if (v3483)
                                                                            {
                                                                                v3484 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3484 = false;
                                                                            }

                                                                            bool v3490;
                                                                            if (v3484)
                                                                            {
                                                                                const bool v3485 = (v3482 == v3390);
                                                                                bool v3486;
                                                                                if (v3485)
                                                                                {
                                                                                    v3486 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3486 = false;
                                                                                }

                                                                                const bool v3487 = !v3486;
                                                                                bool v3489;
                                                                                if (v3487)
                                                                                {
                                                                                    v3489 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const bool v3488 = !input.m_settings.m_routing.m_unisonMaster[v3390].m_present;
                                                                                    v3489 = v3488;
                                                                                }

                                                                                v3490 = v3489;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3490 = false;
                                                                            }

                                                                            bool v3491;
                                                                            if (v3490)
                                                                            {
                                                                                v3491 = ((((input.m_settings.m_routing.m_interrupts[v3390]) >> v3482) & 1u) != 0);
                                                                            }
                                                                            else
                                                                            {
                                                                                v3491 = false;
                                                                            }

                                                                            bool v3492;
                                                                            if (v3491)
                                                                            {
                                                                                v3492 = loop_v3388[7];
                                                                            }
                                                                            else
                                                                            {
                                                                                v3492 = false;
                                                                            }

                                                                            bool v3494;
                                                                            if (v3492)
                                                                            {
                                                                                const bool v3493 = !((((input.m_settings.m_routing.m_muted) >> 7) & 1u) != 0);
                                                                                v3494 = v3493;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3494 = false;
                                                                            }

                                                                            bool v3509;
                                                                            if (v3494)
                                                                            {
                                                                                v3509 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                const size_t v3495 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                                                                                const bool v3496 = (8 < v3389);
                                                                                bool v3497;
                                                                                if (v3496)
                                                                                {
                                                                                    v3497 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3497 = false;
                                                                                }

                                                                                bool v3503;
                                                                                if (v3497)
                                                                                {
                                                                                    const bool v3498 = (v3495 == v3390);
                                                                                    bool v3499;
                                                                                    if (v3498)
                                                                                    {
                                                                                        v3499 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v3499 = false;
                                                                                    }

                                                                                    const bool v3500 = !v3499;
                                                                                    bool v3502;
                                                                                    if (v3500)
                                                                                    {
                                                                                        v3502 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const bool v3501 = !input.m_settings.m_routing.m_unisonMaster[v3390].m_present;
                                                                                        v3502 = v3501;
                                                                                    }

                                                                                    v3503 = v3502;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3503 = false;
                                                                                }

                                                                                bool v3504;
                                                                                if (v3503)
                                                                                {
                                                                                    v3504 = ((((input.m_settings.m_routing.m_interrupts[v3390]) >> v3495) & 1u) != 0);
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3504 = false;
                                                                                }

                                                                                bool v3505;
                                                                                if (v3504)
                                                                                {
                                                                                    v3505 = loop_v3388[8];
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3505 = false;
                                                                                }

                                                                                bool v3507;
                                                                                if (v3505)
                                                                                {
                                                                                    const bool v3506 = !((((input.m_settings.m_routing.m_muted) >> 8) & 1u) != 0);
                                                                                    v3507 = v3506;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3507 = false;
                                                                                }

                                                                                bool v3508;
                                                                                if (v3507)
                                                                                {
                                                                                    v3508 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3508 = false;
                                                                                }

                                                                                v3509 = v3508;
                                                                            }

                                                                            v3510 = v3509;
                                                                        }

                                                                        v3511 = v3510;
                                                                    }

                                                                    v3512 = v3511;
                                                                }

                                                                v3513 = v3512;
                                                            }

                                                            v3514 = v3513;
                                                        }

                                                        v3515 = v3514;
                                                    }

                                                    v3516 = v3515;
                                                }

                                                const size_t v3517 = (static_cast<size_t>(v3389) / static_cast<size_t>(3));
                                                const size_t v3518 = (static_cast<size_t>(v3389) / static_cast<size_t>(3));
                                                bool v3521;
                                                size_t v3522;
                                                if (input.m_settings.m_routing.m_unisonMaster[v3518].m_present)
                                                {
                                                    const size_t v3519 = (static_cast<size_t>(3) * static_cast<size_t>(v3518));
                                                    const size_t v3520 = (static_cast<size_t>(v3519) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3518].m_value));
                                                    v3521 = true;
                                                    v3522 = v3520;
                                                }
                                                else
                                                {
                                                    v3521 = false;
                                                    v3522 = size_t{};
                                                }

                                                size_t v3523;
                                                if (v3521)
                                                {
                                                    v3523 = v3522;
                                                }
                                                else
                                                {
                                                    v3523 = v3389;
                                                }

                                                bool v3524;
                                                if (((((input.m_settings.m_routing.m_onPitchChange) >> v3517) & 1u) != 0))
                                                {
                                                    v3524 = std::get<0>(v3319[v3523]);
                                                }
                                                else
                                                {
                                                    v3524 = false;
                                                }

                                                bool v3526;
                                                if (v3524)
                                                {
                                                    v3526 = true;
                                                }
                                                else
                                                {
                                                    bool v3525;
                                                    if (((((input.m_settings.m_routing.m_onSubTrigger) >> v3517) & 1u) != 0))
                                                    {
                                                        v3525 = std::get<1>(v3319[v3523]);
                                                    }
                                                    else
                                                    {
                                                        v3525 = false;
                                                    }

                                                    v3526 = v3525;
                                                }

                                                bool v3528;
                                                if (v3526)
                                                {
                                                    const bool v3527 = !v3516;
                                                    v3528 = v3527;
                                                }
                                                else
                                                {
                                                    v3528 = false;
                                                }

                                                loop_v3388[v3389] = v3528;
                                            }

                                            unsigned short v3529{};
                                            for (std::size_t v3530 = 0; v3530 < 9; ++v3530)
                                            {
                                                v3529 |= static_cast<unsigned short>(static_cast<unsigned long long>(loop_v3388[v3530]) << v3530);
                                            }

                                            const size_t v3531 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                                            bool v3534;
                                            size_t v3535;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3531].m_present)
                                            {
                                                const size_t v3532 = (static_cast<size_t>(3) * static_cast<size_t>(v3531));
                                                const size_t v3533 = (static_cast<size_t>(v3532) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3531].m_value));
                                                v3534 = true;
                                                v3535 = v3533;
                                            }
                                            else
                                            {
                                                v3534 = false;
                                                v3535 = size_t{};
                                            }

                                            size_t v3536;
                                            if (v3534)
                                            {
                                                v3536 = v3535;
                                            }
                                            else
                                            {
                                                v3536 = 0;
                                            }

                                            const size_t v3537 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                                            bool v3540;
                                            size_t v3541;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3537].m_present)
                                            {
                                                const size_t v3538 = (static_cast<size_t>(3) * static_cast<size_t>(v3537));
                                                const size_t v3539 = (static_cast<size_t>(v3538) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3537].m_value));
                                                v3540 = true;
                                                v3541 = v3539;
                                            }
                                            else
                                            {
                                                v3540 = false;
                                                v3541 = size_t{};
                                            }

                                            size_t v3542;
                                            if (v3540)
                                            {
                                                v3542 = v3541;
                                            }
                                            else
                                            {
                                                v3542 = 1;
                                            }

                                            const size_t v3543 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                                            bool v3546;
                                            size_t v3547;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3543].m_present)
                                            {
                                                const size_t v3544 = (static_cast<size_t>(3) * static_cast<size_t>(v3543));
                                                const size_t v3545 = (static_cast<size_t>(v3544) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3543].m_value));
                                                v3546 = true;
                                                v3547 = v3545;
                                            }
                                            else
                                            {
                                                v3546 = false;
                                                v3547 = size_t{};
                                            }

                                            size_t v3548;
                                            if (v3546)
                                            {
                                                v3548 = v3547;
                                            }
                                            else
                                            {
                                                v3548 = 2;
                                            }

                                            const size_t v3549 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                                            bool v3552;
                                            size_t v3553;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3549].m_present)
                                            {
                                                const size_t v3550 = (static_cast<size_t>(3) * static_cast<size_t>(v3549));
                                                const size_t v3551 = (static_cast<size_t>(v3550) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3549].m_value));
                                                v3552 = true;
                                                v3553 = v3551;
                                            }
                                            else
                                            {
                                                v3552 = false;
                                                v3553 = size_t{};
                                            }

                                            size_t v3554;
                                            if (v3552)
                                            {
                                                v3554 = v3553;
                                            }
                                            else
                                            {
                                                v3554 = 3;
                                            }

                                            const size_t v3555 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                                            bool v3558;
                                            size_t v3559;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3555].m_present)
                                            {
                                                const size_t v3556 = (static_cast<size_t>(3) * static_cast<size_t>(v3555));
                                                const size_t v3557 = (static_cast<size_t>(v3556) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3555].m_value));
                                                v3558 = true;
                                                v3559 = v3557;
                                            }
                                            else
                                            {
                                                v3558 = false;
                                                v3559 = size_t{};
                                            }

                                            size_t v3560;
                                            if (v3558)
                                            {
                                                v3560 = v3559;
                                            }
                                            else
                                            {
                                                v3560 = 4;
                                            }

                                            const size_t v3561 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                                            bool v3564;
                                            size_t v3565;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3561].m_present)
                                            {
                                                const size_t v3562 = (static_cast<size_t>(3) * static_cast<size_t>(v3561));
                                                const size_t v3563 = (static_cast<size_t>(v3562) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3561].m_value));
                                                v3564 = true;
                                                v3565 = v3563;
                                            }
                                            else
                                            {
                                                v3564 = false;
                                                v3565 = size_t{};
                                            }

                                            size_t v3566;
                                            if (v3564)
                                            {
                                                v3566 = v3565;
                                            }
                                            else
                                            {
                                                v3566 = 5;
                                            }

                                            const size_t v3567 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                                            bool v3570;
                                            size_t v3571;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3567].m_present)
                                            {
                                                const size_t v3568 = (static_cast<size_t>(3) * static_cast<size_t>(v3567));
                                                const size_t v3569 = (static_cast<size_t>(v3568) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3567].m_value));
                                                v3570 = true;
                                                v3571 = v3569;
                                            }
                                            else
                                            {
                                                v3570 = false;
                                                v3571 = size_t{};
                                            }

                                            size_t v3572;
                                            if (v3570)
                                            {
                                                v3572 = v3571;
                                            }
                                            else
                                            {
                                                v3572 = 6;
                                            }

                                            const size_t v3573 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                                            bool v3576;
                                            size_t v3577;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3573].m_present)
                                            {
                                                const size_t v3574 = (static_cast<size_t>(3) * static_cast<size_t>(v3573));
                                                const size_t v3575 = (static_cast<size_t>(v3574) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3573].m_value));
                                                v3576 = true;
                                                v3577 = v3575;
                                            }
                                            else
                                            {
                                                v3576 = false;
                                                v3577 = size_t{};
                                            }

                                            size_t v3578;
                                            if (v3576)
                                            {
                                                v3578 = v3577;
                                            }
                                            else
                                            {
                                                v3578 = 7;
                                            }

                                            const size_t v3579 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                                            bool v3582;
                                            size_t v3583;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3579].m_present)
                                            {
                                                const size_t v3580 = (static_cast<size_t>(3) * static_cast<size_t>(v3579));
                                                const size_t v3581 = (static_cast<size_t>(v3580) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3579].m_value));
                                                v3582 = true;
                                                v3583 = v3581;
                                            }
                                            else
                                            {
                                                v3582 = false;
                                                v3583 = size_t{};
                                            }

                                            size_t v3584;
                                            if (v3582)
                                            {
                                                v3584 = v3583;
                                            }
                                            else
                                            {
                                                v3584 = 8;
                                            }

                                            v3585 = true;
                                            v3586 = v3529;
                                            v3587 = true;
                                            v3588 = input.m_settings.m_routing.m_muted;
                                            v3589 = v3536;
                                            v3590 = v3542;
                                            v3591 = v3548;
                                            v3592 = v3554;
                                            v3593 = v3560;
                                            v3594 = v3566;
                                            v3595 = v3572;
                                            v3596 = v3578;
                                            v3597 = v3584;
                                        }
                                        else
                                        {
                                            v3585 = false;
                                            v3586 = static_cast<unsigned short>(0);
                                            v3587 = bool{};
                                            v3588 = static_cast<unsigned short>(0);
                                            v3589 = size_t{};
                                            v3590 = size_t{};
                                            v3591 = size_t{};
                                            v3592 = size_t{};
                                            v3593 = size_t{};
                                            v3594 = size_t{};
                                            v3595 = size_t{};
                                            v3596 = size_t{};
                                            v3597 = size_t{};
                                        }

                                        v3598 = v3585;
                                        v3599 = v3586;
                                        v3600 = v3587;
                                        v3601 = v3588;
                                        v3602 = v3589;
                                        v3603 = v3590;
                                        v3604 = v3591;
                                        v3605 = v3592;
                                        v3606 = v3593;
                                        v3607 = v3594;
                                        v3608 = v3595;
                                        v3609 = v3596;
                                        v3610 = v3597;
                                    }
                                    else
                                    {
                                        v3598 = false;
                                        v3599 = static_cast<unsigned short>(0);
                                        v3600 = bool{};
                                        v3601 = static_cast<unsigned short>(0);
                                        v3602 = size_t{};
                                        v3603 = size_t{};
                                        v3604 = size_t{};
                                        v3605 = size_t{};
                                        v3606 = size_t{};
                                        v3607 = size_t{};
                                        v3608 = size_t{};
                                        v3609 = size_t{};
                                        v3610 = size_t{};
                                    }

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
                                    v3621 = v3608;
                                    v3622 = v3609;
                                    v3623 = v3610;
                                }
                                else
                                {
                                    v3611 = false;
                                    v3612 = static_cast<unsigned short>(0);
                                    v3613 = bool{};
                                    v3614 = static_cast<unsigned short>(0);
                                    v3615 = size_t{};
                                    v3616 = size_t{};
                                    v3617 = size_t{};
                                    v3618 = size_t{};
                                    v3619 = size_t{};
                                    v3620 = size_t{};
                                    v3621 = size_t{};
                                    v3622 = size_t{};
                                    v3623 = size_t{};
                                }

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
                                v3634 = v3621;
                                v3635 = v3622;
                                v3636 = v3623;
                            }
                            else
                            {
                                v3624 = false;
                                v3625 = static_cast<unsigned short>(0);
                                v3626 = bool{};
                                v3627 = static_cast<unsigned short>(0);
                                v3628 = size_t{};
                                v3629 = size_t{};
                                v3630 = size_t{};
                                v3631 = size_t{};
                                v3632 = size_t{};
                                v3633 = size_t{};
                                v3634 = size_t{};
                                v3635 = size_t{};
                                v3636 = size_t{};
                            }

                            std::get<0>(v3310[v3311]) = v3624;
                            std::get<0>(std::get<1>(v3310[v3311])) = v3625;
                            std::get<1>(std::get<1>(v3310[v3311])) = v3626;
                            std::get<2>(std::get<1>(v3310[v3311])) = v3627;
                            std::get<3>(std::get<1>(v3310[v3311]))[0] = v3628;
                            std::get<3>(std::get<1>(v3310[v3311]))[1] = v3629;
                            std::get<3>(std::get<1>(v3310[v3311]))[2] = v3630;
                            std::get<3>(std::get<1>(v3310[v3311]))[3] = v3631;
                            std::get<3>(std::get<1>(v3310[v3311]))[4] = v3632;
                            std::get<3>(std::get<1>(v3310[v3311]))[5] = v3633;
                            std::get<3>(std::get<1>(v3310[v3311]))[6] = v3634;
                            std::get<3>(std::get<1>(v3310[v3311]))[7] = v3635;
                            std::get<3>(std::get<1>(v3310[v3311]))[8] = v3636;
                        }

                        std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>>, 9> v3637;
                        for (std::size_t v3638 = 0; v3638 < 9; ++v3638)
                        {
                            const size_t v3639 = (static_cast<size_t>(v3638) / static_cast<size_t>(3));
                            const size_t v3640 = (static_cast<size_t>(0) + static_cast<size_t>(v3639));
                            bool v3671;
                            std::uint8_t v3672;
                            std::uint8_t v3673;
                            std::uint8_t v3674;
                            std::uint8_t v3675;
                            std::uint8_t v3676;
                            std::uint8_t v3677;
                            size_t v3678;
                            size_t v3679;
                            std::int64_t v3680;
                            double v3681;
                            std::int64_t v3682;
                            if (std::get<0>(v3310[v3297[v3640]]))
                            {
                                bool v3641;
                                if (((((std::get<0>(std::get<1>(v3310[v3297[v3640]]))) >> v3638) & 1u) != 0))
                                {
                                    v3641 = std::get<1>(std::get<1>(v3310[v3297[v3640]]));
                                }
                                else
                                {
                                    v3641 = false;
                                }

                                bool v3643;
                                if (v3641)
                                {
                                    const bool v3642 = !((((std::get<2>(std::get<1>(v3310[v3297[v3640]]))) >> v3638) & 1u) != 0);
                                    v3643 = v3642;
                                }
                                else
                                {
                                    v3643 = false;
                                }

                                const bool v3644 = (v3643 == true);
                                bool v3659;
                                std::uint8_t v3660;
                                std::uint8_t v3661;
                                std::uint8_t v3662;
                                std::uint8_t v3663;
                                std::uint8_t v3664;
                                std::uint8_t v3665;
                                size_t v3666;
                                size_t v3667;
                                std::int64_t v3668;
                                double v3669;
                                std::int64_t v3670;
                                if (v3644)
                                {
                                    const size_t v3645 = (static_cast<size_t>(2) * static_cast<size_t>(v3640));
                                    const size_t v3646 = (static_cast<size_t>(v3645) + static_cast<size_t>(0));
                                    bool v3647;
                                    std::uint8_t v3648;
                                    std::uint8_t v3649;
                                    std::uint8_t v3650;
                                    std::uint8_t v3651;
                                    std::uint8_t v3652;
                                    std::uint8_t v3653;
                                    size_t v3654;
                                    size_t v3655;
                                    std::int64_t v3656;
                                    double v3657;
                                    std::int64_t v3658;
                                    if (std::get<0>(v2947[v2934[v3646]]))
                                    {
                                        v3647 = true;
                                        v3648 = std::get<0>(std::get<0>(std::get<2>(std::get<1>(v2947[v2934[v3646]])[std::get<3>(std::get<1>(v3310[v3297[v3640]]))[v3638]])))[0];
                                        v3649 = std::get<0>(std::get<0>(std::get<2>(std::get<1>(v2947[v2934[v3646]])[std::get<3>(std::get<1>(v3310[v3297[v3640]]))[v3638]])))[1];
                                        v3650 = std::get<0>(std::get<0>(std::get<2>(std::get<1>(v2947[v2934[v3646]])[std::get<3>(std::get<1>(v3310[v3297[v3640]]))[v3638]])))[2];
                                        v3651 = std::get<1>(std::get<0>(std::get<2>(std::get<1>(v2947[v2934[v3646]])[std::get<3>(std::get<1>(v3310[v3297[v3640]]))[v3638]])))[0];
                                        v3652 = std::get<1>(std::get<0>(std::get<2>(std::get<1>(v2947[v2934[v3646]])[std::get<3>(std::get<1>(v3310[v3297[v3640]]))[v3638]])))[1];
                                        v3653 = std::get<1>(std::get<0>(std::get<2>(std::get<1>(v2947[v2934[v3646]])[std::get<3>(std::get<1>(v3310[v3297[v3640]]))[v3638]])))[2];
                                        v3654 = std::get<0>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2947[v2934[v3646]])[std::get<3>(std::get<1>(v3310[v3297[v3640]]))[v3638]]))));
                                        v3655 = std::get<1>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2947[v2934[v3646]])[std::get<3>(std::get<1>(v3310[v3297[v3640]]))[v3638]]))));
                                        v3656 = std::get<1>(std::get<1>(std::get<2>(std::get<1>(v2947[v2934[v3646]])[std::get<3>(std::get<1>(v3310[v3297[v3640]]))[v3638]])));
                                        v3657 = std::get<2>(std::get<1>(std::get<2>(std::get<1>(v2947[v2934[v3646]])[std::get<3>(std::get<1>(v3310[v3297[v3640]]))[v3638]])));
                                        v3658 = input.m_settings.m_octaveOffset[v3638];
                                    }
                                    else
                                    {
                                        v3647 = false;
                                        v3648 = std::uint8_t{};
                                        v3649 = std::uint8_t{};
                                        v3650 = std::uint8_t{};
                                        v3651 = std::uint8_t{};
                                        v3652 = std::uint8_t{};
                                        v3653 = std::uint8_t{};
                                        v3654 = size_t{};
                                        v3655 = size_t{};
                                        v3656 = std::int64_t{};
                                        v3657 = double{};
                                        v3658 = std::int64_t{};
                                    }

                                    v3659 = v3647;
                                    v3660 = v3648;
                                    v3661 = v3649;
                                    v3662 = v3650;
                                    v3663 = v3651;
                                    v3664 = v3652;
                                    v3665 = v3653;
                                    v3666 = v3654;
                                    v3667 = v3655;
                                    v3668 = v3656;
                                    v3669 = v3657;
                                    v3670 = v3658;
                                }
                                else
                                {
                                    v3659 = false;
                                    v3660 = std::uint8_t{};
                                    v3661 = std::uint8_t{};
                                    v3662 = std::uint8_t{};
                                    v3663 = std::uint8_t{};
                                    v3664 = std::uint8_t{};
                                    v3665 = std::uint8_t{};
                                    v3666 = size_t{};
                                    v3667 = size_t{};
                                    v3668 = std::int64_t{};
                                    v3669 = double{};
                                    v3670 = std::int64_t{};
                                }

                                v3671 = v3659;
                                v3672 = v3660;
                                v3673 = v3661;
                                v3674 = v3662;
                                v3675 = v3663;
                                v3676 = v3664;
                                v3677 = v3665;
                                v3678 = v3666;
                                v3679 = v3667;
                                v3680 = v3668;
                                v3681 = v3669;
                                v3682 = v3670;
                            }
                            else
                            {
                                v3671 = false;
                                v3672 = std::uint8_t{};
                                v3673 = std::uint8_t{};
                                v3674 = std::uint8_t{};
                                v3675 = std::uint8_t{};
                                v3676 = std::uint8_t{};
                                v3677 = std::uint8_t{};
                                v3678 = size_t{};
                                v3679 = size_t{};
                                v3680 = std::int64_t{};
                                v3681 = double{};
                                v3682 = std::int64_t{};
                            }

                            std::get<0>(v3637[v3638]) = v3671;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3637[v3638]))))[0] = v3672;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3637[v3638]))))[1] = v3673;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3637[v3638]))))[2] = v3674;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3637[v3638]))))[0] = v3675;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3637[v3638]))))[1] = v3676;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3637[v3638]))))[2] = v3677;
                            std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3637[v3638]))))) = v3678;
                            std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3637[v3638]))))) = v3679;
                            std::get<1>(std::get<1>(std::get<0>(std::get<1>(v3637[v3638])))) = v3680;
                            std::get<2>(std::get<1>(std::get<0>(std::get<1>(v3637[v3638])))) = v3681;
                            std::get<1>(std::get<1>(v3637[v3638])) = v3682;
                        }

                        std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3683;
                        for (std::size_t v3684 = 0; v3684 < 3; ++v3684)
                        {
                            const size_t v3685 = (static_cast<size_t>(3) + static_cast<size_t>(v3684));
                            bool v3700;
                            std::int64_t v3701;
                            unsigned short v3702;
                            bool v3703;
                            unsigned short v3704;
                            size_t v3705;
                            size_t v3706;
                            size_t v3707;
                            size_t v3708;
                            size_t v3709;
                            size_t v3710;
                            size_t v3711;
                            size_t v3712;
                            size_t v3713;
                            if (std::get<0>(v2907[v3685]))
                            {
                                bool v3686;
                                std::int64_t v3687;
                                unsigned short v3688;
                                bool v3689;
                                unsigned short v3690;
                                size_t v3691;
                                size_t v3692;
                                size_t v3693;
                                size_t v3694;
                                size_t v3695;
                                size_t v3696;
                                size_t v3697;
                                size_t v3698;
                                size_t v3699;
                                if (std::get<0>(v3310[v3297[v3685]]))
                                {
                                    v3686 = true;
                                    v3687 = std::get<1>(v2907[v3685]);
                                    v3688 = std::get<0>(std::get<1>(v3310[v3297[v3685]]));
                                    v3689 = std::get<1>(std::get<1>(v3310[v3297[v3685]]));
                                    v3690 = std::get<2>(std::get<1>(v3310[v3297[v3685]]));
                                    v3691 = std::get<3>(std::get<1>(v3310[v3297[v3685]]))[0];
                                    v3692 = std::get<3>(std::get<1>(v3310[v3297[v3685]]))[1];
                                    v3693 = std::get<3>(std::get<1>(v3310[v3297[v3685]]))[2];
                                    v3694 = std::get<3>(std::get<1>(v3310[v3297[v3685]]))[3];
                                    v3695 = std::get<3>(std::get<1>(v3310[v3297[v3685]]))[4];
                                    v3696 = std::get<3>(std::get<1>(v3310[v3297[v3685]]))[5];
                                    v3697 = std::get<3>(std::get<1>(v3310[v3297[v3685]]))[6];
                                    v3698 = std::get<3>(std::get<1>(v3310[v3297[v3685]]))[7];
                                    v3699 = std::get<3>(std::get<1>(v3310[v3297[v3685]]))[8];
                                }
                                else
                                {
                                    v3686 = false;
                                    v3687 = std::int64_t{};
                                    v3688 = static_cast<unsigned short>(0);
                                    v3689 = bool{};
                                    v3690 = static_cast<unsigned short>(0);
                                    v3691 = size_t{};
                                    v3692 = size_t{};
                                    v3693 = size_t{};
                                    v3694 = size_t{};
                                    v3695 = size_t{};
                                    v3696 = size_t{};
                                    v3697 = size_t{};
                                    v3698 = size_t{};
                                    v3699 = size_t{};
                                }

                                v3700 = v3686;
                                v3701 = v3687;
                                v3702 = v3688;
                                v3703 = v3689;
                                v3704 = v3690;
                                v3705 = v3691;
                                v3706 = v3692;
                                v3707 = v3693;
                                v3708 = v3694;
                                v3709 = v3695;
                                v3710 = v3696;
                                v3711 = v3697;
                                v3712 = v3698;
                                v3713 = v3699;
                            }
                            else
                            {
                                v3700 = false;
                                v3701 = std::int64_t{};
                                v3702 = static_cast<unsigned short>(0);
                                v3703 = bool{};
                                v3704 = static_cast<unsigned short>(0);
                                v3705 = size_t{};
                                v3706 = size_t{};
                                v3707 = size_t{};
                                v3708 = size_t{};
                                v3709 = size_t{};
                                v3710 = size_t{};
                                v3711 = size_t{};
                                v3712 = size_t{};
                                v3713 = size_t{};
                            }

                            std::get<0>(v3683[v3684]) = v3700;
                            std::get<0>(std::get<1>(v3683[v3684])) = v3701;
                            std::get<0>(std::get<1>(std::get<1>(v3683[v3684]))) = v3702;
                            std::get<1>(std::get<1>(std::get<1>(v3683[v3684]))) = v3703;
                            std::get<2>(std::get<1>(std::get<1>(v3683[v3684]))) = v3704;
                            std::get<3>(std::get<1>(std::get<1>(v3683[v3684])))[0] = v3705;
                            std::get<3>(std::get<1>(std::get<1>(v3683[v3684])))[1] = v3706;
                            std::get<3>(std::get<1>(std::get<1>(v3683[v3684])))[2] = v3707;
                            std::get<3>(std::get<1>(std::get<1>(v3683[v3684])))[3] = v3708;
                            std::get<3>(std::get<1>(std::get<1>(v3683[v3684])))[4] = v3709;
                            std::get<3>(std::get<1>(std::get<1>(v3683[v3684])))[5] = v3710;
                            std::get<3>(std::get<1>(std::get<1>(v3683[v3684])))[6] = v3711;
                            std::get<3>(std::get<1>(std::get<1>(v3683[v3684])))[7] = v3712;
                            std::get<3>(std::get<1>(std::get<1>(v3683[v3684])))[8] = v3713;
                        }

                        v3714 = v3637;
                        v3715 = v3683;
                    }

                    v3716 = v3714;
                    v3717 = v3715;
                }
                else
                {
                    v3716 = v1900;
                    v3717 = v1902;
                }

                v3718 = v3716;
                v3719 = v3717;
            }
            else
            {
                v3718 = v1900;
                v3719 = v1902;
            }

            std::array<std::tuple<bool, std::tuple<double, double>>, 9> v3720;
            for (std::size_t v3721 = 0; v3721 < 9; ++v3721)
            {
                const size_t v3722 = (static_cast<size_t>(v3721) / static_cast<size_t>(3));
                const bool v3723 = !input.m_sample.m_clockRunning;
                const bool v3724 = (v3723 == true);
                bool v3764;
                double v3765;
                double v3766;
                if (v3724)
                {
                    v3764 = false;
                    v3765 = double{};
                    v3766 = double{};
                }
                else
                {
                    bool v3761;
                    double v3762;
                    double v3763;
                    if (std::get<0>(v3719[v3722]))
                    {
                        bool v3725;
                        if (((((std::get<0>(std::get<1>(std::get<1>(v3719[v3722])))) >> v3721) & 1u) != 0))
                        {
                            v3725 = std::get<1>(std::get<1>(std::get<1>(v3719[v3722])));
                        }
                        else
                        {
                            v3725 = false;
                        }

                        bool v3727;
                        if (v3725)
                        {
                            const bool v3726 = !((((std::get<2>(std::get<1>(std::get<1>(v3719[v3722])))) >> v3721) & 1u) != 0);
                            v3727 = v3726;
                        }
                        else
                        {
                            v3727 = false;
                        }

                        const bool v3728 = (v3727 == true);
                        bool v3738;
                        double v3739;
                        double v3740;
                        if (v3728)
                        {
                            const double v3729 = static_cast<double>(std::get<0>(std::get<1>(v3719[v3722])));
                            const double v3730 = static_cast<double>(input.m_change.m_time.m_period[5]);
                            const double v3731 = (v3729 / v3730);
                            const std::int64_t v3732 = static_cast<std::int64_t>(v1835[v3722]);
                            const double v3733 = static_cast<double>(v3732);
                            const double v3734 = static_cast<double>(input.m_change.m_time.m_period[5]);
                            const double v3735 = (v3733 / v3734);
                            const double v3736 = (v3735 / 0x10000000000000p-51);
                            const double v3737 = (v3731 + v3736);
                            v3738 = true;
                            v3739 = v3731;
                            v3740 = v3737;
                        }
                        else
                        {
                            v3738 = false;
                            v3739 = double{};
                            v3740 = double{};
                        }

                        v3761 = v3738;
                        v3762 = v3739;
                        v3763 = v3740;
                    }
                    else
                    {
                        bool v3741;
                        if (v1899)
                        {
                            v3741 = std::get<0>(v3718[v3721]);
                        }
                        else
                        {
                            v3741 = false;
                        }

                        const bool v3742 = (v3741 == true);
                        bool v3758;
                        double v3759;
                        double v3760;
                        if (v3742)
                        {
                            bool v3752;
                            double v3753;
                            double v3754;
                            if (std::get<0>(v1867[v3722]))
                            {
                                const double v3743 = static_cast<double>(std::get<0>(std::get<1>(v1867[v3722])));
                                const double v3744 = static_cast<double>(input.m_change.m_time.m_period[5]);
                                const double v3745 = (v3743 / v3744);
                                const std::int64_t v3746 = static_cast<std::int64_t>(v1835[v3722]);
                                const double v3747 = static_cast<double>(v3746);
                                const double v3748 = static_cast<double>(input.m_change.m_time.m_period[5]);
                                const double v3749 = (v3747 / v3748);
                                const double v3750 = (v3749 / 0x10000000000000p-51);
                                const double v3751 = (v3745 + v3750);
                                v3752 = true;
                                v3753 = v3745;
                                v3754 = v3751;
                            }
                            else
                            {
                                v3752 = false;
                                v3753 = double{};
                                v3754 = double{};
                            }

                            v3758 = v3752;
                            v3759 = v3753;
                            v3760 = v3754;
                        }
                        else
                        {
                            const bool v3755 = state.m_gateBounds[v3721].m_present;
                            const double v3756 = state.m_gateBounds[v3721].m_value.m_start;
                            const double v3757 = state.m_gateBounds[v3721].m_value.m_endExclusive;
                            v3758 = v3755;
                            v3759 = v3756;
                            v3760 = v3757;
                        }

                        v3761 = v3758;
                        v3762 = v3759;
                        v3763 = v3760;
                    }

                    v3764 = v3761;
                    v3765 = v3762;
                    v3766 = v3763;
                }

                std::get<0>(v3720[v3721]) = v3764;
                std::get<0>(std::get<1>(v3720[v3721])) = v3765;
                std::get<1>(std::get<1>(v3720[v3721])) = v3766;
            }

            std::array<std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>, 9> v3767;
            for (std::size_t v3768 = 0; v3768 < 9; ++v3768)
            {
                std::uint8_t v3780;
                std::uint8_t v3781;
                std::uint8_t v3782;
                std::uint8_t v3783;
                std::uint8_t v3784;
                std::uint8_t v3785;
                size_t v3786;
                size_t v3787;
                std::int64_t v3788;
                double v3789;
                std::int64_t v3790;
                if (std::get<0>(v3718[v3768]))
                {
                    v3780 = std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3718[v3768]))))[0];
                    v3781 = std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3718[v3768]))))[1];
                    v3782 = std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3718[v3768]))))[2];
                    v3783 = std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3718[v3768]))))[0];
                    v3784 = std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3718[v3768]))))[1];
                    v3785 = std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3718[v3768]))))[2];
                    v3786 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3718[v3768])))));
                    v3787 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3718[v3768])))));
                    v3788 = std::get<1>(std::get<1>(std::get<0>(std::get<1>(v3718[v3768]))));
                    v3789 = std::get<2>(std::get<1>(std::get<0>(std::get<1>(v3718[v3768]))));
                    v3790 = std::get<1>(std::get<1>(v3718[v3768]));
                }
                else
                {
                    const std::uint8_t v3769 = state.m_heldNote[v3768].m_pitch.m_selectedSection.m_high[0];
                    const std::uint8_t v3770 = state.m_heldNote[v3768].m_pitch.m_selectedSection.m_high[1];
                    const std::uint8_t v3771 = state.m_heldNote[v3768].m_pitch.m_selectedSection.m_high[2];
                    const std::uint8_t v3772 = state.m_heldNote[v3768].m_pitch.m_selectedSection.m_total[0];
                    const std::uint8_t v3773 = state.m_heldNote[v3768].m_pitch.m_selectedSection.m_total[1];
                    const std::uint8_t v3774 = state.m_heldNote[v3768].m_pitch.m_selectedSection.m_total[2];
                    const size_t v3775 = state.m_heldNote[v3768].m_pitch.m_value.m_fraction.m_numerator;
                    const size_t v3776 = state.m_heldNote[v3768].m_pitch.m_value.m_fraction.m_denominator;
                    const std::int64_t v3777 = state.m_heldNote[v3768].m_pitch.m_value.m_octave;
                    const double v3778 = state.m_heldNote[v3768].m_pitch.m_value.m_fractionOctaves;
                    const std::int64_t v3779 = state.m_heldNote[v3768].m_octave;
                    v3780 = v3769;
                    v3781 = v3770;
                    v3782 = v3771;
                    v3783 = v3772;
                    v3784 = v3773;
                    v3785 = v3774;
                    v3786 = v3775;
                    v3787 = v3776;
                    v3788 = v3777;
                    v3789 = v3778;
                    v3790 = v3779;
                }

                std::get<0>(std::get<0>(std::get<0>(v3767[v3768])))[0] = v3780;
                std::get<0>(std::get<0>(std::get<0>(v3767[v3768])))[1] = v3781;
                std::get<0>(std::get<0>(std::get<0>(v3767[v3768])))[2] = v3782;
                std::get<1>(std::get<0>(std::get<0>(v3767[v3768])))[0] = v3783;
                std::get<1>(std::get<0>(std::get<0>(v3767[v3768])))[1] = v3784;
                std::get<1>(std::get<0>(std::get<0>(v3767[v3768])))[2] = v3785;
                std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3767[v3768])))) = v3786;
                std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3767[v3768])))) = v3787;
                std::get<1>(std::get<1>(std::get<0>(v3767[v3768]))) = v3788;
                std::get<2>(std::get<1>(std::get<0>(v3767[v3768]))) = v3789;
                std::get<1>(v3767[v3768]) = v3790;
            }

            const std::uint8_t v3791 = std::get<0>(std::get<0>(std::get<0>(v3767[0])))[0];
            const std::uint8_t v3792 = std::get<0>(std::get<0>(std::get<0>(v3767[0])))[1];
            const std::uint8_t v3793 = std::get<0>(std::get<0>(std::get<0>(v3767[0])))[2];
            const std::uint8_t v3794 = std::get<1>(std::get<0>(std::get<0>(v3767[0])))[0];
            const std::uint8_t v3795 = std::get<1>(std::get<0>(std::get<0>(v3767[0])))[1];
            const std::uint8_t v3796 = std::get<1>(std::get<0>(std::get<0>(v3767[0])))[2];
            const size_t v3797 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3767[0]))));
            const size_t v3798 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3767[0]))));
            const std::int64_t v3799 = std::get<1>(std::get<1>(std::get<0>(v3767[0])));
            const double v3800 = std::get<2>(std::get<1>(std::get<0>(v3767[0])));
            const std::int64_t v3801 = std::get<1>(v3767[0]);
            const std::uint8_t v3802 = std::get<0>(std::get<0>(std::get<0>(v3767[1])))[0];
            const std::uint8_t v3803 = std::get<0>(std::get<0>(std::get<0>(v3767[1])))[1];
            const std::uint8_t v3804 = std::get<0>(std::get<0>(std::get<0>(v3767[1])))[2];
            const std::uint8_t v3805 = std::get<1>(std::get<0>(std::get<0>(v3767[1])))[0];
            const std::uint8_t v3806 = std::get<1>(std::get<0>(std::get<0>(v3767[1])))[1];
            const std::uint8_t v3807 = std::get<1>(std::get<0>(std::get<0>(v3767[1])))[2];
            const size_t v3808 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3767[1]))));
            const size_t v3809 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3767[1]))));
            const std::int64_t v3810 = std::get<1>(std::get<1>(std::get<0>(v3767[1])));
            const double v3811 = std::get<2>(std::get<1>(std::get<0>(v3767[1])));
            const std::int64_t v3812 = std::get<1>(v3767[1]);
            const std::uint8_t v3813 = std::get<0>(std::get<0>(std::get<0>(v3767[2])))[0];
            const std::uint8_t v3814 = std::get<0>(std::get<0>(std::get<0>(v3767[2])))[1];
            const std::uint8_t v3815 = std::get<0>(std::get<0>(std::get<0>(v3767[2])))[2];
            const std::uint8_t v3816 = std::get<1>(std::get<0>(std::get<0>(v3767[2])))[0];
            const std::uint8_t v3817 = std::get<1>(std::get<0>(std::get<0>(v3767[2])))[1];
            const std::uint8_t v3818 = std::get<1>(std::get<0>(std::get<0>(v3767[2])))[2];
            const size_t v3819 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3767[2]))));
            const size_t v3820 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3767[2]))));
            const std::int64_t v3821 = std::get<1>(std::get<1>(std::get<0>(v3767[2])));
            const double v3822 = std::get<2>(std::get<1>(std::get<0>(v3767[2])));
            const std::int64_t v3823 = std::get<1>(v3767[2]);
            const std::uint8_t v3824 = std::get<0>(std::get<0>(std::get<0>(v3767[3])))[0];
            const std::uint8_t v3825 = std::get<0>(std::get<0>(std::get<0>(v3767[3])))[1];
            const std::uint8_t v3826 = std::get<0>(std::get<0>(std::get<0>(v3767[3])))[2];
            const std::uint8_t v3827 = std::get<1>(std::get<0>(std::get<0>(v3767[3])))[0];
            const std::uint8_t v3828 = std::get<1>(std::get<0>(std::get<0>(v3767[3])))[1];
            const std::uint8_t v3829 = std::get<1>(std::get<0>(std::get<0>(v3767[3])))[2];
            const size_t v3830 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3767[3]))));
            const size_t v3831 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3767[3]))));
            const std::int64_t v3832 = std::get<1>(std::get<1>(std::get<0>(v3767[3])));
            const double v3833 = std::get<2>(std::get<1>(std::get<0>(v3767[3])));
            const std::int64_t v3834 = std::get<1>(v3767[3]);
            const std::uint8_t v3835 = std::get<0>(std::get<0>(std::get<0>(v3767[4])))[0];
            const std::uint8_t v3836 = std::get<0>(std::get<0>(std::get<0>(v3767[4])))[1];
            const std::uint8_t v3837 = std::get<0>(std::get<0>(std::get<0>(v3767[4])))[2];
            const std::uint8_t v3838 = std::get<1>(std::get<0>(std::get<0>(v3767[4])))[0];
            const std::uint8_t v3839 = std::get<1>(std::get<0>(std::get<0>(v3767[4])))[1];
            const std::uint8_t v3840 = std::get<1>(std::get<0>(std::get<0>(v3767[4])))[2];
            const size_t v3841 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3767[4]))));
            const size_t v3842 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3767[4]))));
            const std::int64_t v3843 = std::get<1>(std::get<1>(std::get<0>(v3767[4])));
            const double v3844 = std::get<2>(std::get<1>(std::get<0>(v3767[4])));
            const std::int64_t v3845 = std::get<1>(v3767[4]);
            const std::uint8_t v3846 = std::get<0>(std::get<0>(std::get<0>(v3767[5])))[0];
            const std::uint8_t v3847 = std::get<0>(std::get<0>(std::get<0>(v3767[5])))[1];
            const std::uint8_t v3848 = std::get<0>(std::get<0>(std::get<0>(v3767[5])))[2];
            const std::uint8_t v3849 = std::get<1>(std::get<0>(std::get<0>(v3767[5])))[0];
            const std::uint8_t v3850 = std::get<1>(std::get<0>(std::get<0>(v3767[5])))[1];
            const std::uint8_t v3851 = std::get<1>(std::get<0>(std::get<0>(v3767[5])))[2];
            const size_t v3852 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3767[5]))));
            const size_t v3853 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3767[5]))));
            const std::int64_t v3854 = std::get<1>(std::get<1>(std::get<0>(v3767[5])));
            const double v3855 = std::get<2>(std::get<1>(std::get<0>(v3767[5])));
            const std::int64_t v3856 = std::get<1>(v3767[5]);
            const std::uint8_t v3857 = std::get<0>(std::get<0>(std::get<0>(v3767[6])))[0];
            const std::uint8_t v3858 = std::get<0>(std::get<0>(std::get<0>(v3767[6])))[1];
            const std::uint8_t v3859 = std::get<0>(std::get<0>(std::get<0>(v3767[6])))[2];
            const std::uint8_t v3860 = std::get<1>(std::get<0>(std::get<0>(v3767[6])))[0];
            const std::uint8_t v3861 = std::get<1>(std::get<0>(std::get<0>(v3767[6])))[1];
            const std::uint8_t v3862 = std::get<1>(std::get<0>(std::get<0>(v3767[6])))[2];
            const size_t v3863 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3767[6]))));
            const size_t v3864 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3767[6]))));
            const std::int64_t v3865 = std::get<1>(std::get<1>(std::get<0>(v3767[6])));
            const double v3866 = std::get<2>(std::get<1>(std::get<0>(v3767[6])));
            const std::int64_t v3867 = std::get<1>(v3767[6]);
            const std::uint8_t v3868 = std::get<0>(std::get<0>(std::get<0>(v3767[7])))[0];
            const std::uint8_t v3869 = std::get<0>(std::get<0>(std::get<0>(v3767[7])))[1];
            const std::uint8_t v3870 = std::get<0>(std::get<0>(std::get<0>(v3767[7])))[2];
            const std::uint8_t v3871 = std::get<1>(std::get<0>(std::get<0>(v3767[7])))[0];
            const std::uint8_t v3872 = std::get<1>(std::get<0>(std::get<0>(v3767[7])))[1];
            const std::uint8_t v3873 = std::get<1>(std::get<0>(std::get<0>(v3767[7])))[2];
            const size_t v3874 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3767[7]))));
            const size_t v3875 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3767[7]))));
            const std::int64_t v3876 = std::get<1>(std::get<1>(std::get<0>(v3767[7])));
            const double v3877 = std::get<2>(std::get<1>(std::get<0>(v3767[7])));
            const std::int64_t v3878 = std::get<1>(v3767[7]);
            const std::uint8_t v3879 = std::get<0>(std::get<0>(std::get<0>(v3767[8])))[0];
            const std::uint8_t v3880 = std::get<0>(std::get<0>(std::get<0>(v3767[8])))[1];
            const std::uint8_t v3881 = std::get<0>(std::get<0>(std::get<0>(v3767[8])))[2];
            const std::uint8_t v3882 = std::get<1>(std::get<0>(std::get<0>(v3767[8])))[0];
            const std::uint8_t v3883 = std::get<1>(std::get<0>(std::get<0>(v3767[8])))[1];
            const std::uint8_t v3884 = std::get<1>(std::get<0>(std::get<0>(v3767[8])))[2];
            const size_t v3885 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3767[8]))));
            const size_t v3886 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3767[8]))));
            const std::int64_t v3887 = std::get<1>(std::get<1>(std::get<0>(v3767[8])));
            const double v3888 = std::get<2>(std::get<1>(std::get<0>(v3767[8])));
            const std::int64_t v3889 = std::get<1>(v3767[8]);
            const bool v3890 = std::get<0>(v3720[0]);
            const double v3891 = std::get<0>(std::get<1>(v3720[0]));
            const double v3892 = std::get<1>(std::get<1>(v3720[0]));
            const bool v3893 = std::get<0>(v3720[1]);
            const double v3894 = std::get<0>(std::get<1>(v3720[1]));
            const double v3895 = std::get<1>(std::get<1>(v3720[1]));
            const bool v3896 = std::get<0>(v3720[2]);
            const double v3897 = std::get<0>(std::get<1>(v3720[2]));
            const double v3898 = std::get<1>(std::get<1>(v3720[2]));
            const bool v3899 = std::get<0>(v3720[3]);
            const double v3900 = std::get<0>(std::get<1>(v3720[3]));
            const double v3901 = std::get<1>(std::get<1>(v3720[3]));
            const bool v3902 = std::get<0>(v3720[4]);
            const double v3903 = std::get<0>(std::get<1>(v3720[4]));
            const double v3904 = std::get<1>(std::get<1>(v3720[4]));
            const bool v3905 = std::get<0>(v3720[5]);
            const double v3906 = std::get<0>(std::get<1>(v3720[5]));
            const double v3907 = std::get<1>(std::get<1>(v3720[5]));
            const bool v3908 = std::get<0>(v3720[6]);
            const double v3909 = std::get<0>(std::get<1>(v3720[6]));
            const double v3910 = std::get<1>(std::get<1>(v3720[6]));
            const bool v3911 = std::get<0>(v3720[7]);
            const double v3912 = std::get<0>(std::get<1>(v3720[7]));
            const double v3913 = std::get<1>(std::get<1>(v3720[7]));
            const bool v3914 = std::get<0>(v3720[8]);
            const double v3915 = std::get<0>(std::get<1>(v3720[8]));
            const double v3916 = std::get<1>(std::get<1>(v3720[8]));
            state.m_heldNote[0].m_pitch.m_selectedSection.m_high[0] = v3791;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_high[1] = v3792;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_high[2] = v3793;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_total[0] = v3794;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_total[1] = v3795;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_total[2] = v3796;
            state.m_heldNote[0].m_pitch.m_value.m_fraction.m_numerator = v3797;
            state.m_heldNote[0].m_pitch.m_value.m_fraction.m_denominator = v3798;
            state.m_heldNote[0].m_pitch.m_value.m_octave = v3799;
            state.m_heldNote[0].m_pitch.m_value.m_fractionOctaves = v3800;
            state.m_heldNote[0].m_octave = v3801;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_high[0] = v3802;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_high[1] = v3803;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_high[2] = v3804;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_total[0] = v3805;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_total[1] = v3806;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_total[2] = v3807;
            state.m_heldNote[1].m_pitch.m_value.m_fraction.m_numerator = v3808;
            state.m_heldNote[1].m_pitch.m_value.m_fraction.m_denominator = v3809;
            state.m_heldNote[1].m_pitch.m_value.m_octave = v3810;
            state.m_heldNote[1].m_pitch.m_value.m_fractionOctaves = v3811;
            state.m_heldNote[1].m_octave = v3812;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_high[0] = v3813;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_high[1] = v3814;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_high[2] = v3815;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_total[0] = v3816;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_total[1] = v3817;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_total[2] = v3818;
            state.m_heldNote[2].m_pitch.m_value.m_fraction.m_numerator = v3819;
            state.m_heldNote[2].m_pitch.m_value.m_fraction.m_denominator = v3820;
            state.m_heldNote[2].m_pitch.m_value.m_octave = v3821;
            state.m_heldNote[2].m_pitch.m_value.m_fractionOctaves = v3822;
            state.m_heldNote[2].m_octave = v3823;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_high[0] = v3824;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_high[1] = v3825;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_high[2] = v3826;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_total[0] = v3827;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_total[1] = v3828;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_total[2] = v3829;
            state.m_heldNote[3].m_pitch.m_value.m_fraction.m_numerator = v3830;
            state.m_heldNote[3].m_pitch.m_value.m_fraction.m_denominator = v3831;
            state.m_heldNote[3].m_pitch.m_value.m_octave = v3832;
            state.m_heldNote[3].m_pitch.m_value.m_fractionOctaves = v3833;
            state.m_heldNote[3].m_octave = v3834;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_high[0] = v3835;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_high[1] = v3836;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_high[2] = v3837;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_total[0] = v3838;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_total[1] = v3839;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_total[2] = v3840;
            state.m_heldNote[4].m_pitch.m_value.m_fraction.m_numerator = v3841;
            state.m_heldNote[4].m_pitch.m_value.m_fraction.m_denominator = v3842;
            state.m_heldNote[4].m_pitch.m_value.m_octave = v3843;
            state.m_heldNote[4].m_pitch.m_value.m_fractionOctaves = v3844;
            state.m_heldNote[4].m_octave = v3845;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_high[0] = v3846;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_high[1] = v3847;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_high[2] = v3848;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_total[0] = v3849;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_total[1] = v3850;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_total[2] = v3851;
            state.m_heldNote[5].m_pitch.m_value.m_fraction.m_numerator = v3852;
            state.m_heldNote[5].m_pitch.m_value.m_fraction.m_denominator = v3853;
            state.m_heldNote[5].m_pitch.m_value.m_octave = v3854;
            state.m_heldNote[5].m_pitch.m_value.m_fractionOctaves = v3855;
            state.m_heldNote[5].m_octave = v3856;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_high[0] = v3857;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_high[1] = v3858;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_high[2] = v3859;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_total[0] = v3860;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_total[1] = v3861;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_total[2] = v3862;
            state.m_heldNote[6].m_pitch.m_value.m_fraction.m_numerator = v3863;
            state.m_heldNote[6].m_pitch.m_value.m_fraction.m_denominator = v3864;
            state.m_heldNote[6].m_pitch.m_value.m_octave = v3865;
            state.m_heldNote[6].m_pitch.m_value.m_fractionOctaves = v3866;
            state.m_heldNote[6].m_octave = v3867;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_high[0] = v3868;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_high[1] = v3869;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_high[2] = v3870;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_total[0] = v3871;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_total[1] = v3872;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_total[2] = v3873;
            state.m_heldNote[7].m_pitch.m_value.m_fraction.m_numerator = v3874;
            state.m_heldNote[7].m_pitch.m_value.m_fraction.m_denominator = v3875;
            state.m_heldNote[7].m_pitch.m_value.m_octave = v3876;
            state.m_heldNote[7].m_pitch.m_value.m_fractionOctaves = v3877;
            state.m_heldNote[7].m_octave = v3878;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_high[0] = v3879;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_high[1] = v3880;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_high[2] = v3881;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_total[0] = v3882;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_total[1] = v3883;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_total[2] = v3884;
            state.m_heldNote[8].m_pitch.m_value.m_fraction.m_numerator = v3885;
            state.m_heldNote[8].m_pitch.m_value.m_fraction.m_denominator = v3886;
            state.m_heldNote[8].m_pitch.m_value.m_octave = v3887;
            state.m_heldNote[8].m_pitch.m_value.m_fractionOctaves = v3888;
            state.m_heldNote[8].m_octave = v3889;
            state.m_gateBounds[0].m_present = v3890;
            state.m_gateBounds[0].m_value.m_start = v3891;
            state.m_gateBounds[0].m_value.m_endExclusive = v3892;
            state.m_gateBounds[1].m_present = v3893;
            state.m_gateBounds[1].m_value.m_start = v3894;
            state.m_gateBounds[1].m_value.m_endExclusive = v3895;
            state.m_gateBounds[2].m_present = v3896;
            state.m_gateBounds[2].m_value.m_start = v3897;
            state.m_gateBounds[2].m_value.m_endExclusive = v3898;
            state.m_gateBounds[3].m_present = v3899;
            state.m_gateBounds[3].m_value.m_start = v3900;
            state.m_gateBounds[3].m_value.m_endExclusive = v3901;
            state.m_gateBounds[4].m_present = v3902;
            state.m_gateBounds[4].m_value.m_start = v3903;
            state.m_gateBounds[4].m_value.m_endExclusive = v3904;
            state.m_gateBounds[5].m_present = v3905;
            state.m_gateBounds[5].m_value.m_start = v3906;
            state.m_gateBounds[5].m_value.m_endExclusive = v3907;
            state.m_gateBounds[6].m_present = v3908;
            state.m_gateBounds[6].m_value.m_start = v3909;
            state.m_gateBounds[6].m_value.m_endExclusive = v3910;
            state.m_gateBounds[7].m_present = v3911;
            state.m_gateBounds[7].m_value.m_start = v3912;
            state.m_gateBounds[7].m_value.m_endExclusive = v3913;
            state.m_gateBounds[8].m_present = v3914;
            state.m_gateBounds[8].m_value.m_start = v3915;
            state.m_gateBounds[8].m_value.m_endExclusive = v3916;
            unsigned char v3917{};
            for (std::size_t v3918 = 0; v3918 < 3; ++v3918)
            {
                bool v3921;
                if (v1899)
                {
                    const size_t v3919 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v3920 = (static_cast<size_t>(v3919) + static_cast<size_t>(v3918));
                    v3921 = std::get<0>(v3718[v3920]);
                }
                else
                {
                    v3921 = false;
                }

                v3917 |= static_cast<unsigned char>(static_cast<unsigned long long>(v3921) << v3918);
            }

            unsigned char v3922{};
            for (std::size_t v3923 = 0; v3923 < 3; ++v3923)
            {
                v3922 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v3923);
            }

            bool v3926;
            if (v1899)
            {
                const size_t v3924 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                const size_t v3925 = (static_cast<size_t>(v3924) + static_cast<size_t>(0));
                v3926 = std::get<0>(v3718[v3925]);
            }
            else
            {
                v3926 = false;
            }

            bool v3935;
            if (v3926)
            {
                v3935 = true;
            }
            else
            {
                bool v3929;
                if (v1899)
                {
                    const size_t v3927 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v3928 = (static_cast<size_t>(v3927) + static_cast<size_t>(1));
                    v3929 = std::get<0>(v3718[v3928]);
                }
                else
                {
                    v3929 = false;
                }

                bool v3934;
                if (v3929)
                {
                    v3934 = true;
                }
                else
                {
                    bool v3932;
                    if (v1899)
                    {
                        const size_t v3930 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                        const size_t v3931 = (static_cast<size_t>(v3930) + static_cast<size_t>(2));
                        v3932 = std::get<0>(v3718[v3931]);
                    }
                    else
                    {
                        v3932 = false;
                    }

                    bool v3933;
                    if (v3932)
                    {
                        v3933 = true;
                    }
                    else
                    {
                        v3933 = false;
                    }

                    v3934 = v3933;
                }

                v3935 = v3934;
            }

            const bool v3936 = (v3935 == true);
            double v3941;
            if (v3936)
            {
                const std::int64_t v3937 = static_cast<std::int64_t>(v1835[0]);
                const double v3938 = static_cast<double>(v3937);
                const double v3939 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v3940 = (v3938 / v3939);
                v3941 = v3940;
            }
            else
            {
                v3941 = 1.0;
            }

            bool v3946;
            double v3947;
            if (std::get<0>(v1867[0]))
            {
                const double v3942 = static_cast<double>(std::get<0>(std::get<1>(v1867[0])));
                const double v3943 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v3944 = (v3942 / v3943);
                const double v3945 = (input.m_sample.m_modulatedPhase - v3944);
                v3946 = true;
                v3947 = v3945;
            }
            else
            {
                v3946 = false;
                v3947 = double{};
            }

            double v3948;
            if (v3946)
            {
                v3948 = v3947;
            }
            else
            {
                v3948 = 0.0;
            }

            unsigned char v3949{};
            for (std::size_t v3950 = 0; v3950 < 3; ++v3950)
            {
                bool v3953;
                if (v1899)
                {
                    const size_t v3951 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v3952 = (static_cast<size_t>(v3951) + static_cast<size_t>(v3950));
                    v3953 = std::get<0>(v3718[v3952]);
                }
                else
                {
                    v3953 = false;
                }

                v3949 |= static_cast<unsigned char>(static_cast<unsigned long long>(v3953) << v3950);
            }

            unsigned char v3954{};
            for (std::size_t v3955 = 0; v3955 < 3; ++v3955)
            {
                v3954 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v3955);
            }

            bool v3958;
            if (v1899)
            {
                const size_t v3956 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                const size_t v3957 = (static_cast<size_t>(v3956) + static_cast<size_t>(0));
                v3958 = std::get<0>(v3718[v3957]);
            }
            else
            {
                v3958 = false;
            }

            bool v3967;
            if (v3958)
            {
                v3967 = true;
            }
            else
            {
                bool v3961;
                if (v1899)
                {
                    const size_t v3959 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v3960 = (static_cast<size_t>(v3959) + static_cast<size_t>(1));
                    v3961 = std::get<0>(v3718[v3960]);
                }
                else
                {
                    v3961 = false;
                }

                bool v3966;
                if (v3961)
                {
                    v3966 = true;
                }
                else
                {
                    bool v3964;
                    if (v1899)
                    {
                        const size_t v3962 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                        const size_t v3963 = (static_cast<size_t>(v3962) + static_cast<size_t>(2));
                        v3964 = std::get<0>(v3718[v3963]);
                    }
                    else
                    {
                        v3964 = false;
                    }

                    bool v3965;
                    if (v3964)
                    {
                        v3965 = true;
                    }
                    else
                    {
                        v3965 = false;
                    }

                    v3966 = v3965;
                }

                v3967 = v3966;
            }

            const bool v3968 = (v3967 == true);
            double v3973;
            if (v3968)
            {
                const std::int64_t v3969 = static_cast<std::int64_t>(v1835[1]);
                const double v3970 = static_cast<double>(v3969);
                const double v3971 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v3972 = (v3970 / v3971);
                v3973 = v3972;
            }
            else
            {
                v3973 = 1.0;
            }

            bool v3978;
            double v3979;
            if (std::get<0>(v1867[1]))
            {
                const double v3974 = static_cast<double>(std::get<0>(std::get<1>(v1867[1])));
                const double v3975 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v3976 = (v3974 / v3975);
                const double v3977 = (input.m_sample.m_modulatedPhase - v3976);
                v3978 = true;
                v3979 = v3977;
            }
            else
            {
                v3978 = false;
                v3979 = double{};
            }

            double v3980;
            if (v3978)
            {
                v3980 = v3979;
            }
            else
            {
                v3980 = 0.0;
            }

            unsigned char v3981{};
            for (std::size_t v3982 = 0; v3982 < 3; ++v3982)
            {
                bool v3985;
                if (v1899)
                {
                    const size_t v3983 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v3984 = (static_cast<size_t>(v3983) + static_cast<size_t>(v3982));
                    v3985 = std::get<0>(v3718[v3984]);
                }
                else
                {
                    v3985 = false;
                }

                v3981 |= static_cast<unsigned char>(static_cast<unsigned long long>(v3985) << v3982);
            }

            unsigned char v3986{};
            for (std::size_t v3987 = 0; v3987 < 3; ++v3987)
            {
                v3986 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v3987);
            }

            bool v3990;
            if (v1899)
            {
                const size_t v3988 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                const size_t v3989 = (static_cast<size_t>(v3988) + static_cast<size_t>(0));
                v3990 = std::get<0>(v3718[v3989]);
            }
            else
            {
                v3990 = false;
            }

            bool v3999;
            if (v3990)
            {
                v3999 = true;
            }
            else
            {
                bool v3993;
                if (v1899)
                {
                    const size_t v3991 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v3992 = (static_cast<size_t>(v3991) + static_cast<size_t>(1));
                    v3993 = std::get<0>(v3718[v3992]);
                }
                else
                {
                    v3993 = false;
                }

                bool v3998;
                if (v3993)
                {
                    v3998 = true;
                }
                else
                {
                    bool v3996;
                    if (v1899)
                    {
                        const size_t v3994 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                        const size_t v3995 = (static_cast<size_t>(v3994) + static_cast<size_t>(2));
                        v3996 = std::get<0>(v3718[v3995]);
                    }
                    else
                    {
                        v3996 = false;
                    }

                    bool v3997;
                    if (v3996)
                    {
                        v3997 = true;
                    }
                    else
                    {
                        v3997 = false;
                    }

                    v3998 = v3997;
                }

                v3999 = v3998;
            }

            const bool v4000 = (v3999 == true);
            double v4005;
            if (v4000)
            {
                const std::int64_t v4001 = static_cast<std::int64_t>(v1835[2]);
                const double v4002 = static_cast<double>(v4001);
                const double v4003 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4004 = (v4002 / v4003);
                v4005 = v4004;
            }
            else
            {
                v4005 = 1.0;
            }

            bool v4010;
            double v4011;
            if (std::get<0>(v1867[2]))
            {
                const double v4006 = static_cast<double>(std::get<0>(std::get<1>(v1867[2])));
                const double v4007 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4008 = (v4006 / v4007);
                const double v4009 = (input.m_sample.m_modulatedPhase - v4008);
                v4010 = true;
                v4011 = v4009;
            }
            else
            {
                v4010 = false;
                v4011 = double{};
            }

            double v4012;
            if (v4010)
            {
                v4012 = v4011;
            }
            else
            {
                v4012 = 0.0;
            }

            unsigned short v4013{};
            for (std::size_t v4014 = 0; v4014 < 9; ++v4014)
            {
                v4013 |= static_cast<unsigned short>(static_cast<unsigned long long>(std::get<0>(v3718[v4014])) << v4014);
            }

            bool v4015;
            std::int64_t v4016;
            unsigned v4017;
            if (std::get<0>(v1867[0]))
            {
                v4015 = true;
                v4016 = std::get<0>(std::get<1>(v1867[0]));
                v4017 = std::get<1>(std::get<1>(v1867[0]));
            }
            else
            {
                v4015 = false;
                v4016 = std::int64_t{};
                v4017 = unsigned{};
            }

            bool v4018;
            std::int64_t v4019;
            unsigned v4020;
            if (std::get<0>(v1867[1]))
            {
                v4018 = true;
                v4019 = std::get<0>(std::get<1>(v1867[1]));
                v4020 = std::get<1>(std::get<1>(v1867[1]));
            }
            else
            {
                v4018 = false;
                v4019 = std::int64_t{};
                v4020 = unsigned{};
            }

            bool v4021;
            std::int64_t v4022;
            unsigned v4023;
            if (std::get<0>(v1867[2]))
            {
                v4021 = true;
                v4022 = std::get<0>(std::get<1>(v1867[2]));
                v4023 = std::get<1>(std::get<1>(v1867[2]));
            }
            else
            {
                v4021 = false;
                v4022 = std::int64_t{};
                v4023 = unsigned{};
            }

            bool v4033;
            unsigned char v4034;
            if (std::get<0>(v3719[0]))
            {
                unsigned char v4024{};
                for (std::size_t v4025 = 0; v4025 < 3; ++v4025)
                {
                    const size_t v4026 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v4027 = (static_cast<size_t>(v4026) + static_cast<size_t>(v4025));
                    bool v4028;
                    if (((((std::get<0>(std::get<1>(std::get<1>(v3719[0])))) >> v4027) & 1u) != 0))
                    {
                        v4028 = std::get<1>(std::get<1>(std::get<1>(v3719[0])));
                    }
                    else
                    {
                        v4028 = false;
                    }

                    bool v4032;
                    if (v4028)
                    {
                        const size_t v4029 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                        const size_t v4030 = (static_cast<size_t>(v4029) + static_cast<size_t>(v4025));
                        const bool v4031 = !((((std::get<2>(std::get<1>(std::get<1>(v3719[0])))) >> v4030) & 1u) != 0);
                        v4032 = v4031;
                    }
                    else
                    {
                        v4032 = false;
                    }

                    v4024 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4032) << v4025);
                }

                v4033 = true;
                v4034 = v4024;
            }
            else
            {
                v4033 = false;
                v4034 = static_cast<unsigned char>(0);
            }

            bool v4044;
            unsigned char v4045;
            if (std::get<0>(v3719[1]))
            {
                unsigned char v4035{};
                for (std::size_t v4036 = 0; v4036 < 3; ++v4036)
                {
                    const size_t v4037 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4038 = (static_cast<size_t>(v4037) + static_cast<size_t>(v4036));
                    bool v4039;
                    if (((((std::get<0>(std::get<1>(std::get<1>(v3719[1])))) >> v4038) & 1u) != 0))
                    {
                        v4039 = std::get<1>(std::get<1>(std::get<1>(v3719[1])));
                    }
                    else
                    {
                        v4039 = false;
                    }

                    bool v4043;
                    if (v4039)
                    {
                        const size_t v4040 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                        const size_t v4041 = (static_cast<size_t>(v4040) + static_cast<size_t>(v4036));
                        const bool v4042 = !((((std::get<2>(std::get<1>(std::get<1>(v3719[1])))) >> v4041) & 1u) != 0);
                        v4043 = v4042;
                    }
                    else
                    {
                        v4043 = false;
                    }

                    v4035 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4043) << v4036);
                }

                v4044 = true;
                v4045 = v4035;
            }
            else
            {
                v4044 = false;
                v4045 = static_cast<unsigned char>(0);
            }

            bool v4055;
            unsigned char v4056;
            if (std::get<0>(v3719[2]))
            {
                unsigned char v4046{};
                for (std::size_t v4047 = 0; v4047 < 3; ++v4047)
                {
                    const size_t v4048 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4049 = (static_cast<size_t>(v4048) + static_cast<size_t>(v4047));
                    bool v4050;
                    if (((((std::get<0>(std::get<1>(std::get<1>(v3719[2])))) >> v4049) & 1u) != 0))
                    {
                        v4050 = std::get<1>(std::get<1>(std::get<1>(v3719[2])));
                    }
                    else
                    {
                        v4050 = false;
                    }

                    bool v4054;
                    if (v4050)
                    {
                        const size_t v4051 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                        const size_t v4052 = (static_cast<size_t>(v4051) + static_cast<size_t>(v4047));
                        const bool v4053 = !((((std::get<2>(std::get<1>(std::get<1>(v3719[2])))) >> v4052) & 1u) != 0);
                        v4054 = v4053;
                    }
                    else
                    {
                        v4054 = false;
                    }

                    v4046 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4054) << v4047);
                }

                v4055 = true;
                v4056 = v4046;
            }
            else
            {
                v4055 = false;
                v4056 = static_cast<unsigned char>(0);
            }

            std::array<bool, 9> v4272;
            for (std::size_t v4273 = 0; v4273 < 9; ++v4273)
            {
                bool v4282;
                if (input.m_sample.m_clockRunning)
                {
                    const bool v4274 = state.m_gateBounds[v4273].m_present;
                    const double v4275 = state.m_gateBounds[v4273].m_value.m_start;
                    const double v4276 = state.m_gateBounds[v4273].m_value.m_endExclusive;
                    bool v4281;
                    if (v4274)
                    {
                        const bool v4277 = (v4275 <= input.m_sample.m_modulatedPhase);
                        bool v4280;
                        if (v4277)
                        {
                            const bool v4278 = (input.m_sample.m_modulatedPhase < v4276);
                            bool v4279;
                            if (v4278)
                            {
                                v4279 = true;
                            }
                            else
                            {
                                v4279 = false;
                            }

                            v4280 = v4279;
                        }
                        else
                        {
                            v4280 = false;
                        }

                        v4281 = v4280;
                    }
                    else
                    {
                        v4281 = false;
                    }

                    v4282 = v4281;
                }
                else
                {
                    v4282 = false;
                }

                v4272[v4273] = v4282;
            }

            unsigned short v4283{};
            for (std::size_t v4284 = 0; v4284 < 9; ++v4284)
            {
                v4283 |= static_cast<unsigned short>(static_cast<unsigned long long>(v4272[v4284]) << v4284);
            }

            unsigned char v4285{};
            for (std::size_t v4286 = 0; v4286 < 3; ++v4286)
            {
                bool v4295;
                if (((((v3922) >> v4286) & 1u) != 0))
                {
                    v4295 = true;
                }
                else
                {
                    const size_t v4287 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v4288 = (static_cast<size_t>(v4287) + static_cast<size_t>(v4286));
                    const bool v4289 = !input.m_sample.m_clockRunning;
                    bool v4294;
                    if (v4289)
                    {
                        v4294 = true;
                    }
                    else
                    {
                        const bool v4290 = !v4272[v4288];
                        bool v4293;
                        if (v4290)
                        {
                            const bool v4291 = !input.m_sample.m_transportRunning;
                            bool v4292;
                            if (v4291)
                            {
                                v4292 = true;
                            }
                            else
                            {
                                v4292 = ((((input.m_settings.m_routing.m_muted) >> v4288) & 1u) != 0);
                            }

                            v4293 = v4292;
                        }
                        else
                        {
                            v4293 = false;
                        }

                        v4294 = v4293;
                    }

                    v4295 = v4294;
                }

                v4285 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4295) << v4286);
            }

            unsigned char v4296{};
            for (std::size_t v4297 = 0; v4297 < 3; ++v4297)
            {
                bool v4306;
                if (((((v3954) >> v4297) & 1u) != 0))
                {
                    v4306 = true;
                }
                else
                {
                    const size_t v4298 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4299 = (static_cast<size_t>(v4298) + static_cast<size_t>(v4297));
                    const bool v4300 = !input.m_sample.m_clockRunning;
                    bool v4305;
                    if (v4300)
                    {
                        v4305 = true;
                    }
                    else
                    {
                        const bool v4301 = !v4272[v4299];
                        bool v4304;
                        if (v4301)
                        {
                            const bool v4302 = !input.m_sample.m_transportRunning;
                            bool v4303;
                            if (v4302)
                            {
                                v4303 = true;
                            }
                            else
                            {
                                v4303 = ((((input.m_settings.m_routing.m_muted) >> v4299) & 1u) != 0);
                            }

                            v4304 = v4303;
                        }
                        else
                        {
                            v4304 = false;
                        }

                        v4305 = v4304;
                    }

                    v4306 = v4305;
                }

                v4296 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4306) << v4297);
            }

            unsigned char v4307{};
            for (std::size_t v4308 = 0; v4308 < 3; ++v4308)
            {
                bool v4317;
                if (((((v3986) >> v4308) & 1u) != 0))
                {
                    v4317 = true;
                }
                else
                {
                    const size_t v4309 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4310 = (static_cast<size_t>(v4309) + static_cast<size_t>(v4308));
                    const bool v4311 = !input.m_sample.m_clockRunning;
                    bool v4316;
                    if (v4311)
                    {
                        v4316 = true;
                    }
                    else
                    {
                        const bool v4312 = !v4272[v4310];
                        bool v4315;
                        if (v4312)
                        {
                            const bool v4313 = !input.m_sample.m_transportRunning;
                            bool v4314;
                            if (v4313)
                            {
                                v4314 = true;
                            }
                            else
                            {
                                v4314 = ((((input.m_settings.m_routing.m_muted) >> v4310) & 1u) != 0);
                            }

                            v4315 = v4314;
                        }
                        else
                        {
                            v4315 = false;
                        }

                        v4316 = v4315;
                    }

                    v4317 = v4316;
                }

                v4307 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4317) << v4308);
            }

            v4591 = true;
            v4592 = v3917;
            v4593 = v3922;
            v4594 = v3941;
            v4595 = std::get<0>(v1867[0]);
            v4596 = v3948;
            v4597 = v3949;
            v4598 = v3954;
            v4599 = v3973;
            v4600 = std::get<0>(v1867[1]);
            v4601 = v3980;
            v4602 = v3981;
            v4603 = v3986;
            v4604 = v4005;
            v4605 = std::get<0>(v1867[2]);
            v4606 = v4012;
            v4607 = v4013;
            v4608 = v4015;
            v4609 = v4016;
            v4610 = v4017;
            v4611 = v4018;
            v4612 = v4019;
            v4613 = v4020;
            v4614 = v4021;
            v4615 = v4022;
            v4616 = v4023;
            v4617 = v4033;
            v4618 = v4034;
            v4619 = v4044;
            v4620 = v4045;
            v4621 = v4055;
            v4622 = v4056;
            v4623 = input.m_change.m_rebased;
            v4624 = v4283;
            v4625 = v3917;
            v4626 = v4285;
            v4627 = v3941;
            v4628 = std::get<0>(v1867[0]);
            v4629 = v3948;
            v4630 = v3949;
            v4631 = v4296;
            v4632 = v3973;
            v4633 = std::get<0>(v1867[1]);
            v4634 = v3980;
            v4635 = v3981;
            v4636 = v4307;
            v4637 = v4005;
            v4638 = std::get<0>(v1867[2]);
            v4639 = v4012;
        }
        else
        {
            std::array<bool, 9> v4533;
            for (std::size_t v4534 = 0; v4534 < 9; ++v4534)
            {
                bool v4543;
                if (input.m_sample.m_clockRunning)
                {
                    const bool v4535 = state.m_gateBounds[v4534].m_present;
                    const double v4536 = state.m_gateBounds[v4534].m_value.m_start;
                    const double v4537 = state.m_gateBounds[v4534].m_value.m_endExclusive;
                    bool v4542;
                    if (v4535)
                    {
                        const bool v4538 = (v4536 <= input.m_sample.m_modulatedPhase);
                        bool v4541;
                        if (v4538)
                        {
                            const bool v4539 = (input.m_sample.m_modulatedPhase < v4537);
                            bool v4540;
                            if (v4539)
                            {
                                v4540 = true;
                            }
                            else
                            {
                                v4540 = false;
                            }

                            v4541 = v4540;
                        }
                        else
                        {
                            v4541 = false;
                        }

                        v4542 = v4541;
                    }
                    else
                    {
                        v4542 = false;
                    }

                    v4543 = v4542;
                }
                else
                {
                    v4543 = false;
                }

                v4533[v4534] = v4543;
            }

            unsigned short v4544{};
            for (std::size_t v4545 = 0; v4545 < 9; ++v4545)
            {
                v4544 |= static_cast<unsigned short>(static_cast<unsigned long long>(v4533[v4545]) << v4545);
            }

            unsigned char v4546{};
            for (std::size_t v4547 = 0; v4547 < 3; ++v4547)
            {
                v4546 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4547);
            }

            unsigned char v4548{};
            for (std::size_t v4549 = 0; v4549 < 3; ++v4549)
            {
                v4548 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4549);
            }

            unsigned char v4550{};
            for (std::size_t v4551 = 0; v4551 < 3; ++v4551)
            {
                bool v4560;
                if (((((v4548) >> v4551) & 1u) != 0))
                {
                    v4560 = true;
                }
                else
                {
                    const size_t v4552 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v4553 = (static_cast<size_t>(v4552) + static_cast<size_t>(v4551));
                    const bool v4554 = !input.m_sample.m_clockRunning;
                    bool v4559;
                    if (v4554)
                    {
                        v4559 = true;
                    }
                    else
                    {
                        const bool v4555 = !v4533[v4553];
                        bool v4558;
                        if (v4555)
                        {
                            const bool v4556 = !input.m_sample.m_transportRunning;
                            bool v4557;
                            if (v4556)
                            {
                                v4557 = true;
                            }
                            else
                            {
                                v4557 = ((((input.m_settings.m_routing.m_muted) >> v4553) & 1u) != 0);
                            }

                            v4558 = v4557;
                        }
                        else
                        {
                            v4558 = false;
                        }

                        v4559 = v4558;
                    }

                    v4560 = v4559;
                }

                v4550 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4560) << v4551);
            }

            unsigned char v4561{};
            for (std::size_t v4562 = 0; v4562 < 3; ++v4562)
            {
                v4561 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4562);
            }

            unsigned char v4563{};
            for (std::size_t v4564 = 0; v4564 < 3; ++v4564)
            {
                v4563 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4564);
            }

            unsigned char v4565{};
            for (std::size_t v4566 = 0; v4566 < 3; ++v4566)
            {
                bool v4575;
                if (((((v4563) >> v4566) & 1u) != 0))
                {
                    v4575 = true;
                }
                else
                {
                    const size_t v4567 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4568 = (static_cast<size_t>(v4567) + static_cast<size_t>(v4566));
                    const bool v4569 = !input.m_sample.m_clockRunning;
                    bool v4574;
                    if (v4569)
                    {
                        v4574 = true;
                    }
                    else
                    {
                        const bool v4570 = !v4533[v4568];
                        bool v4573;
                        if (v4570)
                        {
                            const bool v4571 = !input.m_sample.m_transportRunning;
                            bool v4572;
                            if (v4571)
                            {
                                v4572 = true;
                            }
                            else
                            {
                                v4572 = ((((input.m_settings.m_routing.m_muted) >> v4568) & 1u) != 0);
                            }

                            v4573 = v4572;
                        }
                        else
                        {
                            v4573 = false;
                        }

                        v4574 = v4573;
                    }

                    v4575 = v4574;
                }

                v4565 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4575) << v4566);
            }

            unsigned char v4576{};
            for (std::size_t v4577 = 0; v4577 < 3; ++v4577)
            {
                v4576 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4577);
            }

            unsigned char v4578{};
            for (std::size_t v4579 = 0; v4579 < 3; ++v4579)
            {
                v4578 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4579);
            }

            unsigned char v4580{};
            for (std::size_t v4581 = 0; v4581 < 3; ++v4581)
            {
                bool v4590;
                if (((((v4578) >> v4581) & 1u) != 0))
                {
                    v4590 = true;
                }
                else
                {
                    const size_t v4582 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4583 = (static_cast<size_t>(v4582) + static_cast<size_t>(v4581));
                    const bool v4584 = !input.m_sample.m_clockRunning;
                    bool v4589;
                    if (v4584)
                    {
                        v4589 = true;
                    }
                    else
                    {
                        const bool v4585 = !v4533[v4583];
                        bool v4588;
                        if (v4585)
                        {
                            const bool v4586 = !input.m_sample.m_transportRunning;
                            bool v4587;
                            if (v4586)
                            {
                                v4587 = true;
                            }
                            else
                            {
                                v4587 = ((((input.m_settings.m_routing.m_muted) >> v4583) & 1u) != 0);
                            }

                            v4588 = v4587;
                        }
                        else
                        {
                            v4588 = false;
                        }

                        v4589 = v4588;
                    }

                    v4590 = v4589;
                }

                v4580 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4590) << v4581);
            }

            v4591 = false;
            v4592 = static_cast<unsigned char>(0);
            v4593 = static_cast<unsigned char>(0);
            v4594 = double{};
            v4595 = bool{};
            v4596 = double{};
            v4597 = static_cast<unsigned char>(0);
            v4598 = static_cast<unsigned char>(0);
            v4599 = double{};
            v4600 = bool{};
            v4601 = double{};
            v4602 = static_cast<unsigned char>(0);
            v4603 = static_cast<unsigned char>(0);
            v4604 = double{};
            v4605 = bool{};
            v4606 = double{};
            v4607 = static_cast<unsigned short>(0);
            v4608 = false;
            v4609 = std::int64_t{};
            v4610 = unsigned{};
            v4611 = false;
            v4612 = std::int64_t{};
            v4613 = unsigned{};
            v4614 = false;
            v4615 = std::int64_t{};
            v4616 = unsigned{};
            v4617 = false;
            v4618 = static_cast<unsigned char>(0);
            v4619 = false;
            v4620 = static_cast<unsigned char>(0);
            v4621 = false;
            v4622 = static_cast<unsigned char>(0);
            v4623 = bool{};
            v4624 = v4544;
            v4625 = v4546;
            v4626 = v4550;
            v4627 = 1.0;
            v4628 = false;
            v4629 = 0.0;
            v4630 = v4561;
            v4631 = v4565;
            v4632 = 1.0;
            v4633 = false;
            v4634 = 0.0;
            v4635 = v4576;
            v4636 = v4580;
            v4637 = 1.0;
            v4638 = false;
            v4639 = 0.0;
        }

        Output output;
        output.m_change.m_present = v4591;
        output.m_change.m_value.m_events[0].m_trigger = v4592;
        output.m_change.m_value.m_events[0].m_release = v4593;
        output.m_change.m_value.m_events[0].m_holdFactor = v4594;
        output.m_change.m_value.m_events[0].m_voiceCellCrossed = v4595;
        output.m_change.m_value.m_events[0].m_subsampleTrigger = v4596;
        output.m_change.m_value.m_events[1].m_trigger = v4597;
        output.m_change.m_value.m_events[1].m_release = v4598;
        output.m_change.m_value.m_events[1].m_holdFactor = v4599;
        output.m_change.m_value.m_events[1].m_voiceCellCrossed = v4600;
        output.m_change.m_value.m_events[1].m_subsampleTrigger = v4601;
        output.m_change.m_value.m_events[2].m_trigger = v4602;
        output.m_change.m_value.m_events[2].m_release = v4603;
        output.m_change.m_value.m_events[2].m_holdFactor = v4604;
        output.m_change.m_value.m_events[2].m_voiceCellCrossed = v4605;
        output.m_change.m_value.m_events[2].m_subsampleTrigger = v4606;
        output.m_change.m_value.m_noteStarted = v4607;
        output.m_change.m_value.m_crossings[0].m_present = v4608;
        output.m_change.m_value.m_crossings[0].m_value.m_tick = v4609;
        output.m_change.m_value.m_crossings[0].m_value.m_direction = v4610;
        output.m_change.m_value.m_crossings[1].m_present = v4611;
        output.m_change.m_value.m_crossings[1].m_value.m_tick = v4612;
        output.m_change.m_value.m_crossings[1].m_value.m_direction = v4613;
        output.m_change.m_value.m_crossings[2].m_present = v4614;
        output.m_change.m_value.m_crossings[2].m_value.m_tick = v4615;
        output.m_change.m_value.m_crossings[2].m_value.m_direction = v4616;
        output.m_change.m_value.m_enteredCellTrigger[0].m_present = v4617;
        output.m_change.m_value.m_enteredCellTrigger[0].m_value = v4618;
        output.m_change.m_value.m_enteredCellTrigger[1].m_present = v4619;
        output.m_change.m_value.m_enteredCellTrigger[1].m_value = v4620;
        output.m_change.m_value.m_enteredCellTrigger[2].m_present = v4621;
        output.m_change.m_value.m_enteredCellTrigger[2].m_value = v4622;
        output.m_change.m_value.m_rebased = v4623;
        output.m_controls.m_gate = v4624;
        output.m_controls.m_ahd[0].m_events.m_trigger = v4625;
        output.m_controls.m_ahd[0].m_events.m_release = v4626;
        output.m_controls.m_ahd[0].m_events.m_holdFactor = v4627;
        output.m_controls.m_ahd[0].m_events.m_voiceCellCrossed = v4628;
        output.m_controls.m_ahd[0].m_events.m_subsampleTrigger = v4629;
        output.m_controls.m_ahd[0].m_deltas.m_deltaPhase = input.m_sample.m_deltas.m_deltaPhase;
        output.m_controls.m_ahd[0].m_deltas.m_releaseDelta = input.m_sample.m_deltas.m_releaseDelta;
        output.m_controls.m_ahd[1].m_events.m_trigger = v4630;
        output.m_controls.m_ahd[1].m_events.m_release = v4631;
        output.m_controls.m_ahd[1].m_events.m_holdFactor = v4632;
        output.m_controls.m_ahd[1].m_events.m_voiceCellCrossed = v4633;
        output.m_controls.m_ahd[1].m_events.m_subsampleTrigger = v4634;
        output.m_controls.m_ahd[1].m_deltas.m_deltaPhase = input.m_sample.m_deltas.m_deltaPhase;
        output.m_controls.m_ahd[1].m_deltas.m_releaseDelta = input.m_sample.m_deltas.m_releaseDelta;
        output.m_controls.m_ahd[2].m_events.m_trigger = v4635;
        output.m_controls.m_ahd[2].m_events.m_release = v4636;
        output.m_controls.m_ahd[2].m_events.m_holdFactor = v4637;
        output.m_controls.m_ahd[2].m_events.m_voiceCellCrossed = v4638;
        output.m_controls.m_ahd[2].m_events.m_subsampleTrigger = v4639;
        output.m_controls.m_ahd[2].m_deltas.m_deltaPhase = input.m_sample.m_deltas.m_deltaPhase;
        output.m_controls.m_ahd[2].m_deltas.m_releaseDelta = input.m_sample.m_deltas.m_releaseDelta;
        return output;
    }

};
