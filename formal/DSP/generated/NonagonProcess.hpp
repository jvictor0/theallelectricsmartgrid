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
            bool m_started;
            struct
            {
                bool m_present;
                struct
                {
                    double m_phase;
                    unsigned char m_previousCrossing;
                } m_value;

            } m_turnaround{};

        } m_sample;

    };

    struct Output
    {
        struct
        {
            bool m_present;
            struct
            {
                unsigned short m_noteStarted;
                struct m_crossings_Element
                {
                    bool m_present;
                    struct
                    {
                        double m_phase;
                        unsigned m_direction;
                    } m_value;

                };

                std::array<m_crossings_Element, 3> m_crossings{};
                bool m_started;
            } m_value;

        } m_change{};

        struct
        {
            unsigned short m_gate;
            unsigned short m_preGate;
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

                struct
                {
                    bool m_present;
                    double m_value;
                } m_turnaroundPhase{};

            };

            std::array<m_ahd_Element, 3> m_ahd;
            double m_phase;
            bool m_transportRunning;
        } m_controls;

    };

    template<typename State>
    static Output Process(State& state, [[maybe_unused]] const Input& input)
    {
        const bool v0 = (input.m_anyChange == true);
        bool v4789;
        unsigned short v4790;
        bool v4791;
        double v4792;
        unsigned v4793;
        bool v4794;
        double v4795;
        unsigned v4796;
        bool v4797;
        double v4798;
        unsigned v4799;
        bool v4800;
        unsigned short v4801;
        unsigned short v4802;
        unsigned char v4803;
        unsigned char v4804;
        double v4805;
        bool v4806;
        double v4807;
        bool v4808;
        double v4809;
        unsigned char v4810;
        unsigned char v4811;
        double v4812;
        bool v4813;
        double v4814;
        bool v4815;
        double v4816;
        unsigned char v4817;
        unsigned char v4818;
        double v4819;
        bool v4820;
        double v4821;
        bool v4822;
        double v4823;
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

            std::array<size_t, 3> v1862;
            for (std::size_t v1863 = 0; v1863 < 3; ++v1863)
            {
                [[maybe_unused]] size_t loop_v1864;
                loop_v1864 = input.m_change.m_time.m_period[5];
                for (std::size_t v1865 = 0; v1865 < 6; ++v1865)
                {
                    const size_t v1866 = (static_cast<size_t>(3) * static_cast<size_t>(v1863));
                    const size_t v1867 = (static_cast<size_t>(v1866) + static_cast<size_t>(0));
                    const unsigned char v1868 = state.m_logic.m_snd.m_chooser[v1867].m_lens;
                    const bool v1871 = (((static_cast<unsigned long long>(v1868) >> v1865) & 1u) != 0);
                    bool v1886;
                    if (v1871)
                    {
                        v1886 = true;
                    }
                    else
                    {
                        const size_t v1872 = (static_cast<size_t>(3) * static_cast<size_t>(v1863));
                        const size_t v1873 = (static_cast<size_t>(v1872) + static_cast<size_t>(1));
                        const unsigned char v1874 = state.m_logic.m_snd.m_chooser[v1873].m_lens;
                        const bool v1877 = (((static_cast<unsigned long long>(v1874) >> v1865) & 1u) != 0);
                        bool v1885;
                        if (v1877)
                        {
                            v1885 = true;
                        }
                        else
                        {
                            const size_t v1878 = (static_cast<size_t>(3) * static_cast<size_t>(v1863));
                            const size_t v1879 = (static_cast<size_t>(v1878) + static_cast<size_t>(2));
                            const unsigned char v1880 = state.m_logic.m_snd.m_chooser[v1879].m_lens;
                            const bool v1883 = (((static_cast<unsigned long long>(v1880) >> v1865) & 1u) != 0);
                            bool v1884;
                            if (v1883)
                            {
                                v1884 = true;
                            }
                            else
                            {
                                v1884 = false;
                            }

                            v1885 = v1884;
                        }

                        v1886 = v1885;
                    }

                    bool v1889;
                    if (input.m_settings.m_arp.m_clock[v1863].m_present)
                    {
                        const bool v1887 = (input.m_settings.m_arp.m_clock[v1863].m_value == v1865);
                        bool v1888;
                        if (v1887)
                        {
                            v1888 = true;
                        }
                        else
                        {
                            v1888 = false;
                        }

                        v1889 = v1888;
                    }
                    else
                    {
                        v1889 = false;
                    }

                    bool v1890;
                    if (v1889)
                    {
                        v1890 = true;
                    }
                    else
                    {
                        v1890 = v1886;
                    }

                    const bool v1891 = (v1890 == true);
                    size_t v1893;
                    if (v1891)
                    {
                        const size_t v1892 = std::gcd<size_t, size_t>(loop_v1864, input.m_change.m_time.m_period[v1865]);
                        v1893 = v1892;
                    }
                    else
                    {
                        v1893 = loop_v1864;
                    }

                    loop_v1864 = v1893;
                }

                v1862[v1863] = loop_v1864;
            }

            std::array<std::tuple<bool, std::tuple<std::int64_t, unsigned>>, 3> v1894;
            for (std::size_t v1895 = 0; v1895 < 3; ++v1895)
            {
                const bool v1896 = (input.m_sample.m_clockRunning == true);
                bool v1918;
                std::int64_t v1919;
                unsigned v1920;
                if (v1896)
                {
                    bool v1897;
                    std::int64_t v1898;
                    std::int64_t v1899;
                    if (input.m_change.m_previousTick.m_present)
                    {
                        v1897 = true;
                        v1898 = input.m_change.m_previousTick.m_value;
                        v1899 = input.m_change.m_currentTick;
                    }
                    else
                    {
                        v1897 = false;
                        v1898 = std::int64_t{};
                        v1899 = std::int64_t{};
                    }

                    bool v1915;
                    std::int64_t v1916;
                    unsigned v1917;
                    if (v1897)
                    {
                        const std::int64_t v1900 = static_cast<std::int64_t>(v1862[v1895]);
                        const std::int64_t v1901 = CodegenInteger::FloorDiv(v1898, v1900);
                        const std::int64_t v1902 = CodegenInteger::FloorDiv(v1899, v1900);
                        const bool v1903 = (v1901 < v1902);
                        bool v1912;
                        std::int64_t v1913;
                        unsigned v1914;
                        if (v1903)
                        {
                            const std::int64_t v1904 = (static_cast<std::int64_t>(v1902) * static_cast<std::int64_t>(v1900));
                            v1912 = true;
                            v1913 = v1904;
                            v1914 = 0u;
                        }
                        else
                        {
                            const bool v1905 = (v1902 < v1901);
                            bool v1909;
                            std::int64_t v1910;
                            unsigned v1911;
                            if (v1905)
                            {
                                const std::int64_t v1906 = static_cast<std::int64_t>(1);
                                const std::int64_t v1907 = (static_cast<std::int64_t>(v1902) + static_cast<std::int64_t>(v1906));
                                const std::int64_t v1908 = (static_cast<std::int64_t>(v1907) * static_cast<std::int64_t>(v1900));
                                v1909 = true;
                                v1910 = v1908;
                                v1911 = 1u;
                            }
                            else
                            {
                                v1909 = false;
                                v1910 = std::int64_t{};
                                v1911 = unsigned{};
                            }

                            v1912 = v1909;
                            v1913 = v1910;
                            v1914 = v1911;
                        }

                        v1915 = v1912;
                        v1916 = v1913;
                        v1917 = v1914;
                    }
                    else
                    {
                        v1915 = false;
                        v1916 = std::int64_t{};
                        v1917 = unsigned{};
                    }

                    v1918 = v1915;
                    v1919 = v1916;
                    v1920 = v1917;
                }
                else
                {
                    v1918 = false;
                    v1919 = std::int64_t{};
                    v1920 = unsigned{};
                }

                std::get<0>(v1894[v1895]) = v1918;
                std::get<0>(std::get<1>(v1894[v1895])) = v1919;
                std::get<1>(std::get<1>(v1894[v1895])) = v1920;
            }

            bool v1921;
            std::int64_t v1922;
            std::int64_t v1923;
            if (input.m_change.m_previousTick.m_present)
            {
                v1921 = true;
                v1922 = input.m_change.m_previousTick.m_value;
                v1923 = input.m_change.m_currentTick;
            }
            else
            {
                v1921 = false;
                v1922 = std::int64_t{};
                v1923 = std::int64_t{};
            }

            bool v1926;
            if (v1921)
            {
                const bool v1924 = (v1922 < v1923);
                bool v1925;
                if (v1924)
                {
                    v1925 = true;
                }
                else
                {
                    v1925 = false;
                }

                v1926 = v1925;
            }
            else
            {
                v1926 = false;
            }

            std::array<bool, 9> v1927;
            for (std::size_t v1928 = 0; v1928 < 9; ++v1928)
            {
                v1927[v1928] = false;
            }

            std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v1929;
            for (std::size_t v1930 = 0; v1930 < 3; ++v1930)
            {
                std::get<0>(v1929[v1930]) = false;
                std::get<0>(std::get<1>(v1929[v1930])) = std::int64_t{};
                std::get<0>(std::get<1>(std::get<1>(v1929[v1930]))) = static_cast<unsigned short>(0);
                std::get<1>(std::get<1>(std::get<1>(v1929[v1930]))) = bool{};
                std::get<2>(std::get<1>(std::get<1>(v1929[v1930]))) = static_cast<unsigned short>(0);
                std::get<3>(std::get<1>(std::get<1>(v1929[v1930])))[0] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1929[v1930])))[1] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1929[v1930])))[2] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1929[v1930])))[3] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1929[v1930])))[4] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1929[v1930])))[5] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1929[v1930])))[6] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1929[v1930])))[7] = size_t{};
                std::get<3>(std::get<1>(std::get<1>(v1929[v1930])))[8] = size_t{};
            }

            std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>>, 9> v1931;
            for (std::size_t v1932 = 0; v1932 < 9; ++v1932)
            {
                std::get<0>(v1931[v1932]) = false;
                std::get<0>(std::get<0>(std::get<0>(std::get<1>(v1931[v1932]))))[0] = std::uint8_t{};
                std::get<0>(std::get<0>(std::get<0>(std::get<1>(v1931[v1932]))))[1] = std::uint8_t{};
                std::get<0>(std::get<0>(std::get<0>(std::get<1>(v1931[v1932]))))[2] = std::uint8_t{};
                std::get<1>(std::get<0>(std::get<0>(std::get<1>(v1931[v1932]))))[0] = std::uint8_t{};
                std::get<1>(std::get<0>(std::get<0>(std::get<1>(v1931[v1932]))))[1] = std::uint8_t{};
                std::get<1>(std::get<0>(std::get<0>(std::get<1>(v1931[v1932]))))[2] = std::uint8_t{};
                std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v1931[v1932]))))) = size_t{};
                std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v1931[v1932]))))) = size_t{};
                std::get<1>(std::get<1>(std::get<0>(std::get<1>(v1931[v1932])))) = std::int64_t{};
                std::get<2>(std::get<1>(std::get<0>(std::get<1>(v1931[v1932])))) = double{};
                std::get<1>(std::get<1>(v1931[v1932])) = std::int64_t{};
            }

            bool v1933;
            if (input.m_sample.m_transportRunning)
            {
                v1933 = input.m_sample.m_clockRunning;
            }
            else
            {
                v1933 = false;
            }

            const bool v1934 = (v1933 == true);
            std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>>, 9> v3752;
            std::array<bool, 9> v3753;
            std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3754;
            if (v1934)
            {
                bool v1935;
                std::int64_t v1936;
                std::int64_t v1937;
                if (input.m_change.m_previousTick.m_present)
                {
                    v1935 = true;
                    v1936 = input.m_change.m_previousTick.m_value;
                    v1937 = input.m_change.m_currentTick;
                }
                else
                {
                    v1935 = false;
                    v1936 = std::int64_t{};
                    v1937 = std::int64_t{};
                }

                std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>>, 9> v3749;
                std::array<bool, 9> v3750;
                std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3751;
                if (v1935)
                {
                    const bool v1938 = (v1926 == true);
                    std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>>, 9> v3746;
                    std::array<bool, 9> v3747;
                    std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3748;
                    if (v1938)
                    {
                        [[maybe_unused]] unsigned char loop_v1939;
                        loop_v1939 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v1940 = 0; v1940 < 6; ++v1940)
                        {
                            const std::int64_t v1941 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v1940]);
                            const std::int64_t v1942 = CodegenInteger::FloorDiv(v1936, v1941);
                            bool v1943;
                            size_t v1944;
                            if (input.m_change.m_time.m_rhythm[v1940].m_reset.m_present)
                            {
                                v1943 = true;
                                v1944 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v1940].m_reset.m_value];
                            }
                            else
                            {
                                v1943 = false;
                                v1944 = size_t{};
                            }

                            size_t v1951;
                            if (v1943)
                            {
                                const size_t v1945 = (static_cast<size_t>(v1944) % static_cast<size_t>(input.m_change.m_time.m_period[v1940]));
                                const bool v1946 = (v1945 == 0);
                                bool v1947;
                                if (v1946)
                                {
                                    v1947 = true;
                                }
                                else
                                {
                                    v1947 = false;
                                }

                                const bool v1948 = (v1947 == true);
                                size_t v1950;
                                if (v1948)
                                {
                                    const size_t v1949 = (static_cast<size_t>(v1944) / static_cast<size_t>(input.m_change.m_time.m_period[v1940]));
                                    v1950 = v1949;
                                }
                                else
                                {
                                    v1950 = 0;
                                }

                                v1951 = v1950;
                            }
                            else
                            {
                                v1951 = 0;
                            }

                            const bool v1952 = (0 < v1951);
                            std::int64_t v1955;
                            if (v1952)
                            {
                                const std::int64_t v1953 = static_cast<std::int64_t>(v1951);
                                const std::int64_t v1954 = CodegenInteger::FloorMod(v1942, v1953);
                                v1955 = v1954;
                            }
                            else
                            {
                                v1955 = v1942;
                            }

                            const std::int64_t v1956 = static_cast<std::int64_t>(input.m_change.m_time.m_rhythm[v1940].m_gates.m_size);
                            const std::int64_t v1957 = CodegenInteger::FloorMod(v1955, v1956);
                            const size_t v1958 = static_cast<size_t>(v1957);
                            const bool v1959 = (((((input.m_change.m_time.m_rhythm[v1940].m_gates.m_gate) >> v1958) & 1u) != 0) == true);
                            unsigned char v1962;
                            if (v1959)
                            {
                                const unsigned char v1960 = static_cast<unsigned char>((v1940 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v1940 : 0ULL) & 63ULL);
                                const unsigned char v1961 = (loop_v1939 | v1960);
                                v1962 = v1961;
                            }
                            else
                            {
                                v1962 = loop_v1939;
                            }

                            loop_v1939 = v1962;
                        }

                        std::array<std::tuple<size_t, size_t>, 3> v1963;
                        for (std::size_t v1964 = 0; v1964 < 3; ++v1964)
                        {
                            bool v1965;
                            size_t v1966;
                            if (input.m_settings.m_arp.m_clock[v1964].m_present)
                            {
                                v1965 = true;
                                v1966 = input.m_settings.m_arp.m_clock[v1964].m_value;
                            }
                            else
                            {
                                v1965 = false;
                                v1966 = size_t{};
                            }

                            size_t v1967;
                            if (v1965)
                            {
                                v1967 = v1966;
                            }
                            else
                            {
                                v1967 = 6;
                            }

                            bool v1968;
                            size_t v1969;
                            if (input.m_settings.m_arp.m_reset[v1964].m_present)
                            {
                                v1968 = true;
                                v1969 = input.m_settings.m_arp.m_reset[v1964].m_value;
                            }
                            else
                            {
                                v1968 = false;
                                v1969 = size_t{};
                            }

                            size_t v1970;
                            if (v1968)
                            {
                                v1970 = v1969;
                            }
                            else
                            {
                                v1970 = 6;
                            }

                            std::get<0>(v1963[v1964]) = v1967;
                            std::get<1>(v1963[v1964]) = v1970;
                        }

                        std::array<size_t, 3> v1971;
                        for (std::size_t v1972 = 0; v1972 < 3; ++v1972)
                        {
                            [[maybe_unused]] size_t loop_v1973;
                            loop_v1973 = v1972;
                            for (std::size_t v1974 = 0; v1974 < 3; ++v1974)
                            {
                                const bool v1975 = (v1974 < loop_v1973);
                                bool v1976;
                                if (v1975)
                                {
                                    v1976 = true;
                                }
                                else
                                {
                                    v1976 = false;
                                }

                                bool v1979;
                                if (v1976)
                                {
                                    const bool v1977 = (std::get<0>(v1963[v1974]) == std::get<0>(v1963[v1972]));
                                    bool v1978;
                                    if (v1977)
                                    {
                                        v1978 = true;
                                    }
                                    else
                                    {
                                        v1978 = false;
                                    }

                                    v1979 = v1978;
                                }
                                else
                                {
                                    v1979 = false;
                                }

                                bool v1982;
                                if (v1979)
                                {
                                    const bool v1980 = (std::get<1>(v1963[v1974]) == std::get<1>(v1963[v1972]));
                                    bool v1981;
                                    if (v1980)
                                    {
                                        v1981 = true;
                                    }
                                    else
                                    {
                                        v1981 = false;
                                    }

                                    v1982 = v1981;
                                }
                                else
                                {
                                    v1982 = false;
                                }

                                const bool v1983 = (v1982 == true);
                                size_t v1984;
                                if (v1983)
                                {
                                    v1984 = v1974;
                                }
                                else
                                {
                                    v1984 = loop_v1973;
                                }

                                loop_v1973 = v1984;
                            }

                            v1971[v1972] = loop_v1973;
                        }

                        std::array<std::tuple<size_t, std::int64_t>, 3> v1985;
                        for (std::size_t v1986 = 0; v1986 < 3; ++v1986)
                        {
                            const bool v1987 = (v1971[v1986] == v1986);
                            bool v1988;
                            if (v1987)
                            {
                                v1988 = true;
                            }
                            else
                            {
                                v1988 = false;
                            }

                            const bool v1989 = (v1988 == true);
                            size_t v2007;
                            std::int64_t v2008;
                            if (v1989)
                            {
                                size_t v2005;
                                std::int64_t v2006;
                                if (input.m_settings.m_arp.m_clock[v1986].m_present)
                                {
                                    const std::int64_t v1990 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v1986].m_value]);
                                    const std::int64_t v1991 = CodegenInteger::FloorDiv(v1936, v1990);
                                    bool v1992;
                                    size_t v1993;
                                    if (input.m_settings.m_arp.m_reset[v1986].m_present)
                                    {
                                        v1992 = true;
                                        v1993 = input.m_change.m_time.m_period[input.m_settings.m_arp.m_reset[v1986].m_value];
                                    }
                                    else
                                    {
                                        v1992 = false;
                                        v1993 = size_t{};
                                    }

                                    size_t v2000;
                                    if (v1992)
                                    {
                                        const size_t v1994 = (static_cast<size_t>(v1993) % static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v1986].m_value]));
                                        const bool v1995 = (v1994 == 0);
                                        bool v1996;
                                        if (v1995)
                                        {
                                            v1996 = true;
                                        }
                                        else
                                        {
                                            v1996 = false;
                                        }

                                        const bool v1997 = (v1996 == true);
                                        size_t v1999;
                                        if (v1997)
                                        {
                                            const size_t v1998 = (static_cast<size_t>(v1993) / static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v1986].m_value]));
                                            v1999 = v1998;
                                        }
                                        else
                                        {
                                            v1999 = 0;
                                        }

                                        v2000 = v1999;
                                    }
                                    else
                                    {
                                        v2000 = 0;
                                    }

                                    const bool v2001 = (0 < v2000);
                                    std::int64_t v2004;
                                    if (v2001)
                                    {
                                        const std::int64_t v2002 = static_cast<std::int64_t>(v2000);
                                        const std::int64_t v2003 = CodegenInteger::FloorMod(v1991, v2002);
                                        v2004 = v2003;
                                    }
                                    else
                                    {
                                        v2004 = v1991;
                                    }

                                    v2005 = v2000;
                                    v2006 = v2004;
                                }
                                else
                                {
                                    v2005 = 0;
                                    v2006 = static_cast<std::int64_t>(0LL);
                                }

                                v2007 = v2005;
                                v2008 = v2006;
                            }
                            else
                            {
                                v2007 = 0;
                                v2008 = static_cast<std::int64_t>(0LL);
                            }

                            std::get<0>(v1985[v1986]) = v2007;
                            std::get<1>(v1985[v1986]) = v2008;
                        }

                        std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v2009;
                        for (std::size_t v2010 = 0; v2010 < 9; ++v2010)
                        {
                            const size_t v2011 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                            const bool v2012 = !input.m_settings.m_arp.m_clock[v2011].m_present;
                            const bool v2013 = (v2012 == true);
                            double v2277;
                            if (v2013)
                            {
                                const bool v2014 = (input.m_settings.m_arp.m_settings[v2010].m_cycle == true);
                                double v2096;
                                if (v2014)
                                {
                                    [[maybe_unused]] unsigned char loop_v2015;
                                    loop_v2015 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2016 = 0; v2016 < 8; ++v2016)
                                    {
                                        const bool v2017 = (((((input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_gate) >> v2016) & 1u) != 0) == true);
                                        unsigned char v2021;
                                        if (v2017)
                                        {
                                            const size_t v2018 = static_cast<size_t>(loop_v2015);
                                            const size_t v2019 = (static_cast<size_t>(v2018) + static_cast<size_t>(1));
                                            const unsigned char v2020 = static_cast<unsigned char>((static_cast<unsigned long long>(v2019)) & 127ULL);
                                            v2021 = v2020;
                                        }
                                        else
                                        {
                                            v2021 = loop_v2015;
                                        }

                                        loop_v2015 = v2021;
                                    }

                                    const size_t v2022 = static_cast<size_t>(loop_v2015);
                                    const bool v2023 = (input.m_settings.m_arp.m_settings[v2010].m_retro == true);
                                    std::int64_t v2026;
                                    if (v2023)
                                    {
                                        const std::int64_t v2024 = static_cast<std::int64_t>(v2022);
                                        const std::int64_t v2025 = (static_cast<std::int64_t>(v2024) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2026 = v2025;
                                    }
                                    else
                                    {
                                        v2026 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2027 = static_cast<double>(v2026);
                                    const double v2028 = (v2027 * input.m_settings.m_arp.m_settings[v2010].m_interval);
                                    const double v2029 = (input.m_settings.m_arp.m_settings[v2010].m_offset + v2028);
                                    const double v2030 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2031 = (v2030 * input.m_settings.m_arp.m_settings[v2010].m_pageInterval);
                                    const double v2032 = (v2029 + v2031);
                                    [[maybe_unused]] unsigned char loop_v2033;
                                    loop_v2033 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2034 = 0; v2034 < 8; ++v2034)
                                    {
                                        const bool v2035 = (((((input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_gate) >> v2034) & 1u) != 0) == true);
                                        unsigned char v2039;
                                        if (v2035)
                                        {
                                            const size_t v2036 = static_cast<size_t>(loop_v2033);
                                            const size_t v2037 = (static_cast<size_t>(v2036) + static_cast<size_t>(1));
                                            const unsigned char v2038 = static_cast<unsigned char>((static_cast<unsigned long long>(v2037)) & 127ULL);
                                            v2039 = v2038;
                                        }
                                        else
                                        {
                                            v2039 = loop_v2033;
                                        }

                                        loop_v2033 = v2039;
                                    }

                                    const size_t v2040 = static_cast<size_t>(loop_v2033);
                                    const bool v2041 = (input.m_settings.m_arp.m_settings[v2010].m_retro == true);
                                    std::int64_t v2044;
                                    if (v2041)
                                    {
                                        const std::int64_t v2042 = static_cast<std::int64_t>(v2040);
                                        const std::int64_t v2043 = (static_cast<std::int64_t>(v2042) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2044 = v2043;
                                    }
                                    else
                                    {
                                        v2044 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2045 = static_cast<double>(v2044);
                                    const double v2046 = (v2045 * input.m_settings.m_arp.m_settings[v2010].m_interval);
                                    const double v2047 = (input.m_settings.m_arp.m_settings[v2010].m_offset + v2046);
                                    const double v2048 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2049 = (v2048 * input.m_settings.m_arp.m_settings[v2010].m_pageInterval);
                                    const double v2050 = (v2047 + v2049);
                                    const double v2051 = (v2050 / 0x10000000000000p-51);
                                    const double v2052 = std::floor(v2051);
                                    const double v2053 = (0x10000000000000p-51 * v2052);
                                    const double v2054 = (v2032 - v2053);
                                    const bool v2055 = (1.0 < v2054);
                                    double v2057;
                                    if (v2055)
                                    {
                                        const double v2056 = (0x10000000000000p-51 - v2054);
                                        v2057 = v2056;
                                    }
                                    else
                                    {
                                        v2057 = v2054;
                                    }

                                    v2096 = v2057;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v2058;
                                    loop_v2058 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2059 = 0; v2059 < 8; ++v2059)
                                    {
                                        const bool v2060 = (((((input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_gate) >> v2059) & 1u) != 0) == true);
                                        unsigned char v2064;
                                        if (v2060)
                                        {
                                            const size_t v2061 = static_cast<size_t>(loop_v2058);
                                            const size_t v2062 = (static_cast<size_t>(v2061) + static_cast<size_t>(1));
                                            const unsigned char v2063 = static_cast<unsigned char>((static_cast<unsigned long long>(v2062)) & 127ULL);
                                            v2064 = v2063;
                                        }
                                        else
                                        {
                                            v2064 = loop_v2058;
                                        }

                                        loop_v2058 = v2064;
                                    }

                                    const size_t v2065 = static_cast<size_t>(loop_v2058);
                                    const bool v2066 = (input.m_settings.m_arp.m_settings[v2010].m_retro == true);
                                    std::int64_t v2069;
                                    if (v2066)
                                    {
                                        const std::int64_t v2067 = static_cast<std::int64_t>(v2065);
                                        const std::int64_t v2068 = (static_cast<std::int64_t>(v2067) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2069 = v2068;
                                    }
                                    else
                                    {
                                        v2069 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2070 = static_cast<double>(v2069);
                                    const double v2071 = (v2070 * input.m_settings.m_arp.m_settings[v2010].m_interval);
                                    const double v2072 = (input.m_settings.m_arp.m_settings[v2010].m_offset + v2071);
                                    const double v2073 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2074 = (v2073 * input.m_settings.m_arp.m_settings[v2010].m_pageInterval);
                                    const double v2075 = (v2072 + v2074);
                                    [[maybe_unused]] unsigned char loop_v2076;
                                    loop_v2076 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2077 = 0; v2077 < 8; ++v2077)
                                    {
                                        const bool v2078 = (((((input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_gate) >> v2077) & 1u) != 0) == true);
                                        unsigned char v2082;
                                        if (v2078)
                                        {
                                            const size_t v2079 = static_cast<size_t>(loop_v2076);
                                            const size_t v2080 = (static_cast<size_t>(v2079) + static_cast<size_t>(1));
                                            const unsigned char v2081 = static_cast<unsigned char>((static_cast<unsigned long long>(v2080)) & 127ULL);
                                            v2082 = v2081;
                                        }
                                        else
                                        {
                                            v2082 = loop_v2076;
                                        }

                                        loop_v2076 = v2082;
                                    }

                                    const size_t v2083 = static_cast<size_t>(loop_v2076);
                                    const bool v2084 = (input.m_settings.m_arp.m_settings[v2010].m_retro == true);
                                    std::int64_t v2087;
                                    if (v2084)
                                    {
                                        const std::int64_t v2085 = static_cast<std::int64_t>(v2083);
                                        const std::int64_t v2086 = (static_cast<std::int64_t>(v2085) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2087 = v2086;
                                    }
                                    else
                                    {
                                        v2087 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2088 = static_cast<double>(v2087);
                                    const double v2089 = (v2088 * input.m_settings.m_arp.m_settings[v2010].m_interval);
                                    const double v2090 = (input.m_settings.m_arp.m_settings[v2010].m_offset + v2089);
                                    const double v2091 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2092 = (v2091 * input.m_settings.m_arp.m_settings[v2010].m_pageInterval);
                                    const double v2093 = (v2090 + v2092);
                                    const double v2094 = std::floor(v2093);
                                    const double v2095 = (v2075 - v2094);
                                    v2096 = v2095;
                                }

                                const bool v2097 = (input.m_settings.m_arp.m_settings[v2010].m_invert == true);
                                double v2099;
                                if (v2097)
                                {
                                    const double v2098 = (1.0 - v2096);
                                    v2099 = v2098;
                                }
                                else
                                {
                                    v2099 = v2096;
                                }

                                const double v2100 = (input.m_settings.m_arp.m_settings[v2010].m_max - input.m_settings.m_arp.m_settings[v2010].m_min);
                                const double v2101 = (v2099 * v2100);
                                const double v2102 = (input.m_settings.m_arp.m_settings[v2010].m_min + v2101);
                                v2277 = v2102;
                            }
                            else
                            {
                                const std::int64_t v2103 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_size);
                                const size_t v2104 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                                const std::int64_t v2105 = CodegenInteger::FloorMod(std::get<1>(v1985[v1971[v2104]]), v2103);
                                const size_t v2106 = static_cast<size_t>(v2105);
                                const std::int64_t v2107 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_size);
                                const size_t v2108 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                                const std::int64_t v2109 = CodegenInteger::FloorDiv(std::get<1>(v1985[v1971[v2108]]), v2107);
                                [[maybe_unused]] unsigned char loop_v2110;
                                loop_v2110 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v2111 = 0; v2111 < 8; ++v2111)
                                {
                                    const bool v2112 = (v2111 <= v2106);
                                    bool v2113;
                                    if (v2112)
                                    {
                                        v2113 = true;
                                    }
                                    else
                                    {
                                        v2113 = false;
                                    }

                                    bool v2114;
                                    if (v2113)
                                    {
                                        v2114 = ((((input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_gate) >> v2111) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v2114 = false;
                                    }

                                    const bool v2115 = (v2114 == true);
                                    unsigned char v2119;
                                    if (v2115)
                                    {
                                        const size_t v2116 = static_cast<size_t>(loop_v2110);
                                        const size_t v2117 = (static_cast<size_t>(v2116) + static_cast<size_t>(1));
                                        const unsigned char v2118 = static_cast<unsigned char>((static_cast<unsigned long long>(v2117)) & 127ULL);
                                        v2119 = v2118;
                                    }
                                    else
                                    {
                                        v2119 = loop_v2110;
                                    }

                                    loop_v2110 = v2119;
                                }

                                const size_t v2120 = static_cast<size_t>(loop_v2110);
                                const std::int64_t v2121 = static_cast<std::int64_t>(v2120);
                                const std::int64_t v2122 = (static_cast<std::int64_t>(v2121) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const bool v2123 = (((((input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_gate) >> v2106) & 1u) != 0) == true);
                                std::int64_t v2186;
                                std::int64_t v2187;
                                if (v2123)
                                {
                                    v2186 = v2109;
                                    v2187 = v2122;
                                }
                                else
                                {
                                    const size_t v2124 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_size));
                                    const size_t v2125 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                                    const bool v2126 = (std::get<0>(v1985[v1971[v2125]]) == 0);
                                    bool v2127;
                                    if (v2126)
                                    {
                                        v2127 = true;
                                    }
                                    else
                                    {
                                        v2127 = false;
                                    }

                                    const bool v2128 = (v2127 == true);
                                    size_t v2133;
                                    if (v2128)
                                    {
                                        v2133 = input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_size;
                                    }
                                    else
                                    {
                                        const size_t v2129 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                                        const bool v2130 = (v2124 <= std::get<0>(v1985[v1971[v2129]]));
                                        size_t v2132;
                                        if (v2130)
                                        {
                                            v2132 = v2124;
                                        }
                                        else
                                        {
                                            const size_t v2131 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                                            v2132 = std::get<0>(v1985[v1971[v2131]]);
                                        }

                                        v2133 = v2132;
                                    }

                                    struct loop_v2134_Type
                                    {
                                        size_t m_rhythmSlot;
                                        std::int64_t m_motivePosition;
                                        std::int64_t m_noteIndex;
                                    };

                                    [[maybe_unused]] loop_v2134_Type loop_v2134;
                                    loop_v2134.m_rhythmSlot = v2106;
                                    loop_v2134.m_motivePosition = static_cast<std::int64_t>(0LL);
                                    loop_v2134.m_noteIndex = static_cast<std::int64_t>(0LL);
                                    for (std::size_t v2135 = 0; v2135 < 15; ++v2135)
                                    {
                                        const size_t v2136 = (static_cast<size_t>(15) - static_cast<size_t>(v2135));
                                        const bool v2137 = (v2136 < v2133);
                                        size_t v2182;
                                        std::int64_t v2183;
                                        std::int64_t v2184;
                                        if (v2137)
                                        {
                                            const std::int64_t v2138 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_size);
                                            const std::int64_t v2139 = static_cast<std::int64_t>(v2136);
                                            const size_t v2140 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                                            const std::int64_t v2141 = (static_cast<std::int64_t>(std::get<1>(v1985[v1971[v2140]])) - static_cast<std::int64_t>(v2139));
                                            const size_t v2142 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                                            const bool v2143 = (0 < std::get<0>(v1985[v1971[v2142]]));
                                            std::int64_t v2149;
                                            if (v2143)
                                            {
                                                const bool v2144 = (v2141 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v2148;
                                                if (v2144)
                                                {
                                                    const size_t v2145 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                                                    const std::int64_t v2146 = static_cast<std::int64_t>(std::get<0>(v1985[v1971[v2145]]));
                                                    const std::int64_t v2147 = (static_cast<std::int64_t>(v2141) + static_cast<std::int64_t>(v2146));
                                                    v2148 = v2147;
                                                }
                                                else
                                                {
                                                    v2148 = v2141;
                                                }

                                                v2149 = v2148;
                                            }
                                            else
                                            {
                                                v2149 = v2141;
                                            }

                                            const std::int64_t v2150 = CodegenInteger::FloorMod(v2149, v2138);
                                            const size_t v2151 = static_cast<size_t>(v2150);
                                            const std::int64_t v2152 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_size);
                                            const std::int64_t v2153 = static_cast<std::int64_t>(v2136);
                                            const size_t v2154 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                                            const std::int64_t v2155 = (static_cast<std::int64_t>(std::get<1>(v1985[v1971[v2154]])) - static_cast<std::int64_t>(v2153));
                                            const size_t v2156 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                                            const bool v2157 = (0 < std::get<0>(v1985[v1971[v2156]]));
                                            std::int64_t v2163;
                                            if (v2157)
                                            {
                                                const bool v2158 = (v2155 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v2162;
                                                if (v2158)
                                                {
                                                    const size_t v2159 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                                                    const std::int64_t v2160 = static_cast<std::int64_t>(std::get<0>(v1985[v1971[v2159]]));
                                                    const std::int64_t v2161 = (static_cast<std::int64_t>(v2155) + static_cast<std::int64_t>(v2160));
                                                    v2162 = v2161;
                                                }
                                                else
                                                {
                                                    v2162 = v2155;
                                                }

                                                v2163 = v2162;
                                            }
                                            else
                                            {
                                                v2163 = v2155;
                                            }

                                            const std::int64_t v2164 = CodegenInteger::FloorDiv(v2163, v2152);
                                            [[maybe_unused]] unsigned char loop_v2165;
                                            loop_v2165 = static_cast<unsigned char>(0ULL);
                                            for (std::size_t v2166 = 0; v2166 < 8; ++v2166)
                                            {
                                                const bool v2167 = (v2166 <= v2151);
                                                bool v2168;
                                                if (v2167)
                                                {
                                                    v2168 = true;
                                                }
                                                else
                                                {
                                                    v2168 = false;
                                                }

                                                bool v2169;
                                                if (v2168)
                                                {
                                                    v2169 = ((((input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_gate) >> v2166) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v2169 = false;
                                                }

                                                const bool v2170 = (v2169 == true);
                                                unsigned char v2174;
                                                if (v2170)
                                                {
                                                    const size_t v2171 = static_cast<size_t>(loop_v2165);
                                                    const size_t v2172 = (static_cast<size_t>(v2171) + static_cast<size_t>(1));
                                                    const unsigned char v2173 = static_cast<unsigned char>((static_cast<unsigned long long>(v2172)) & 127ULL);
                                                    v2174 = v2173;
                                                }
                                                else
                                                {
                                                    v2174 = loop_v2165;
                                                }

                                                loop_v2165 = v2174;
                                            }

                                            const size_t v2175 = static_cast<size_t>(loop_v2165);
                                            const std::int64_t v2176 = static_cast<std::int64_t>(v2175);
                                            const std::int64_t v2177 = (static_cast<std::int64_t>(v2176) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const bool v2178 = (((((input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_gate) >> v2151) & 1u) != 0) == true);
                                            size_t v2179;
                                            std::int64_t v2180;
                                            std::int64_t v2181;
                                            if (v2178)
                                            {
                                                v2179 = v2151;
                                                v2180 = v2164;
                                                v2181 = v2177;
                                            }
                                            else
                                            {
                                                v2179 = loop_v2134.m_rhythmSlot;
                                                v2180 = loop_v2134.m_motivePosition;
                                                v2181 = loop_v2134.m_noteIndex;
                                            }

                                            v2182 = v2179;
                                            v2183 = v2180;
                                            v2184 = v2181;
                                        }
                                        else
                                        {
                                            v2182 = loop_v2134.m_rhythmSlot;
                                            v2183 = loop_v2134.m_motivePosition;
                                            v2184 = loop_v2134.m_noteIndex;
                                        }

                                        loop_v2134.m_rhythmSlot = v2182;
                                        loop_v2134.m_motivePosition = v2183;
                                        loop_v2134.m_noteIndex = v2184;
                                    }

                                    v2186 = loop_v2134.m_motivePosition;
                                    v2187 = loop_v2134.m_noteIndex;
                                }

                                const bool v2188 = (input.m_settings.m_arp.m_settings[v2010].m_cycle == true);
                                double v2270;
                                if (v2188)
                                {
                                    [[maybe_unused]] unsigned char loop_v2189;
                                    loop_v2189 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2190 = 0; v2190 < 8; ++v2190)
                                    {
                                        const bool v2191 = (((((input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_gate) >> v2190) & 1u) != 0) == true);
                                        unsigned char v2195;
                                        if (v2191)
                                        {
                                            const size_t v2192 = static_cast<size_t>(loop_v2189);
                                            const size_t v2193 = (static_cast<size_t>(v2192) + static_cast<size_t>(1));
                                            const unsigned char v2194 = static_cast<unsigned char>((static_cast<unsigned long long>(v2193)) & 127ULL);
                                            v2195 = v2194;
                                        }
                                        else
                                        {
                                            v2195 = loop_v2189;
                                        }

                                        loop_v2189 = v2195;
                                    }

                                    const size_t v2196 = static_cast<size_t>(loop_v2189);
                                    const bool v2197 = (input.m_settings.m_arp.m_settings[v2010].m_retro == true);
                                    std::int64_t v2200;
                                    if (v2197)
                                    {
                                        const std::int64_t v2198 = static_cast<std::int64_t>(v2196);
                                        const std::int64_t v2199 = (static_cast<std::int64_t>(v2198) - static_cast<std::int64_t>(v2187));
                                        v2200 = v2199;
                                    }
                                    else
                                    {
                                        v2200 = v2187;
                                    }

                                    const double v2201 = static_cast<double>(v2200);
                                    const double v2202 = (v2201 * input.m_settings.m_arp.m_settings[v2010].m_interval);
                                    const double v2203 = (input.m_settings.m_arp.m_settings[v2010].m_offset + v2202);
                                    const double v2204 = static_cast<double>(v2186);
                                    const double v2205 = (v2204 * input.m_settings.m_arp.m_settings[v2010].m_pageInterval);
                                    const double v2206 = (v2203 + v2205);
                                    [[maybe_unused]] unsigned char loop_v2207;
                                    loop_v2207 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2208 = 0; v2208 < 8; ++v2208)
                                    {
                                        const bool v2209 = (((((input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_gate) >> v2208) & 1u) != 0) == true);
                                        unsigned char v2213;
                                        if (v2209)
                                        {
                                            const size_t v2210 = static_cast<size_t>(loop_v2207);
                                            const size_t v2211 = (static_cast<size_t>(v2210) + static_cast<size_t>(1));
                                            const unsigned char v2212 = static_cast<unsigned char>((static_cast<unsigned long long>(v2211)) & 127ULL);
                                            v2213 = v2212;
                                        }
                                        else
                                        {
                                            v2213 = loop_v2207;
                                        }

                                        loop_v2207 = v2213;
                                    }

                                    const size_t v2214 = static_cast<size_t>(loop_v2207);
                                    const bool v2215 = (input.m_settings.m_arp.m_settings[v2010].m_retro == true);
                                    std::int64_t v2218;
                                    if (v2215)
                                    {
                                        const std::int64_t v2216 = static_cast<std::int64_t>(v2214);
                                        const std::int64_t v2217 = (static_cast<std::int64_t>(v2216) - static_cast<std::int64_t>(v2187));
                                        v2218 = v2217;
                                    }
                                    else
                                    {
                                        v2218 = v2187;
                                    }

                                    const double v2219 = static_cast<double>(v2218);
                                    const double v2220 = (v2219 * input.m_settings.m_arp.m_settings[v2010].m_interval);
                                    const double v2221 = (input.m_settings.m_arp.m_settings[v2010].m_offset + v2220);
                                    const double v2222 = static_cast<double>(v2186);
                                    const double v2223 = (v2222 * input.m_settings.m_arp.m_settings[v2010].m_pageInterval);
                                    const double v2224 = (v2221 + v2223);
                                    const double v2225 = (v2224 / 0x10000000000000p-51);
                                    const double v2226 = std::floor(v2225);
                                    const double v2227 = (0x10000000000000p-51 * v2226);
                                    const double v2228 = (v2206 - v2227);
                                    const bool v2229 = (1.0 < v2228);
                                    double v2231;
                                    if (v2229)
                                    {
                                        const double v2230 = (0x10000000000000p-51 - v2228);
                                        v2231 = v2230;
                                    }
                                    else
                                    {
                                        v2231 = v2228;
                                    }

                                    v2270 = v2231;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v2232;
                                    loop_v2232 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2233 = 0; v2233 < 8; ++v2233)
                                    {
                                        const bool v2234 = (((((input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_gate) >> v2233) & 1u) != 0) == true);
                                        unsigned char v2238;
                                        if (v2234)
                                        {
                                            const size_t v2235 = static_cast<size_t>(loop_v2232);
                                            const size_t v2236 = (static_cast<size_t>(v2235) + static_cast<size_t>(1));
                                            const unsigned char v2237 = static_cast<unsigned char>((static_cast<unsigned long long>(v2236)) & 127ULL);
                                            v2238 = v2237;
                                        }
                                        else
                                        {
                                            v2238 = loop_v2232;
                                        }

                                        loop_v2232 = v2238;
                                    }

                                    const size_t v2239 = static_cast<size_t>(loop_v2232);
                                    const bool v2240 = (input.m_settings.m_arp.m_settings[v2010].m_retro == true);
                                    std::int64_t v2243;
                                    if (v2240)
                                    {
                                        const std::int64_t v2241 = static_cast<std::int64_t>(v2239);
                                        const std::int64_t v2242 = (static_cast<std::int64_t>(v2241) - static_cast<std::int64_t>(v2187));
                                        v2243 = v2242;
                                    }
                                    else
                                    {
                                        v2243 = v2187;
                                    }

                                    const double v2244 = static_cast<double>(v2243);
                                    const double v2245 = (v2244 * input.m_settings.m_arp.m_settings[v2010].m_interval);
                                    const double v2246 = (input.m_settings.m_arp.m_settings[v2010].m_offset + v2245);
                                    const double v2247 = static_cast<double>(v2186);
                                    const double v2248 = (v2247 * input.m_settings.m_arp.m_settings[v2010].m_pageInterval);
                                    const double v2249 = (v2246 + v2248);
                                    [[maybe_unused]] unsigned char loop_v2250;
                                    loop_v2250 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2251 = 0; v2251 < 8; ++v2251)
                                    {
                                        const bool v2252 = (((((input.m_settings.m_arp.m_settings[v2010].m_rhythm.m_gate) >> v2251) & 1u) != 0) == true);
                                        unsigned char v2256;
                                        if (v2252)
                                        {
                                            const size_t v2253 = static_cast<size_t>(loop_v2250);
                                            const size_t v2254 = (static_cast<size_t>(v2253) + static_cast<size_t>(1));
                                            const unsigned char v2255 = static_cast<unsigned char>((static_cast<unsigned long long>(v2254)) & 127ULL);
                                            v2256 = v2255;
                                        }
                                        else
                                        {
                                            v2256 = loop_v2250;
                                        }

                                        loop_v2250 = v2256;
                                    }

                                    const size_t v2257 = static_cast<size_t>(loop_v2250);
                                    const bool v2258 = (input.m_settings.m_arp.m_settings[v2010].m_retro == true);
                                    std::int64_t v2261;
                                    if (v2258)
                                    {
                                        const std::int64_t v2259 = static_cast<std::int64_t>(v2257);
                                        const std::int64_t v2260 = (static_cast<std::int64_t>(v2259) - static_cast<std::int64_t>(v2187));
                                        v2261 = v2260;
                                    }
                                    else
                                    {
                                        v2261 = v2187;
                                    }

                                    const double v2262 = static_cast<double>(v2261);
                                    const double v2263 = (v2262 * input.m_settings.m_arp.m_settings[v2010].m_interval);
                                    const double v2264 = (input.m_settings.m_arp.m_settings[v2010].m_offset + v2263);
                                    const double v2265 = static_cast<double>(v2186);
                                    const double v2266 = (v2265 * input.m_settings.m_arp.m_settings[v2010].m_pageInterval);
                                    const double v2267 = (v2264 + v2266);
                                    const double v2268 = std::floor(v2267);
                                    const double v2269 = (v2249 - v2268);
                                    v2270 = v2269;
                                }

                                const bool v2271 = (input.m_settings.m_arp.m_settings[v2010].m_invert == true);
                                double v2273;
                                if (v2271)
                                {
                                    const double v2272 = (1.0 - v2270);
                                    v2273 = v2272;
                                }
                                else
                                {
                                    v2273 = v2270;
                                }

                                const double v2274 = (input.m_settings.m_arp.m_settings[v2010].m_max - input.m_settings.m_arp.m_settings[v2010].m_min);
                                const double v2275 = (v2273 * v2274);
                                const double v2276 = (input.m_settings.m_arp.m_settings[v2010].m_min + v2275);
                                v2277 = v2276;
                            }

                            const size_t v2278 = (static_cast<size_t>(v2010) / static_cast<size_t>(3));
                            [[maybe_unused]] const auto v2279 = SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd, v2010, loop_v1939, v2277);
                            std::get<0>(std::get<0>(v2009[v2010])) = v1936;
                            std::get<1>(std::get<0>(v2009[v2010])) = loop_v1939;
                            std::get<0>(std::get<2>(std::get<0>(v2009[v2010]))) = std::get<0>(v1985[v1971[v2278]]);
                            std::get<1>(std::get<2>(std::get<0>(v2009[v2010]))) = std::get<1>(v1985[v1971[v2278]]);
                            std::get<1>(v2009[v2010]) = v2277;
                            std::get<0>(std::get<0>(std::get<2>(v2009[v2010])))[0] = v2279.m_selectedSection.m_high[0];
                            std::get<0>(std::get<0>(std::get<2>(v2009[v2010])))[1] = v2279.m_selectedSection.m_high[1];
                            std::get<0>(std::get<0>(std::get<2>(v2009[v2010])))[2] = v2279.m_selectedSection.m_high[2];
                            std::get<1>(std::get<0>(std::get<2>(v2009[v2010])))[0] = v2279.m_selectedSection.m_total[0];
                            std::get<1>(std::get<0>(std::get<2>(v2009[v2010])))[1] = v2279.m_selectedSection.m_total[1];
                            std::get<1>(std::get<0>(std::get<2>(v2009[v2010])))[2] = v2279.m_selectedSection.m_total[2];
                            std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2009[v2010])))) = v2279.m_value.m_fraction.m_numerator;
                            std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2009[v2010])))) = v2279.m_value.m_fraction.m_denominator;
                            std::get<1>(std::get<1>(std::get<2>(v2009[v2010]))) = v2279.m_value.m_octave;
                            std::get<2>(std::get<1>(std::get<2>(v2009[v2010]))) = v2279.m_value.m_fractionOctaves;
                        }

                        [[maybe_unused]] unsigned char loop_v2280;
                        loop_v2280 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v2281 = 0; v2281 < 6; ++v2281)
                        {
                            const std::int64_t v2282 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v2281]);
                            const std::int64_t v2283 = CodegenInteger::FloorDiv(v1937, v2282);
                            bool v2284;
                            size_t v2285;
                            if (input.m_change.m_time.m_rhythm[v2281].m_reset.m_present)
                            {
                                v2284 = true;
                                v2285 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v2281].m_reset.m_value];
                            }
                            else
                            {
                                v2284 = false;
                                v2285 = size_t{};
                            }

                            size_t v2292;
                            if (v2284)
                            {
                                const size_t v2286 = (static_cast<size_t>(v2285) % static_cast<size_t>(input.m_change.m_time.m_period[v2281]));
                                const bool v2287 = (v2286 == 0);
                                bool v2288;
                                if (v2287)
                                {
                                    v2288 = true;
                                }
                                else
                                {
                                    v2288 = false;
                                }

                                const bool v2289 = (v2288 == true);
                                size_t v2291;
                                if (v2289)
                                {
                                    const size_t v2290 = (static_cast<size_t>(v2285) / static_cast<size_t>(input.m_change.m_time.m_period[v2281]));
                                    v2291 = v2290;
                                }
                                else
                                {
                                    v2291 = 0;
                                }

                                v2292 = v2291;
                            }
                            else
                            {
                                v2292 = 0;
                            }

                            const bool v2293 = (0 < v2292);
                            std::int64_t v2296;
                            if (v2293)
                            {
                                const std::int64_t v2294 = static_cast<std::int64_t>(v2292);
                                const std::int64_t v2295 = CodegenInteger::FloorMod(v2283, v2294);
                                v2296 = v2295;
                            }
                            else
                            {
                                v2296 = v2283;
                            }

                            const std::int64_t v2297 = static_cast<std::int64_t>(input.m_change.m_time.m_rhythm[v2281].m_gates.m_size);
                            const std::int64_t v2298 = CodegenInteger::FloorMod(v2296, v2297);
                            const size_t v2299 = static_cast<size_t>(v2298);
                            const bool v2300 = (((((input.m_change.m_time.m_rhythm[v2281].m_gates.m_gate) >> v2299) & 1u) != 0) == true);
                            unsigned char v2303;
                            if (v2300)
                            {
                                const unsigned char v2301 = static_cast<unsigned char>((v2281 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v2281 : 0ULL) & 63ULL);
                                const unsigned char v2302 = (loop_v2280 | v2301);
                                v2303 = v2302;
                            }
                            else
                            {
                                v2303 = loop_v2280;
                            }

                            loop_v2280 = v2303;
                        }

                        std::array<std::tuple<size_t, size_t>, 3> v2304;
                        for (std::size_t v2305 = 0; v2305 < 3; ++v2305)
                        {
                            bool v2306;
                            size_t v2307;
                            if (input.m_settings.m_arp.m_clock[v2305].m_present)
                            {
                                v2306 = true;
                                v2307 = input.m_settings.m_arp.m_clock[v2305].m_value;
                            }
                            else
                            {
                                v2306 = false;
                                v2307 = size_t{};
                            }

                            size_t v2308;
                            if (v2306)
                            {
                                v2308 = v2307;
                            }
                            else
                            {
                                v2308 = 6;
                            }

                            bool v2309;
                            size_t v2310;
                            if (input.m_settings.m_arp.m_reset[v2305].m_present)
                            {
                                v2309 = true;
                                v2310 = input.m_settings.m_arp.m_reset[v2305].m_value;
                            }
                            else
                            {
                                v2309 = false;
                                v2310 = size_t{};
                            }

                            size_t v2311;
                            if (v2309)
                            {
                                v2311 = v2310;
                            }
                            else
                            {
                                v2311 = 6;
                            }

                            std::get<0>(v2304[v2305]) = v2308;
                            std::get<1>(v2304[v2305]) = v2311;
                        }

                        std::array<size_t, 3> v2312;
                        for (std::size_t v2313 = 0; v2313 < 3; ++v2313)
                        {
                            [[maybe_unused]] size_t loop_v2314;
                            loop_v2314 = v2313;
                            for (std::size_t v2315 = 0; v2315 < 3; ++v2315)
                            {
                                const bool v2316 = (v2315 < loop_v2314);
                                bool v2317;
                                if (v2316)
                                {
                                    v2317 = true;
                                }
                                else
                                {
                                    v2317 = false;
                                }

                                bool v2320;
                                if (v2317)
                                {
                                    const bool v2318 = (std::get<0>(v2304[v2315]) == std::get<0>(v2304[v2313]));
                                    bool v2319;
                                    if (v2318)
                                    {
                                        v2319 = true;
                                    }
                                    else
                                    {
                                        v2319 = false;
                                    }

                                    v2320 = v2319;
                                }
                                else
                                {
                                    v2320 = false;
                                }

                                bool v2323;
                                if (v2320)
                                {
                                    const bool v2321 = (std::get<1>(v2304[v2315]) == std::get<1>(v2304[v2313]));
                                    bool v2322;
                                    if (v2321)
                                    {
                                        v2322 = true;
                                    }
                                    else
                                    {
                                        v2322 = false;
                                    }

                                    v2323 = v2322;
                                }
                                else
                                {
                                    v2323 = false;
                                }

                                const bool v2324 = (v2323 == true);
                                size_t v2325;
                                if (v2324)
                                {
                                    v2325 = v2315;
                                }
                                else
                                {
                                    v2325 = loop_v2314;
                                }

                                loop_v2314 = v2325;
                            }

                            v2312[v2313] = loop_v2314;
                        }

                        std::array<std::tuple<size_t, std::int64_t>, 3> v2326;
                        for (std::size_t v2327 = 0; v2327 < 3; ++v2327)
                        {
                            const bool v2328 = (v2312[v2327] == v2327);
                            bool v2329;
                            if (v2328)
                            {
                                v2329 = true;
                            }
                            else
                            {
                                v2329 = false;
                            }

                            const bool v2330 = (v2329 == true);
                            size_t v2348;
                            std::int64_t v2349;
                            if (v2330)
                            {
                                size_t v2346;
                                std::int64_t v2347;
                                if (input.m_settings.m_arp.m_clock[v2327].m_present)
                                {
                                    const std::int64_t v2331 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2327].m_value]);
                                    const std::int64_t v2332 = CodegenInteger::FloorDiv(v1937, v2331);
                                    bool v2333;
                                    size_t v2334;
                                    if (input.m_settings.m_arp.m_reset[v2327].m_present)
                                    {
                                        v2333 = true;
                                        v2334 = input.m_change.m_time.m_period[input.m_settings.m_arp.m_reset[v2327].m_value];
                                    }
                                    else
                                    {
                                        v2333 = false;
                                        v2334 = size_t{};
                                    }

                                    size_t v2341;
                                    if (v2333)
                                    {
                                        const size_t v2335 = (static_cast<size_t>(v2334) % static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2327].m_value]));
                                        const bool v2336 = (v2335 == 0);
                                        bool v2337;
                                        if (v2336)
                                        {
                                            v2337 = true;
                                        }
                                        else
                                        {
                                            v2337 = false;
                                        }

                                        const bool v2338 = (v2337 == true);
                                        size_t v2340;
                                        if (v2338)
                                        {
                                            const size_t v2339 = (static_cast<size_t>(v2334) / static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2327].m_value]));
                                            v2340 = v2339;
                                        }
                                        else
                                        {
                                            v2340 = 0;
                                        }

                                        v2341 = v2340;
                                    }
                                    else
                                    {
                                        v2341 = 0;
                                    }

                                    const bool v2342 = (0 < v2341);
                                    std::int64_t v2345;
                                    if (v2342)
                                    {
                                        const std::int64_t v2343 = static_cast<std::int64_t>(v2341);
                                        const std::int64_t v2344 = CodegenInteger::FloorMod(v2332, v2343);
                                        v2345 = v2344;
                                    }
                                    else
                                    {
                                        v2345 = v2332;
                                    }

                                    v2346 = v2341;
                                    v2347 = v2345;
                                }
                                else
                                {
                                    v2346 = 0;
                                    v2347 = static_cast<std::int64_t>(0LL);
                                }

                                v2348 = v2346;
                                v2349 = v2347;
                            }
                            else
                            {
                                v2348 = 0;
                                v2349 = static_cast<std::int64_t>(0LL);
                            }

                            std::get<0>(v2326[v2327]) = v2348;
                            std::get<1>(v2326[v2327]) = v2349;
                        }

                        std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v2350;
                        for (std::size_t v2351 = 0; v2351 < 9; ++v2351)
                        {
                            const size_t v2352 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                            const bool v2353 = !input.m_settings.m_arp.m_clock[v2352].m_present;
                            const bool v2354 = (v2353 == true);
                            double v2618;
                            if (v2354)
                            {
                                const bool v2355 = (input.m_settings.m_arp.m_settings[v2351].m_cycle == true);
                                double v2437;
                                if (v2355)
                                {
                                    [[maybe_unused]] unsigned char loop_v2356;
                                    loop_v2356 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2357 = 0; v2357 < 8; ++v2357)
                                    {
                                        const bool v2358 = (((((input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_gate) >> v2357) & 1u) != 0) == true);
                                        unsigned char v2362;
                                        if (v2358)
                                        {
                                            const size_t v2359 = static_cast<size_t>(loop_v2356);
                                            const size_t v2360 = (static_cast<size_t>(v2359) + static_cast<size_t>(1));
                                            const unsigned char v2361 = static_cast<unsigned char>((static_cast<unsigned long long>(v2360)) & 127ULL);
                                            v2362 = v2361;
                                        }
                                        else
                                        {
                                            v2362 = loop_v2356;
                                        }

                                        loop_v2356 = v2362;
                                    }

                                    const size_t v2363 = static_cast<size_t>(loop_v2356);
                                    const bool v2364 = (input.m_settings.m_arp.m_settings[v2351].m_retro == true);
                                    std::int64_t v2367;
                                    if (v2364)
                                    {
                                        const std::int64_t v2365 = static_cast<std::int64_t>(v2363);
                                        const std::int64_t v2366 = (static_cast<std::int64_t>(v2365) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2367 = v2366;
                                    }
                                    else
                                    {
                                        v2367 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2368 = static_cast<double>(v2367);
                                    const double v2369 = (v2368 * input.m_settings.m_arp.m_settings[v2351].m_interval);
                                    const double v2370 = (input.m_settings.m_arp.m_settings[v2351].m_offset + v2369);
                                    const double v2371 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2372 = (v2371 * input.m_settings.m_arp.m_settings[v2351].m_pageInterval);
                                    const double v2373 = (v2370 + v2372);
                                    [[maybe_unused]] unsigned char loop_v2374;
                                    loop_v2374 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2375 = 0; v2375 < 8; ++v2375)
                                    {
                                        const bool v2376 = (((((input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_gate) >> v2375) & 1u) != 0) == true);
                                        unsigned char v2380;
                                        if (v2376)
                                        {
                                            const size_t v2377 = static_cast<size_t>(loop_v2374);
                                            const size_t v2378 = (static_cast<size_t>(v2377) + static_cast<size_t>(1));
                                            const unsigned char v2379 = static_cast<unsigned char>((static_cast<unsigned long long>(v2378)) & 127ULL);
                                            v2380 = v2379;
                                        }
                                        else
                                        {
                                            v2380 = loop_v2374;
                                        }

                                        loop_v2374 = v2380;
                                    }

                                    const size_t v2381 = static_cast<size_t>(loop_v2374);
                                    const bool v2382 = (input.m_settings.m_arp.m_settings[v2351].m_retro == true);
                                    std::int64_t v2385;
                                    if (v2382)
                                    {
                                        const std::int64_t v2383 = static_cast<std::int64_t>(v2381);
                                        const std::int64_t v2384 = (static_cast<std::int64_t>(v2383) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2385 = v2384;
                                    }
                                    else
                                    {
                                        v2385 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2386 = static_cast<double>(v2385);
                                    const double v2387 = (v2386 * input.m_settings.m_arp.m_settings[v2351].m_interval);
                                    const double v2388 = (input.m_settings.m_arp.m_settings[v2351].m_offset + v2387);
                                    const double v2389 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2390 = (v2389 * input.m_settings.m_arp.m_settings[v2351].m_pageInterval);
                                    const double v2391 = (v2388 + v2390);
                                    const double v2392 = (v2391 / 0x10000000000000p-51);
                                    const double v2393 = std::floor(v2392);
                                    const double v2394 = (0x10000000000000p-51 * v2393);
                                    const double v2395 = (v2373 - v2394);
                                    const bool v2396 = (1.0 < v2395);
                                    double v2398;
                                    if (v2396)
                                    {
                                        const double v2397 = (0x10000000000000p-51 - v2395);
                                        v2398 = v2397;
                                    }
                                    else
                                    {
                                        v2398 = v2395;
                                    }

                                    v2437 = v2398;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v2399;
                                    loop_v2399 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2400 = 0; v2400 < 8; ++v2400)
                                    {
                                        const bool v2401 = (((((input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_gate) >> v2400) & 1u) != 0) == true);
                                        unsigned char v2405;
                                        if (v2401)
                                        {
                                            const size_t v2402 = static_cast<size_t>(loop_v2399);
                                            const size_t v2403 = (static_cast<size_t>(v2402) + static_cast<size_t>(1));
                                            const unsigned char v2404 = static_cast<unsigned char>((static_cast<unsigned long long>(v2403)) & 127ULL);
                                            v2405 = v2404;
                                        }
                                        else
                                        {
                                            v2405 = loop_v2399;
                                        }

                                        loop_v2399 = v2405;
                                    }

                                    const size_t v2406 = static_cast<size_t>(loop_v2399);
                                    const bool v2407 = (input.m_settings.m_arp.m_settings[v2351].m_retro == true);
                                    std::int64_t v2410;
                                    if (v2407)
                                    {
                                        const std::int64_t v2408 = static_cast<std::int64_t>(v2406);
                                        const std::int64_t v2409 = (static_cast<std::int64_t>(v2408) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2410 = v2409;
                                    }
                                    else
                                    {
                                        v2410 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2411 = static_cast<double>(v2410);
                                    const double v2412 = (v2411 * input.m_settings.m_arp.m_settings[v2351].m_interval);
                                    const double v2413 = (input.m_settings.m_arp.m_settings[v2351].m_offset + v2412);
                                    const double v2414 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2415 = (v2414 * input.m_settings.m_arp.m_settings[v2351].m_pageInterval);
                                    const double v2416 = (v2413 + v2415);
                                    [[maybe_unused]] unsigned char loop_v2417;
                                    loop_v2417 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2418 = 0; v2418 < 8; ++v2418)
                                    {
                                        const bool v2419 = (((((input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_gate) >> v2418) & 1u) != 0) == true);
                                        unsigned char v2423;
                                        if (v2419)
                                        {
                                            const size_t v2420 = static_cast<size_t>(loop_v2417);
                                            const size_t v2421 = (static_cast<size_t>(v2420) + static_cast<size_t>(1));
                                            const unsigned char v2422 = static_cast<unsigned char>((static_cast<unsigned long long>(v2421)) & 127ULL);
                                            v2423 = v2422;
                                        }
                                        else
                                        {
                                            v2423 = loop_v2417;
                                        }

                                        loop_v2417 = v2423;
                                    }

                                    const size_t v2424 = static_cast<size_t>(loop_v2417);
                                    const bool v2425 = (input.m_settings.m_arp.m_settings[v2351].m_retro == true);
                                    std::int64_t v2428;
                                    if (v2425)
                                    {
                                        const std::int64_t v2426 = static_cast<std::int64_t>(v2424);
                                        const std::int64_t v2427 = (static_cast<std::int64_t>(v2426) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v2428 = v2427;
                                    }
                                    else
                                    {
                                        v2428 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v2429 = static_cast<double>(v2428);
                                    const double v2430 = (v2429 * input.m_settings.m_arp.m_settings[v2351].m_interval);
                                    const double v2431 = (input.m_settings.m_arp.m_settings[v2351].m_offset + v2430);
                                    const double v2432 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v2433 = (v2432 * input.m_settings.m_arp.m_settings[v2351].m_pageInterval);
                                    const double v2434 = (v2431 + v2433);
                                    const double v2435 = std::floor(v2434);
                                    const double v2436 = (v2416 - v2435);
                                    v2437 = v2436;
                                }

                                const bool v2438 = (input.m_settings.m_arp.m_settings[v2351].m_invert == true);
                                double v2440;
                                if (v2438)
                                {
                                    const double v2439 = (1.0 - v2437);
                                    v2440 = v2439;
                                }
                                else
                                {
                                    v2440 = v2437;
                                }

                                const double v2441 = (input.m_settings.m_arp.m_settings[v2351].m_max - input.m_settings.m_arp.m_settings[v2351].m_min);
                                const double v2442 = (v2440 * v2441);
                                const double v2443 = (input.m_settings.m_arp.m_settings[v2351].m_min + v2442);
                                v2618 = v2443;
                            }
                            else
                            {
                                const std::int64_t v2444 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_size);
                                const size_t v2445 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                                const std::int64_t v2446 = CodegenInteger::FloorMod(std::get<1>(v2326[v2312[v2445]]), v2444);
                                const size_t v2447 = static_cast<size_t>(v2446);
                                const std::int64_t v2448 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_size);
                                const size_t v2449 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                                const std::int64_t v2450 = CodegenInteger::FloorDiv(std::get<1>(v2326[v2312[v2449]]), v2448);
                                [[maybe_unused]] unsigned char loop_v2451;
                                loop_v2451 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v2452 = 0; v2452 < 8; ++v2452)
                                {
                                    const bool v2453 = (v2452 <= v2447);
                                    bool v2454;
                                    if (v2453)
                                    {
                                        v2454 = true;
                                    }
                                    else
                                    {
                                        v2454 = false;
                                    }

                                    bool v2455;
                                    if (v2454)
                                    {
                                        v2455 = ((((input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_gate) >> v2452) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v2455 = false;
                                    }

                                    const bool v2456 = (v2455 == true);
                                    unsigned char v2460;
                                    if (v2456)
                                    {
                                        const size_t v2457 = static_cast<size_t>(loop_v2451);
                                        const size_t v2458 = (static_cast<size_t>(v2457) + static_cast<size_t>(1));
                                        const unsigned char v2459 = static_cast<unsigned char>((static_cast<unsigned long long>(v2458)) & 127ULL);
                                        v2460 = v2459;
                                    }
                                    else
                                    {
                                        v2460 = loop_v2451;
                                    }

                                    loop_v2451 = v2460;
                                }

                                const size_t v2461 = static_cast<size_t>(loop_v2451);
                                const std::int64_t v2462 = static_cast<std::int64_t>(v2461);
                                const std::int64_t v2463 = (static_cast<std::int64_t>(v2462) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const bool v2464 = (((((input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_gate) >> v2447) & 1u) != 0) == true);
                                std::int64_t v2527;
                                std::int64_t v2528;
                                if (v2464)
                                {
                                    v2527 = v2450;
                                    v2528 = v2463;
                                }
                                else
                                {
                                    const size_t v2465 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_size));
                                    const size_t v2466 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                                    const bool v2467 = (std::get<0>(v2326[v2312[v2466]]) == 0);
                                    bool v2468;
                                    if (v2467)
                                    {
                                        v2468 = true;
                                    }
                                    else
                                    {
                                        v2468 = false;
                                    }

                                    const bool v2469 = (v2468 == true);
                                    size_t v2474;
                                    if (v2469)
                                    {
                                        v2474 = input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_size;
                                    }
                                    else
                                    {
                                        const size_t v2470 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                                        const bool v2471 = (v2465 <= std::get<0>(v2326[v2312[v2470]]));
                                        size_t v2473;
                                        if (v2471)
                                        {
                                            v2473 = v2465;
                                        }
                                        else
                                        {
                                            const size_t v2472 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                                            v2473 = std::get<0>(v2326[v2312[v2472]]);
                                        }

                                        v2474 = v2473;
                                    }

                                    struct loop_v2475_Type
                                    {
                                        size_t m_rhythmSlot;
                                        std::int64_t m_motivePosition;
                                        std::int64_t m_noteIndex;
                                    };

                                    [[maybe_unused]] loop_v2475_Type loop_v2475;
                                    loop_v2475.m_rhythmSlot = v2447;
                                    loop_v2475.m_motivePosition = static_cast<std::int64_t>(0LL);
                                    loop_v2475.m_noteIndex = static_cast<std::int64_t>(0LL);
                                    for (std::size_t v2476 = 0; v2476 < 15; ++v2476)
                                    {
                                        const size_t v2477 = (static_cast<size_t>(15) - static_cast<size_t>(v2476));
                                        const bool v2478 = (v2477 < v2474);
                                        size_t v2523;
                                        std::int64_t v2524;
                                        std::int64_t v2525;
                                        if (v2478)
                                        {
                                            const std::int64_t v2479 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_size);
                                            const std::int64_t v2480 = static_cast<std::int64_t>(v2477);
                                            const size_t v2481 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                                            const std::int64_t v2482 = (static_cast<std::int64_t>(std::get<1>(v2326[v2312[v2481]])) - static_cast<std::int64_t>(v2480));
                                            const size_t v2483 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                                            const bool v2484 = (0 < std::get<0>(v2326[v2312[v2483]]));
                                            std::int64_t v2490;
                                            if (v2484)
                                            {
                                                const bool v2485 = (v2482 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v2489;
                                                if (v2485)
                                                {
                                                    const size_t v2486 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                                                    const std::int64_t v2487 = static_cast<std::int64_t>(std::get<0>(v2326[v2312[v2486]]));
                                                    const std::int64_t v2488 = (static_cast<std::int64_t>(v2482) + static_cast<std::int64_t>(v2487));
                                                    v2489 = v2488;
                                                }
                                                else
                                                {
                                                    v2489 = v2482;
                                                }

                                                v2490 = v2489;
                                            }
                                            else
                                            {
                                                v2490 = v2482;
                                            }

                                            const std::int64_t v2491 = CodegenInteger::FloorMod(v2490, v2479);
                                            const size_t v2492 = static_cast<size_t>(v2491);
                                            const std::int64_t v2493 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_size);
                                            const std::int64_t v2494 = static_cast<std::int64_t>(v2477);
                                            const size_t v2495 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                                            const std::int64_t v2496 = (static_cast<std::int64_t>(std::get<1>(v2326[v2312[v2495]])) - static_cast<std::int64_t>(v2494));
                                            const size_t v2497 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                                            const bool v2498 = (0 < std::get<0>(v2326[v2312[v2497]]));
                                            std::int64_t v2504;
                                            if (v2498)
                                            {
                                                const bool v2499 = (v2496 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v2503;
                                                if (v2499)
                                                {
                                                    const size_t v2500 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                                                    const std::int64_t v2501 = static_cast<std::int64_t>(std::get<0>(v2326[v2312[v2500]]));
                                                    const std::int64_t v2502 = (static_cast<std::int64_t>(v2496) + static_cast<std::int64_t>(v2501));
                                                    v2503 = v2502;
                                                }
                                                else
                                                {
                                                    v2503 = v2496;
                                                }

                                                v2504 = v2503;
                                            }
                                            else
                                            {
                                                v2504 = v2496;
                                            }

                                            const std::int64_t v2505 = CodegenInteger::FloorDiv(v2504, v2493);
                                            [[maybe_unused]] unsigned char loop_v2506;
                                            loop_v2506 = static_cast<unsigned char>(0ULL);
                                            for (std::size_t v2507 = 0; v2507 < 8; ++v2507)
                                            {
                                                const bool v2508 = (v2507 <= v2492);
                                                bool v2509;
                                                if (v2508)
                                                {
                                                    v2509 = true;
                                                }
                                                else
                                                {
                                                    v2509 = false;
                                                }

                                                bool v2510;
                                                if (v2509)
                                                {
                                                    v2510 = ((((input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_gate) >> v2507) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v2510 = false;
                                                }

                                                const bool v2511 = (v2510 == true);
                                                unsigned char v2515;
                                                if (v2511)
                                                {
                                                    const size_t v2512 = static_cast<size_t>(loop_v2506);
                                                    const size_t v2513 = (static_cast<size_t>(v2512) + static_cast<size_t>(1));
                                                    const unsigned char v2514 = static_cast<unsigned char>((static_cast<unsigned long long>(v2513)) & 127ULL);
                                                    v2515 = v2514;
                                                }
                                                else
                                                {
                                                    v2515 = loop_v2506;
                                                }

                                                loop_v2506 = v2515;
                                            }

                                            const size_t v2516 = static_cast<size_t>(loop_v2506);
                                            const std::int64_t v2517 = static_cast<std::int64_t>(v2516);
                                            const std::int64_t v2518 = (static_cast<std::int64_t>(v2517) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const bool v2519 = (((((input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_gate) >> v2492) & 1u) != 0) == true);
                                            size_t v2520;
                                            std::int64_t v2521;
                                            std::int64_t v2522;
                                            if (v2519)
                                            {
                                                v2520 = v2492;
                                                v2521 = v2505;
                                                v2522 = v2518;
                                            }
                                            else
                                            {
                                                v2520 = loop_v2475.m_rhythmSlot;
                                                v2521 = loop_v2475.m_motivePosition;
                                                v2522 = loop_v2475.m_noteIndex;
                                            }

                                            v2523 = v2520;
                                            v2524 = v2521;
                                            v2525 = v2522;
                                        }
                                        else
                                        {
                                            v2523 = loop_v2475.m_rhythmSlot;
                                            v2524 = loop_v2475.m_motivePosition;
                                            v2525 = loop_v2475.m_noteIndex;
                                        }

                                        loop_v2475.m_rhythmSlot = v2523;
                                        loop_v2475.m_motivePosition = v2524;
                                        loop_v2475.m_noteIndex = v2525;
                                    }

                                    v2527 = loop_v2475.m_motivePosition;
                                    v2528 = loop_v2475.m_noteIndex;
                                }

                                const bool v2529 = (input.m_settings.m_arp.m_settings[v2351].m_cycle == true);
                                double v2611;
                                if (v2529)
                                {
                                    [[maybe_unused]] unsigned char loop_v2530;
                                    loop_v2530 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2531 = 0; v2531 < 8; ++v2531)
                                    {
                                        const bool v2532 = (((((input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_gate) >> v2531) & 1u) != 0) == true);
                                        unsigned char v2536;
                                        if (v2532)
                                        {
                                            const size_t v2533 = static_cast<size_t>(loop_v2530);
                                            const size_t v2534 = (static_cast<size_t>(v2533) + static_cast<size_t>(1));
                                            const unsigned char v2535 = static_cast<unsigned char>((static_cast<unsigned long long>(v2534)) & 127ULL);
                                            v2536 = v2535;
                                        }
                                        else
                                        {
                                            v2536 = loop_v2530;
                                        }

                                        loop_v2530 = v2536;
                                    }

                                    const size_t v2537 = static_cast<size_t>(loop_v2530);
                                    const bool v2538 = (input.m_settings.m_arp.m_settings[v2351].m_retro == true);
                                    std::int64_t v2541;
                                    if (v2538)
                                    {
                                        const std::int64_t v2539 = static_cast<std::int64_t>(v2537);
                                        const std::int64_t v2540 = (static_cast<std::int64_t>(v2539) - static_cast<std::int64_t>(v2528));
                                        v2541 = v2540;
                                    }
                                    else
                                    {
                                        v2541 = v2528;
                                    }

                                    const double v2542 = static_cast<double>(v2541);
                                    const double v2543 = (v2542 * input.m_settings.m_arp.m_settings[v2351].m_interval);
                                    const double v2544 = (input.m_settings.m_arp.m_settings[v2351].m_offset + v2543);
                                    const double v2545 = static_cast<double>(v2527);
                                    const double v2546 = (v2545 * input.m_settings.m_arp.m_settings[v2351].m_pageInterval);
                                    const double v2547 = (v2544 + v2546);
                                    [[maybe_unused]] unsigned char loop_v2548;
                                    loop_v2548 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2549 = 0; v2549 < 8; ++v2549)
                                    {
                                        const bool v2550 = (((((input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_gate) >> v2549) & 1u) != 0) == true);
                                        unsigned char v2554;
                                        if (v2550)
                                        {
                                            const size_t v2551 = static_cast<size_t>(loop_v2548);
                                            const size_t v2552 = (static_cast<size_t>(v2551) + static_cast<size_t>(1));
                                            const unsigned char v2553 = static_cast<unsigned char>((static_cast<unsigned long long>(v2552)) & 127ULL);
                                            v2554 = v2553;
                                        }
                                        else
                                        {
                                            v2554 = loop_v2548;
                                        }

                                        loop_v2548 = v2554;
                                    }

                                    const size_t v2555 = static_cast<size_t>(loop_v2548);
                                    const bool v2556 = (input.m_settings.m_arp.m_settings[v2351].m_retro == true);
                                    std::int64_t v2559;
                                    if (v2556)
                                    {
                                        const std::int64_t v2557 = static_cast<std::int64_t>(v2555);
                                        const std::int64_t v2558 = (static_cast<std::int64_t>(v2557) - static_cast<std::int64_t>(v2528));
                                        v2559 = v2558;
                                    }
                                    else
                                    {
                                        v2559 = v2528;
                                    }

                                    const double v2560 = static_cast<double>(v2559);
                                    const double v2561 = (v2560 * input.m_settings.m_arp.m_settings[v2351].m_interval);
                                    const double v2562 = (input.m_settings.m_arp.m_settings[v2351].m_offset + v2561);
                                    const double v2563 = static_cast<double>(v2527);
                                    const double v2564 = (v2563 * input.m_settings.m_arp.m_settings[v2351].m_pageInterval);
                                    const double v2565 = (v2562 + v2564);
                                    const double v2566 = (v2565 / 0x10000000000000p-51);
                                    const double v2567 = std::floor(v2566);
                                    const double v2568 = (0x10000000000000p-51 * v2567);
                                    const double v2569 = (v2547 - v2568);
                                    const bool v2570 = (1.0 < v2569);
                                    double v2572;
                                    if (v2570)
                                    {
                                        const double v2571 = (0x10000000000000p-51 - v2569);
                                        v2572 = v2571;
                                    }
                                    else
                                    {
                                        v2572 = v2569;
                                    }

                                    v2611 = v2572;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v2573;
                                    loop_v2573 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2574 = 0; v2574 < 8; ++v2574)
                                    {
                                        const bool v2575 = (((((input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_gate) >> v2574) & 1u) != 0) == true);
                                        unsigned char v2579;
                                        if (v2575)
                                        {
                                            const size_t v2576 = static_cast<size_t>(loop_v2573);
                                            const size_t v2577 = (static_cast<size_t>(v2576) + static_cast<size_t>(1));
                                            const unsigned char v2578 = static_cast<unsigned char>((static_cast<unsigned long long>(v2577)) & 127ULL);
                                            v2579 = v2578;
                                        }
                                        else
                                        {
                                            v2579 = loop_v2573;
                                        }

                                        loop_v2573 = v2579;
                                    }

                                    const size_t v2580 = static_cast<size_t>(loop_v2573);
                                    const bool v2581 = (input.m_settings.m_arp.m_settings[v2351].m_retro == true);
                                    std::int64_t v2584;
                                    if (v2581)
                                    {
                                        const std::int64_t v2582 = static_cast<std::int64_t>(v2580);
                                        const std::int64_t v2583 = (static_cast<std::int64_t>(v2582) - static_cast<std::int64_t>(v2528));
                                        v2584 = v2583;
                                    }
                                    else
                                    {
                                        v2584 = v2528;
                                    }

                                    const double v2585 = static_cast<double>(v2584);
                                    const double v2586 = (v2585 * input.m_settings.m_arp.m_settings[v2351].m_interval);
                                    const double v2587 = (input.m_settings.m_arp.m_settings[v2351].m_offset + v2586);
                                    const double v2588 = static_cast<double>(v2527);
                                    const double v2589 = (v2588 * input.m_settings.m_arp.m_settings[v2351].m_pageInterval);
                                    const double v2590 = (v2587 + v2589);
                                    [[maybe_unused]] unsigned char loop_v2591;
                                    loop_v2591 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2592 = 0; v2592 < 8; ++v2592)
                                    {
                                        const bool v2593 = (((((input.m_settings.m_arp.m_settings[v2351].m_rhythm.m_gate) >> v2592) & 1u) != 0) == true);
                                        unsigned char v2597;
                                        if (v2593)
                                        {
                                            const size_t v2594 = static_cast<size_t>(loop_v2591);
                                            const size_t v2595 = (static_cast<size_t>(v2594) + static_cast<size_t>(1));
                                            const unsigned char v2596 = static_cast<unsigned char>((static_cast<unsigned long long>(v2595)) & 127ULL);
                                            v2597 = v2596;
                                        }
                                        else
                                        {
                                            v2597 = loop_v2591;
                                        }

                                        loop_v2591 = v2597;
                                    }

                                    const size_t v2598 = static_cast<size_t>(loop_v2591);
                                    const bool v2599 = (input.m_settings.m_arp.m_settings[v2351].m_retro == true);
                                    std::int64_t v2602;
                                    if (v2599)
                                    {
                                        const std::int64_t v2600 = static_cast<std::int64_t>(v2598);
                                        const std::int64_t v2601 = (static_cast<std::int64_t>(v2600) - static_cast<std::int64_t>(v2528));
                                        v2602 = v2601;
                                    }
                                    else
                                    {
                                        v2602 = v2528;
                                    }

                                    const double v2603 = static_cast<double>(v2602);
                                    const double v2604 = (v2603 * input.m_settings.m_arp.m_settings[v2351].m_interval);
                                    const double v2605 = (input.m_settings.m_arp.m_settings[v2351].m_offset + v2604);
                                    const double v2606 = static_cast<double>(v2527);
                                    const double v2607 = (v2606 * input.m_settings.m_arp.m_settings[v2351].m_pageInterval);
                                    const double v2608 = (v2605 + v2607);
                                    const double v2609 = std::floor(v2608);
                                    const double v2610 = (v2590 - v2609);
                                    v2611 = v2610;
                                }

                                const bool v2612 = (input.m_settings.m_arp.m_settings[v2351].m_invert == true);
                                double v2614;
                                if (v2612)
                                {
                                    const double v2613 = (1.0 - v2611);
                                    v2614 = v2613;
                                }
                                else
                                {
                                    v2614 = v2611;
                                }

                                const double v2615 = (input.m_settings.m_arp.m_settings[v2351].m_max - input.m_settings.m_arp.m_settings[v2351].m_min);
                                const double v2616 = (v2614 * v2615);
                                const double v2617 = (input.m_settings.m_arp.m_settings[v2351].m_min + v2616);
                                v2618 = v2617;
                            }

                            const size_t v2619 = (static_cast<size_t>(v2351) / static_cast<size_t>(3));
                            [[maybe_unused]] const auto v2620 = SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd, v2351, loop_v2280, v2618);
                            std::get<0>(std::get<0>(v2350[v2351])) = v1937;
                            std::get<1>(std::get<0>(v2350[v2351])) = loop_v2280;
                            std::get<0>(std::get<2>(std::get<0>(v2350[v2351]))) = std::get<0>(v2326[v2312[v2619]]);
                            std::get<1>(std::get<2>(std::get<0>(v2350[v2351]))) = std::get<1>(v2326[v2312[v2619]]);
                            std::get<1>(v2350[v2351]) = v2618;
                            std::get<0>(std::get<0>(std::get<2>(v2350[v2351])))[0] = v2620.m_selectedSection.m_high[0];
                            std::get<0>(std::get<0>(std::get<2>(v2350[v2351])))[1] = v2620.m_selectedSection.m_high[1];
                            std::get<0>(std::get<0>(std::get<2>(v2350[v2351])))[2] = v2620.m_selectedSection.m_high[2];
                            std::get<1>(std::get<0>(std::get<2>(v2350[v2351])))[0] = v2620.m_selectedSection.m_total[0];
                            std::get<1>(std::get<0>(std::get<2>(v2350[v2351])))[1] = v2620.m_selectedSection.m_total[1];
                            std::get<1>(std::get<0>(std::get<2>(v2350[v2351])))[2] = v2620.m_selectedSection.m_total[2];
                            std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2350[v2351])))) = v2620.m_value.m_fraction.m_numerator;
                            std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2350[v2351])))) = v2620.m_value.m_fraction.m_denominator;
                            std::get<1>(std::get<1>(std::get<2>(v2350[v2351]))) = v2620.m_value.m_octave;
                            std::get<2>(std::get<1>(std::get<2>(v2350[v2351]))) = v2620.m_value.m_fractionOctaves;
                        }

                        std::array<std::tuple<bool, bool>, 9> v2621;
                        for (std::size_t v2622 = 0; v2622 < 9; ++v2622)
                        {
                            const unsigned char v2623 = state.m_logic.m_snd.m_chooser[v2622].m_lens;
                            const bool v2626 = (((static_cast<unsigned long long>(v2623) >> 0) & 1u) != 0);
                            bool v2635;
                            if (v2626)
                            {
                                bool v2634;
                                if (input.m_change.m_previousTick.m_present)
                                {
                                    const std::int64_t v2627 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                                    const std::int64_t v2628 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2627);
                                    const std::int64_t v2629 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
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

                            bool v2691;
                            if (v2635)
                            {
                                v2691 = true;
                            }
                            else
                            {
                                const bool v2636 = (((static_cast<unsigned long long>(v2623) >> 1) & 1u) != 0);
                                bool v2645;
                                if (v2636)
                                {
                                    bool v2644;
                                    if (input.m_change.m_previousTick.m_present)
                                    {
                                        const std::int64_t v2637 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                                        const std::int64_t v2638 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2637);
                                        const std::int64_t v2639 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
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

                                bool v2690;
                                if (v2645)
                                {
                                    v2690 = true;
                                }
                                else
                                {
                                    const bool v2646 = (((static_cast<unsigned long long>(v2623) >> 2) & 1u) != 0);
                                    bool v2655;
                                    if (v2646)
                                    {
                                        bool v2654;
                                        if (input.m_change.m_previousTick.m_present)
                                        {
                                            const std::int64_t v2647 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                            const std::int64_t v2648 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2647);
                                            const std::int64_t v2649 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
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

                                    bool v2689;
                                    if (v2655)
                                    {
                                        v2689 = true;
                                    }
                                    else
                                    {
                                        const bool v2656 = (((static_cast<unsigned long long>(v2623) >> 3) & 1u) != 0);
                                        bool v2665;
                                        if (v2656)
                                        {
                                            bool v2664;
                                            if (input.m_change.m_previousTick.m_present)
                                            {
                                                const std::int64_t v2657 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                                const std::int64_t v2658 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2657);
                                                const std::int64_t v2659 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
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

                                        bool v2688;
                                        if (v2665)
                                        {
                                            v2688 = true;
                                        }
                                        else
                                        {
                                            const bool v2666 = (((static_cast<unsigned long long>(v2623) >> 4) & 1u) != 0);
                                            bool v2675;
                                            if (v2666)
                                            {
                                                bool v2674;
                                                if (input.m_change.m_previousTick.m_present)
                                                {
                                                    const std::int64_t v2667 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                                    const std::int64_t v2668 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2667);
                                                    const std::int64_t v2669 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                                    const std::int64_t v2670 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2669);
                                                    const bool v2671 = (v2668 == v2670);
                                                    bool v2672;
                                                    if (v2671)
                                                    {
                                                        v2672 = true;
                                                    }
                                                    else
                                                    {
                                                        v2672 = false;
                                                    }

                                                    const bool v2673 = !v2672;
                                                    v2674 = v2673;
                                                }
                                                else
                                                {
                                                    v2674 = false;
                                                }

                                                v2675 = v2674;
                                            }
                                            else
                                            {
                                                v2675 = false;
                                            }

                                            bool v2687;
                                            if (v2675)
                                            {
                                                v2687 = true;
                                            }
                                            else
                                            {
                                                const bool v2676 = (((static_cast<unsigned long long>(v2623) >> 5) & 1u) != 0);
                                                bool v2685;
                                                if (v2676)
                                                {
                                                    bool v2684;
                                                    if (input.m_change.m_previousTick.m_present)
                                                    {
                                                        const std::int64_t v2677 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                                        const std::int64_t v2678 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2677);
                                                        const std::int64_t v2679 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                                        const std::int64_t v2680 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2679);
                                                        const bool v2681 = (v2678 == v2680);
                                                        bool v2682;
                                                        if (v2681)
                                                        {
                                                            v2682 = true;
                                                        }
                                                        else
                                                        {
                                                            v2682 = false;
                                                        }

                                                        const bool v2683 = !v2682;
                                                        v2684 = v2683;
                                                    }
                                                    else
                                                    {
                                                        v2684 = false;
                                                    }

                                                    v2685 = v2684;
                                                }
                                                else
                                                {
                                                    v2685 = false;
                                                }

                                                bool v2686;
                                                if (v2685)
                                                {
                                                    v2686 = true;
                                                }
                                                else
                                                {
                                                    v2686 = false;
                                                }

                                                v2687 = v2686;
                                            }

                                            v2688 = v2687;
                                        }

                                        v2689 = v2688;
                                    }

                                    v2690 = v2689;
                                }

                                v2691 = v2690;
                            }

                            const size_t v2692 = (static_cast<size_t>(v2622) / static_cast<size_t>(3));
                            bool v2701;
                            if (input.m_settings.m_arp.m_clock[v2692].m_present)
                            {
                                bool v2700;
                                if (input.m_change.m_previousTick.m_present)
                                {
                                    const std::int64_t v2693 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2692].m_value]);
                                    const std::int64_t v2694 = CodegenInteger::FloorDiv(input.m_change.m_previousTick.m_value, v2693);
                                    const std::int64_t v2695 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v2692].m_value]);
                                    const std::int64_t v2696 = CodegenInteger::FloorDiv(input.m_change.m_currentTick, v2695);
                                    const bool v2697 = (v2694 == v2696);
                                    bool v2698;
                                    if (v2697)
                                    {
                                        v2698 = true;
                                    }
                                    else
                                    {
                                        v2698 = false;
                                    }

                                    const bool v2699 = !v2698;
                                    v2700 = v2699;
                                }
                                else
                                {
                                    v2700 = false;
                                }

                                v2701 = v2700;
                            }
                            else
                            {
                                v2701 = false;
                            }

                            bool v2702;
                            if (v2691)
                            {
                                v2702 = true;
                            }
                            else
                            {
                                v2702 = v2701;
                            }

                            bool v2711;
                            if (v2702)
                            {
                                const bool v2703 = (std::get<1>(std::get<1>(std::get<2>(v2009[v2622]))) == std::get<1>(std::get<1>(std::get<2>(v2350[v2622]))));
                                bool v2704;
                                if (v2703)
                                {
                                    v2704 = true;
                                }
                                else
                                {
                                    v2704 = false;
                                }

                                bool v2709;
                                if (v2704)
                                {
                                    const size_t v2705 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2009[v2622]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2350[v2622]))))));
                                    const size_t v2706 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2350[v2622]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2009[v2622]))))));
                                    const bool v2707 = (v2705 == v2706);
                                    bool v2708;
                                    if (v2707)
                                    {
                                        v2708 = true;
                                    }
                                    else
                                    {
                                        v2708 = false;
                                    }

                                    v2709 = v2708;
                                }
                                else
                                {
                                    v2709 = false;
                                }

                                const bool v2710 = !v2709;
                                v2711 = v2710;
                            }
                            else
                            {
                                v2711 = false;
                            }

                            bool v2715;
                            if (v2701)
                            {
                                const std::int64_t v2712 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v2622].m_rhythm.m_size);
                                const std::int64_t v2713 = CodegenInteger::FloorMod(std::get<1>(std::get<2>(std::get<0>(v2350[v2622]))), v2712);
                                const size_t v2714 = static_cast<size_t>(v2713);
                                v2715 = ((((input.m_settings.m_arp.m_settings[v2622].m_rhythm.m_gate) >> v2714) & 1u) != 0);
                            }
                            else
                            {
                                v2715 = false;
                            }

                            std::get<0>(v2621[v2622]) = v2711;
                            std::get<1>(v2621[v2622]) = v2715;
                        }

                        std::array<bool, 9> v2716;
                        for (std::size_t v2717 = 0; v2717 < 9; ++v2717)
                        {
                            v2716[v2717] = false;
                        }

                        [[maybe_unused]] std::array<bool, 9> loop_v2718;
                        loop_v2718 = v2716;
                        for (std::size_t v2719 = 0; v2719 < 9; ++v2719)
                        {
                            const size_t v2720 = (static_cast<size_t>(v2719) / static_cast<size_t>(3));
                            const size_t v2721 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                            const bool v2722 = (0 < v2719);
                            bool v2723;
                            if (v2722)
                            {
                                v2723 = true;
                            }
                            else
                            {
                                v2723 = false;
                            }

                            bool v2729;
                            if (v2723)
                            {
                                const bool v2724 = (v2721 == v2720);
                                bool v2725;
                                if (v2724)
                                {
                                    v2725 = true;
                                }
                                else
                                {
                                    v2725 = false;
                                }

                                const bool v2726 = !v2725;
                                bool v2728;
                                if (v2726)
                                {
                                    v2728 = true;
                                }
                                else
                                {
                                    const bool v2727 = !input.m_settings.m_routing.m_unisonMaster[v2720].m_present;
                                    v2728 = v2727;
                                }

                                v2729 = v2728;
                            }
                            else
                            {
                                v2729 = false;
                            }

                            bool v2730;
                            if (v2729)
                            {
                                v2730 = ((((input.m_settings.m_routing.m_interrupts[v2720]) >> v2721) & 1u) != 0);
                            }
                            else
                            {
                                v2730 = false;
                            }

                            bool v2731;
                            if (v2730)
                            {
                                v2731 = loop_v2718[0];
                            }
                            else
                            {
                                v2731 = false;
                            }

                            bool v2733;
                            if (v2731)
                            {
                                const bool v2732 = !((((input.m_settings.m_routing.m_muted) >> 0) & 1u) != 0);
                                v2733 = v2732;
                            }
                            else
                            {
                                v2733 = false;
                            }

                            bool v2846;
                            if (v2733)
                            {
                                v2846 = true;
                            }
                            else
                            {
                                const size_t v2734 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                                const bool v2735 = (1 < v2719);
                                bool v2736;
                                if (v2735)
                                {
                                    v2736 = true;
                                }
                                else
                                {
                                    v2736 = false;
                                }

                                bool v2742;
                                if (v2736)
                                {
                                    const bool v2737 = (v2734 == v2720);
                                    bool v2738;
                                    if (v2737)
                                    {
                                        v2738 = true;
                                    }
                                    else
                                    {
                                        v2738 = false;
                                    }

                                    const bool v2739 = !v2738;
                                    bool v2741;
                                    if (v2739)
                                    {
                                        v2741 = true;
                                    }
                                    else
                                    {
                                        const bool v2740 = !input.m_settings.m_routing.m_unisonMaster[v2720].m_present;
                                        v2741 = v2740;
                                    }

                                    v2742 = v2741;
                                }
                                else
                                {
                                    v2742 = false;
                                }

                                bool v2743;
                                if (v2742)
                                {
                                    v2743 = ((((input.m_settings.m_routing.m_interrupts[v2720]) >> v2734) & 1u) != 0);
                                }
                                else
                                {
                                    v2743 = false;
                                }

                                bool v2744;
                                if (v2743)
                                {
                                    v2744 = loop_v2718[1];
                                }
                                else
                                {
                                    v2744 = false;
                                }

                                bool v2746;
                                if (v2744)
                                {
                                    const bool v2745 = !((((input.m_settings.m_routing.m_muted) >> 1) & 1u) != 0);
                                    v2746 = v2745;
                                }
                                else
                                {
                                    v2746 = false;
                                }

                                bool v2845;
                                if (v2746)
                                {
                                    v2845 = true;
                                }
                                else
                                {
                                    const size_t v2747 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                                    const bool v2748 = (2 < v2719);
                                    bool v2749;
                                    if (v2748)
                                    {
                                        v2749 = true;
                                    }
                                    else
                                    {
                                        v2749 = false;
                                    }

                                    bool v2755;
                                    if (v2749)
                                    {
                                        const bool v2750 = (v2747 == v2720);
                                        bool v2751;
                                        if (v2750)
                                        {
                                            v2751 = true;
                                        }
                                        else
                                        {
                                            v2751 = false;
                                        }

                                        const bool v2752 = !v2751;
                                        bool v2754;
                                        if (v2752)
                                        {
                                            v2754 = true;
                                        }
                                        else
                                        {
                                            const bool v2753 = !input.m_settings.m_routing.m_unisonMaster[v2720].m_present;
                                            v2754 = v2753;
                                        }

                                        v2755 = v2754;
                                    }
                                    else
                                    {
                                        v2755 = false;
                                    }

                                    bool v2756;
                                    if (v2755)
                                    {
                                        v2756 = ((((input.m_settings.m_routing.m_interrupts[v2720]) >> v2747) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v2756 = false;
                                    }

                                    bool v2757;
                                    if (v2756)
                                    {
                                        v2757 = loop_v2718[2];
                                    }
                                    else
                                    {
                                        v2757 = false;
                                    }

                                    bool v2759;
                                    if (v2757)
                                    {
                                        const bool v2758 = !((((input.m_settings.m_routing.m_muted) >> 2) & 1u) != 0);
                                        v2759 = v2758;
                                    }
                                    else
                                    {
                                        v2759 = false;
                                    }

                                    bool v2844;
                                    if (v2759)
                                    {
                                        v2844 = true;
                                    }
                                    else
                                    {
                                        const size_t v2760 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                                        const bool v2761 = (3 < v2719);
                                        bool v2762;
                                        if (v2761)
                                        {
                                            v2762 = true;
                                        }
                                        else
                                        {
                                            v2762 = false;
                                        }

                                        bool v2768;
                                        if (v2762)
                                        {
                                            const bool v2763 = (v2760 == v2720);
                                            bool v2764;
                                            if (v2763)
                                            {
                                                v2764 = true;
                                            }
                                            else
                                            {
                                                v2764 = false;
                                            }

                                            const bool v2765 = !v2764;
                                            bool v2767;
                                            if (v2765)
                                            {
                                                v2767 = true;
                                            }
                                            else
                                            {
                                                const bool v2766 = !input.m_settings.m_routing.m_unisonMaster[v2720].m_present;
                                                v2767 = v2766;
                                            }

                                            v2768 = v2767;
                                        }
                                        else
                                        {
                                            v2768 = false;
                                        }

                                        bool v2769;
                                        if (v2768)
                                        {
                                            v2769 = ((((input.m_settings.m_routing.m_interrupts[v2720]) >> v2760) & 1u) != 0);
                                        }
                                        else
                                        {
                                            v2769 = false;
                                        }

                                        bool v2770;
                                        if (v2769)
                                        {
                                            v2770 = loop_v2718[3];
                                        }
                                        else
                                        {
                                            v2770 = false;
                                        }

                                        bool v2772;
                                        if (v2770)
                                        {
                                            const bool v2771 = !((((input.m_settings.m_routing.m_muted) >> 3) & 1u) != 0);
                                            v2772 = v2771;
                                        }
                                        else
                                        {
                                            v2772 = false;
                                        }

                                        bool v2843;
                                        if (v2772)
                                        {
                                            v2843 = true;
                                        }
                                        else
                                        {
                                            const size_t v2773 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                                            const bool v2774 = (4 < v2719);
                                            bool v2775;
                                            if (v2774)
                                            {
                                                v2775 = true;
                                            }
                                            else
                                            {
                                                v2775 = false;
                                            }

                                            bool v2781;
                                            if (v2775)
                                            {
                                                const bool v2776 = (v2773 == v2720);
                                                bool v2777;
                                                if (v2776)
                                                {
                                                    v2777 = true;
                                                }
                                                else
                                                {
                                                    v2777 = false;
                                                }

                                                const bool v2778 = !v2777;
                                                bool v2780;
                                                if (v2778)
                                                {
                                                    v2780 = true;
                                                }
                                                else
                                                {
                                                    const bool v2779 = !input.m_settings.m_routing.m_unisonMaster[v2720].m_present;
                                                    v2780 = v2779;
                                                }

                                                v2781 = v2780;
                                            }
                                            else
                                            {
                                                v2781 = false;
                                            }

                                            bool v2782;
                                            if (v2781)
                                            {
                                                v2782 = ((((input.m_settings.m_routing.m_interrupts[v2720]) >> v2773) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v2782 = false;
                                            }

                                            bool v2783;
                                            if (v2782)
                                            {
                                                v2783 = loop_v2718[4];
                                            }
                                            else
                                            {
                                                v2783 = false;
                                            }

                                            bool v2785;
                                            if (v2783)
                                            {
                                                const bool v2784 = !((((input.m_settings.m_routing.m_muted) >> 4) & 1u) != 0);
                                                v2785 = v2784;
                                            }
                                            else
                                            {
                                                v2785 = false;
                                            }

                                            bool v2842;
                                            if (v2785)
                                            {
                                                v2842 = true;
                                            }
                                            else
                                            {
                                                const size_t v2786 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                                                const bool v2787 = (5 < v2719);
                                                bool v2788;
                                                if (v2787)
                                                {
                                                    v2788 = true;
                                                }
                                                else
                                                {
                                                    v2788 = false;
                                                }

                                                bool v2794;
                                                if (v2788)
                                                {
                                                    const bool v2789 = (v2786 == v2720);
                                                    bool v2790;
                                                    if (v2789)
                                                    {
                                                        v2790 = true;
                                                    }
                                                    else
                                                    {
                                                        v2790 = false;
                                                    }

                                                    const bool v2791 = !v2790;
                                                    bool v2793;
                                                    if (v2791)
                                                    {
                                                        v2793 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v2792 = !input.m_settings.m_routing.m_unisonMaster[v2720].m_present;
                                                        v2793 = v2792;
                                                    }

                                                    v2794 = v2793;
                                                }
                                                else
                                                {
                                                    v2794 = false;
                                                }

                                                bool v2795;
                                                if (v2794)
                                                {
                                                    v2795 = ((((input.m_settings.m_routing.m_interrupts[v2720]) >> v2786) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v2795 = false;
                                                }

                                                bool v2796;
                                                if (v2795)
                                                {
                                                    v2796 = loop_v2718[5];
                                                }
                                                else
                                                {
                                                    v2796 = false;
                                                }

                                                bool v2798;
                                                if (v2796)
                                                {
                                                    const bool v2797 = !((((input.m_settings.m_routing.m_muted) >> 5) & 1u) != 0);
                                                    v2798 = v2797;
                                                }
                                                else
                                                {
                                                    v2798 = false;
                                                }

                                                bool v2841;
                                                if (v2798)
                                                {
                                                    v2841 = true;
                                                }
                                                else
                                                {
                                                    const size_t v2799 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                                                    const bool v2800 = (6 < v2719);
                                                    bool v2801;
                                                    if (v2800)
                                                    {
                                                        v2801 = true;
                                                    }
                                                    else
                                                    {
                                                        v2801 = false;
                                                    }

                                                    bool v2807;
                                                    if (v2801)
                                                    {
                                                        const bool v2802 = (v2799 == v2720);
                                                        bool v2803;
                                                        if (v2802)
                                                        {
                                                            v2803 = true;
                                                        }
                                                        else
                                                        {
                                                            v2803 = false;
                                                        }

                                                        const bool v2804 = !v2803;
                                                        bool v2806;
                                                        if (v2804)
                                                        {
                                                            v2806 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v2805 = !input.m_settings.m_routing.m_unisonMaster[v2720].m_present;
                                                            v2806 = v2805;
                                                        }

                                                        v2807 = v2806;
                                                    }
                                                    else
                                                    {
                                                        v2807 = false;
                                                    }

                                                    bool v2808;
                                                    if (v2807)
                                                    {
                                                        v2808 = ((((input.m_settings.m_routing.m_interrupts[v2720]) >> v2799) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v2808 = false;
                                                    }

                                                    bool v2809;
                                                    if (v2808)
                                                    {
                                                        v2809 = loop_v2718[6];
                                                    }
                                                    else
                                                    {
                                                        v2809 = false;
                                                    }

                                                    bool v2811;
                                                    if (v2809)
                                                    {
                                                        const bool v2810 = !((((input.m_settings.m_routing.m_muted) >> 6) & 1u) != 0);
                                                        v2811 = v2810;
                                                    }
                                                    else
                                                    {
                                                        v2811 = false;
                                                    }

                                                    bool v2840;
                                                    if (v2811)
                                                    {
                                                        v2840 = true;
                                                    }
                                                    else
                                                    {
                                                        const size_t v2812 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                                                        const bool v2813 = (7 < v2719);
                                                        bool v2814;
                                                        if (v2813)
                                                        {
                                                            v2814 = true;
                                                        }
                                                        else
                                                        {
                                                            v2814 = false;
                                                        }

                                                        bool v2820;
                                                        if (v2814)
                                                        {
                                                            const bool v2815 = (v2812 == v2720);
                                                            bool v2816;
                                                            if (v2815)
                                                            {
                                                                v2816 = true;
                                                            }
                                                            else
                                                            {
                                                                v2816 = false;
                                                            }

                                                            const bool v2817 = !v2816;
                                                            bool v2819;
                                                            if (v2817)
                                                            {
                                                                v2819 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v2818 = !input.m_settings.m_routing.m_unisonMaster[v2720].m_present;
                                                                v2819 = v2818;
                                                            }

                                                            v2820 = v2819;
                                                        }
                                                        else
                                                        {
                                                            v2820 = false;
                                                        }

                                                        bool v2821;
                                                        if (v2820)
                                                        {
                                                            v2821 = ((((input.m_settings.m_routing.m_interrupts[v2720]) >> v2812) & 1u) != 0);
                                                        }
                                                        else
                                                        {
                                                            v2821 = false;
                                                        }

                                                        bool v2822;
                                                        if (v2821)
                                                        {
                                                            v2822 = loop_v2718[7];
                                                        }
                                                        else
                                                        {
                                                            v2822 = false;
                                                        }

                                                        bool v2824;
                                                        if (v2822)
                                                        {
                                                            const bool v2823 = !((((input.m_settings.m_routing.m_muted) >> 7) & 1u) != 0);
                                                            v2824 = v2823;
                                                        }
                                                        else
                                                        {
                                                            v2824 = false;
                                                        }

                                                        bool v2839;
                                                        if (v2824)
                                                        {
                                                            v2839 = true;
                                                        }
                                                        else
                                                        {
                                                            const size_t v2825 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                                                            const bool v2826 = (8 < v2719);
                                                            bool v2827;
                                                            if (v2826)
                                                            {
                                                                v2827 = true;
                                                            }
                                                            else
                                                            {
                                                                v2827 = false;
                                                            }

                                                            bool v2833;
                                                            if (v2827)
                                                            {
                                                                const bool v2828 = (v2825 == v2720);
                                                                bool v2829;
                                                                if (v2828)
                                                                {
                                                                    v2829 = true;
                                                                }
                                                                else
                                                                {
                                                                    v2829 = false;
                                                                }

                                                                const bool v2830 = !v2829;
                                                                bool v2832;
                                                                if (v2830)
                                                                {
                                                                    v2832 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v2831 = !input.m_settings.m_routing.m_unisonMaster[v2720].m_present;
                                                                    v2832 = v2831;
                                                                }

                                                                v2833 = v2832;
                                                            }
                                                            else
                                                            {
                                                                v2833 = false;
                                                            }

                                                            bool v2834;
                                                            if (v2833)
                                                            {
                                                                v2834 = ((((input.m_settings.m_routing.m_interrupts[v2720]) >> v2825) & 1u) != 0);
                                                            }
                                                            else
                                                            {
                                                                v2834 = false;
                                                            }

                                                            bool v2835;
                                                            if (v2834)
                                                            {
                                                                v2835 = loop_v2718[8];
                                                            }
                                                            else
                                                            {
                                                                v2835 = false;
                                                            }

                                                            bool v2837;
                                                            if (v2835)
                                                            {
                                                                const bool v2836 = !((((input.m_settings.m_routing.m_muted) >> 8) & 1u) != 0);
                                                                v2837 = v2836;
                                                            }
                                                            else
                                                            {
                                                                v2837 = false;
                                                            }

                                                            bool v2838;
                                                            if (v2837)
                                                            {
                                                                v2838 = true;
                                                            }
                                                            else
                                                            {
                                                                v2838 = false;
                                                            }

                                                            v2839 = v2838;
                                                        }

                                                        v2840 = v2839;
                                                    }

                                                    v2841 = v2840;
                                                }

                                                v2842 = v2841;
                                            }

                                            v2843 = v2842;
                                        }

                                        v2844 = v2843;
                                    }

                                    v2845 = v2844;
                                }

                                v2846 = v2845;
                            }

                            const size_t v2847 = (static_cast<size_t>(v2719) / static_cast<size_t>(3));
                            const size_t v2848 = (static_cast<size_t>(v2719) / static_cast<size_t>(3));
                            bool v2851;
                            size_t v2852;
                            if (input.m_settings.m_routing.m_unisonMaster[v2848].m_present)
                            {
                                const size_t v2849 = (static_cast<size_t>(3) * static_cast<size_t>(v2848));
                                const size_t v2850 = (static_cast<size_t>(v2849) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2848].m_value));
                                v2851 = true;
                                v2852 = v2850;
                            }
                            else
                            {
                                v2851 = false;
                                v2852 = size_t{};
                            }

                            size_t v2853;
                            if (v2851)
                            {
                                v2853 = v2852;
                            }
                            else
                            {
                                v2853 = v2719;
                            }

                            bool v2854;
                            if (((((input.m_settings.m_routing.m_onPitchChange) >> v2847) & 1u) != 0))
                            {
                                v2854 = std::get<0>(v2621[v2853]);
                            }
                            else
                            {
                                v2854 = false;
                            }

                            bool v2856;
                            if (v2854)
                            {
                                v2856 = true;
                            }
                            else
                            {
                                bool v2855;
                                if (((((input.m_settings.m_routing.m_onSubTrigger) >> v2847) & 1u) != 0))
                                {
                                    v2855 = std::get<1>(v2621[v2853]);
                                }
                                else
                                {
                                    v2855 = false;
                                }

                                v2856 = v2855;
                            }

                            bool v2858;
                            if (v2856)
                            {
                                const bool v2857 = !v2846;
                                v2858 = v2857;
                            }
                            else
                            {
                                v2858 = false;
                            }

                            loop_v2718[v2719] = v2858;
                        }

                        unsigned short v2859{};
                        for (std::size_t v2860 = 0; v2860 < 9; ++v2860)
                        {
                            v2859 |= static_cast<unsigned short>(static_cast<unsigned long long>(loop_v2718[v2860]) << v2860);
                        }

                        const size_t v2861 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                        bool v2864;
                        size_t v2865;
                        if (input.m_settings.m_routing.m_unisonMaster[v2861].m_present)
                        {
                            const size_t v2862 = (static_cast<size_t>(3) * static_cast<size_t>(v2861));
                            const size_t v2863 = (static_cast<size_t>(v2862) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2861].m_value));
                            v2864 = true;
                            v2865 = v2863;
                        }
                        else
                        {
                            v2864 = false;
                            v2865 = size_t{};
                        }

                        size_t v2866;
                        if (v2864)
                        {
                            v2866 = v2865;
                        }
                        else
                        {
                            v2866 = 0;
                        }

                        const size_t v2867 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                        bool v2870;
                        size_t v2871;
                        if (input.m_settings.m_routing.m_unisonMaster[v2867].m_present)
                        {
                            const size_t v2868 = (static_cast<size_t>(3) * static_cast<size_t>(v2867));
                            const size_t v2869 = (static_cast<size_t>(v2868) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2867].m_value));
                            v2870 = true;
                            v2871 = v2869;
                        }
                        else
                        {
                            v2870 = false;
                            v2871 = size_t{};
                        }

                        size_t v2872;
                        if (v2870)
                        {
                            v2872 = v2871;
                        }
                        else
                        {
                            v2872 = 1;
                        }

                        const size_t v2873 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                        bool v2876;
                        size_t v2877;
                        if (input.m_settings.m_routing.m_unisonMaster[v2873].m_present)
                        {
                            const size_t v2874 = (static_cast<size_t>(3) * static_cast<size_t>(v2873));
                            const size_t v2875 = (static_cast<size_t>(v2874) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2873].m_value));
                            v2876 = true;
                            v2877 = v2875;
                        }
                        else
                        {
                            v2876 = false;
                            v2877 = size_t{};
                        }

                        size_t v2878;
                        if (v2876)
                        {
                            v2878 = v2877;
                        }
                        else
                        {
                            v2878 = 2;
                        }

                        const size_t v2879 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                        bool v2882;
                        size_t v2883;
                        if (input.m_settings.m_routing.m_unisonMaster[v2879].m_present)
                        {
                            const size_t v2880 = (static_cast<size_t>(3) * static_cast<size_t>(v2879));
                            const size_t v2881 = (static_cast<size_t>(v2880) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2879].m_value));
                            v2882 = true;
                            v2883 = v2881;
                        }
                        else
                        {
                            v2882 = false;
                            v2883 = size_t{};
                        }

                        size_t v2884;
                        if (v2882)
                        {
                            v2884 = v2883;
                        }
                        else
                        {
                            v2884 = 3;
                        }

                        const size_t v2885 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                        bool v2888;
                        size_t v2889;
                        if (input.m_settings.m_routing.m_unisonMaster[v2885].m_present)
                        {
                            const size_t v2886 = (static_cast<size_t>(3) * static_cast<size_t>(v2885));
                            const size_t v2887 = (static_cast<size_t>(v2886) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2885].m_value));
                            v2888 = true;
                            v2889 = v2887;
                        }
                        else
                        {
                            v2888 = false;
                            v2889 = size_t{};
                        }

                        size_t v2890;
                        if (v2888)
                        {
                            v2890 = v2889;
                        }
                        else
                        {
                            v2890 = 4;
                        }

                        const size_t v2891 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                        bool v2894;
                        size_t v2895;
                        if (input.m_settings.m_routing.m_unisonMaster[v2891].m_present)
                        {
                            const size_t v2892 = (static_cast<size_t>(3) * static_cast<size_t>(v2891));
                            const size_t v2893 = (static_cast<size_t>(v2892) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2891].m_value));
                            v2894 = true;
                            v2895 = v2893;
                        }
                        else
                        {
                            v2894 = false;
                            v2895 = size_t{};
                        }

                        size_t v2896;
                        if (v2894)
                        {
                            v2896 = v2895;
                        }
                        else
                        {
                            v2896 = 5;
                        }

                        const size_t v2897 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                        bool v2900;
                        size_t v2901;
                        if (input.m_settings.m_routing.m_unisonMaster[v2897].m_present)
                        {
                            const size_t v2898 = (static_cast<size_t>(3) * static_cast<size_t>(v2897));
                            const size_t v2899 = (static_cast<size_t>(v2898) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2897].m_value));
                            v2900 = true;
                            v2901 = v2899;
                        }
                        else
                        {
                            v2900 = false;
                            v2901 = size_t{};
                        }

                        size_t v2902;
                        if (v2900)
                        {
                            v2902 = v2901;
                        }
                        else
                        {
                            v2902 = 6;
                        }

                        const size_t v2903 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                        bool v2906;
                        size_t v2907;
                        if (input.m_settings.m_routing.m_unisonMaster[v2903].m_present)
                        {
                            const size_t v2904 = (static_cast<size_t>(3) * static_cast<size_t>(v2903));
                            const size_t v2905 = (static_cast<size_t>(v2904) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2903].m_value));
                            v2906 = true;
                            v2907 = v2905;
                        }
                        else
                        {
                            v2906 = false;
                            v2907 = size_t{};
                        }

                        size_t v2908;
                        if (v2906)
                        {
                            v2908 = v2907;
                        }
                        else
                        {
                            v2908 = 7;
                        }

                        const size_t v2909 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                        bool v2912;
                        size_t v2913;
                        if (input.m_settings.m_routing.m_unisonMaster[v2909].m_present)
                        {
                            const size_t v2910 = (static_cast<size_t>(3) * static_cast<size_t>(v2909));
                            const size_t v2911 = (static_cast<size_t>(v2910) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v2909].m_value));
                            v2912 = true;
                            v2913 = v2911;
                        }
                        else
                        {
                            v2912 = false;
                            v2913 = size_t{};
                        }

                        size_t v2914;
                        if (v2912)
                        {
                            v2914 = v2913;
                        }
                        else
                        {
                            v2914 = 8;
                        }

                        std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>>, 9> v2915;
                        for (std::size_t v2916 = 0; v2916 < 9; ++v2916)
                        {
                            bool v2917;
                            if (((((v2859) >> v2916) & 1u) != 0))
                            {
                                v2917 = true;
                            }
                            else
                            {
                                v2917 = false;
                            }

                            bool v2919;
                            if (v2917)
                            {
                                const bool v2918 = !((((input.m_settings.m_routing.m_muted) >> v2916) & 1u) != 0);
                                v2919 = v2918;
                            }
                            else
                            {
                                v2919 = false;
                            }

                            bool v2921;
                            if (v2919)
                            {
                                const size_t v2920 = (static_cast<size_t>(v2916) / static_cast<size_t>(3));
                                v2921 = std::get<0>(v1894[v2920]);
                            }
                            else
                            {
                                v2921 = false;
                            }

                            const bool v2922 = (v2921 == true);
                            bool v2924;
                            std::uint8_t v2925;
                            std::uint8_t v2926;
                            std::uint8_t v2927;
                            std::uint8_t v2928;
                            std::uint8_t v2929;
                            std::uint8_t v2930;
                            size_t v2931;
                            size_t v2932;
                            std::int64_t v2933;
                            double v2934;
                            std::int64_t v2935;
                            if (v2922)
                            {
                                std::array<size_t, 9> v2923;
                                v2923[0] = v2866;
                                v2923[1] = v2872;
                                v2923[2] = v2878;
                                v2923[3] = v2884;
                                v2923[4] = v2890;
                                v2923[5] = v2896;
                                v2923[6] = v2902;
                                v2923[7] = v2908;
                                v2923[8] = v2914;
                                v2924 = true;
                                v2925 = std::get<0>(std::get<0>(std::get<2>(v2350[v2923[v2916]])))[0];
                                v2926 = std::get<0>(std::get<0>(std::get<2>(v2350[v2923[v2916]])))[1];
                                v2927 = std::get<0>(std::get<0>(std::get<2>(v2350[v2923[v2916]])))[2];
                                v2928 = std::get<1>(std::get<0>(std::get<2>(v2350[v2923[v2916]])))[0];
                                v2929 = std::get<1>(std::get<0>(std::get<2>(v2350[v2923[v2916]])))[1];
                                v2930 = std::get<1>(std::get<0>(std::get<2>(v2350[v2923[v2916]])))[2];
                                v2931 = std::get<0>(std::get<0>(std::get<1>(std::get<2>(v2350[v2923[v2916]]))));
                                v2932 = std::get<1>(std::get<0>(std::get<1>(std::get<2>(v2350[v2923[v2916]]))));
                                v2933 = std::get<1>(std::get<1>(std::get<2>(v2350[v2923[v2916]])));
                                v2934 = std::get<2>(std::get<1>(std::get<2>(v2350[v2923[v2916]])));
                                v2935 = input.m_settings.m_octaveOffset[v2916];
                            }
                            else
                            {
                                v2924 = false;
                                v2925 = std::uint8_t{};
                                v2926 = std::uint8_t{};
                                v2927 = std::uint8_t{};
                                v2928 = std::uint8_t{};
                                v2929 = std::uint8_t{};
                                v2930 = std::uint8_t{};
                                v2931 = size_t{};
                                v2932 = size_t{};
                                v2933 = std::int64_t{};
                                v2934 = double{};
                                v2935 = std::int64_t{};
                            }

                            std::get<0>(v2915[v2916]) = v2924;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v2915[v2916]))))[0] = v2925;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v2915[v2916]))))[1] = v2926;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v2915[v2916]))))[2] = v2927;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v2915[v2916]))))[0] = v2928;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v2915[v2916]))))[1] = v2929;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v2915[v2916]))))[2] = v2930;
                            std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v2915[v2916]))))) = v2931;
                            std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v2915[v2916]))))) = v2932;
                            std::get<1>(std::get<1>(std::get<0>(std::get<1>(v2915[v2916])))) = v2933;
                            std::get<2>(std::get<1>(std::get<0>(std::get<1>(v2915[v2916])))) = v2934;
                            std::get<1>(std::get<1>(v2915[v2916])) = v2935;
                        }

                        std::array<bool, 9> v2936;
                        for (std::size_t v2937 = 0; v2937 < 9; ++v2937)
                        {
                            bool v2938;
                            if (((((v2859) >> v2937) & 1u) != 0))
                            {
                                v2938 = true;
                            }
                            else
                            {
                                v2938 = false;
                            }

                            v2936[v2937] = v2938;
                        }

                        v3746 = v2915;
                        v3747 = v2936;
                        v3748 = v1929;
                    }
                    else
                    {
                        std::array<std::tuple<bool, std::int64_t>, 6> v2939;
                        for (std::size_t v2940 = 0; v2940 < 6; ++v2940)
                        {
                            const size_t v2941 = (static_cast<size_t>(v2940) % static_cast<size_t>(3));
                            bool v2952;
                            std::int64_t v2953;
                            if (std::get<0>(v1894[v2941]))
                            {
                                const bool v2942 = (v2940 < 3);
                                bool v2950;
                                std::int64_t v2951;
                                if (v2942)
                                {
                                    v2950 = true;
                                    v2951 = std::get<0>(std::get<1>(v1894[v2941]));
                                }
                                else
                                {
                                    const bool v2943 = (std::get<1>(std::get<1>(v1894[v2941])) == 1u);
                                    bool v2944;
                                    if (v2943)
                                    {
                                        v2944 = true;
                                    }
                                    else
                                    {
                                        v2944 = false;
                                    }

                                    const bool v2945 = (v2944 == true);
                                    bool v2948;
                                    std::int64_t v2949;
                                    if (v2945)
                                    {
                                        const std::int64_t v2946 = static_cast<std::int64_t>(v1862[v2941]);
                                        const std::int64_t v2947 = (static_cast<std::int64_t>(std::get<0>(std::get<1>(v1894[v2941]))) - static_cast<std::int64_t>(v2946));
                                        v2948 = true;
                                        v2949 = v2947;
                                    }
                                    else
                                    {
                                        v2948 = false;
                                        v2949 = std::int64_t{};
                                    }

                                    v2950 = v2948;
                                    v2951 = v2949;
                                }

                                v2952 = v2950;
                                v2953 = v2951;
                            }
                            else
                            {
                                v2952 = false;
                                v2953 = std::int64_t{};
                            }

                            std::get<0>(v2939[v2940]) = v2952;
                            std::get<1>(v2939[v2940]) = v2953;
                        }

                        std::array<std::tuple<bool, std::int64_t>, 12> v2954;
                        for (std::size_t v2955 = 0; v2955 < 12; ++v2955)
                        {
                            const size_t v2956 = (static_cast<size_t>(v2955) / static_cast<size_t>(2));
                            bool v2964;
                            std::int64_t v2965;
                            if (std::get<0>(v2939[v2956]))
                            {
                                const size_t v2957 = (static_cast<size_t>(v2955) % static_cast<size_t>(2));
                                const bool v2958 = (v2957 == 0);
                                bool v2959;
                                if (v2958)
                                {
                                    v2959 = true;
                                }
                                else
                                {
                                    v2959 = false;
                                }

                                const bool v2960 = (v2959 == true);
                                std::int64_t v2963;
                                if (v2960)
                                {
                                    const std::int64_t v2961 = static_cast<std::int64_t>(1);
                                    const std::int64_t v2962 = (static_cast<std::int64_t>(std::get<1>(v2939[v2956])) - static_cast<std::int64_t>(v2961));
                                    v2963 = v2962;
                                }
                                else
                                {
                                    v2963 = std::get<1>(v2939[v2956]);
                                }

                                v2964 = true;
                                v2965 = v2963;
                            }
                            else
                            {
                                v2964 = false;
                                v2965 = std::int64_t{};
                            }

                            std::get<0>(v2954[v2955]) = v2964;
                            std::get<1>(v2954[v2955]) = v2965;
                        }

                        std::array<size_t, 12> v2966;
                        for (std::size_t v2967 = 0; v2967 < 12; ++v2967)
                        {
                            size_t v2978;
                            if (std::get<0>(v2954[v2967]))
                            {
                                [[maybe_unused]] size_t loop_v2968;
                                loop_v2968 = v2967;
                                for (std::size_t v2969 = 0; v2969 < 12; ++v2969)
                                {
                                    const bool v2970 = (v2969 < loop_v2968);
                                    bool v2971;
                                    if (v2970)
                                    {
                                        v2971 = true;
                                    }
                                    else
                                    {
                                        v2971 = false;
                                    }

                                    bool v2975;
                                    if (v2971)
                                    {
                                        bool v2974;
                                        if (std::get<0>(v2954[v2969]))
                                        {
                                            const bool v2972 = (std::get<1>(v2954[v2969]) == std::get<1>(v2954[v2967]));
                                            bool v2973;
                                            if (v2972)
                                            {
                                                v2973 = true;
                                            }
                                            else
                                            {
                                                v2973 = false;
                                            }

                                            v2974 = v2973;
                                        }
                                        else
                                        {
                                            v2974 = false;
                                        }

                                        v2975 = v2974;
                                    }
                                    else
                                    {
                                        v2975 = false;
                                    }

                                    const bool v2976 = (v2975 == true);
                                    size_t v2977;
                                    if (v2976)
                                    {
                                        v2977 = v2969;
                                    }
                                    else
                                    {
                                        v2977 = loop_v2968;
                                    }

                                    loop_v2968 = v2977;
                                }

                                v2978 = loop_v2968;
                            }
                            else
                            {
                                v2978 = v2967;
                            }

                            v2966[v2967] = v2978;
                        }

                        std::array<std::tuple<bool, std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9>>, 12> v2979;
                        for (std::size_t v2980 = 0; v2980 < 12; ++v2980)
                        {
                            const bool v2981 = (v2966[v2980] == v2980);
                            bool v2982;
                            if (v2981)
                            {
                                v2982 = true;
                            }
                            else
                            {
                                v2982 = false;
                            }

                            const bool v2983 = (v2982 == true);
                            bool v3327;
                            std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v3328;
                            if (v2983)
                            {
                                bool v3325;
                                std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v3326;
                                if (std::get<0>(v2954[v2980]))
                                {
                                    [[maybe_unused]] unsigned char loop_v2984;
                                    loop_v2984 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v2985 = 0; v2985 < 6; ++v2985)
                                    {
                                        const std::int64_t v2986 = static_cast<std::int64_t>(input.m_change.m_time.m_period[v2985]);
                                        const std::int64_t v2987 = CodegenInteger::FloorDiv(std::get<1>(v2954[v2980]), v2986);
                                        bool v2988;
                                        size_t v2989;
                                        if (input.m_change.m_time.m_rhythm[v2985].m_reset.m_present)
                                        {
                                            v2988 = true;
                                            v2989 = input.m_change.m_time.m_period[input.m_change.m_time.m_rhythm[v2985].m_reset.m_value];
                                        }
                                        else
                                        {
                                            v2988 = false;
                                            v2989 = size_t{};
                                        }

                                        size_t v2996;
                                        if (v2988)
                                        {
                                            const size_t v2990 = (static_cast<size_t>(v2989) % static_cast<size_t>(input.m_change.m_time.m_period[v2985]));
                                            const bool v2991 = (v2990 == 0);
                                            bool v2992;
                                            if (v2991)
                                            {
                                                v2992 = true;
                                            }
                                            else
                                            {
                                                v2992 = false;
                                            }

                                            const bool v2993 = (v2992 == true);
                                            size_t v2995;
                                            if (v2993)
                                            {
                                                const size_t v2994 = (static_cast<size_t>(v2989) / static_cast<size_t>(input.m_change.m_time.m_period[v2985]));
                                                v2995 = v2994;
                                            }
                                            else
                                            {
                                                v2995 = 0;
                                            }

                                            v2996 = v2995;
                                        }
                                        else
                                        {
                                            v2996 = 0;
                                        }

                                        const bool v2997 = (0 < v2996);
                                        std::int64_t v3000;
                                        if (v2997)
                                        {
                                            const std::int64_t v2998 = static_cast<std::int64_t>(v2996);
                                            const std::int64_t v2999 = CodegenInteger::FloorMod(v2987, v2998);
                                            v3000 = v2999;
                                        }
                                        else
                                        {
                                            v3000 = v2987;
                                        }

                                        const std::int64_t v3001 = static_cast<std::int64_t>(input.m_change.m_time.m_rhythm[v2985].m_gates.m_size);
                                        const std::int64_t v3002 = CodegenInteger::FloorMod(v3000, v3001);
                                        const size_t v3003 = static_cast<size_t>(v3002);
                                        const bool v3004 = (((((input.m_change.m_time.m_rhythm[v2985].m_gates.m_gate) >> v3003) & 1u) != 0) == true);
                                        unsigned char v3007;
                                        if (v3004)
                                        {
                                            const unsigned char v3005 = static_cast<unsigned char>((v2985 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v2985 : 0ULL) & 63ULL);
                                            const unsigned char v3006 = (loop_v2984 | v3005);
                                            v3007 = v3006;
                                        }
                                        else
                                        {
                                            v3007 = loop_v2984;
                                        }

                                        loop_v2984 = v3007;
                                    }

                                    std::array<std::tuple<size_t, size_t>, 3> v3008;
                                    for (std::size_t v3009 = 0; v3009 < 3; ++v3009)
                                    {
                                        bool v3010;
                                        size_t v3011;
                                        if (input.m_settings.m_arp.m_clock[v3009].m_present)
                                        {
                                            v3010 = true;
                                            v3011 = input.m_settings.m_arp.m_clock[v3009].m_value;
                                        }
                                        else
                                        {
                                            v3010 = false;
                                            v3011 = size_t{};
                                        }

                                        size_t v3012;
                                        if (v3010)
                                        {
                                            v3012 = v3011;
                                        }
                                        else
                                        {
                                            v3012 = 6;
                                        }

                                        bool v3013;
                                        size_t v3014;
                                        if (input.m_settings.m_arp.m_reset[v3009].m_present)
                                        {
                                            v3013 = true;
                                            v3014 = input.m_settings.m_arp.m_reset[v3009].m_value;
                                        }
                                        else
                                        {
                                            v3013 = false;
                                            v3014 = size_t{};
                                        }

                                        size_t v3015;
                                        if (v3013)
                                        {
                                            v3015 = v3014;
                                        }
                                        else
                                        {
                                            v3015 = 6;
                                        }

                                        std::get<0>(v3008[v3009]) = v3012;
                                        std::get<1>(v3008[v3009]) = v3015;
                                    }

                                    std::array<size_t, 3> v3016;
                                    for (std::size_t v3017 = 0; v3017 < 3; ++v3017)
                                    {
                                        [[maybe_unused]] size_t loop_v3018;
                                        loop_v3018 = v3017;
                                        for (std::size_t v3019 = 0; v3019 < 3; ++v3019)
                                        {
                                            const bool v3020 = (v3019 < loop_v3018);
                                            bool v3021;
                                            if (v3020)
                                            {
                                                v3021 = true;
                                            }
                                            else
                                            {
                                                v3021 = false;
                                            }

                                            bool v3024;
                                            if (v3021)
                                            {
                                                const bool v3022 = (std::get<0>(v3008[v3019]) == std::get<0>(v3008[v3017]));
                                                bool v3023;
                                                if (v3022)
                                                {
                                                    v3023 = true;
                                                }
                                                else
                                                {
                                                    v3023 = false;
                                                }

                                                v3024 = v3023;
                                            }
                                            else
                                            {
                                                v3024 = false;
                                            }

                                            bool v3027;
                                            if (v3024)
                                            {
                                                const bool v3025 = (std::get<1>(v3008[v3019]) == std::get<1>(v3008[v3017]));
                                                bool v3026;
                                                if (v3025)
                                                {
                                                    v3026 = true;
                                                }
                                                else
                                                {
                                                    v3026 = false;
                                                }

                                                v3027 = v3026;
                                            }
                                            else
                                            {
                                                v3027 = false;
                                            }

                                            const bool v3028 = (v3027 == true);
                                            size_t v3029;
                                            if (v3028)
                                            {
                                                v3029 = v3019;
                                            }
                                            else
                                            {
                                                v3029 = loop_v3018;
                                            }

                                            loop_v3018 = v3029;
                                        }

                                        v3016[v3017] = loop_v3018;
                                    }

                                    std::array<std::tuple<size_t, std::int64_t>, 3> v3030;
                                    for (std::size_t v3031 = 0; v3031 < 3; ++v3031)
                                    {
                                        const bool v3032 = (v3016[v3031] == v3031);
                                        bool v3033;
                                        if (v3032)
                                        {
                                            v3033 = true;
                                        }
                                        else
                                        {
                                            v3033 = false;
                                        }

                                        const bool v3034 = (v3033 == true);
                                        size_t v3052;
                                        std::int64_t v3053;
                                        if (v3034)
                                        {
                                            size_t v3050;
                                            std::int64_t v3051;
                                            if (input.m_settings.m_arp.m_clock[v3031].m_present)
                                            {
                                                const std::int64_t v3035 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v3031].m_value]);
                                                const std::int64_t v3036 = CodegenInteger::FloorDiv(std::get<1>(v2954[v2980]), v3035);
                                                bool v3037;
                                                size_t v3038;
                                                if (input.m_settings.m_arp.m_reset[v3031].m_present)
                                                {
                                                    v3037 = true;
                                                    v3038 = input.m_change.m_time.m_period[input.m_settings.m_arp.m_reset[v3031].m_value];
                                                }
                                                else
                                                {
                                                    v3037 = false;
                                                    v3038 = size_t{};
                                                }

                                                size_t v3045;
                                                if (v3037)
                                                {
                                                    const size_t v3039 = (static_cast<size_t>(v3038) % static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v3031].m_value]));
                                                    const bool v3040 = (v3039 == 0);
                                                    bool v3041;
                                                    if (v3040)
                                                    {
                                                        v3041 = true;
                                                    }
                                                    else
                                                    {
                                                        v3041 = false;
                                                    }

                                                    const bool v3042 = (v3041 == true);
                                                    size_t v3044;
                                                    if (v3042)
                                                    {
                                                        const size_t v3043 = (static_cast<size_t>(v3038) / static_cast<size_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v3031].m_value]));
                                                        v3044 = v3043;
                                                    }
                                                    else
                                                    {
                                                        v3044 = 0;
                                                    }

                                                    v3045 = v3044;
                                                }
                                                else
                                                {
                                                    v3045 = 0;
                                                }

                                                const bool v3046 = (0 < v3045);
                                                std::int64_t v3049;
                                                if (v3046)
                                                {
                                                    const std::int64_t v3047 = static_cast<std::int64_t>(v3045);
                                                    const std::int64_t v3048 = CodegenInteger::FloorMod(v3036, v3047);
                                                    v3049 = v3048;
                                                }
                                                else
                                                {
                                                    v3049 = v3036;
                                                }

                                                v3050 = v3045;
                                                v3051 = v3049;
                                            }
                                            else
                                            {
                                                v3050 = 0;
                                                v3051 = static_cast<std::int64_t>(0LL);
                                            }

                                            v3052 = v3050;
                                            v3053 = v3051;
                                        }
                                        else
                                        {
                                            v3052 = 0;
                                            v3053 = static_cast<std::int64_t>(0LL);
                                        }

                                        std::get<0>(v3030[v3031]) = v3052;
                                        std::get<1>(v3030[v3031]) = v3053;
                                    }

                                    std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v3054;
                                    for (std::size_t v3055 = 0; v3055 < 9; ++v3055)
                                    {
                                        const size_t v3056 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                        const bool v3057 = !input.m_settings.m_arp.m_clock[v3056].m_present;
                                        const bool v3058 = (v3057 == true);
                                        double v3322;
                                        if (v3058)
                                        {
                                            const bool v3059 = (input.m_settings.m_arp.m_settings[v3055].m_cycle == true);
                                            double v3141;
                                            if (v3059)
                                            {
                                                [[maybe_unused]] unsigned char loop_v3060;
                                                loop_v3060 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3061 = 0; v3061 < 8; ++v3061)
                                                {
                                                    const bool v3062 = (((((input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_gate) >> v3061) & 1u) != 0) == true);
                                                    unsigned char v3066;
                                                    if (v3062)
                                                    {
                                                        const size_t v3063 = static_cast<size_t>(loop_v3060);
                                                        const size_t v3064 = (static_cast<size_t>(v3063) + static_cast<size_t>(1));
                                                        const unsigned char v3065 = static_cast<unsigned char>((static_cast<unsigned long long>(v3064)) & 127ULL);
                                                        v3066 = v3065;
                                                    }
                                                    else
                                                    {
                                                        v3066 = loop_v3060;
                                                    }

                                                    loop_v3060 = v3066;
                                                }

                                                const size_t v3067 = static_cast<size_t>(loop_v3060);
                                                const bool v3068 = (input.m_settings.m_arp.m_settings[v3055].m_retro == true);
                                                std::int64_t v3071;
                                                if (v3068)
                                                {
                                                    const std::int64_t v3069 = static_cast<std::int64_t>(v3067);
                                                    const std::int64_t v3070 = (static_cast<std::int64_t>(v3069) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                                    v3071 = v3070;
                                                }
                                                else
                                                {
                                                    v3071 = static_cast<std::int64_t>(0LL);
                                                }

                                                const double v3072 = static_cast<double>(v3071);
                                                const double v3073 = (v3072 * input.m_settings.m_arp.m_settings[v3055].m_interval);
                                                const double v3074 = (input.m_settings.m_arp.m_settings[v3055].m_offset + v3073);
                                                const double v3075 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                                const double v3076 = (v3075 * input.m_settings.m_arp.m_settings[v3055].m_pageInterval);
                                                const double v3077 = (v3074 + v3076);
                                                [[maybe_unused]] unsigned char loop_v3078;
                                                loop_v3078 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3079 = 0; v3079 < 8; ++v3079)
                                                {
                                                    const bool v3080 = (((((input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_gate) >> v3079) & 1u) != 0) == true);
                                                    unsigned char v3084;
                                                    if (v3080)
                                                    {
                                                        const size_t v3081 = static_cast<size_t>(loop_v3078);
                                                        const size_t v3082 = (static_cast<size_t>(v3081) + static_cast<size_t>(1));
                                                        const unsigned char v3083 = static_cast<unsigned char>((static_cast<unsigned long long>(v3082)) & 127ULL);
                                                        v3084 = v3083;
                                                    }
                                                    else
                                                    {
                                                        v3084 = loop_v3078;
                                                    }

                                                    loop_v3078 = v3084;
                                                }

                                                const size_t v3085 = static_cast<size_t>(loop_v3078);
                                                const bool v3086 = (input.m_settings.m_arp.m_settings[v3055].m_retro == true);
                                                std::int64_t v3089;
                                                if (v3086)
                                                {
                                                    const std::int64_t v3087 = static_cast<std::int64_t>(v3085);
                                                    const std::int64_t v3088 = (static_cast<std::int64_t>(v3087) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                                    v3089 = v3088;
                                                }
                                                else
                                                {
                                                    v3089 = static_cast<std::int64_t>(0LL);
                                                }

                                                const double v3090 = static_cast<double>(v3089);
                                                const double v3091 = (v3090 * input.m_settings.m_arp.m_settings[v3055].m_interval);
                                                const double v3092 = (input.m_settings.m_arp.m_settings[v3055].m_offset + v3091);
                                                const double v3093 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                                const double v3094 = (v3093 * input.m_settings.m_arp.m_settings[v3055].m_pageInterval);
                                                const double v3095 = (v3092 + v3094);
                                                const double v3096 = (v3095 / 0x10000000000000p-51);
                                                const double v3097 = std::floor(v3096);
                                                const double v3098 = (0x10000000000000p-51 * v3097);
                                                const double v3099 = (v3077 - v3098);
                                                const bool v3100 = (1.0 < v3099);
                                                double v3102;
                                                if (v3100)
                                                {
                                                    const double v3101 = (0x10000000000000p-51 - v3099);
                                                    v3102 = v3101;
                                                }
                                                else
                                                {
                                                    v3102 = v3099;
                                                }

                                                v3141 = v3102;
                                            }
                                            else
                                            {
                                                [[maybe_unused]] unsigned char loop_v3103;
                                                loop_v3103 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3104 = 0; v3104 < 8; ++v3104)
                                                {
                                                    const bool v3105 = (((((input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_gate) >> v3104) & 1u) != 0) == true);
                                                    unsigned char v3109;
                                                    if (v3105)
                                                    {
                                                        const size_t v3106 = static_cast<size_t>(loop_v3103);
                                                        const size_t v3107 = (static_cast<size_t>(v3106) + static_cast<size_t>(1));
                                                        const unsigned char v3108 = static_cast<unsigned char>((static_cast<unsigned long long>(v3107)) & 127ULL);
                                                        v3109 = v3108;
                                                    }
                                                    else
                                                    {
                                                        v3109 = loop_v3103;
                                                    }

                                                    loop_v3103 = v3109;
                                                }

                                                const size_t v3110 = static_cast<size_t>(loop_v3103);
                                                const bool v3111 = (input.m_settings.m_arp.m_settings[v3055].m_retro == true);
                                                std::int64_t v3114;
                                                if (v3111)
                                                {
                                                    const std::int64_t v3112 = static_cast<std::int64_t>(v3110);
                                                    const std::int64_t v3113 = (static_cast<std::int64_t>(v3112) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                                    v3114 = v3113;
                                                }
                                                else
                                                {
                                                    v3114 = static_cast<std::int64_t>(0LL);
                                                }

                                                const double v3115 = static_cast<double>(v3114);
                                                const double v3116 = (v3115 * input.m_settings.m_arp.m_settings[v3055].m_interval);
                                                const double v3117 = (input.m_settings.m_arp.m_settings[v3055].m_offset + v3116);
                                                const double v3118 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                                const double v3119 = (v3118 * input.m_settings.m_arp.m_settings[v3055].m_pageInterval);
                                                const double v3120 = (v3117 + v3119);
                                                [[maybe_unused]] unsigned char loop_v3121;
                                                loop_v3121 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3122 = 0; v3122 < 8; ++v3122)
                                                {
                                                    const bool v3123 = (((((input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_gate) >> v3122) & 1u) != 0) == true);
                                                    unsigned char v3127;
                                                    if (v3123)
                                                    {
                                                        const size_t v3124 = static_cast<size_t>(loop_v3121);
                                                        const size_t v3125 = (static_cast<size_t>(v3124) + static_cast<size_t>(1));
                                                        const unsigned char v3126 = static_cast<unsigned char>((static_cast<unsigned long long>(v3125)) & 127ULL);
                                                        v3127 = v3126;
                                                    }
                                                    else
                                                    {
                                                        v3127 = loop_v3121;
                                                    }

                                                    loop_v3121 = v3127;
                                                }

                                                const size_t v3128 = static_cast<size_t>(loop_v3121);
                                                const bool v3129 = (input.m_settings.m_arp.m_settings[v3055].m_retro == true);
                                                std::int64_t v3132;
                                                if (v3129)
                                                {
                                                    const std::int64_t v3130 = static_cast<std::int64_t>(v3128);
                                                    const std::int64_t v3131 = (static_cast<std::int64_t>(v3130) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                                    v3132 = v3131;
                                                }
                                                else
                                                {
                                                    v3132 = static_cast<std::int64_t>(0LL);
                                                }

                                                const double v3133 = static_cast<double>(v3132);
                                                const double v3134 = (v3133 * input.m_settings.m_arp.m_settings[v3055].m_interval);
                                                const double v3135 = (input.m_settings.m_arp.m_settings[v3055].m_offset + v3134);
                                                const double v3136 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                                const double v3137 = (v3136 * input.m_settings.m_arp.m_settings[v3055].m_pageInterval);
                                                const double v3138 = (v3135 + v3137);
                                                const double v3139 = std::floor(v3138);
                                                const double v3140 = (v3120 - v3139);
                                                v3141 = v3140;
                                            }

                                            const bool v3142 = (input.m_settings.m_arp.m_settings[v3055].m_invert == true);
                                            double v3144;
                                            if (v3142)
                                            {
                                                const double v3143 = (1.0 - v3141);
                                                v3144 = v3143;
                                            }
                                            else
                                            {
                                                v3144 = v3141;
                                            }

                                            const double v3145 = (input.m_settings.m_arp.m_settings[v3055].m_max - input.m_settings.m_arp.m_settings[v3055].m_min);
                                            const double v3146 = (v3144 * v3145);
                                            const double v3147 = (input.m_settings.m_arp.m_settings[v3055].m_min + v3146);
                                            v3322 = v3147;
                                        }
                                        else
                                        {
                                            const std::int64_t v3148 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_size);
                                            const size_t v3149 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                            const std::int64_t v3150 = CodegenInteger::FloorMod(std::get<1>(v3030[v3016[v3149]]), v3148);
                                            const size_t v3151 = static_cast<size_t>(v3150);
                                            const std::int64_t v3152 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_size);
                                            const size_t v3153 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                            const std::int64_t v3154 = CodegenInteger::FloorDiv(std::get<1>(v3030[v3016[v3153]]), v3152);
                                            [[maybe_unused]] unsigned char loop_v3155;
                                            loop_v3155 = static_cast<unsigned char>(0ULL);
                                            for (std::size_t v3156 = 0; v3156 < 8; ++v3156)
                                            {
                                                const bool v3157 = (v3156 <= v3151);
                                                bool v3158;
                                                if (v3157)
                                                {
                                                    v3158 = true;
                                                }
                                                else
                                                {
                                                    v3158 = false;
                                                }

                                                bool v3159;
                                                if (v3158)
                                                {
                                                    v3159 = ((((input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_gate) >> v3156) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v3159 = false;
                                                }

                                                const bool v3160 = (v3159 == true);
                                                unsigned char v3164;
                                                if (v3160)
                                                {
                                                    const size_t v3161 = static_cast<size_t>(loop_v3155);
                                                    const size_t v3162 = (static_cast<size_t>(v3161) + static_cast<size_t>(1));
                                                    const unsigned char v3163 = static_cast<unsigned char>((static_cast<unsigned long long>(v3162)) & 127ULL);
                                                    v3164 = v3163;
                                                }
                                                else
                                                {
                                                    v3164 = loop_v3155;
                                                }

                                                loop_v3155 = v3164;
                                            }

                                            const size_t v3165 = static_cast<size_t>(loop_v3155);
                                            const std::int64_t v3166 = static_cast<std::int64_t>(v3165);
                                            const std::int64_t v3167 = (static_cast<std::int64_t>(v3166) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const bool v3168 = (((((input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_gate) >> v3151) & 1u) != 0) == true);
                                            std::int64_t v3231;
                                            std::int64_t v3232;
                                            if (v3168)
                                            {
                                                v3231 = v3154;
                                                v3232 = v3167;
                                            }
                                            else
                                            {
                                                const size_t v3169 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_size));
                                                const size_t v3170 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                                const bool v3171 = (std::get<0>(v3030[v3016[v3170]]) == 0);
                                                bool v3172;
                                                if (v3171)
                                                {
                                                    v3172 = true;
                                                }
                                                else
                                                {
                                                    v3172 = false;
                                                }

                                                const bool v3173 = (v3172 == true);
                                                size_t v3178;
                                                if (v3173)
                                                {
                                                    v3178 = input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_size;
                                                }
                                                else
                                                {
                                                    const size_t v3174 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                                    const bool v3175 = (v3169 <= std::get<0>(v3030[v3016[v3174]]));
                                                    size_t v3177;
                                                    if (v3175)
                                                    {
                                                        v3177 = v3169;
                                                    }
                                                    else
                                                    {
                                                        const size_t v3176 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                                        v3177 = std::get<0>(v3030[v3016[v3176]]);
                                                    }

                                                    v3178 = v3177;
                                                }

                                                struct loop_v3179_Type
                                                {
                                                    size_t m_rhythmSlot;
                                                    std::int64_t m_motivePosition;
                                                    std::int64_t m_noteIndex;
                                                };

                                                [[maybe_unused]] loop_v3179_Type loop_v3179;
                                                loop_v3179.m_rhythmSlot = v3151;
                                                loop_v3179.m_motivePosition = static_cast<std::int64_t>(0LL);
                                                loop_v3179.m_noteIndex = static_cast<std::int64_t>(0LL);
                                                for (std::size_t v3180 = 0; v3180 < 15; ++v3180)
                                                {
                                                    const size_t v3181 = (static_cast<size_t>(15) - static_cast<size_t>(v3180));
                                                    const bool v3182 = (v3181 < v3178);
                                                    size_t v3227;
                                                    std::int64_t v3228;
                                                    std::int64_t v3229;
                                                    if (v3182)
                                                    {
                                                        const std::int64_t v3183 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_size);
                                                        const std::int64_t v3184 = static_cast<std::int64_t>(v3181);
                                                        const size_t v3185 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                                        const std::int64_t v3186 = (static_cast<std::int64_t>(std::get<1>(v3030[v3016[v3185]])) - static_cast<std::int64_t>(v3184));
                                                        const size_t v3187 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                                        const bool v3188 = (0 < std::get<0>(v3030[v3016[v3187]]));
                                                        std::int64_t v3194;
                                                        if (v3188)
                                                        {
                                                            const bool v3189 = (v3186 < static_cast<std::int64_t>(0LL));
                                                            std::int64_t v3193;
                                                            if (v3189)
                                                            {
                                                                const size_t v3190 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                                                const std::int64_t v3191 = static_cast<std::int64_t>(std::get<0>(v3030[v3016[v3190]]));
                                                                const std::int64_t v3192 = (static_cast<std::int64_t>(v3186) + static_cast<std::int64_t>(v3191));
                                                                v3193 = v3192;
                                                            }
                                                            else
                                                            {
                                                                v3193 = v3186;
                                                            }

                                                            v3194 = v3193;
                                                        }
                                                        else
                                                        {
                                                            v3194 = v3186;
                                                        }

                                                        const std::int64_t v3195 = CodegenInteger::FloorMod(v3194, v3183);
                                                        const size_t v3196 = static_cast<size_t>(v3195);
                                                        const std::int64_t v3197 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_size);
                                                        const std::int64_t v3198 = static_cast<std::int64_t>(v3181);
                                                        const size_t v3199 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                                        const std::int64_t v3200 = (static_cast<std::int64_t>(std::get<1>(v3030[v3016[v3199]])) - static_cast<std::int64_t>(v3198));
                                                        const size_t v3201 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                                        const bool v3202 = (0 < std::get<0>(v3030[v3016[v3201]]));
                                                        std::int64_t v3208;
                                                        if (v3202)
                                                        {
                                                            const bool v3203 = (v3200 < static_cast<std::int64_t>(0LL));
                                                            std::int64_t v3207;
                                                            if (v3203)
                                                            {
                                                                const size_t v3204 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                                                const std::int64_t v3205 = static_cast<std::int64_t>(std::get<0>(v3030[v3016[v3204]]));
                                                                const std::int64_t v3206 = (static_cast<std::int64_t>(v3200) + static_cast<std::int64_t>(v3205));
                                                                v3207 = v3206;
                                                            }
                                                            else
                                                            {
                                                                v3207 = v3200;
                                                            }

                                                            v3208 = v3207;
                                                        }
                                                        else
                                                        {
                                                            v3208 = v3200;
                                                        }

                                                        const std::int64_t v3209 = CodegenInteger::FloorDiv(v3208, v3197);
                                                        [[maybe_unused]] unsigned char loop_v3210;
                                                        loop_v3210 = static_cast<unsigned char>(0ULL);
                                                        for (std::size_t v3211 = 0; v3211 < 8; ++v3211)
                                                        {
                                                            const bool v3212 = (v3211 <= v3196);
                                                            bool v3213;
                                                            if (v3212)
                                                            {
                                                                v3213 = true;
                                                            }
                                                            else
                                                            {
                                                                v3213 = false;
                                                            }

                                                            bool v3214;
                                                            if (v3213)
                                                            {
                                                                v3214 = ((((input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_gate) >> v3211) & 1u) != 0);
                                                            }
                                                            else
                                                            {
                                                                v3214 = false;
                                                            }

                                                            const bool v3215 = (v3214 == true);
                                                            unsigned char v3219;
                                                            if (v3215)
                                                            {
                                                                const size_t v3216 = static_cast<size_t>(loop_v3210);
                                                                const size_t v3217 = (static_cast<size_t>(v3216) + static_cast<size_t>(1));
                                                                const unsigned char v3218 = static_cast<unsigned char>((static_cast<unsigned long long>(v3217)) & 127ULL);
                                                                v3219 = v3218;
                                                            }
                                                            else
                                                            {
                                                                v3219 = loop_v3210;
                                                            }

                                                            loop_v3210 = v3219;
                                                        }

                                                        const size_t v3220 = static_cast<size_t>(loop_v3210);
                                                        const std::int64_t v3221 = static_cast<std::int64_t>(v3220);
                                                        const std::int64_t v3222 = (static_cast<std::int64_t>(v3221) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                                        const bool v3223 = (((((input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_gate) >> v3196) & 1u) != 0) == true);
                                                        size_t v3224;
                                                        std::int64_t v3225;
                                                        std::int64_t v3226;
                                                        if (v3223)
                                                        {
                                                            v3224 = v3196;
                                                            v3225 = v3209;
                                                            v3226 = v3222;
                                                        }
                                                        else
                                                        {
                                                            v3224 = loop_v3179.m_rhythmSlot;
                                                            v3225 = loop_v3179.m_motivePosition;
                                                            v3226 = loop_v3179.m_noteIndex;
                                                        }

                                                        v3227 = v3224;
                                                        v3228 = v3225;
                                                        v3229 = v3226;
                                                    }
                                                    else
                                                    {
                                                        v3227 = loop_v3179.m_rhythmSlot;
                                                        v3228 = loop_v3179.m_motivePosition;
                                                        v3229 = loop_v3179.m_noteIndex;
                                                    }

                                                    loop_v3179.m_rhythmSlot = v3227;
                                                    loop_v3179.m_motivePosition = v3228;
                                                    loop_v3179.m_noteIndex = v3229;
                                                }

                                                v3231 = loop_v3179.m_motivePosition;
                                                v3232 = loop_v3179.m_noteIndex;
                                            }

                                            const bool v3233 = (input.m_settings.m_arp.m_settings[v3055].m_cycle == true);
                                            double v3315;
                                            if (v3233)
                                            {
                                                [[maybe_unused]] unsigned char loop_v3234;
                                                loop_v3234 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3235 = 0; v3235 < 8; ++v3235)
                                                {
                                                    const bool v3236 = (((((input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_gate) >> v3235) & 1u) != 0) == true);
                                                    unsigned char v3240;
                                                    if (v3236)
                                                    {
                                                        const size_t v3237 = static_cast<size_t>(loop_v3234);
                                                        const size_t v3238 = (static_cast<size_t>(v3237) + static_cast<size_t>(1));
                                                        const unsigned char v3239 = static_cast<unsigned char>((static_cast<unsigned long long>(v3238)) & 127ULL);
                                                        v3240 = v3239;
                                                    }
                                                    else
                                                    {
                                                        v3240 = loop_v3234;
                                                    }

                                                    loop_v3234 = v3240;
                                                }

                                                const size_t v3241 = static_cast<size_t>(loop_v3234);
                                                const bool v3242 = (input.m_settings.m_arp.m_settings[v3055].m_retro == true);
                                                std::int64_t v3245;
                                                if (v3242)
                                                {
                                                    const std::int64_t v3243 = static_cast<std::int64_t>(v3241);
                                                    const std::int64_t v3244 = (static_cast<std::int64_t>(v3243) - static_cast<std::int64_t>(v3232));
                                                    v3245 = v3244;
                                                }
                                                else
                                                {
                                                    v3245 = v3232;
                                                }

                                                const double v3246 = static_cast<double>(v3245);
                                                const double v3247 = (v3246 * input.m_settings.m_arp.m_settings[v3055].m_interval);
                                                const double v3248 = (input.m_settings.m_arp.m_settings[v3055].m_offset + v3247);
                                                const double v3249 = static_cast<double>(v3231);
                                                const double v3250 = (v3249 * input.m_settings.m_arp.m_settings[v3055].m_pageInterval);
                                                const double v3251 = (v3248 + v3250);
                                                [[maybe_unused]] unsigned char loop_v3252;
                                                loop_v3252 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3253 = 0; v3253 < 8; ++v3253)
                                                {
                                                    const bool v3254 = (((((input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_gate) >> v3253) & 1u) != 0) == true);
                                                    unsigned char v3258;
                                                    if (v3254)
                                                    {
                                                        const size_t v3255 = static_cast<size_t>(loop_v3252);
                                                        const size_t v3256 = (static_cast<size_t>(v3255) + static_cast<size_t>(1));
                                                        const unsigned char v3257 = static_cast<unsigned char>((static_cast<unsigned long long>(v3256)) & 127ULL);
                                                        v3258 = v3257;
                                                    }
                                                    else
                                                    {
                                                        v3258 = loop_v3252;
                                                    }

                                                    loop_v3252 = v3258;
                                                }

                                                const size_t v3259 = static_cast<size_t>(loop_v3252);
                                                const bool v3260 = (input.m_settings.m_arp.m_settings[v3055].m_retro == true);
                                                std::int64_t v3263;
                                                if (v3260)
                                                {
                                                    const std::int64_t v3261 = static_cast<std::int64_t>(v3259);
                                                    const std::int64_t v3262 = (static_cast<std::int64_t>(v3261) - static_cast<std::int64_t>(v3232));
                                                    v3263 = v3262;
                                                }
                                                else
                                                {
                                                    v3263 = v3232;
                                                }

                                                const double v3264 = static_cast<double>(v3263);
                                                const double v3265 = (v3264 * input.m_settings.m_arp.m_settings[v3055].m_interval);
                                                const double v3266 = (input.m_settings.m_arp.m_settings[v3055].m_offset + v3265);
                                                const double v3267 = static_cast<double>(v3231);
                                                const double v3268 = (v3267 * input.m_settings.m_arp.m_settings[v3055].m_pageInterval);
                                                const double v3269 = (v3266 + v3268);
                                                const double v3270 = (v3269 / 0x10000000000000p-51);
                                                const double v3271 = std::floor(v3270);
                                                const double v3272 = (0x10000000000000p-51 * v3271);
                                                const double v3273 = (v3251 - v3272);
                                                const bool v3274 = (1.0 < v3273);
                                                double v3276;
                                                if (v3274)
                                                {
                                                    const double v3275 = (0x10000000000000p-51 - v3273);
                                                    v3276 = v3275;
                                                }
                                                else
                                                {
                                                    v3276 = v3273;
                                                }

                                                v3315 = v3276;
                                            }
                                            else
                                            {
                                                [[maybe_unused]] unsigned char loop_v3277;
                                                loop_v3277 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3278 = 0; v3278 < 8; ++v3278)
                                                {
                                                    const bool v3279 = (((((input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_gate) >> v3278) & 1u) != 0) == true);
                                                    unsigned char v3283;
                                                    if (v3279)
                                                    {
                                                        const size_t v3280 = static_cast<size_t>(loop_v3277);
                                                        const size_t v3281 = (static_cast<size_t>(v3280) + static_cast<size_t>(1));
                                                        const unsigned char v3282 = static_cast<unsigned char>((static_cast<unsigned long long>(v3281)) & 127ULL);
                                                        v3283 = v3282;
                                                    }
                                                    else
                                                    {
                                                        v3283 = loop_v3277;
                                                    }

                                                    loop_v3277 = v3283;
                                                }

                                                const size_t v3284 = static_cast<size_t>(loop_v3277);
                                                const bool v3285 = (input.m_settings.m_arp.m_settings[v3055].m_retro == true);
                                                std::int64_t v3288;
                                                if (v3285)
                                                {
                                                    const std::int64_t v3286 = static_cast<std::int64_t>(v3284);
                                                    const std::int64_t v3287 = (static_cast<std::int64_t>(v3286) - static_cast<std::int64_t>(v3232));
                                                    v3288 = v3287;
                                                }
                                                else
                                                {
                                                    v3288 = v3232;
                                                }

                                                const double v3289 = static_cast<double>(v3288);
                                                const double v3290 = (v3289 * input.m_settings.m_arp.m_settings[v3055].m_interval);
                                                const double v3291 = (input.m_settings.m_arp.m_settings[v3055].m_offset + v3290);
                                                const double v3292 = static_cast<double>(v3231);
                                                const double v3293 = (v3292 * input.m_settings.m_arp.m_settings[v3055].m_pageInterval);
                                                const double v3294 = (v3291 + v3293);
                                                [[maybe_unused]] unsigned char loop_v3295;
                                                loop_v3295 = static_cast<unsigned char>(0ULL);
                                                for (std::size_t v3296 = 0; v3296 < 8; ++v3296)
                                                {
                                                    const bool v3297 = (((((input.m_settings.m_arp.m_settings[v3055].m_rhythm.m_gate) >> v3296) & 1u) != 0) == true);
                                                    unsigned char v3301;
                                                    if (v3297)
                                                    {
                                                        const size_t v3298 = static_cast<size_t>(loop_v3295);
                                                        const size_t v3299 = (static_cast<size_t>(v3298) + static_cast<size_t>(1));
                                                        const unsigned char v3300 = static_cast<unsigned char>((static_cast<unsigned long long>(v3299)) & 127ULL);
                                                        v3301 = v3300;
                                                    }
                                                    else
                                                    {
                                                        v3301 = loop_v3295;
                                                    }

                                                    loop_v3295 = v3301;
                                                }

                                                const size_t v3302 = static_cast<size_t>(loop_v3295);
                                                const bool v3303 = (input.m_settings.m_arp.m_settings[v3055].m_retro == true);
                                                std::int64_t v3306;
                                                if (v3303)
                                                {
                                                    const std::int64_t v3304 = static_cast<std::int64_t>(v3302);
                                                    const std::int64_t v3305 = (static_cast<std::int64_t>(v3304) - static_cast<std::int64_t>(v3232));
                                                    v3306 = v3305;
                                                }
                                                else
                                                {
                                                    v3306 = v3232;
                                                }

                                                const double v3307 = static_cast<double>(v3306);
                                                const double v3308 = (v3307 * input.m_settings.m_arp.m_settings[v3055].m_interval);
                                                const double v3309 = (input.m_settings.m_arp.m_settings[v3055].m_offset + v3308);
                                                const double v3310 = static_cast<double>(v3231);
                                                const double v3311 = (v3310 * input.m_settings.m_arp.m_settings[v3055].m_pageInterval);
                                                const double v3312 = (v3309 + v3311);
                                                const double v3313 = std::floor(v3312);
                                                const double v3314 = (v3294 - v3313);
                                                v3315 = v3314;
                                            }

                                            const bool v3316 = (input.m_settings.m_arp.m_settings[v3055].m_invert == true);
                                            double v3318;
                                            if (v3316)
                                            {
                                                const double v3317 = (1.0 - v3315);
                                                v3318 = v3317;
                                            }
                                            else
                                            {
                                                v3318 = v3315;
                                            }

                                            const double v3319 = (input.m_settings.m_arp.m_settings[v3055].m_max - input.m_settings.m_arp.m_settings[v3055].m_min);
                                            const double v3320 = (v3318 * v3319);
                                            const double v3321 = (input.m_settings.m_arp.m_settings[v3055].m_min + v3320);
                                            v3322 = v3321;
                                        }

                                        const size_t v3323 = (static_cast<size_t>(v3055) / static_cast<size_t>(3));
                                        [[maybe_unused]] const auto v3324 = SelectNonagonPitch::EvaluateFields(state.m_logic.m_snd, v3055, loop_v2984, v3322);
                                        std::get<0>(std::get<0>(v3054[v3055])) = std::get<1>(v2954[v2980]);
                                        std::get<1>(std::get<0>(v3054[v3055])) = loop_v2984;
                                        std::get<0>(std::get<2>(std::get<0>(v3054[v3055]))) = std::get<0>(v3030[v3016[v3323]]);
                                        std::get<1>(std::get<2>(std::get<0>(v3054[v3055]))) = std::get<1>(v3030[v3016[v3323]]);
                                        std::get<1>(v3054[v3055]) = v3322;
                                        std::get<0>(std::get<0>(std::get<2>(v3054[v3055])))[0] = v3324.m_selectedSection.m_high[0];
                                        std::get<0>(std::get<0>(std::get<2>(v3054[v3055])))[1] = v3324.m_selectedSection.m_high[1];
                                        std::get<0>(std::get<0>(std::get<2>(v3054[v3055])))[2] = v3324.m_selectedSection.m_high[2];
                                        std::get<1>(std::get<0>(std::get<2>(v3054[v3055])))[0] = v3324.m_selectedSection.m_total[0];
                                        std::get<1>(std::get<0>(std::get<2>(v3054[v3055])))[1] = v3324.m_selectedSection.m_total[1];
                                        std::get<1>(std::get<0>(std::get<2>(v3054[v3055])))[2] = v3324.m_selectedSection.m_total[2];
                                        std::get<0>(std::get<0>(std::get<1>(std::get<2>(v3054[v3055])))) = v3324.m_value.m_fraction.m_numerator;
                                        std::get<1>(std::get<0>(std::get<1>(std::get<2>(v3054[v3055])))) = v3324.m_value.m_fraction.m_denominator;
                                        std::get<1>(std::get<1>(std::get<2>(v3054[v3055]))) = v3324.m_value.m_octave;
                                        std::get<2>(std::get<1>(std::get<2>(v3054[v3055]))) = v3324.m_value.m_fractionOctaves;
                                    }

                                    v3325 = true;
                                    v3326 = v3054;
                                }
                                else
                                {
                                    v3325 = false;
                                    v3326 = std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9>{};
                                }

                                v3327 = v3325;
                                v3328 = v3326;
                            }
                            else
                            {
                                v3327 = false;
                                v3328 = std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9>{};
                            }

                            std::get<0>(v2979[v2980]) = v3327;
                            std::get<1>(v2979[v2980]) = v3328;
                        }

                        std::array<size_t, 6> v3329;
                        for (std::size_t v3330 = 0; v3330 < 6; ++v3330)
                        {
                            size_t v3341;
                            if (std::get<0>(v2939[v3330]))
                            {
                                [[maybe_unused]] size_t loop_v3331;
                                loop_v3331 = v3330;
                                for (std::size_t v3332 = 0; v3332 < 6; ++v3332)
                                {
                                    const bool v3333 = (v3332 < loop_v3331);
                                    bool v3334;
                                    if (v3333)
                                    {
                                        v3334 = true;
                                    }
                                    else
                                    {
                                        v3334 = false;
                                    }

                                    bool v3338;
                                    if (v3334)
                                    {
                                        bool v3337;
                                        if (std::get<0>(v2939[v3332]))
                                        {
                                            const bool v3335 = (std::get<1>(v2939[v3332]) == std::get<1>(v2939[v3330]));
                                            bool v3336;
                                            if (v3335)
                                            {
                                                v3336 = true;
                                            }
                                            else
                                            {
                                                v3336 = false;
                                            }

                                            v3337 = v3336;
                                        }
                                        else
                                        {
                                            v3337 = false;
                                        }

                                        v3338 = v3337;
                                    }
                                    else
                                    {
                                        v3338 = false;
                                    }

                                    const bool v3339 = (v3338 == true);
                                    size_t v3340;
                                    if (v3339)
                                    {
                                        v3340 = v3332;
                                    }
                                    else
                                    {
                                        v3340 = loop_v3331;
                                    }

                                    loop_v3331 = v3340;
                                }

                                v3341 = loop_v3331;
                            }
                            else
                            {
                                v3341 = v3330;
                            }

                            v3329[v3330] = v3341;
                        }

                        std::array<std::tuple<bool, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>, 6> v3342;
                        for (std::size_t v3343 = 0; v3343 < 6; ++v3343)
                        {
                            const bool v3344 = (v3329[v3343] == v3343);
                            bool v3345;
                            if (v3344)
                            {
                                v3345 = true;
                            }
                            else
                            {
                                v3345 = false;
                            }

                            const bool v3346 = (v3345 == true);
                            bool v3656;
                            unsigned short v3657;
                            bool v3658;
                            unsigned short v3659;
                            size_t v3660;
                            size_t v3661;
                            size_t v3662;
                            size_t v3663;
                            size_t v3664;
                            size_t v3665;
                            size_t v3666;
                            size_t v3667;
                            size_t v3668;
                            if (v3346)
                            {
                                bool v3643;
                                unsigned short v3644;
                                bool v3645;
                                unsigned short v3646;
                                size_t v3647;
                                size_t v3648;
                                size_t v3649;
                                size_t v3650;
                                size_t v3651;
                                size_t v3652;
                                size_t v3653;
                                size_t v3654;
                                size_t v3655;
                                if (std::get<0>(v2939[v3343]))
                                {
                                    const size_t v3347 = (static_cast<size_t>(2) * static_cast<size_t>(v3343));
                                    const size_t v3348 = (static_cast<size_t>(v3347) + static_cast<size_t>(0));
                                    bool v3630;
                                    unsigned short v3631;
                                    bool v3632;
                                    unsigned short v3633;
                                    size_t v3634;
                                    size_t v3635;
                                    size_t v3636;
                                    size_t v3637;
                                    size_t v3638;
                                    size_t v3639;
                                    size_t v3640;
                                    size_t v3641;
                                    size_t v3642;
                                    if (std::get<0>(v2979[v2966[v3348]]))
                                    {
                                        const size_t v3349 = (static_cast<size_t>(2) * static_cast<size_t>(v3343));
                                        const size_t v3350 = (static_cast<size_t>(v3349) + static_cast<size_t>(1));
                                        bool v3617;
                                        unsigned short v3618;
                                        bool v3619;
                                        unsigned short v3620;
                                        size_t v3621;
                                        size_t v3622;
                                        size_t v3623;
                                        size_t v3624;
                                        size_t v3625;
                                        size_t v3626;
                                        size_t v3627;
                                        size_t v3628;
                                        size_t v3629;
                                        if (std::get<0>(v2979[v2966[v3350]]))
                                        {
                                            std::array<std::tuple<bool, bool>, 9> v3351;
                                            for (std::size_t v3352 = 0; v3352 < 9; ++v3352)
                                            {
                                                const unsigned char v3353 = state.m_logic.m_snd.m_chooser[v3352].m_lens;
                                                const bool v3356 = (((static_cast<unsigned long long>(v3353) >> 0) & 1u) != 0);
                                                bool v3361;
                                                if (v3356)
                                                {
                                                    const std::int64_t v3357 = static_cast<std::int64_t>(input.m_change.m_time.m_period[0]);
                                                    const std::int64_t v3358 = CodegenInteger::FloorMod(std::get<1>(v2939[v3343]), v3357);
                                                    const bool v3359 = (v3358 == static_cast<std::int64_t>(0LL));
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
                                                else
                                                {
                                                    v3361 = false;
                                                }

                                                bool v3397;
                                                if (v3361)
                                                {
                                                    v3397 = true;
                                                }
                                                else
                                                {
                                                    const bool v3362 = (((static_cast<unsigned long long>(v3353) >> 1) & 1u) != 0);
                                                    bool v3367;
                                                    if (v3362)
                                                    {
                                                        const std::int64_t v3363 = static_cast<std::int64_t>(input.m_change.m_time.m_period[1]);
                                                        const std::int64_t v3364 = CodegenInteger::FloorMod(std::get<1>(v2939[v3343]), v3363);
                                                        const bool v3365 = (v3364 == static_cast<std::int64_t>(0LL));
                                                        bool v3366;
                                                        if (v3365)
                                                        {
                                                            v3366 = true;
                                                        }
                                                        else
                                                        {
                                                            v3366 = false;
                                                        }

                                                        v3367 = v3366;
                                                    }
                                                    else
                                                    {
                                                        v3367 = false;
                                                    }

                                                    bool v3396;
                                                    if (v3367)
                                                    {
                                                        v3396 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v3368 = (((static_cast<unsigned long long>(v3353) >> 2) & 1u) != 0);
                                                        bool v3373;
                                                        if (v3368)
                                                        {
                                                            const std::int64_t v3369 = static_cast<std::int64_t>(input.m_change.m_time.m_period[2]);
                                                            const std::int64_t v3370 = CodegenInteger::FloorMod(std::get<1>(v2939[v3343]), v3369);
                                                            const bool v3371 = (v3370 == static_cast<std::int64_t>(0LL));
                                                            bool v3372;
                                                            if (v3371)
                                                            {
                                                                v3372 = true;
                                                            }
                                                            else
                                                            {
                                                                v3372 = false;
                                                            }

                                                            v3373 = v3372;
                                                        }
                                                        else
                                                        {
                                                            v3373 = false;
                                                        }

                                                        bool v3395;
                                                        if (v3373)
                                                        {
                                                            v3395 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v3374 = (((static_cast<unsigned long long>(v3353) >> 3) & 1u) != 0);
                                                            bool v3379;
                                                            if (v3374)
                                                            {
                                                                const std::int64_t v3375 = static_cast<std::int64_t>(input.m_change.m_time.m_period[3]);
                                                                const std::int64_t v3376 = CodegenInteger::FloorMod(std::get<1>(v2939[v3343]), v3375);
                                                                const bool v3377 = (v3376 == static_cast<std::int64_t>(0LL));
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

                                                            bool v3394;
                                                            if (v3379)
                                                            {
                                                                v3394 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v3380 = (((static_cast<unsigned long long>(v3353) >> 4) & 1u) != 0);
                                                                bool v3385;
                                                                if (v3380)
                                                                {
                                                                    const std::int64_t v3381 = static_cast<std::int64_t>(input.m_change.m_time.m_period[4]);
                                                                    const std::int64_t v3382 = CodegenInteger::FloorMod(std::get<1>(v2939[v3343]), v3381);
                                                                    const bool v3383 = (v3382 == static_cast<std::int64_t>(0LL));
                                                                    bool v3384;
                                                                    if (v3383)
                                                                    {
                                                                        v3384 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3384 = false;
                                                                    }

                                                                    v3385 = v3384;
                                                                }
                                                                else
                                                                {
                                                                    v3385 = false;
                                                                }

                                                                bool v3393;
                                                                if (v3385)
                                                                {
                                                                    v3393 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v3386 = (((static_cast<unsigned long long>(v3353) >> 5) & 1u) != 0);
                                                                    bool v3391;
                                                                    if (v3386)
                                                                    {
                                                                        const std::int64_t v3387 = static_cast<std::int64_t>(input.m_change.m_time.m_period[5]);
                                                                        const std::int64_t v3388 = CodegenInteger::FloorMod(std::get<1>(v2939[v3343]), v3387);
                                                                        const bool v3389 = (v3388 == static_cast<std::int64_t>(0LL));
                                                                        bool v3390;
                                                                        if (v3389)
                                                                        {
                                                                            v3390 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3390 = false;
                                                                        }

                                                                        v3391 = v3390;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3391 = false;
                                                                    }

                                                                    bool v3392;
                                                                    if (v3391)
                                                                    {
                                                                        v3392 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3392 = false;
                                                                    }

                                                                    v3393 = v3392;
                                                                }

                                                                v3394 = v3393;
                                                            }

                                                            v3395 = v3394;
                                                        }

                                                        v3396 = v3395;
                                                    }

                                                    v3397 = v3396;
                                                }

                                                const size_t v3398 = (static_cast<size_t>(v3352) / static_cast<size_t>(3));
                                                bool v3403;
                                                if (input.m_settings.m_arp.m_clock[v3398].m_present)
                                                {
                                                    const std::int64_t v3399 = static_cast<std::int64_t>(input.m_change.m_time.m_period[input.m_settings.m_arp.m_clock[v3398].m_value]);
                                                    const std::int64_t v3400 = CodegenInteger::FloorMod(std::get<1>(v2939[v3343]), v3399);
                                                    const bool v3401 = (v3400 == static_cast<std::int64_t>(0LL));
                                                    bool v3402;
                                                    if (v3401)
                                                    {
                                                        v3402 = true;
                                                    }
                                                    else
                                                    {
                                                        v3402 = false;
                                                    }

                                                    v3403 = v3402;
                                                }
                                                else
                                                {
                                                    v3403 = false;
                                                }

                                                bool v3404;
                                                if (v3397)
                                                {
                                                    v3404 = true;
                                                }
                                                else
                                                {
                                                    v3404 = v3403;
                                                }

                                                bool v3413;
                                                if (v3404)
                                                {
                                                    const bool v3405 = (std::get<1>(std::get<1>(std::get<2>(std::get<1>(v2979[v2966[v3348]])[v3352]))) == std::get<1>(std::get<1>(std::get<2>(std::get<1>(v2979[v2966[v3350]])[v3352]))));
                                                    bool v3406;
                                                    if (v3405)
                                                    {
                                                        v3406 = true;
                                                    }
                                                    else
                                                    {
                                                        v3406 = false;
                                                    }

                                                    bool v3411;
                                                    if (v3406)
                                                    {
                                                        const size_t v3407 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2979[v2966[v3348]])[v3352]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2979[v2966[v3350]])[v3352]))))));
                                                        const size_t v3408 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2979[v2966[v3350]])[v3352]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2979[v2966[v3348]])[v3352]))))));
                                                        const bool v3409 = (v3407 == v3408);
                                                        bool v3410;
                                                        if (v3409)
                                                        {
                                                            v3410 = true;
                                                        }
                                                        else
                                                        {
                                                            v3410 = false;
                                                        }

                                                        v3411 = v3410;
                                                    }
                                                    else
                                                    {
                                                        v3411 = false;
                                                    }

                                                    const bool v3412 = !v3411;
                                                    v3413 = v3412;
                                                }
                                                else
                                                {
                                                    v3413 = false;
                                                }

                                                bool v3417;
                                                if (v3403)
                                                {
                                                    const std::int64_t v3414 = static_cast<std::int64_t>(input.m_settings.m_arp.m_settings[v3352].m_rhythm.m_size);
                                                    const std::int64_t v3415 = CodegenInteger::FloorMod(std::get<1>(std::get<2>(std::get<0>(std::get<1>(v2979[v2966[v3350]])[v3352]))), v3414);
                                                    const size_t v3416 = static_cast<size_t>(v3415);
                                                    v3417 = ((((input.m_settings.m_arp.m_settings[v3352].m_rhythm.m_gate) >> v3416) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v3417 = false;
                                                }

                                                std::get<0>(v3351[v3352]) = v3413;
                                                std::get<1>(v3351[v3352]) = v3417;
                                            }

                                            std::array<bool, 9> v3418;
                                            for (std::size_t v3419 = 0; v3419 < 9; ++v3419)
                                            {
                                                v3418[v3419] = false;
                                            }

                                            [[maybe_unused]] std::array<bool, 9> loop_v3420;
                                            loop_v3420 = v3418;
                                            for (std::size_t v3421 = 0; v3421 < 9; ++v3421)
                                            {
                                                const size_t v3422 = (static_cast<size_t>(v3421) / static_cast<size_t>(3));
                                                const size_t v3423 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                                                const bool v3424 = (0 < v3421);
                                                bool v3425;
                                                if (v3424)
                                                {
                                                    v3425 = true;
                                                }
                                                else
                                                {
                                                    v3425 = false;
                                                }

                                                bool v3431;
                                                if (v3425)
                                                {
                                                    const bool v3426 = (v3423 == v3422);
                                                    bool v3427;
                                                    if (v3426)
                                                    {
                                                        v3427 = true;
                                                    }
                                                    else
                                                    {
                                                        v3427 = false;
                                                    }

                                                    const bool v3428 = !v3427;
                                                    bool v3430;
                                                    if (v3428)
                                                    {
                                                        v3430 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v3429 = !input.m_settings.m_routing.m_unisonMaster[v3422].m_present;
                                                        v3430 = v3429;
                                                    }

                                                    v3431 = v3430;
                                                }
                                                else
                                                {
                                                    v3431 = false;
                                                }

                                                bool v3432;
                                                if (v3431)
                                                {
                                                    v3432 = ((((input.m_settings.m_routing.m_interrupts[v3422]) >> v3423) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v3432 = false;
                                                }

                                                bool v3433;
                                                if (v3432)
                                                {
                                                    v3433 = loop_v3420[0];
                                                }
                                                else
                                                {
                                                    v3433 = false;
                                                }

                                                bool v3435;
                                                if (v3433)
                                                {
                                                    const bool v3434 = !((((input.m_settings.m_routing.m_muted) >> 0) & 1u) != 0);
                                                    v3435 = v3434;
                                                }
                                                else
                                                {
                                                    v3435 = false;
                                                }

                                                bool v3548;
                                                if (v3435)
                                                {
                                                    v3548 = true;
                                                }
                                                else
                                                {
                                                    const size_t v3436 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                                                    const bool v3437 = (1 < v3421);
                                                    bool v3438;
                                                    if (v3437)
                                                    {
                                                        v3438 = true;
                                                    }
                                                    else
                                                    {
                                                        v3438 = false;
                                                    }

                                                    bool v3444;
                                                    if (v3438)
                                                    {
                                                        const bool v3439 = (v3436 == v3422);
                                                        bool v3440;
                                                        if (v3439)
                                                        {
                                                            v3440 = true;
                                                        }
                                                        else
                                                        {
                                                            v3440 = false;
                                                        }

                                                        const bool v3441 = !v3440;
                                                        bool v3443;
                                                        if (v3441)
                                                        {
                                                            v3443 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v3442 = !input.m_settings.m_routing.m_unisonMaster[v3422].m_present;
                                                            v3443 = v3442;
                                                        }

                                                        v3444 = v3443;
                                                    }
                                                    else
                                                    {
                                                        v3444 = false;
                                                    }

                                                    bool v3445;
                                                    if (v3444)
                                                    {
                                                        v3445 = ((((input.m_settings.m_routing.m_interrupts[v3422]) >> v3436) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v3445 = false;
                                                    }

                                                    bool v3446;
                                                    if (v3445)
                                                    {
                                                        v3446 = loop_v3420[1];
                                                    }
                                                    else
                                                    {
                                                        v3446 = false;
                                                    }

                                                    bool v3448;
                                                    if (v3446)
                                                    {
                                                        const bool v3447 = !((((input.m_settings.m_routing.m_muted) >> 1) & 1u) != 0);
                                                        v3448 = v3447;
                                                    }
                                                    else
                                                    {
                                                        v3448 = false;
                                                    }

                                                    bool v3547;
                                                    if (v3448)
                                                    {
                                                        v3547 = true;
                                                    }
                                                    else
                                                    {
                                                        const size_t v3449 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                                                        const bool v3450 = (2 < v3421);
                                                        bool v3451;
                                                        if (v3450)
                                                        {
                                                            v3451 = true;
                                                        }
                                                        else
                                                        {
                                                            v3451 = false;
                                                        }

                                                        bool v3457;
                                                        if (v3451)
                                                        {
                                                            const bool v3452 = (v3449 == v3422);
                                                            bool v3453;
                                                            if (v3452)
                                                            {
                                                                v3453 = true;
                                                            }
                                                            else
                                                            {
                                                                v3453 = false;
                                                            }

                                                            const bool v3454 = !v3453;
                                                            bool v3456;
                                                            if (v3454)
                                                            {
                                                                v3456 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v3455 = !input.m_settings.m_routing.m_unisonMaster[v3422].m_present;
                                                                v3456 = v3455;
                                                            }

                                                            v3457 = v3456;
                                                        }
                                                        else
                                                        {
                                                            v3457 = false;
                                                        }

                                                        bool v3458;
                                                        if (v3457)
                                                        {
                                                            v3458 = ((((input.m_settings.m_routing.m_interrupts[v3422]) >> v3449) & 1u) != 0);
                                                        }
                                                        else
                                                        {
                                                            v3458 = false;
                                                        }

                                                        bool v3459;
                                                        if (v3458)
                                                        {
                                                            v3459 = loop_v3420[2];
                                                        }
                                                        else
                                                        {
                                                            v3459 = false;
                                                        }

                                                        bool v3461;
                                                        if (v3459)
                                                        {
                                                            const bool v3460 = !((((input.m_settings.m_routing.m_muted) >> 2) & 1u) != 0);
                                                            v3461 = v3460;
                                                        }
                                                        else
                                                        {
                                                            v3461 = false;
                                                        }

                                                        bool v3546;
                                                        if (v3461)
                                                        {
                                                            v3546 = true;
                                                        }
                                                        else
                                                        {
                                                            const size_t v3462 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                                                            const bool v3463 = (3 < v3421);
                                                            bool v3464;
                                                            if (v3463)
                                                            {
                                                                v3464 = true;
                                                            }
                                                            else
                                                            {
                                                                v3464 = false;
                                                            }

                                                            bool v3470;
                                                            if (v3464)
                                                            {
                                                                const bool v3465 = (v3462 == v3422);
                                                                bool v3466;
                                                                if (v3465)
                                                                {
                                                                    v3466 = true;
                                                                }
                                                                else
                                                                {
                                                                    v3466 = false;
                                                                }

                                                                const bool v3467 = !v3466;
                                                                bool v3469;
                                                                if (v3467)
                                                                {
                                                                    v3469 = true;
                                                                }
                                                                else
                                                                {
                                                                    const bool v3468 = !input.m_settings.m_routing.m_unisonMaster[v3422].m_present;
                                                                    v3469 = v3468;
                                                                }

                                                                v3470 = v3469;
                                                            }
                                                            else
                                                            {
                                                                v3470 = false;
                                                            }

                                                            bool v3471;
                                                            if (v3470)
                                                            {
                                                                v3471 = ((((input.m_settings.m_routing.m_interrupts[v3422]) >> v3462) & 1u) != 0);
                                                            }
                                                            else
                                                            {
                                                                v3471 = false;
                                                            }

                                                            bool v3472;
                                                            if (v3471)
                                                            {
                                                                v3472 = loop_v3420[3];
                                                            }
                                                            else
                                                            {
                                                                v3472 = false;
                                                            }

                                                            bool v3474;
                                                            if (v3472)
                                                            {
                                                                const bool v3473 = !((((input.m_settings.m_routing.m_muted) >> 3) & 1u) != 0);
                                                                v3474 = v3473;
                                                            }
                                                            else
                                                            {
                                                                v3474 = false;
                                                            }

                                                            bool v3545;
                                                            if (v3474)
                                                            {
                                                                v3545 = true;
                                                            }
                                                            else
                                                            {
                                                                const size_t v3475 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                                                                const bool v3476 = (4 < v3421);
                                                                bool v3477;
                                                                if (v3476)
                                                                {
                                                                    v3477 = true;
                                                                }
                                                                else
                                                                {
                                                                    v3477 = false;
                                                                }

                                                                bool v3483;
                                                                if (v3477)
                                                                {
                                                                    const bool v3478 = (v3475 == v3422);
                                                                    bool v3479;
                                                                    if (v3478)
                                                                    {
                                                                        v3479 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3479 = false;
                                                                    }

                                                                    const bool v3480 = !v3479;
                                                                    bool v3482;
                                                                    if (v3480)
                                                                    {
                                                                        v3482 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        const bool v3481 = !input.m_settings.m_routing.m_unisonMaster[v3422].m_present;
                                                                        v3482 = v3481;
                                                                    }

                                                                    v3483 = v3482;
                                                                }
                                                                else
                                                                {
                                                                    v3483 = false;
                                                                }

                                                                bool v3484;
                                                                if (v3483)
                                                                {
                                                                    v3484 = ((((input.m_settings.m_routing.m_interrupts[v3422]) >> v3475) & 1u) != 0);
                                                                }
                                                                else
                                                                {
                                                                    v3484 = false;
                                                                }

                                                                bool v3485;
                                                                if (v3484)
                                                                {
                                                                    v3485 = loop_v3420[4];
                                                                }
                                                                else
                                                                {
                                                                    v3485 = false;
                                                                }

                                                                bool v3487;
                                                                if (v3485)
                                                                {
                                                                    const bool v3486 = !((((input.m_settings.m_routing.m_muted) >> 4) & 1u) != 0);
                                                                    v3487 = v3486;
                                                                }
                                                                else
                                                                {
                                                                    v3487 = false;
                                                                }

                                                                bool v3544;
                                                                if (v3487)
                                                                {
                                                                    v3544 = true;
                                                                }
                                                                else
                                                                {
                                                                    const size_t v3488 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                                                                    const bool v3489 = (5 < v3421);
                                                                    bool v3490;
                                                                    if (v3489)
                                                                    {
                                                                        v3490 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3490 = false;
                                                                    }

                                                                    bool v3496;
                                                                    if (v3490)
                                                                    {
                                                                        const bool v3491 = (v3488 == v3422);
                                                                        bool v3492;
                                                                        if (v3491)
                                                                        {
                                                                            v3492 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3492 = false;
                                                                        }

                                                                        const bool v3493 = !v3492;
                                                                        bool v3495;
                                                                        if (v3493)
                                                                        {
                                                                            v3495 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            const bool v3494 = !input.m_settings.m_routing.m_unisonMaster[v3422].m_present;
                                                                            v3495 = v3494;
                                                                        }

                                                                        v3496 = v3495;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3496 = false;
                                                                    }

                                                                    bool v3497;
                                                                    if (v3496)
                                                                    {
                                                                        v3497 = ((((input.m_settings.m_routing.m_interrupts[v3422]) >> v3488) & 1u) != 0);
                                                                    }
                                                                    else
                                                                    {
                                                                        v3497 = false;
                                                                    }

                                                                    bool v3498;
                                                                    if (v3497)
                                                                    {
                                                                        v3498 = loop_v3420[5];
                                                                    }
                                                                    else
                                                                    {
                                                                        v3498 = false;
                                                                    }

                                                                    bool v3500;
                                                                    if (v3498)
                                                                    {
                                                                        const bool v3499 = !((((input.m_settings.m_routing.m_muted) >> 5) & 1u) != 0);
                                                                        v3500 = v3499;
                                                                    }
                                                                    else
                                                                    {
                                                                        v3500 = false;
                                                                    }

                                                                    bool v3543;
                                                                    if (v3500)
                                                                    {
                                                                        v3543 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v3501 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                                                                        const bool v3502 = (6 < v3421);
                                                                        bool v3503;
                                                                        if (v3502)
                                                                        {
                                                                            v3503 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3503 = false;
                                                                        }

                                                                        bool v3509;
                                                                        if (v3503)
                                                                        {
                                                                            const bool v3504 = (v3501 == v3422);
                                                                            bool v3505;
                                                                            if (v3504)
                                                                            {
                                                                                v3505 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3505 = false;
                                                                            }

                                                                            const bool v3506 = !v3505;
                                                                            bool v3508;
                                                                            if (v3506)
                                                                            {
                                                                                v3508 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                const bool v3507 = !input.m_settings.m_routing.m_unisonMaster[v3422].m_present;
                                                                                v3508 = v3507;
                                                                            }

                                                                            v3509 = v3508;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3509 = false;
                                                                        }

                                                                        bool v3510;
                                                                        if (v3509)
                                                                        {
                                                                            v3510 = ((((input.m_settings.m_routing.m_interrupts[v3422]) >> v3501) & 1u) != 0);
                                                                        }
                                                                        else
                                                                        {
                                                                            v3510 = false;
                                                                        }

                                                                        bool v3511;
                                                                        if (v3510)
                                                                        {
                                                                            v3511 = loop_v3420[6];
                                                                        }
                                                                        else
                                                                        {
                                                                            v3511 = false;
                                                                        }

                                                                        bool v3513;
                                                                        if (v3511)
                                                                        {
                                                                            const bool v3512 = !((((input.m_settings.m_routing.m_muted) >> 6) & 1u) != 0);
                                                                            v3513 = v3512;
                                                                        }
                                                                        else
                                                                        {
                                                                            v3513 = false;
                                                                        }

                                                                        bool v3542;
                                                                        if (v3513)
                                                                        {
                                                                            v3542 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v3514 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                                                                            const bool v3515 = (7 < v3421);
                                                                            bool v3516;
                                                                            if (v3515)
                                                                            {
                                                                                v3516 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3516 = false;
                                                                            }

                                                                            bool v3522;
                                                                            if (v3516)
                                                                            {
                                                                                const bool v3517 = (v3514 == v3422);
                                                                                bool v3518;
                                                                                if (v3517)
                                                                                {
                                                                                    v3518 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3518 = false;
                                                                                }

                                                                                const bool v3519 = !v3518;
                                                                                bool v3521;
                                                                                if (v3519)
                                                                                {
                                                                                    v3521 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const bool v3520 = !input.m_settings.m_routing.m_unisonMaster[v3422].m_present;
                                                                                    v3521 = v3520;
                                                                                }

                                                                                v3522 = v3521;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3522 = false;
                                                                            }

                                                                            bool v3523;
                                                                            if (v3522)
                                                                            {
                                                                                v3523 = ((((input.m_settings.m_routing.m_interrupts[v3422]) >> v3514) & 1u) != 0);
                                                                            }
                                                                            else
                                                                            {
                                                                                v3523 = false;
                                                                            }

                                                                            bool v3524;
                                                                            if (v3523)
                                                                            {
                                                                                v3524 = loop_v3420[7];
                                                                            }
                                                                            else
                                                                            {
                                                                                v3524 = false;
                                                                            }

                                                                            bool v3526;
                                                                            if (v3524)
                                                                            {
                                                                                const bool v3525 = !((((input.m_settings.m_routing.m_muted) >> 7) & 1u) != 0);
                                                                                v3526 = v3525;
                                                                            }
                                                                            else
                                                                            {
                                                                                v3526 = false;
                                                                            }

                                                                            bool v3541;
                                                                            if (v3526)
                                                                            {
                                                                                v3541 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                const size_t v3527 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                                                                                const bool v3528 = (8 < v3421);
                                                                                bool v3529;
                                                                                if (v3528)
                                                                                {
                                                                                    v3529 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3529 = false;
                                                                                }

                                                                                bool v3535;
                                                                                if (v3529)
                                                                                {
                                                                                    const bool v3530 = (v3527 == v3422);
                                                                                    bool v3531;
                                                                                    if (v3530)
                                                                                    {
                                                                                        v3531 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v3531 = false;
                                                                                    }

                                                                                    const bool v3532 = !v3531;
                                                                                    bool v3534;
                                                                                    if (v3532)
                                                                                    {
                                                                                        v3534 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const bool v3533 = !input.m_settings.m_routing.m_unisonMaster[v3422].m_present;
                                                                                        v3534 = v3533;
                                                                                    }

                                                                                    v3535 = v3534;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3535 = false;
                                                                                }

                                                                                bool v3536;
                                                                                if (v3535)
                                                                                {
                                                                                    v3536 = ((((input.m_settings.m_routing.m_interrupts[v3422]) >> v3527) & 1u) != 0);
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3536 = false;
                                                                                }

                                                                                bool v3537;
                                                                                if (v3536)
                                                                                {
                                                                                    v3537 = loop_v3420[8];
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3537 = false;
                                                                                }

                                                                                bool v3539;
                                                                                if (v3537)
                                                                                {
                                                                                    const bool v3538 = !((((input.m_settings.m_routing.m_muted) >> 8) & 1u) != 0);
                                                                                    v3539 = v3538;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3539 = false;
                                                                                }

                                                                                bool v3540;
                                                                                if (v3539)
                                                                                {
                                                                                    v3540 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v3540 = false;
                                                                                }

                                                                                v3541 = v3540;
                                                                            }

                                                                            v3542 = v3541;
                                                                        }

                                                                        v3543 = v3542;
                                                                    }

                                                                    v3544 = v3543;
                                                                }

                                                                v3545 = v3544;
                                                            }

                                                            v3546 = v3545;
                                                        }

                                                        v3547 = v3546;
                                                    }

                                                    v3548 = v3547;
                                                }

                                                const size_t v3549 = (static_cast<size_t>(v3421) / static_cast<size_t>(3));
                                                const size_t v3550 = (static_cast<size_t>(v3421) / static_cast<size_t>(3));
                                                bool v3553;
                                                size_t v3554;
                                                if (input.m_settings.m_routing.m_unisonMaster[v3550].m_present)
                                                {
                                                    const size_t v3551 = (static_cast<size_t>(3) * static_cast<size_t>(v3550));
                                                    const size_t v3552 = (static_cast<size_t>(v3551) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3550].m_value));
                                                    v3553 = true;
                                                    v3554 = v3552;
                                                }
                                                else
                                                {
                                                    v3553 = false;
                                                    v3554 = size_t{};
                                                }

                                                size_t v3555;
                                                if (v3553)
                                                {
                                                    v3555 = v3554;
                                                }
                                                else
                                                {
                                                    v3555 = v3421;
                                                }

                                                bool v3556;
                                                if (((((input.m_settings.m_routing.m_onPitchChange) >> v3549) & 1u) != 0))
                                                {
                                                    v3556 = std::get<0>(v3351[v3555]);
                                                }
                                                else
                                                {
                                                    v3556 = false;
                                                }

                                                bool v3558;
                                                if (v3556)
                                                {
                                                    v3558 = true;
                                                }
                                                else
                                                {
                                                    bool v3557;
                                                    if (((((input.m_settings.m_routing.m_onSubTrigger) >> v3549) & 1u) != 0))
                                                    {
                                                        v3557 = std::get<1>(v3351[v3555]);
                                                    }
                                                    else
                                                    {
                                                        v3557 = false;
                                                    }

                                                    v3558 = v3557;
                                                }

                                                bool v3560;
                                                if (v3558)
                                                {
                                                    const bool v3559 = !v3548;
                                                    v3560 = v3559;
                                                }
                                                else
                                                {
                                                    v3560 = false;
                                                }

                                                loop_v3420[v3421] = v3560;
                                            }

                                            unsigned short v3561{};
                                            for (std::size_t v3562 = 0; v3562 < 9; ++v3562)
                                            {
                                                v3561 |= static_cast<unsigned short>(static_cast<unsigned long long>(loop_v3420[v3562]) << v3562);
                                            }

                                            const size_t v3563 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                                            bool v3566;
                                            size_t v3567;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3563].m_present)
                                            {
                                                const size_t v3564 = (static_cast<size_t>(3) * static_cast<size_t>(v3563));
                                                const size_t v3565 = (static_cast<size_t>(v3564) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3563].m_value));
                                                v3566 = true;
                                                v3567 = v3565;
                                            }
                                            else
                                            {
                                                v3566 = false;
                                                v3567 = size_t{};
                                            }

                                            size_t v3568;
                                            if (v3566)
                                            {
                                                v3568 = v3567;
                                            }
                                            else
                                            {
                                                v3568 = 0;
                                            }

                                            const size_t v3569 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                                            bool v3572;
                                            size_t v3573;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3569].m_present)
                                            {
                                                const size_t v3570 = (static_cast<size_t>(3) * static_cast<size_t>(v3569));
                                                const size_t v3571 = (static_cast<size_t>(v3570) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3569].m_value));
                                                v3572 = true;
                                                v3573 = v3571;
                                            }
                                            else
                                            {
                                                v3572 = false;
                                                v3573 = size_t{};
                                            }

                                            size_t v3574;
                                            if (v3572)
                                            {
                                                v3574 = v3573;
                                            }
                                            else
                                            {
                                                v3574 = 1;
                                            }

                                            const size_t v3575 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                                            bool v3578;
                                            size_t v3579;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3575].m_present)
                                            {
                                                const size_t v3576 = (static_cast<size_t>(3) * static_cast<size_t>(v3575));
                                                const size_t v3577 = (static_cast<size_t>(v3576) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3575].m_value));
                                                v3578 = true;
                                                v3579 = v3577;
                                            }
                                            else
                                            {
                                                v3578 = false;
                                                v3579 = size_t{};
                                            }

                                            size_t v3580;
                                            if (v3578)
                                            {
                                                v3580 = v3579;
                                            }
                                            else
                                            {
                                                v3580 = 2;
                                            }

                                            const size_t v3581 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                                            bool v3584;
                                            size_t v3585;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3581].m_present)
                                            {
                                                const size_t v3582 = (static_cast<size_t>(3) * static_cast<size_t>(v3581));
                                                const size_t v3583 = (static_cast<size_t>(v3582) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3581].m_value));
                                                v3584 = true;
                                                v3585 = v3583;
                                            }
                                            else
                                            {
                                                v3584 = false;
                                                v3585 = size_t{};
                                            }

                                            size_t v3586;
                                            if (v3584)
                                            {
                                                v3586 = v3585;
                                            }
                                            else
                                            {
                                                v3586 = 3;
                                            }

                                            const size_t v3587 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                                            bool v3590;
                                            size_t v3591;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3587].m_present)
                                            {
                                                const size_t v3588 = (static_cast<size_t>(3) * static_cast<size_t>(v3587));
                                                const size_t v3589 = (static_cast<size_t>(v3588) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3587].m_value));
                                                v3590 = true;
                                                v3591 = v3589;
                                            }
                                            else
                                            {
                                                v3590 = false;
                                                v3591 = size_t{};
                                            }

                                            size_t v3592;
                                            if (v3590)
                                            {
                                                v3592 = v3591;
                                            }
                                            else
                                            {
                                                v3592 = 4;
                                            }

                                            const size_t v3593 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                                            bool v3596;
                                            size_t v3597;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3593].m_present)
                                            {
                                                const size_t v3594 = (static_cast<size_t>(3) * static_cast<size_t>(v3593));
                                                const size_t v3595 = (static_cast<size_t>(v3594) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3593].m_value));
                                                v3596 = true;
                                                v3597 = v3595;
                                            }
                                            else
                                            {
                                                v3596 = false;
                                                v3597 = size_t{};
                                            }

                                            size_t v3598;
                                            if (v3596)
                                            {
                                                v3598 = v3597;
                                            }
                                            else
                                            {
                                                v3598 = 5;
                                            }

                                            const size_t v3599 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                                            bool v3602;
                                            size_t v3603;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3599].m_present)
                                            {
                                                const size_t v3600 = (static_cast<size_t>(3) * static_cast<size_t>(v3599));
                                                const size_t v3601 = (static_cast<size_t>(v3600) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3599].m_value));
                                                v3602 = true;
                                                v3603 = v3601;
                                            }
                                            else
                                            {
                                                v3602 = false;
                                                v3603 = size_t{};
                                            }

                                            size_t v3604;
                                            if (v3602)
                                            {
                                                v3604 = v3603;
                                            }
                                            else
                                            {
                                                v3604 = 6;
                                            }

                                            const size_t v3605 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                                            bool v3608;
                                            size_t v3609;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3605].m_present)
                                            {
                                                const size_t v3606 = (static_cast<size_t>(3) * static_cast<size_t>(v3605));
                                                const size_t v3607 = (static_cast<size_t>(v3606) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3605].m_value));
                                                v3608 = true;
                                                v3609 = v3607;
                                            }
                                            else
                                            {
                                                v3608 = false;
                                                v3609 = size_t{};
                                            }

                                            size_t v3610;
                                            if (v3608)
                                            {
                                                v3610 = v3609;
                                            }
                                            else
                                            {
                                                v3610 = 7;
                                            }

                                            const size_t v3611 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                                            bool v3614;
                                            size_t v3615;
                                            if (input.m_settings.m_routing.m_unisonMaster[v3611].m_present)
                                            {
                                                const size_t v3612 = (static_cast<size_t>(3) * static_cast<size_t>(v3611));
                                                const size_t v3613 = (static_cast<size_t>(v3612) + static_cast<size_t>(input.m_settings.m_routing.m_unisonMaster[v3611].m_value));
                                                v3614 = true;
                                                v3615 = v3613;
                                            }
                                            else
                                            {
                                                v3614 = false;
                                                v3615 = size_t{};
                                            }

                                            size_t v3616;
                                            if (v3614)
                                            {
                                                v3616 = v3615;
                                            }
                                            else
                                            {
                                                v3616 = 8;
                                            }

                                            v3617 = true;
                                            v3618 = v3561;
                                            v3619 = true;
                                            v3620 = input.m_settings.m_routing.m_muted;
                                            v3621 = v3568;
                                            v3622 = v3574;
                                            v3623 = v3580;
                                            v3624 = v3586;
                                            v3625 = v3592;
                                            v3626 = v3598;
                                            v3627 = v3604;
                                            v3628 = v3610;
                                            v3629 = v3616;
                                        }
                                        else
                                        {
                                            v3617 = false;
                                            v3618 = static_cast<unsigned short>(0);
                                            v3619 = bool{};
                                            v3620 = static_cast<unsigned short>(0);
                                            v3621 = size_t{};
                                            v3622 = size_t{};
                                            v3623 = size_t{};
                                            v3624 = size_t{};
                                            v3625 = size_t{};
                                            v3626 = size_t{};
                                            v3627 = size_t{};
                                            v3628 = size_t{};
                                            v3629 = size_t{};
                                        }

                                        v3630 = v3617;
                                        v3631 = v3618;
                                        v3632 = v3619;
                                        v3633 = v3620;
                                        v3634 = v3621;
                                        v3635 = v3622;
                                        v3636 = v3623;
                                        v3637 = v3624;
                                        v3638 = v3625;
                                        v3639 = v3626;
                                        v3640 = v3627;
                                        v3641 = v3628;
                                        v3642 = v3629;
                                    }
                                    else
                                    {
                                        v3630 = false;
                                        v3631 = static_cast<unsigned short>(0);
                                        v3632 = bool{};
                                        v3633 = static_cast<unsigned short>(0);
                                        v3634 = size_t{};
                                        v3635 = size_t{};
                                        v3636 = size_t{};
                                        v3637 = size_t{};
                                        v3638 = size_t{};
                                        v3639 = size_t{};
                                        v3640 = size_t{};
                                        v3641 = size_t{};
                                        v3642 = size_t{};
                                    }

                                    v3643 = v3630;
                                    v3644 = v3631;
                                    v3645 = v3632;
                                    v3646 = v3633;
                                    v3647 = v3634;
                                    v3648 = v3635;
                                    v3649 = v3636;
                                    v3650 = v3637;
                                    v3651 = v3638;
                                    v3652 = v3639;
                                    v3653 = v3640;
                                    v3654 = v3641;
                                    v3655 = v3642;
                                }
                                else
                                {
                                    v3643 = false;
                                    v3644 = static_cast<unsigned short>(0);
                                    v3645 = bool{};
                                    v3646 = static_cast<unsigned short>(0);
                                    v3647 = size_t{};
                                    v3648 = size_t{};
                                    v3649 = size_t{};
                                    v3650 = size_t{};
                                    v3651 = size_t{};
                                    v3652 = size_t{};
                                    v3653 = size_t{};
                                    v3654 = size_t{};
                                    v3655 = size_t{};
                                }

                                v3656 = v3643;
                                v3657 = v3644;
                                v3658 = v3645;
                                v3659 = v3646;
                                v3660 = v3647;
                                v3661 = v3648;
                                v3662 = v3649;
                                v3663 = v3650;
                                v3664 = v3651;
                                v3665 = v3652;
                                v3666 = v3653;
                                v3667 = v3654;
                                v3668 = v3655;
                            }
                            else
                            {
                                v3656 = false;
                                v3657 = static_cast<unsigned short>(0);
                                v3658 = bool{};
                                v3659 = static_cast<unsigned short>(0);
                                v3660 = size_t{};
                                v3661 = size_t{};
                                v3662 = size_t{};
                                v3663 = size_t{};
                                v3664 = size_t{};
                                v3665 = size_t{};
                                v3666 = size_t{};
                                v3667 = size_t{};
                                v3668 = size_t{};
                            }

                            std::get<0>(v3342[v3343]) = v3656;
                            std::get<0>(std::get<1>(v3342[v3343])) = v3657;
                            std::get<1>(std::get<1>(v3342[v3343])) = v3658;
                            std::get<2>(std::get<1>(v3342[v3343])) = v3659;
                            std::get<3>(std::get<1>(v3342[v3343]))[0] = v3660;
                            std::get<3>(std::get<1>(v3342[v3343]))[1] = v3661;
                            std::get<3>(std::get<1>(v3342[v3343]))[2] = v3662;
                            std::get<3>(std::get<1>(v3342[v3343]))[3] = v3663;
                            std::get<3>(std::get<1>(v3342[v3343]))[4] = v3664;
                            std::get<3>(std::get<1>(v3342[v3343]))[5] = v3665;
                            std::get<3>(std::get<1>(v3342[v3343]))[6] = v3666;
                            std::get<3>(std::get<1>(v3342[v3343]))[7] = v3667;
                            std::get<3>(std::get<1>(v3342[v3343]))[8] = v3668;
                        }

                        std::array<std::tuple<bool, std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>>, 9> v3669;
                        for (std::size_t v3670 = 0; v3670 < 9; ++v3670)
                        {
                            const size_t v3671 = (static_cast<size_t>(v3670) / static_cast<size_t>(3));
                            const size_t v3672 = (static_cast<size_t>(0) + static_cast<size_t>(v3671));
                            bool v3703;
                            std::uint8_t v3704;
                            std::uint8_t v3705;
                            std::uint8_t v3706;
                            std::uint8_t v3707;
                            std::uint8_t v3708;
                            std::uint8_t v3709;
                            size_t v3710;
                            size_t v3711;
                            std::int64_t v3712;
                            double v3713;
                            std::int64_t v3714;
                            if (std::get<0>(v3342[v3329[v3672]]))
                            {
                                bool v3673;
                                if (((((std::get<0>(std::get<1>(v3342[v3329[v3672]]))) >> v3670) & 1u) != 0))
                                {
                                    v3673 = std::get<1>(std::get<1>(v3342[v3329[v3672]]));
                                }
                                else
                                {
                                    v3673 = false;
                                }

                                bool v3675;
                                if (v3673)
                                {
                                    const bool v3674 = !((((std::get<2>(std::get<1>(v3342[v3329[v3672]]))) >> v3670) & 1u) != 0);
                                    v3675 = v3674;
                                }
                                else
                                {
                                    v3675 = false;
                                }

                                const bool v3676 = (v3675 == true);
                                bool v3691;
                                std::uint8_t v3692;
                                std::uint8_t v3693;
                                std::uint8_t v3694;
                                std::uint8_t v3695;
                                std::uint8_t v3696;
                                std::uint8_t v3697;
                                size_t v3698;
                                size_t v3699;
                                std::int64_t v3700;
                                double v3701;
                                std::int64_t v3702;
                                if (v3676)
                                {
                                    const size_t v3677 = (static_cast<size_t>(2) * static_cast<size_t>(v3672));
                                    const size_t v3678 = (static_cast<size_t>(v3677) + static_cast<size_t>(0));
                                    bool v3679;
                                    std::uint8_t v3680;
                                    std::uint8_t v3681;
                                    std::uint8_t v3682;
                                    std::uint8_t v3683;
                                    std::uint8_t v3684;
                                    std::uint8_t v3685;
                                    size_t v3686;
                                    size_t v3687;
                                    std::int64_t v3688;
                                    double v3689;
                                    std::int64_t v3690;
                                    if (std::get<0>(v2979[v2966[v3678]]))
                                    {
                                        v3679 = true;
                                        v3680 = std::get<0>(std::get<0>(std::get<2>(std::get<1>(v2979[v2966[v3678]])[std::get<3>(std::get<1>(v3342[v3329[v3672]]))[v3670]])))[0];
                                        v3681 = std::get<0>(std::get<0>(std::get<2>(std::get<1>(v2979[v2966[v3678]])[std::get<3>(std::get<1>(v3342[v3329[v3672]]))[v3670]])))[1];
                                        v3682 = std::get<0>(std::get<0>(std::get<2>(std::get<1>(v2979[v2966[v3678]])[std::get<3>(std::get<1>(v3342[v3329[v3672]]))[v3670]])))[2];
                                        v3683 = std::get<1>(std::get<0>(std::get<2>(std::get<1>(v2979[v2966[v3678]])[std::get<3>(std::get<1>(v3342[v3329[v3672]]))[v3670]])))[0];
                                        v3684 = std::get<1>(std::get<0>(std::get<2>(std::get<1>(v2979[v2966[v3678]])[std::get<3>(std::get<1>(v3342[v3329[v3672]]))[v3670]])))[1];
                                        v3685 = std::get<1>(std::get<0>(std::get<2>(std::get<1>(v2979[v2966[v3678]])[std::get<3>(std::get<1>(v3342[v3329[v3672]]))[v3670]])))[2];
                                        v3686 = std::get<0>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2979[v2966[v3678]])[std::get<3>(std::get<1>(v3342[v3329[v3672]]))[v3670]]))));
                                        v3687 = std::get<1>(std::get<0>(std::get<1>(std::get<2>(std::get<1>(v2979[v2966[v3678]])[std::get<3>(std::get<1>(v3342[v3329[v3672]]))[v3670]]))));
                                        v3688 = std::get<1>(std::get<1>(std::get<2>(std::get<1>(v2979[v2966[v3678]])[std::get<3>(std::get<1>(v3342[v3329[v3672]]))[v3670]])));
                                        v3689 = std::get<2>(std::get<1>(std::get<2>(std::get<1>(v2979[v2966[v3678]])[std::get<3>(std::get<1>(v3342[v3329[v3672]]))[v3670]])));
                                        v3690 = input.m_settings.m_octaveOffset[v3670];
                                    }
                                    else
                                    {
                                        v3679 = false;
                                        v3680 = std::uint8_t{};
                                        v3681 = std::uint8_t{};
                                        v3682 = std::uint8_t{};
                                        v3683 = std::uint8_t{};
                                        v3684 = std::uint8_t{};
                                        v3685 = std::uint8_t{};
                                        v3686 = size_t{};
                                        v3687 = size_t{};
                                        v3688 = std::int64_t{};
                                        v3689 = double{};
                                        v3690 = std::int64_t{};
                                    }

                                    v3691 = v3679;
                                    v3692 = v3680;
                                    v3693 = v3681;
                                    v3694 = v3682;
                                    v3695 = v3683;
                                    v3696 = v3684;
                                    v3697 = v3685;
                                    v3698 = v3686;
                                    v3699 = v3687;
                                    v3700 = v3688;
                                    v3701 = v3689;
                                    v3702 = v3690;
                                }
                                else
                                {
                                    v3691 = false;
                                    v3692 = std::uint8_t{};
                                    v3693 = std::uint8_t{};
                                    v3694 = std::uint8_t{};
                                    v3695 = std::uint8_t{};
                                    v3696 = std::uint8_t{};
                                    v3697 = std::uint8_t{};
                                    v3698 = size_t{};
                                    v3699 = size_t{};
                                    v3700 = std::int64_t{};
                                    v3701 = double{};
                                    v3702 = std::int64_t{};
                                }

                                v3703 = v3691;
                                v3704 = v3692;
                                v3705 = v3693;
                                v3706 = v3694;
                                v3707 = v3695;
                                v3708 = v3696;
                                v3709 = v3697;
                                v3710 = v3698;
                                v3711 = v3699;
                                v3712 = v3700;
                                v3713 = v3701;
                                v3714 = v3702;
                            }
                            else
                            {
                                v3703 = false;
                                v3704 = std::uint8_t{};
                                v3705 = std::uint8_t{};
                                v3706 = std::uint8_t{};
                                v3707 = std::uint8_t{};
                                v3708 = std::uint8_t{};
                                v3709 = std::uint8_t{};
                                v3710 = size_t{};
                                v3711 = size_t{};
                                v3712 = std::int64_t{};
                                v3713 = double{};
                                v3714 = std::int64_t{};
                            }

                            std::get<0>(v3669[v3670]) = v3703;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3669[v3670]))))[0] = v3704;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3669[v3670]))))[1] = v3705;
                            std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3669[v3670]))))[2] = v3706;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3669[v3670]))))[0] = v3707;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3669[v3670]))))[1] = v3708;
                            std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3669[v3670]))))[2] = v3709;
                            std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3669[v3670]))))) = v3710;
                            std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3669[v3670]))))) = v3711;
                            std::get<1>(std::get<1>(std::get<0>(std::get<1>(v3669[v3670])))) = v3712;
                            std::get<2>(std::get<1>(std::get<0>(std::get<1>(v3669[v3670])))) = v3713;
                            std::get<1>(std::get<1>(v3669[v3670])) = v3714;
                        }

                        std::array<std::tuple<bool, std::tuple<std::int64_t, std::tuple<unsigned short, bool, unsigned short, std::array<size_t, 9>>>>, 3> v3715;
                        for (std::size_t v3716 = 0; v3716 < 3; ++v3716)
                        {
                            const size_t v3717 = (static_cast<size_t>(3) + static_cast<size_t>(v3716));
                            bool v3732;
                            std::int64_t v3733;
                            unsigned short v3734;
                            bool v3735;
                            unsigned short v3736;
                            size_t v3737;
                            size_t v3738;
                            size_t v3739;
                            size_t v3740;
                            size_t v3741;
                            size_t v3742;
                            size_t v3743;
                            size_t v3744;
                            size_t v3745;
                            if (std::get<0>(v2939[v3717]))
                            {
                                bool v3718;
                                std::int64_t v3719;
                                unsigned short v3720;
                                bool v3721;
                                unsigned short v3722;
                                size_t v3723;
                                size_t v3724;
                                size_t v3725;
                                size_t v3726;
                                size_t v3727;
                                size_t v3728;
                                size_t v3729;
                                size_t v3730;
                                size_t v3731;
                                if (std::get<0>(v3342[v3329[v3717]]))
                                {
                                    v3718 = true;
                                    v3719 = std::get<1>(v2939[v3717]);
                                    v3720 = std::get<0>(std::get<1>(v3342[v3329[v3717]]));
                                    v3721 = std::get<1>(std::get<1>(v3342[v3329[v3717]]));
                                    v3722 = std::get<2>(std::get<1>(v3342[v3329[v3717]]));
                                    v3723 = std::get<3>(std::get<1>(v3342[v3329[v3717]]))[0];
                                    v3724 = std::get<3>(std::get<1>(v3342[v3329[v3717]]))[1];
                                    v3725 = std::get<3>(std::get<1>(v3342[v3329[v3717]]))[2];
                                    v3726 = std::get<3>(std::get<1>(v3342[v3329[v3717]]))[3];
                                    v3727 = std::get<3>(std::get<1>(v3342[v3329[v3717]]))[4];
                                    v3728 = std::get<3>(std::get<1>(v3342[v3329[v3717]]))[5];
                                    v3729 = std::get<3>(std::get<1>(v3342[v3329[v3717]]))[6];
                                    v3730 = std::get<3>(std::get<1>(v3342[v3329[v3717]]))[7];
                                    v3731 = std::get<3>(std::get<1>(v3342[v3329[v3717]]))[8];
                                }
                                else
                                {
                                    v3718 = false;
                                    v3719 = std::int64_t{};
                                    v3720 = static_cast<unsigned short>(0);
                                    v3721 = bool{};
                                    v3722 = static_cast<unsigned short>(0);
                                    v3723 = size_t{};
                                    v3724 = size_t{};
                                    v3725 = size_t{};
                                    v3726 = size_t{};
                                    v3727 = size_t{};
                                    v3728 = size_t{};
                                    v3729 = size_t{};
                                    v3730 = size_t{};
                                    v3731 = size_t{};
                                }

                                v3732 = v3718;
                                v3733 = v3719;
                                v3734 = v3720;
                                v3735 = v3721;
                                v3736 = v3722;
                                v3737 = v3723;
                                v3738 = v3724;
                                v3739 = v3725;
                                v3740 = v3726;
                                v3741 = v3727;
                                v3742 = v3728;
                                v3743 = v3729;
                                v3744 = v3730;
                                v3745 = v3731;
                            }
                            else
                            {
                                v3732 = false;
                                v3733 = std::int64_t{};
                                v3734 = static_cast<unsigned short>(0);
                                v3735 = bool{};
                                v3736 = static_cast<unsigned short>(0);
                                v3737 = size_t{};
                                v3738 = size_t{};
                                v3739 = size_t{};
                                v3740 = size_t{};
                                v3741 = size_t{};
                                v3742 = size_t{};
                                v3743 = size_t{};
                                v3744 = size_t{};
                                v3745 = size_t{};
                            }

                            std::get<0>(v3715[v3716]) = v3732;
                            std::get<0>(std::get<1>(v3715[v3716])) = v3733;
                            std::get<0>(std::get<1>(std::get<1>(v3715[v3716]))) = v3734;
                            std::get<1>(std::get<1>(std::get<1>(v3715[v3716]))) = v3735;
                            std::get<2>(std::get<1>(std::get<1>(v3715[v3716]))) = v3736;
                            std::get<3>(std::get<1>(std::get<1>(v3715[v3716])))[0] = v3737;
                            std::get<3>(std::get<1>(std::get<1>(v3715[v3716])))[1] = v3738;
                            std::get<3>(std::get<1>(std::get<1>(v3715[v3716])))[2] = v3739;
                            std::get<3>(std::get<1>(std::get<1>(v3715[v3716])))[3] = v3740;
                            std::get<3>(std::get<1>(std::get<1>(v3715[v3716])))[4] = v3741;
                            std::get<3>(std::get<1>(std::get<1>(v3715[v3716])))[5] = v3742;
                            std::get<3>(std::get<1>(std::get<1>(v3715[v3716])))[6] = v3743;
                            std::get<3>(std::get<1>(std::get<1>(v3715[v3716])))[7] = v3744;
                            std::get<3>(std::get<1>(std::get<1>(v3715[v3716])))[8] = v3745;
                        }

                        v3746 = v3669;
                        v3747 = v1927;
                        v3748 = v3715;
                    }

                    v3749 = v3746;
                    v3750 = v3747;
                    v3751 = v3748;
                }
                else
                {
                    v3749 = v1931;
                    v3750 = v1927;
                    v3751 = v1929;
                }

                v3752 = v3749;
                v3753 = v3750;
                v3754 = v3751;
            }
            else
            {
                v3752 = v1931;
                v3753 = v1927;
                v3754 = v1929;
            }

            std::array<std::tuple<bool, std::tuple<double, double>>, 9> v3755;
            for (std::size_t v3756 = 0; v3756 < 9; ++v3756)
            {
                const size_t v3757 = (static_cast<size_t>(v3756) / static_cast<size_t>(3));
                const bool v3758 = !input.m_sample.m_clockRunning;
                const bool v3759 = (v3758 == true);
                bool v3803;
                double v3804;
                double v3805;
                if (v3759)
                {
                    v3803 = false;
                    v3804 = double{};
                    v3805 = double{};
                }
                else
                {
                    bool v3800;
                    double v3801;
                    double v3802;
                    if (std::get<0>(v3754[v3757]))
                    {
                        bool v3760;
                        if (((((std::get<0>(std::get<1>(std::get<1>(v3754[v3757])))) >> v3756) & 1u) != 0))
                        {
                            v3760 = std::get<1>(std::get<1>(std::get<1>(v3754[v3757])));
                        }
                        else
                        {
                            v3760 = false;
                        }

                        bool v3762;
                        if (v3760)
                        {
                            const bool v3761 = !((((std::get<2>(std::get<1>(std::get<1>(v3754[v3757])))) >> v3756) & 1u) != 0);
                            v3762 = v3761;
                        }
                        else
                        {
                            v3762 = false;
                        }

                        const bool v3763 = (v3762 == true);
                        bool v3773;
                        double v3774;
                        double v3775;
                        if (v3763)
                        {
                            const double v3764 = static_cast<double>(std::get<0>(std::get<1>(v3754[v3757])));
                            const double v3765 = static_cast<double>(input.m_change.m_time.m_period[5]);
                            const double v3766 = (v3764 / v3765);
                            const std::int64_t v3767 = static_cast<std::int64_t>(v1862[v3757]);
                            const double v3768 = static_cast<double>(v3767);
                            const double v3769 = static_cast<double>(input.m_change.m_time.m_period[5]);
                            const double v3770 = (v3768 / v3769);
                            const double v3771 = (v3770 / 0x10000000000000p-51);
                            const double v3772 = (v3766 + v3771);
                            v3773 = true;
                            v3774 = v3766;
                            v3775 = v3772;
                        }
                        else
                        {
                            v3773 = false;
                            v3774 = double{};
                            v3775 = double{};
                        }

                        v3800 = v3773;
                        v3801 = v3774;
                        v3802 = v3775;
                    }
                    else
                    {
                        bool v3776;
                        if (v1926)
                        {
                            v3776 = std::get<0>(v3752[v3756]);
                        }
                        else
                        {
                            v3776 = false;
                        }

                        const bool v3777 = (v3776 == true);
                        bool v3797;
                        double v3798;
                        double v3799;
                        if (v3777)
                        {
                            bool v3787;
                            double v3788;
                            double v3789;
                            if (std::get<0>(v1894[v3757]))
                            {
                                const double v3778 = static_cast<double>(std::get<0>(std::get<1>(v1894[v3757])));
                                const double v3779 = static_cast<double>(input.m_change.m_time.m_period[5]);
                                const double v3780 = (v3778 / v3779);
                                const std::int64_t v3781 = static_cast<std::int64_t>(v1862[v3757]);
                                const double v3782 = static_cast<double>(v3781);
                                const double v3783 = static_cast<double>(input.m_change.m_time.m_period[5]);
                                const double v3784 = (v3782 / v3783);
                                const double v3785 = (v3784 / 0x10000000000000p-51);
                                const double v3786 = (v3780 + v3785);
                                v3787 = true;
                                v3788 = v3780;
                                v3789 = v3786;
                            }
                            else
                            {
                                v3787 = false;
                                v3788 = double{};
                                v3789 = double{};
                            }

                            v3797 = v3787;
                            v3798 = v3788;
                            v3799 = v3789;
                        }
                        else
                        {
                            const bool v3790 = (input.m_sample.m_started == true);
                            bool v3794;
                            double v3795;
                            double v3796;
                            if (v3790)
                            {
                                v3794 = false;
                                v3795 = double{};
                                v3796 = double{};
                            }
                            else
                            {
                                const bool v3791 = state.m_gateBounds[v3756].m_present;
                                const double v3792 = state.m_gateBounds[v3756].m_value.m_start;
                                const double v3793 = state.m_gateBounds[v3756].m_value.m_endExclusive;
                                v3794 = v3791;
                                v3795 = v3792;
                                v3796 = v3793;
                            }

                            v3797 = v3794;
                            v3798 = v3795;
                            v3799 = v3796;
                        }

                        v3800 = v3797;
                        v3801 = v3798;
                        v3802 = v3799;
                    }

                    v3803 = v3800;
                    v3804 = v3801;
                    v3805 = v3802;
                }

                std::get<0>(v3755[v3756]) = v3803;
                std::get<0>(std::get<1>(v3755[v3756])) = v3804;
                std::get<1>(std::get<1>(v3755[v3756])) = v3805;
            }

            std::array<std::tuple<bool, std::tuple<double, double>>, 9> v3806;
            for (std::size_t v3807 = 0; v3807 < 9; ++v3807)
            {
                const size_t v3808 = (static_cast<size_t>(v3807) / static_cast<size_t>(3));
                const bool v3809 = !input.m_sample.m_clockRunning;
                const bool v3810 = (v3809 == true);
                bool v3853;
                double v3854;
                double v3855;
                if (v3810)
                {
                    v3853 = false;
                    v3854 = double{};
                    v3855 = double{};
                }
                else
                {
                    bool v3850;
                    double v3851;
                    double v3852;
                    if (std::get<0>(v3754[v3808]))
                    {
                        bool v3811;
                        if (((((std::get<0>(std::get<1>(std::get<1>(v3754[v3808])))) >> v3807) & 1u) != 0))
                        {
                            v3811 = std::get<1>(std::get<1>(std::get<1>(v3754[v3808])));
                        }
                        else
                        {
                            v3811 = false;
                        }

                        const bool v3812 = (v3811 == true);
                        bool v3822;
                        double v3823;
                        double v3824;
                        if (v3812)
                        {
                            const double v3813 = static_cast<double>(std::get<0>(std::get<1>(v3754[v3808])));
                            const double v3814 = static_cast<double>(input.m_change.m_time.m_period[5]);
                            const double v3815 = (v3813 / v3814);
                            const std::int64_t v3816 = static_cast<std::int64_t>(v1862[v3808]);
                            const double v3817 = static_cast<double>(v3816);
                            const double v3818 = static_cast<double>(input.m_change.m_time.m_period[5]);
                            const double v3819 = (v3817 / v3818);
                            const double v3820 = (v3819 / 0x10000000000000p-51);
                            const double v3821 = (v3815 + v3820);
                            v3822 = true;
                            v3823 = v3815;
                            v3824 = v3821;
                        }
                        else
                        {
                            v3822 = false;
                            v3823 = double{};
                            v3824 = double{};
                        }

                        v3850 = v3822;
                        v3851 = v3823;
                        v3852 = v3824;
                    }
                    else
                    {
                        bool v3825;
                        if (v1926)
                        {
                            v3825 = v3753[v3807];
                        }
                        else
                        {
                            v3825 = false;
                        }

                        bool v3826;
                        if (v3825)
                        {
                            v3826 = std::get<0>(v1894[v3808]);
                        }
                        else
                        {
                            v3826 = false;
                        }

                        const bool v3827 = (v3826 == true);
                        bool v3847;
                        double v3848;
                        double v3849;
                        if (v3827)
                        {
                            bool v3837;
                            double v3838;
                            double v3839;
                            if (std::get<0>(v1894[v3808]))
                            {
                                const double v3828 = static_cast<double>(std::get<0>(std::get<1>(v1894[v3808])));
                                const double v3829 = static_cast<double>(input.m_change.m_time.m_period[5]);
                                const double v3830 = (v3828 / v3829);
                                const std::int64_t v3831 = static_cast<std::int64_t>(v1862[v3808]);
                                const double v3832 = static_cast<double>(v3831);
                                const double v3833 = static_cast<double>(input.m_change.m_time.m_period[5]);
                                const double v3834 = (v3832 / v3833);
                                const double v3835 = (v3834 / 0x10000000000000p-51);
                                const double v3836 = (v3830 + v3835);
                                v3837 = true;
                                v3838 = v3830;
                                v3839 = v3836;
                            }
                            else
                            {
                                v3837 = false;
                                v3838 = double{};
                                v3839 = double{};
                            }

                            v3847 = v3837;
                            v3848 = v3838;
                            v3849 = v3839;
                        }
                        else
                        {
                            const bool v3840 = (input.m_sample.m_started == true);
                            bool v3844;
                            double v3845;
                            double v3846;
                            if (v3840)
                            {
                                v3844 = false;
                                v3845 = double{};
                                v3846 = double{};
                            }
                            else
                            {
                                const bool v3841 = state.m_preGateBounds[v3807].m_present;
                                const double v3842 = state.m_preGateBounds[v3807].m_value.m_start;
                                const double v3843 = state.m_preGateBounds[v3807].m_value.m_endExclusive;
                                v3844 = v3841;
                                v3845 = v3842;
                                v3846 = v3843;
                            }

                            v3847 = v3844;
                            v3848 = v3845;
                            v3849 = v3846;
                        }

                        v3850 = v3847;
                        v3851 = v3848;
                        v3852 = v3849;
                    }

                    v3853 = v3850;
                    v3854 = v3851;
                    v3855 = v3852;
                }

                std::get<0>(v3806[v3807]) = v3853;
                std::get<0>(std::get<1>(v3806[v3807])) = v3854;
                std::get<1>(std::get<1>(v3806[v3807])) = v3855;
            }

            std::array<std::tuple<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>, std::int64_t>, 9> v3856;
            for (std::size_t v3857 = 0; v3857 < 9; ++v3857)
            {
                std::uint8_t v3869;
                std::uint8_t v3870;
                std::uint8_t v3871;
                std::uint8_t v3872;
                std::uint8_t v3873;
                std::uint8_t v3874;
                size_t v3875;
                size_t v3876;
                std::int64_t v3877;
                double v3878;
                std::int64_t v3879;
                if (std::get<0>(v3752[v3857]))
                {
                    v3869 = std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3752[v3857]))))[0];
                    v3870 = std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3752[v3857]))))[1];
                    v3871 = std::get<0>(std::get<0>(std::get<0>(std::get<1>(v3752[v3857]))))[2];
                    v3872 = std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3752[v3857]))))[0];
                    v3873 = std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3752[v3857]))))[1];
                    v3874 = std::get<1>(std::get<0>(std::get<0>(std::get<1>(v3752[v3857]))))[2];
                    v3875 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3752[v3857])))));
                    v3876 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(std::get<1>(v3752[v3857])))));
                    v3877 = std::get<1>(std::get<1>(std::get<0>(std::get<1>(v3752[v3857]))));
                    v3878 = std::get<2>(std::get<1>(std::get<0>(std::get<1>(v3752[v3857]))));
                    v3879 = std::get<1>(std::get<1>(v3752[v3857]));
                }
                else
                {
                    const std::uint8_t v3858 = state.m_heldNote[v3857].m_pitch.m_selectedSection.m_high[0];
                    const std::uint8_t v3859 = state.m_heldNote[v3857].m_pitch.m_selectedSection.m_high[1];
                    const std::uint8_t v3860 = state.m_heldNote[v3857].m_pitch.m_selectedSection.m_high[2];
                    const std::uint8_t v3861 = state.m_heldNote[v3857].m_pitch.m_selectedSection.m_total[0];
                    const std::uint8_t v3862 = state.m_heldNote[v3857].m_pitch.m_selectedSection.m_total[1];
                    const std::uint8_t v3863 = state.m_heldNote[v3857].m_pitch.m_selectedSection.m_total[2];
                    const size_t v3864 = state.m_heldNote[v3857].m_pitch.m_value.m_fraction.m_numerator;
                    const size_t v3865 = state.m_heldNote[v3857].m_pitch.m_value.m_fraction.m_denominator;
                    const std::int64_t v3866 = state.m_heldNote[v3857].m_pitch.m_value.m_octave;
                    const double v3867 = state.m_heldNote[v3857].m_pitch.m_value.m_fractionOctaves;
                    const std::int64_t v3868 = state.m_heldNote[v3857].m_octave;
                    v3869 = v3858;
                    v3870 = v3859;
                    v3871 = v3860;
                    v3872 = v3861;
                    v3873 = v3862;
                    v3874 = v3863;
                    v3875 = v3864;
                    v3876 = v3865;
                    v3877 = v3866;
                    v3878 = v3867;
                    v3879 = v3868;
                }

                std::get<0>(std::get<0>(std::get<0>(v3856[v3857])))[0] = v3869;
                std::get<0>(std::get<0>(std::get<0>(v3856[v3857])))[1] = v3870;
                std::get<0>(std::get<0>(std::get<0>(v3856[v3857])))[2] = v3871;
                std::get<1>(std::get<0>(std::get<0>(v3856[v3857])))[0] = v3872;
                std::get<1>(std::get<0>(std::get<0>(v3856[v3857])))[1] = v3873;
                std::get<1>(std::get<0>(std::get<0>(v3856[v3857])))[2] = v3874;
                std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3856[v3857])))) = v3875;
                std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3856[v3857])))) = v3876;
                std::get<1>(std::get<1>(std::get<0>(v3856[v3857]))) = v3877;
                std::get<2>(std::get<1>(std::get<0>(v3856[v3857]))) = v3878;
                std::get<1>(v3856[v3857]) = v3879;
            }

            const std::uint8_t v3880 = std::get<0>(std::get<0>(std::get<0>(v3856[0])))[0];
            const std::uint8_t v3881 = std::get<0>(std::get<0>(std::get<0>(v3856[0])))[1];
            const std::uint8_t v3882 = std::get<0>(std::get<0>(std::get<0>(v3856[0])))[2];
            const std::uint8_t v3883 = std::get<1>(std::get<0>(std::get<0>(v3856[0])))[0];
            const std::uint8_t v3884 = std::get<1>(std::get<0>(std::get<0>(v3856[0])))[1];
            const std::uint8_t v3885 = std::get<1>(std::get<0>(std::get<0>(v3856[0])))[2];
            const size_t v3886 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3856[0]))));
            const size_t v3887 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3856[0]))));
            const std::int64_t v3888 = std::get<1>(std::get<1>(std::get<0>(v3856[0])));
            const double v3889 = std::get<2>(std::get<1>(std::get<0>(v3856[0])));
            const std::int64_t v3890 = std::get<1>(v3856[0]);
            const std::uint8_t v3891 = std::get<0>(std::get<0>(std::get<0>(v3856[1])))[0];
            const std::uint8_t v3892 = std::get<0>(std::get<0>(std::get<0>(v3856[1])))[1];
            const std::uint8_t v3893 = std::get<0>(std::get<0>(std::get<0>(v3856[1])))[2];
            const std::uint8_t v3894 = std::get<1>(std::get<0>(std::get<0>(v3856[1])))[0];
            const std::uint8_t v3895 = std::get<1>(std::get<0>(std::get<0>(v3856[1])))[1];
            const std::uint8_t v3896 = std::get<1>(std::get<0>(std::get<0>(v3856[1])))[2];
            const size_t v3897 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3856[1]))));
            const size_t v3898 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3856[1]))));
            const std::int64_t v3899 = std::get<1>(std::get<1>(std::get<0>(v3856[1])));
            const double v3900 = std::get<2>(std::get<1>(std::get<0>(v3856[1])));
            const std::int64_t v3901 = std::get<1>(v3856[1]);
            const std::uint8_t v3902 = std::get<0>(std::get<0>(std::get<0>(v3856[2])))[0];
            const std::uint8_t v3903 = std::get<0>(std::get<0>(std::get<0>(v3856[2])))[1];
            const std::uint8_t v3904 = std::get<0>(std::get<0>(std::get<0>(v3856[2])))[2];
            const std::uint8_t v3905 = std::get<1>(std::get<0>(std::get<0>(v3856[2])))[0];
            const std::uint8_t v3906 = std::get<1>(std::get<0>(std::get<0>(v3856[2])))[1];
            const std::uint8_t v3907 = std::get<1>(std::get<0>(std::get<0>(v3856[2])))[2];
            const size_t v3908 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3856[2]))));
            const size_t v3909 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3856[2]))));
            const std::int64_t v3910 = std::get<1>(std::get<1>(std::get<0>(v3856[2])));
            const double v3911 = std::get<2>(std::get<1>(std::get<0>(v3856[2])));
            const std::int64_t v3912 = std::get<1>(v3856[2]);
            const std::uint8_t v3913 = std::get<0>(std::get<0>(std::get<0>(v3856[3])))[0];
            const std::uint8_t v3914 = std::get<0>(std::get<0>(std::get<0>(v3856[3])))[1];
            const std::uint8_t v3915 = std::get<0>(std::get<0>(std::get<0>(v3856[3])))[2];
            const std::uint8_t v3916 = std::get<1>(std::get<0>(std::get<0>(v3856[3])))[0];
            const std::uint8_t v3917 = std::get<1>(std::get<0>(std::get<0>(v3856[3])))[1];
            const std::uint8_t v3918 = std::get<1>(std::get<0>(std::get<0>(v3856[3])))[2];
            const size_t v3919 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3856[3]))));
            const size_t v3920 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3856[3]))));
            const std::int64_t v3921 = std::get<1>(std::get<1>(std::get<0>(v3856[3])));
            const double v3922 = std::get<2>(std::get<1>(std::get<0>(v3856[3])));
            const std::int64_t v3923 = std::get<1>(v3856[3]);
            const std::uint8_t v3924 = std::get<0>(std::get<0>(std::get<0>(v3856[4])))[0];
            const std::uint8_t v3925 = std::get<0>(std::get<0>(std::get<0>(v3856[4])))[1];
            const std::uint8_t v3926 = std::get<0>(std::get<0>(std::get<0>(v3856[4])))[2];
            const std::uint8_t v3927 = std::get<1>(std::get<0>(std::get<0>(v3856[4])))[0];
            const std::uint8_t v3928 = std::get<1>(std::get<0>(std::get<0>(v3856[4])))[1];
            const std::uint8_t v3929 = std::get<1>(std::get<0>(std::get<0>(v3856[4])))[2];
            const size_t v3930 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3856[4]))));
            const size_t v3931 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3856[4]))));
            const std::int64_t v3932 = std::get<1>(std::get<1>(std::get<0>(v3856[4])));
            const double v3933 = std::get<2>(std::get<1>(std::get<0>(v3856[4])));
            const std::int64_t v3934 = std::get<1>(v3856[4]);
            const std::uint8_t v3935 = std::get<0>(std::get<0>(std::get<0>(v3856[5])))[0];
            const std::uint8_t v3936 = std::get<0>(std::get<0>(std::get<0>(v3856[5])))[1];
            const std::uint8_t v3937 = std::get<0>(std::get<0>(std::get<0>(v3856[5])))[2];
            const std::uint8_t v3938 = std::get<1>(std::get<0>(std::get<0>(v3856[5])))[0];
            const std::uint8_t v3939 = std::get<1>(std::get<0>(std::get<0>(v3856[5])))[1];
            const std::uint8_t v3940 = std::get<1>(std::get<0>(std::get<0>(v3856[5])))[2];
            const size_t v3941 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3856[5]))));
            const size_t v3942 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3856[5]))));
            const std::int64_t v3943 = std::get<1>(std::get<1>(std::get<0>(v3856[5])));
            const double v3944 = std::get<2>(std::get<1>(std::get<0>(v3856[5])));
            const std::int64_t v3945 = std::get<1>(v3856[5]);
            const std::uint8_t v3946 = std::get<0>(std::get<0>(std::get<0>(v3856[6])))[0];
            const std::uint8_t v3947 = std::get<0>(std::get<0>(std::get<0>(v3856[6])))[1];
            const std::uint8_t v3948 = std::get<0>(std::get<0>(std::get<0>(v3856[6])))[2];
            const std::uint8_t v3949 = std::get<1>(std::get<0>(std::get<0>(v3856[6])))[0];
            const std::uint8_t v3950 = std::get<1>(std::get<0>(std::get<0>(v3856[6])))[1];
            const std::uint8_t v3951 = std::get<1>(std::get<0>(std::get<0>(v3856[6])))[2];
            const size_t v3952 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3856[6]))));
            const size_t v3953 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3856[6]))));
            const std::int64_t v3954 = std::get<1>(std::get<1>(std::get<0>(v3856[6])));
            const double v3955 = std::get<2>(std::get<1>(std::get<0>(v3856[6])));
            const std::int64_t v3956 = std::get<1>(v3856[6]);
            const std::uint8_t v3957 = std::get<0>(std::get<0>(std::get<0>(v3856[7])))[0];
            const std::uint8_t v3958 = std::get<0>(std::get<0>(std::get<0>(v3856[7])))[1];
            const std::uint8_t v3959 = std::get<0>(std::get<0>(std::get<0>(v3856[7])))[2];
            const std::uint8_t v3960 = std::get<1>(std::get<0>(std::get<0>(v3856[7])))[0];
            const std::uint8_t v3961 = std::get<1>(std::get<0>(std::get<0>(v3856[7])))[1];
            const std::uint8_t v3962 = std::get<1>(std::get<0>(std::get<0>(v3856[7])))[2];
            const size_t v3963 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3856[7]))));
            const size_t v3964 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3856[7]))));
            const std::int64_t v3965 = std::get<1>(std::get<1>(std::get<0>(v3856[7])));
            const double v3966 = std::get<2>(std::get<1>(std::get<0>(v3856[7])));
            const std::int64_t v3967 = std::get<1>(v3856[7]);
            const std::uint8_t v3968 = std::get<0>(std::get<0>(std::get<0>(v3856[8])))[0];
            const std::uint8_t v3969 = std::get<0>(std::get<0>(std::get<0>(v3856[8])))[1];
            const std::uint8_t v3970 = std::get<0>(std::get<0>(std::get<0>(v3856[8])))[2];
            const std::uint8_t v3971 = std::get<1>(std::get<0>(std::get<0>(v3856[8])))[0];
            const std::uint8_t v3972 = std::get<1>(std::get<0>(std::get<0>(v3856[8])))[1];
            const std::uint8_t v3973 = std::get<1>(std::get<0>(std::get<0>(v3856[8])))[2];
            const size_t v3974 = std::get<0>(std::get<0>(std::get<1>(std::get<0>(v3856[8]))));
            const size_t v3975 = std::get<1>(std::get<0>(std::get<1>(std::get<0>(v3856[8]))));
            const std::int64_t v3976 = std::get<1>(std::get<1>(std::get<0>(v3856[8])));
            const double v3977 = std::get<2>(std::get<1>(std::get<0>(v3856[8])));
            const std::int64_t v3978 = std::get<1>(v3856[8]);
            const bool v3979 = std::get<0>(v3755[0]);
            const double v3980 = std::get<0>(std::get<1>(v3755[0]));
            const double v3981 = std::get<1>(std::get<1>(v3755[0]));
            const bool v3982 = std::get<0>(v3755[1]);
            const double v3983 = std::get<0>(std::get<1>(v3755[1]));
            const double v3984 = std::get<1>(std::get<1>(v3755[1]));
            const bool v3985 = std::get<0>(v3755[2]);
            const double v3986 = std::get<0>(std::get<1>(v3755[2]));
            const double v3987 = std::get<1>(std::get<1>(v3755[2]));
            const bool v3988 = std::get<0>(v3755[3]);
            const double v3989 = std::get<0>(std::get<1>(v3755[3]));
            const double v3990 = std::get<1>(std::get<1>(v3755[3]));
            const bool v3991 = std::get<0>(v3755[4]);
            const double v3992 = std::get<0>(std::get<1>(v3755[4]));
            const double v3993 = std::get<1>(std::get<1>(v3755[4]));
            const bool v3994 = std::get<0>(v3755[5]);
            const double v3995 = std::get<0>(std::get<1>(v3755[5]));
            const double v3996 = std::get<1>(std::get<1>(v3755[5]));
            const bool v3997 = std::get<0>(v3755[6]);
            const double v3998 = std::get<0>(std::get<1>(v3755[6]));
            const double v3999 = std::get<1>(std::get<1>(v3755[6]));
            const bool v4000 = std::get<0>(v3755[7]);
            const double v4001 = std::get<0>(std::get<1>(v3755[7]));
            const double v4002 = std::get<1>(std::get<1>(v3755[7]));
            const bool v4003 = std::get<0>(v3755[8]);
            const double v4004 = std::get<0>(std::get<1>(v3755[8]));
            const double v4005 = std::get<1>(std::get<1>(v3755[8]));
            const bool v4006 = std::get<0>(v3806[0]);
            const double v4007 = std::get<0>(std::get<1>(v3806[0]));
            const double v4008 = std::get<1>(std::get<1>(v3806[0]));
            const bool v4009 = std::get<0>(v3806[1]);
            const double v4010 = std::get<0>(std::get<1>(v3806[1]));
            const double v4011 = std::get<1>(std::get<1>(v3806[1]));
            const bool v4012 = std::get<0>(v3806[2]);
            const double v4013 = std::get<0>(std::get<1>(v3806[2]));
            const double v4014 = std::get<1>(std::get<1>(v3806[2]));
            const bool v4015 = std::get<0>(v3806[3]);
            const double v4016 = std::get<0>(std::get<1>(v3806[3]));
            const double v4017 = std::get<1>(std::get<1>(v3806[3]));
            const bool v4018 = std::get<0>(v3806[4]);
            const double v4019 = std::get<0>(std::get<1>(v3806[4]));
            const double v4020 = std::get<1>(std::get<1>(v3806[4]));
            const bool v4021 = std::get<0>(v3806[5]);
            const double v4022 = std::get<0>(std::get<1>(v3806[5]));
            const double v4023 = std::get<1>(std::get<1>(v3806[5]));
            const bool v4024 = std::get<0>(v3806[6]);
            const double v4025 = std::get<0>(std::get<1>(v3806[6]));
            const double v4026 = std::get<1>(std::get<1>(v3806[6]));
            const bool v4027 = std::get<0>(v3806[7]);
            const double v4028 = std::get<0>(std::get<1>(v3806[7]));
            const double v4029 = std::get<1>(std::get<1>(v3806[7]));
            const bool v4030 = std::get<0>(v3806[8]);
            const double v4031 = std::get<0>(std::get<1>(v3806[8]));
            const double v4032 = std::get<1>(std::get<1>(v3806[8]));
            state.m_heldNote[0].m_pitch.m_selectedSection.m_high[0] = v3880;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_high[1] = v3881;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_high[2] = v3882;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_total[0] = v3883;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_total[1] = v3884;
            state.m_heldNote[0].m_pitch.m_selectedSection.m_total[2] = v3885;
            state.m_heldNote[0].m_pitch.m_value.m_fraction.m_numerator = v3886;
            state.m_heldNote[0].m_pitch.m_value.m_fraction.m_denominator = v3887;
            state.m_heldNote[0].m_pitch.m_value.m_octave = v3888;
            state.m_heldNote[0].m_pitch.m_value.m_fractionOctaves = v3889;
            state.m_heldNote[0].m_octave = v3890;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_high[0] = v3891;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_high[1] = v3892;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_high[2] = v3893;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_total[0] = v3894;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_total[1] = v3895;
            state.m_heldNote[1].m_pitch.m_selectedSection.m_total[2] = v3896;
            state.m_heldNote[1].m_pitch.m_value.m_fraction.m_numerator = v3897;
            state.m_heldNote[1].m_pitch.m_value.m_fraction.m_denominator = v3898;
            state.m_heldNote[1].m_pitch.m_value.m_octave = v3899;
            state.m_heldNote[1].m_pitch.m_value.m_fractionOctaves = v3900;
            state.m_heldNote[1].m_octave = v3901;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_high[0] = v3902;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_high[1] = v3903;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_high[2] = v3904;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_total[0] = v3905;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_total[1] = v3906;
            state.m_heldNote[2].m_pitch.m_selectedSection.m_total[2] = v3907;
            state.m_heldNote[2].m_pitch.m_value.m_fraction.m_numerator = v3908;
            state.m_heldNote[2].m_pitch.m_value.m_fraction.m_denominator = v3909;
            state.m_heldNote[2].m_pitch.m_value.m_octave = v3910;
            state.m_heldNote[2].m_pitch.m_value.m_fractionOctaves = v3911;
            state.m_heldNote[2].m_octave = v3912;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_high[0] = v3913;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_high[1] = v3914;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_high[2] = v3915;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_total[0] = v3916;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_total[1] = v3917;
            state.m_heldNote[3].m_pitch.m_selectedSection.m_total[2] = v3918;
            state.m_heldNote[3].m_pitch.m_value.m_fraction.m_numerator = v3919;
            state.m_heldNote[3].m_pitch.m_value.m_fraction.m_denominator = v3920;
            state.m_heldNote[3].m_pitch.m_value.m_octave = v3921;
            state.m_heldNote[3].m_pitch.m_value.m_fractionOctaves = v3922;
            state.m_heldNote[3].m_octave = v3923;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_high[0] = v3924;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_high[1] = v3925;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_high[2] = v3926;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_total[0] = v3927;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_total[1] = v3928;
            state.m_heldNote[4].m_pitch.m_selectedSection.m_total[2] = v3929;
            state.m_heldNote[4].m_pitch.m_value.m_fraction.m_numerator = v3930;
            state.m_heldNote[4].m_pitch.m_value.m_fraction.m_denominator = v3931;
            state.m_heldNote[4].m_pitch.m_value.m_octave = v3932;
            state.m_heldNote[4].m_pitch.m_value.m_fractionOctaves = v3933;
            state.m_heldNote[4].m_octave = v3934;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_high[0] = v3935;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_high[1] = v3936;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_high[2] = v3937;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_total[0] = v3938;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_total[1] = v3939;
            state.m_heldNote[5].m_pitch.m_selectedSection.m_total[2] = v3940;
            state.m_heldNote[5].m_pitch.m_value.m_fraction.m_numerator = v3941;
            state.m_heldNote[5].m_pitch.m_value.m_fraction.m_denominator = v3942;
            state.m_heldNote[5].m_pitch.m_value.m_octave = v3943;
            state.m_heldNote[5].m_pitch.m_value.m_fractionOctaves = v3944;
            state.m_heldNote[5].m_octave = v3945;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_high[0] = v3946;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_high[1] = v3947;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_high[2] = v3948;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_total[0] = v3949;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_total[1] = v3950;
            state.m_heldNote[6].m_pitch.m_selectedSection.m_total[2] = v3951;
            state.m_heldNote[6].m_pitch.m_value.m_fraction.m_numerator = v3952;
            state.m_heldNote[6].m_pitch.m_value.m_fraction.m_denominator = v3953;
            state.m_heldNote[6].m_pitch.m_value.m_octave = v3954;
            state.m_heldNote[6].m_pitch.m_value.m_fractionOctaves = v3955;
            state.m_heldNote[6].m_octave = v3956;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_high[0] = v3957;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_high[1] = v3958;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_high[2] = v3959;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_total[0] = v3960;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_total[1] = v3961;
            state.m_heldNote[7].m_pitch.m_selectedSection.m_total[2] = v3962;
            state.m_heldNote[7].m_pitch.m_value.m_fraction.m_numerator = v3963;
            state.m_heldNote[7].m_pitch.m_value.m_fraction.m_denominator = v3964;
            state.m_heldNote[7].m_pitch.m_value.m_octave = v3965;
            state.m_heldNote[7].m_pitch.m_value.m_fractionOctaves = v3966;
            state.m_heldNote[7].m_octave = v3967;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_high[0] = v3968;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_high[1] = v3969;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_high[2] = v3970;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_total[0] = v3971;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_total[1] = v3972;
            state.m_heldNote[8].m_pitch.m_selectedSection.m_total[2] = v3973;
            state.m_heldNote[8].m_pitch.m_value.m_fraction.m_numerator = v3974;
            state.m_heldNote[8].m_pitch.m_value.m_fraction.m_denominator = v3975;
            state.m_heldNote[8].m_pitch.m_value.m_octave = v3976;
            state.m_heldNote[8].m_pitch.m_value.m_fractionOctaves = v3977;
            state.m_heldNote[8].m_octave = v3978;
            state.m_gateBounds[0].m_present = v3979;
            state.m_gateBounds[0].m_value.m_start = v3980;
            state.m_gateBounds[0].m_value.m_endExclusive = v3981;
            state.m_gateBounds[1].m_present = v3982;
            state.m_gateBounds[1].m_value.m_start = v3983;
            state.m_gateBounds[1].m_value.m_endExclusive = v3984;
            state.m_gateBounds[2].m_present = v3985;
            state.m_gateBounds[2].m_value.m_start = v3986;
            state.m_gateBounds[2].m_value.m_endExclusive = v3987;
            state.m_gateBounds[3].m_present = v3988;
            state.m_gateBounds[3].m_value.m_start = v3989;
            state.m_gateBounds[3].m_value.m_endExclusive = v3990;
            state.m_gateBounds[4].m_present = v3991;
            state.m_gateBounds[4].m_value.m_start = v3992;
            state.m_gateBounds[4].m_value.m_endExclusive = v3993;
            state.m_gateBounds[5].m_present = v3994;
            state.m_gateBounds[5].m_value.m_start = v3995;
            state.m_gateBounds[5].m_value.m_endExclusive = v3996;
            state.m_gateBounds[6].m_present = v3997;
            state.m_gateBounds[6].m_value.m_start = v3998;
            state.m_gateBounds[6].m_value.m_endExclusive = v3999;
            state.m_gateBounds[7].m_present = v4000;
            state.m_gateBounds[7].m_value.m_start = v4001;
            state.m_gateBounds[7].m_value.m_endExclusive = v4002;
            state.m_gateBounds[8].m_present = v4003;
            state.m_gateBounds[8].m_value.m_start = v4004;
            state.m_gateBounds[8].m_value.m_endExclusive = v4005;
            state.m_preGateBounds[0].m_present = v4006;
            state.m_preGateBounds[0].m_value.m_start = v4007;
            state.m_preGateBounds[0].m_value.m_endExclusive = v4008;
            state.m_preGateBounds[1].m_present = v4009;
            state.m_preGateBounds[1].m_value.m_start = v4010;
            state.m_preGateBounds[1].m_value.m_endExclusive = v4011;
            state.m_preGateBounds[2].m_present = v4012;
            state.m_preGateBounds[2].m_value.m_start = v4013;
            state.m_preGateBounds[2].m_value.m_endExclusive = v4014;
            state.m_preGateBounds[3].m_present = v4015;
            state.m_preGateBounds[3].m_value.m_start = v4016;
            state.m_preGateBounds[3].m_value.m_endExclusive = v4017;
            state.m_preGateBounds[4].m_present = v4018;
            state.m_preGateBounds[4].m_value.m_start = v4019;
            state.m_preGateBounds[4].m_value.m_endExclusive = v4020;
            state.m_preGateBounds[5].m_present = v4021;
            state.m_preGateBounds[5].m_value.m_start = v4022;
            state.m_preGateBounds[5].m_value.m_endExclusive = v4023;
            state.m_preGateBounds[6].m_present = v4024;
            state.m_preGateBounds[6].m_value.m_start = v4025;
            state.m_preGateBounds[6].m_value.m_endExclusive = v4026;
            state.m_preGateBounds[7].m_present = v4027;
            state.m_preGateBounds[7].m_value.m_start = v4028;
            state.m_preGateBounds[7].m_value.m_endExclusive = v4029;
            state.m_preGateBounds[8].m_present = v4030;
            state.m_preGateBounds[8].m_value.m_start = v4031;
            state.m_preGateBounds[8].m_value.m_endExclusive = v4032;
            unsigned short v4033{};
            for (std::size_t v4034 = 0; v4034 < 9; ++v4034)
            {
                v4033 |= static_cast<unsigned short>(static_cast<unsigned long long>(std::get<0>(v3752[v4034])) << v4034);
            }

            bool v4038;
            double v4039;
            unsigned v4040;
            if (std::get<0>(v1894[0]))
            {
                const double v4035 = static_cast<double>(std::get<0>(std::get<1>(v1894[0])));
                const double v4036 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4037 = (v4035 / v4036);
                v4038 = true;
                v4039 = v4037;
                v4040 = std::get<1>(std::get<1>(v1894[0]));
            }
            else
            {
                v4038 = false;
                v4039 = double{};
                v4040 = unsigned{};
            }

            bool v4044;
            double v4045;
            unsigned v4046;
            if (std::get<0>(v1894[1]))
            {
                const double v4041 = static_cast<double>(std::get<0>(std::get<1>(v1894[1])));
                const double v4042 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4043 = (v4041 / v4042);
                v4044 = true;
                v4045 = v4043;
                v4046 = std::get<1>(std::get<1>(v1894[1]));
            }
            else
            {
                v4044 = false;
                v4045 = double{};
                v4046 = unsigned{};
            }

            bool v4050;
            double v4051;
            unsigned v4052;
            if (std::get<0>(v1894[2]))
            {
                const double v4047 = static_cast<double>(std::get<0>(std::get<1>(v1894[2])));
                const double v4048 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4049 = (v4047 / v4048);
                v4050 = true;
                v4051 = v4049;
                v4052 = std::get<1>(std::get<1>(v1894[2]));
            }
            else
            {
                v4050 = false;
                v4051 = double{};
                v4052 = unsigned{};
            }

            unsigned char v4053{};
            for (std::size_t v4054 = 0; v4054 < 3; ++v4054)
            {
                bool v4057;
                if (v1926)
                {
                    const size_t v4055 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v4056 = (static_cast<size_t>(v4055) + static_cast<size_t>(v4054));
                    v4057 = std::get<0>(v3752[v4056]);
                }
                else
                {
                    v4057 = false;
                }

                v4053 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4057) << v4054);
            }

            unsigned char v4058{};
            for (std::size_t v4059 = 0; v4059 < 3; ++v4059)
            {
                v4058 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4059);
            }

            bool v4062;
            if (v1926)
            {
                const size_t v4060 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                const size_t v4061 = (static_cast<size_t>(v4060) + static_cast<size_t>(0));
                v4062 = std::get<0>(v3752[v4061]);
            }
            else
            {
                v4062 = false;
            }

            bool v4071;
            if (v4062)
            {
                v4071 = true;
            }
            else
            {
                bool v4065;
                if (v1926)
                {
                    const size_t v4063 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v4064 = (static_cast<size_t>(v4063) + static_cast<size_t>(1));
                    v4065 = std::get<0>(v3752[v4064]);
                }
                else
                {
                    v4065 = false;
                }

                bool v4070;
                if (v4065)
                {
                    v4070 = true;
                }
                else
                {
                    bool v4068;
                    if (v1926)
                    {
                        const size_t v4066 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                        const size_t v4067 = (static_cast<size_t>(v4066) + static_cast<size_t>(2));
                        v4068 = std::get<0>(v3752[v4067]);
                    }
                    else
                    {
                        v4068 = false;
                    }

                    bool v4069;
                    if (v4068)
                    {
                        v4069 = true;
                    }
                    else
                    {
                        v4069 = false;
                    }

                    v4070 = v4069;
                }

                v4071 = v4070;
            }

            const bool v4072 = (v4071 == true);
            double v4077;
            if (v4072)
            {
                const std::int64_t v4073 = static_cast<std::int64_t>(v1862[0]);
                const double v4074 = static_cast<double>(v4073);
                const double v4075 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4076 = (v4074 / v4075);
                v4077 = v4076;
            }
            else
            {
                v4077 = 1.0;
            }

            bool v4082;
            double v4083;
            if (std::get<0>(v1894[0]))
            {
                const double v4078 = static_cast<double>(std::get<0>(std::get<1>(v1894[0])));
                const double v4079 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4080 = (v4078 / v4079);
                const double v4081 = (input.m_sample.m_modulatedPhase - v4080);
                v4082 = true;
                v4083 = v4081;
            }
            else
            {
                v4082 = false;
                v4083 = double{};
            }

            double v4084;
            if (v4082)
            {
                v4084 = v4083;
            }
            else
            {
                v4084 = 0.0;
            }

            unsigned char v4085{};
            for (std::size_t v4086 = 0; v4086 < 3; ++v4086)
            {
                bool v4089;
                if (v1926)
                {
                    const size_t v4087 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4088 = (static_cast<size_t>(v4087) + static_cast<size_t>(v4086));
                    v4089 = std::get<0>(v3752[v4088]);
                }
                else
                {
                    v4089 = false;
                }

                v4085 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4089) << v4086);
            }

            unsigned char v4090{};
            for (std::size_t v4091 = 0; v4091 < 3; ++v4091)
            {
                v4090 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4091);
            }

            bool v4094;
            if (v1926)
            {
                const size_t v4092 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                const size_t v4093 = (static_cast<size_t>(v4092) + static_cast<size_t>(0));
                v4094 = std::get<0>(v3752[v4093]);
            }
            else
            {
                v4094 = false;
            }

            bool v4103;
            if (v4094)
            {
                v4103 = true;
            }
            else
            {
                bool v4097;
                if (v1926)
                {
                    const size_t v4095 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4096 = (static_cast<size_t>(v4095) + static_cast<size_t>(1));
                    v4097 = std::get<0>(v3752[v4096]);
                }
                else
                {
                    v4097 = false;
                }

                bool v4102;
                if (v4097)
                {
                    v4102 = true;
                }
                else
                {
                    bool v4100;
                    if (v1926)
                    {
                        const size_t v4098 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                        const size_t v4099 = (static_cast<size_t>(v4098) + static_cast<size_t>(2));
                        v4100 = std::get<0>(v3752[v4099]);
                    }
                    else
                    {
                        v4100 = false;
                    }

                    bool v4101;
                    if (v4100)
                    {
                        v4101 = true;
                    }
                    else
                    {
                        v4101 = false;
                    }

                    v4102 = v4101;
                }

                v4103 = v4102;
            }

            const bool v4104 = (v4103 == true);
            double v4109;
            if (v4104)
            {
                const std::int64_t v4105 = static_cast<std::int64_t>(v1862[1]);
                const double v4106 = static_cast<double>(v4105);
                const double v4107 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4108 = (v4106 / v4107);
                v4109 = v4108;
            }
            else
            {
                v4109 = 1.0;
            }

            bool v4114;
            double v4115;
            if (std::get<0>(v1894[1]))
            {
                const double v4110 = static_cast<double>(std::get<0>(std::get<1>(v1894[1])));
                const double v4111 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4112 = (v4110 / v4111);
                const double v4113 = (input.m_sample.m_modulatedPhase - v4112);
                v4114 = true;
                v4115 = v4113;
            }
            else
            {
                v4114 = false;
                v4115 = double{};
            }

            double v4116;
            if (v4114)
            {
                v4116 = v4115;
            }
            else
            {
                v4116 = 0.0;
            }

            unsigned char v4117{};
            for (std::size_t v4118 = 0; v4118 < 3; ++v4118)
            {
                bool v4121;
                if (v1926)
                {
                    const size_t v4119 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4120 = (static_cast<size_t>(v4119) + static_cast<size_t>(v4118));
                    v4121 = std::get<0>(v3752[v4120]);
                }
                else
                {
                    v4121 = false;
                }

                v4117 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4121) << v4118);
            }

            unsigned char v4122{};
            for (std::size_t v4123 = 0; v4123 < 3; ++v4123)
            {
                v4122 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4123);
            }

            bool v4126;
            if (v1926)
            {
                const size_t v4124 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                const size_t v4125 = (static_cast<size_t>(v4124) + static_cast<size_t>(0));
                v4126 = std::get<0>(v3752[v4125]);
            }
            else
            {
                v4126 = false;
            }

            bool v4135;
            if (v4126)
            {
                v4135 = true;
            }
            else
            {
                bool v4129;
                if (v1926)
                {
                    const size_t v4127 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4128 = (static_cast<size_t>(v4127) + static_cast<size_t>(1));
                    v4129 = std::get<0>(v3752[v4128]);
                }
                else
                {
                    v4129 = false;
                }

                bool v4134;
                if (v4129)
                {
                    v4134 = true;
                }
                else
                {
                    bool v4132;
                    if (v1926)
                    {
                        const size_t v4130 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                        const size_t v4131 = (static_cast<size_t>(v4130) + static_cast<size_t>(2));
                        v4132 = std::get<0>(v3752[v4131]);
                    }
                    else
                    {
                        v4132 = false;
                    }

                    bool v4133;
                    if (v4132)
                    {
                        v4133 = true;
                    }
                    else
                    {
                        v4133 = false;
                    }

                    v4134 = v4133;
                }

                v4135 = v4134;
            }

            const bool v4136 = (v4135 == true);
            double v4141;
            if (v4136)
            {
                const std::int64_t v4137 = static_cast<std::int64_t>(v1862[2]);
                const double v4138 = static_cast<double>(v4137);
                const double v4139 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4140 = (v4138 / v4139);
                v4141 = v4140;
            }
            else
            {
                v4141 = 1.0;
            }

            bool v4146;
            double v4147;
            if (std::get<0>(v1894[2]))
            {
                const double v4142 = static_cast<double>(std::get<0>(std::get<1>(v1894[2])));
                const double v4143 = static_cast<double>(input.m_change.m_time.m_period[5]);
                const double v4144 = (v4142 / v4143);
                const double v4145 = (input.m_sample.m_modulatedPhase - v4144);
                v4146 = true;
                v4147 = v4145;
            }
            else
            {
                v4146 = false;
                v4147 = double{};
            }

            double v4148;
            if (v4146)
            {
                v4148 = v4147;
            }
            else
            {
                v4148 = 0.0;
            }

            std::array<bool, 9> v4391;
            for (std::size_t v4392 = 0; v4392 < 9; ++v4392)
            {
                bool v4401;
                if (input.m_sample.m_clockRunning)
                {
                    const bool v4393 = state.m_gateBounds[v4392].m_present;
                    const double v4394 = state.m_gateBounds[v4392].m_value.m_start;
                    const double v4395 = state.m_gateBounds[v4392].m_value.m_endExclusive;
                    bool v4400;
                    if (v4393)
                    {
                        const bool v4396 = (v4394 <= input.m_sample.m_modulatedPhase);
                        bool v4399;
                        if (v4396)
                        {
                            const bool v4397 = (input.m_sample.m_modulatedPhase < v4395);
                            bool v4398;
                            if (v4397)
                            {
                                v4398 = true;
                            }
                            else
                            {
                                v4398 = false;
                            }

                            v4399 = v4398;
                        }
                        else
                        {
                            v4399 = false;
                        }

                        v4400 = v4399;
                    }
                    else
                    {
                        v4400 = false;
                    }

                    v4401 = v4400;
                }
                else
                {
                    v4401 = false;
                }

                v4391[v4392] = v4401;
            }

            unsigned short v4402{};
            for (std::size_t v4403 = 0; v4403 < 9; ++v4403)
            {
                v4402 |= static_cast<unsigned short>(static_cast<unsigned long long>(v4391[v4403]) << v4403);
            }

            unsigned short v4404{};
            for (std::size_t v4405 = 0; v4405 < 9; ++v4405)
            {
                bool v4414;
                if (input.m_sample.m_clockRunning)
                {
                    const bool v4406 = state.m_preGateBounds[v4405].m_present;
                    const double v4407 = state.m_preGateBounds[v4405].m_value.m_start;
                    const double v4408 = state.m_preGateBounds[v4405].m_value.m_endExclusive;
                    bool v4413;
                    if (v4406)
                    {
                        const bool v4409 = (v4407 <= input.m_sample.m_modulatedPhase);
                        bool v4412;
                        if (v4409)
                        {
                            const bool v4410 = (input.m_sample.m_modulatedPhase < v4408);
                            bool v4411;
                            if (v4410)
                            {
                                v4411 = true;
                            }
                            else
                            {
                                v4411 = false;
                            }

                            v4412 = v4411;
                        }
                        else
                        {
                            v4412 = false;
                        }

                        v4413 = v4412;
                    }
                    else
                    {
                        v4413 = false;
                    }

                    v4414 = v4413;
                }
                else
                {
                    v4414 = false;
                }

                v4404 |= static_cast<unsigned short>(static_cast<unsigned long long>(v4414) << v4405);
            }

            unsigned char v4415{};
            for (std::size_t v4416 = 0; v4416 < 3; ++v4416)
            {
                bool v4425;
                if (((((v4058) >> v4416) & 1u) != 0))
                {
                    v4425 = true;
                }
                else
                {
                    const size_t v4417 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v4418 = (static_cast<size_t>(v4417) + static_cast<size_t>(v4416));
                    const bool v4419 = !input.m_sample.m_clockRunning;
                    bool v4424;
                    if (v4419)
                    {
                        v4424 = true;
                    }
                    else
                    {
                        const bool v4420 = !v4391[v4418];
                        bool v4423;
                        if (v4420)
                        {
                            const bool v4421 = !input.m_sample.m_transportRunning;
                            bool v4422;
                            if (v4421)
                            {
                                v4422 = true;
                            }
                            else
                            {
                                v4422 = ((((input.m_settings.m_routing.m_muted) >> v4418) & 1u) != 0);
                            }

                            v4423 = v4422;
                        }
                        else
                        {
                            v4423 = false;
                        }

                        v4424 = v4423;
                    }

                    v4425 = v4424;
                }

                v4415 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4425) << v4416);
            }

            bool v4429;
            double v4430;
            if (input.m_sample.m_turnaround.m_present)
            {
                const bool v4426 = (((((input.m_sample.m_turnaround.m_value.m_previousCrossing) >> 0) & 1u) != 0) == true);
                bool v4427;
                double v4428;
                if (v4426)
                {
                    v4427 = false;
                    v4428 = double{};
                }
                else
                {
                    v4427 = true;
                    v4428 = input.m_sample.m_turnaround.m_value.m_phase;
                }

                v4429 = v4427;
                v4430 = v4428;
            }
            else
            {
                v4429 = false;
                v4430 = double{};
            }

            unsigned char v4431{};
            for (std::size_t v4432 = 0; v4432 < 3; ++v4432)
            {
                bool v4441;
                if (((((v4090) >> v4432) & 1u) != 0))
                {
                    v4441 = true;
                }
                else
                {
                    const size_t v4433 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4434 = (static_cast<size_t>(v4433) + static_cast<size_t>(v4432));
                    const bool v4435 = !input.m_sample.m_clockRunning;
                    bool v4440;
                    if (v4435)
                    {
                        v4440 = true;
                    }
                    else
                    {
                        const bool v4436 = !v4391[v4434];
                        bool v4439;
                        if (v4436)
                        {
                            const bool v4437 = !input.m_sample.m_transportRunning;
                            bool v4438;
                            if (v4437)
                            {
                                v4438 = true;
                            }
                            else
                            {
                                v4438 = ((((input.m_settings.m_routing.m_muted) >> v4434) & 1u) != 0);
                            }

                            v4439 = v4438;
                        }
                        else
                        {
                            v4439 = false;
                        }

                        v4440 = v4439;
                    }

                    v4441 = v4440;
                }

                v4431 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4441) << v4432);
            }

            bool v4445;
            double v4446;
            if (input.m_sample.m_turnaround.m_present)
            {
                const bool v4442 = (((((input.m_sample.m_turnaround.m_value.m_previousCrossing) >> 1) & 1u) != 0) == true);
                bool v4443;
                double v4444;
                if (v4442)
                {
                    v4443 = false;
                    v4444 = double{};
                }
                else
                {
                    v4443 = true;
                    v4444 = input.m_sample.m_turnaround.m_value.m_phase;
                }

                v4445 = v4443;
                v4446 = v4444;
            }
            else
            {
                v4445 = false;
                v4446 = double{};
            }

            unsigned char v4447{};
            for (std::size_t v4448 = 0; v4448 < 3; ++v4448)
            {
                bool v4457;
                if (((((v4122) >> v4448) & 1u) != 0))
                {
                    v4457 = true;
                }
                else
                {
                    const size_t v4449 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4450 = (static_cast<size_t>(v4449) + static_cast<size_t>(v4448));
                    const bool v4451 = !input.m_sample.m_clockRunning;
                    bool v4456;
                    if (v4451)
                    {
                        v4456 = true;
                    }
                    else
                    {
                        const bool v4452 = !v4391[v4450];
                        bool v4455;
                        if (v4452)
                        {
                            const bool v4453 = !input.m_sample.m_transportRunning;
                            bool v4454;
                            if (v4453)
                            {
                                v4454 = true;
                            }
                            else
                            {
                                v4454 = ((((input.m_settings.m_routing.m_muted) >> v4450) & 1u) != 0);
                            }

                            v4455 = v4454;
                        }
                        else
                        {
                            v4455 = false;
                        }

                        v4456 = v4455;
                    }

                    v4457 = v4456;
                }

                v4447 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4457) << v4448);
            }

            bool v4461;
            double v4462;
            if (input.m_sample.m_turnaround.m_present)
            {
                const bool v4458 = (((((input.m_sample.m_turnaround.m_value.m_previousCrossing) >> 2) & 1u) != 0) == true);
                bool v4459;
                double v4460;
                if (v4458)
                {
                    v4459 = false;
                    v4460 = double{};
                }
                else
                {
                    v4459 = true;
                    v4460 = input.m_sample.m_turnaround.m_value.m_phase;
                }

                v4461 = v4459;
                v4462 = v4460;
            }
            else
            {
                v4461 = false;
                v4462 = double{};
            }

            v4789 = true;
            v4790 = v4033;
            v4791 = v4038;
            v4792 = v4039;
            v4793 = v4040;
            v4794 = v4044;
            v4795 = v4045;
            v4796 = v4046;
            v4797 = v4050;
            v4798 = v4051;
            v4799 = v4052;
            v4800 = input.m_sample.m_started;
            v4801 = v4402;
            v4802 = v4404;
            v4803 = v4053;
            v4804 = v4415;
            v4805 = v4077;
            v4806 = std::get<0>(v1894[0]);
            v4807 = v4084;
            v4808 = v4429;
            v4809 = v4430;
            v4810 = v4085;
            v4811 = v4431;
            v4812 = v4109;
            v4813 = std::get<0>(v1894[1]);
            v4814 = v4116;
            v4815 = v4445;
            v4816 = v4446;
            v4817 = v4117;
            v4818 = v4447;
            v4819 = v4141;
            v4820 = std::get<0>(v1894[2]);
            v4821 = v4148;
            v4822 = v4461;
            v4823 = v4462;
        }
        else
        {
            std::array<bool, 9> v4705;
            for (std::size_t v4706 = 0; v4706 < 9; ++v4706)
            {
                bool v4715;
                if (input.m_sample.m_clockRunning)
                {
                    const bool v4707 = state.m_gateBounds[v4706].m_present;
                    const double v4708 = state.m_gateBounds[v4706].m_value.m_start;
                    const double v4709 = state.m_gateBounds[v4706].m_value.m_endExclusive;
                    bool v4714;
                    if (v4707)
                    {
                        const bool v4710 = (v4708 <= input.m_sample.m_modulatedPhase);
                        bool v4713;
                        if (v4710)
                        {
                            const bool v4711 = (input.m_sample.m_modulatedPhase < v4709);
                            bool v4712;
                            if (v4711)
                            {
                                v4712 = true;
                            }
                            else
                            {
                                v4712 = false;
                            }

                            v4713 = v4712;
                        }
                        else
                        {
                            v4713 = false;
                        }

                        v4714 = v4713;
                    }
                    else
                    {
                        v4714 = false;
                    }

                    v4715 = v4714;
                }
                else
                {
                    v4715 = false;
                }

                v4705[v4706] = v4715;
            }

            unsigned short v4716{};
            for (std::size_t v4717 = 0; v4717 < 9; ++v4717)
            {
                v4716 |= static_cast<unsigned short>(static_cast<unsigned long long>(v4705[v4717]) << v4717);
            }

            unsigned short v4718{};
            for (std::size_t v4719 = 0; v4719 < 9; ++v4719)
            {
                bool v4728;
                if (input.m_sample.m_clockRunning)
                {
                    const bool v4720 = state.m_preGateBounds[v4719].m_present;
                    const double v4721 = state.m_preGateBounds[v4719].m_value.m_start;
                    const double v4722 = state.m_preGateBounds[v4719].m_value.m_endExclusive;
                    bool v4727;
                    if (v4720)
                    {
                        const bool v4723 = (v4721 <= input.m_sample.m_modulatedPhase);
                        bool v4726;
                        if (v4723)
                        {
                            const bool v4724 = (input.m_sample.m_modulatedPhase < v4722);
                            bool v4725;
                            if (v4724)
                            {
                                v4725 = true;
                            }
                            else
                            {
                                v4725 = false;
                            }

                            v4726 = v4725;
                        }
                        else
                        {
                            v4726 = false;
                        }

                        v4727 = v4726;
                    }
                    else
                    {
                        v4727 = false;
                    }

                    v4728 = v4727;
                }
                else
                {
                    v4728 = false;
                }

                v4718 |= static_cast<unsigned short>(static_cast<unsigned long long>(v4728) << v4719);
            }

            unsigned char v4729{};
            for (std::size_t v4730 = 0; v4730 < 3; ++v4730)
            {
                v4729 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4730);
            }

            unsigned char v4731{};
            for (std::size_t v4732 = 0; v4732 < 3; ++v4732)
            {
                v4731 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4732);
            }

            unsigned char v4733{};
            for (std::size_t v4734 = 0; v4734 < 3; ++v4734)
            {
                bool v4743;
                if (((((v4731) >> v4734) & 1u) != 0))
                {
                    v4743 = true;
                }
                else
                {
                    const size_t v4735 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v4736 = (static_cast<size_t>(v4735) + static_cast<size_t>(v4734));
                    const bool v4737 = !input.m_sample.m_clockRunning;
                    bool v4742;
                    if (v4737)
                    {
                        v4742 = true;
                    }
                    else
                    {
                        const bool v4738 = !v4705[v4736];
                        bool v4741;
                        if (v4738)
                        {
                            const bool v4739 = !input.m_sample.m_transportRunning;
                            bool v4740;
                            if (v4739)
                            {
                                v4740 = true;
                            }
                            else
                            {
                                v4740 = ((((input.m_settings.m_routing.m_muted) >> v4736) & 1u) != 0);
                            }

                            v4741 = v4740;
                        }
                        else
                        {
                            v4741 = false;
                        }

                        v4742 = v4741;
                    }

                    v4743 = v4742;
                }

                v4733 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4743) << v4734);
            }

            bool v4747;
            double v4748;
            if (input.m_sample.m_turnaround.m_present)
            {
                const bool v4744 = (((((input.m_sample.m_turnaround.m_value.m_previousCrossing) >> 0) & 1u) != 0) == true);
                bool v4745;
                double v4746;
                if (v4744)
                {
                    v4745 = false;
                    v4746 = double{};
                }
                else
                {
                    v4745 = true;
                    v4746 = input.m_sample.m_turnaround.m_value.m_phase;
                }

                v4747 = v4745;
                v4748 = v4746;
            }
            else
            {
                v4747 = false;
                v4748 = double{};
            }

            unsigned char v4749{};
            for (std::size_t v4750 = 0; v4750 < 3; ++v4750)
            {
                v4749 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4750);
            }

            unsigned char v4751{};
            for (std::size_t v4752 = 0; v4752 < 3; ++v4752)
            {
                v4751 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4752);
            }

            unsigned char v4753{};
            for (std::size_t v4754 = 0; v4754 < 3; ++v4754)
            {
                bool v4763;
                if (((((v4751) >> v4754) & 1u) != 0))
                {
                    v4763 = true;
                }
                else
                {
                    const size_t v4755 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v4756 = (static_cast<size_t>(v4755) + static_cast<size_t>(v4754));
                    const bool v4757 = !input.m_sample.m_clockRunning;
                    bool v4762;
                    if (v4757)
                    {
                        v4762 = true;
                    }
                    else
                    {
                        const bool v4758 = !v4705[v4756];
                        bool v4761;
                        if (v4758)
                        {
                            const bool v4759 = !input.m_sample.m_transportRunning;
                            bool v4760;
                            if (v4759)
                            {
                                v4760 = true;
                            }
                            else
                            {
                                v4760 = ((((input.m_settings.m_routing.m_muted) >> v4756) & 1u) != 0);
                            }

                            v4761 = v4760;
                        }
                        else
                        {
                            v4761 = false;
                        }

                        v4762 = v4761;
                    }

                    v4763 = v4762;
                }

                v4753 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4763) << v4754);
            }

            bool v4767;
            double v4768;
            if (input.m_sample.m_turnaround.m_present)
            {
                const bool v4764 = (((((input.m_sample.m_turnaround.m_value.m_previousCrossing) >> 1) & 1u) != 0) == true);
                bool v4765;
                double v4766;
                if (v4764)
                {
                    v4765 = false;
                    v4766 = double{};
                }
                else
                {
                    v4765 = true;
                    v4766 = input.m_sample.m_turnaround.m_value.m_phase;
                }

                v4767 = v4765;
                v4768 = v4766;
            }
            else
            {
                v4767 = false;
                v4768 = double{};
            }

            unsigned char v4769{};
            for (std::size_t v4770 = 0; v4770 < 3; ++v4770)
            {
                v4769 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4770);
            }

            unsigned char v4771{};
            for (std::size_t v4772 = 0; v4772 < 3; ++v4772)
            {
                v4771 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v4772);
            }

            unsigned char v4773{};
            for (std::size_t v4774 = 0; v4774 < 3; ++v4774)
            {
                bool v4783;
                if (((((v4771) >> v4774) & 1u) != 0))
                {
                    v4783 = true;
                }
                else
                {
                    const size_t v4775 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v4776 = (static_cast<size_t>(v4775) + static_cast<size_t>(v4774));
                    const bool v4777 = !input.m_sample.m_clockRunning;
                    bool v4782;
                    if (v4777)
                    {
                        v4782 = true;
                    }
                    else
                    {
                        const bool v4778 = !v4705[v4776];
                        bool v4781;
                        if (v4778)
                        {
                            const bool v4779 = !input.m_sample.m_transportRunning;
                            bool v4780;
                            if (v4779)
                            {
                                v4780 = true;
                            }
                            else
                            {
                                v4780 = ((((input.m_settings.m_routing.m_muted) >> v4776) & 1u) != 0);
                            }

                            v4781 = v4780;
                        }
                        else
                        {
                            v4781 = false;
                        }

                        v4782 = v4781;
                    }

                    v4783 = v4782;
                }

                v4773 |= static_cast<unsigned char>(static_cast<unsigned long long>(v4783) << v4774);
            }

            bool v4787;
            double v4788;
            if (input.m_sample.m_turnaround.m_present)
            {
                const bool v4784 = (((((input.m_sample.m_turnaround.m_value.m_previousCrossing) >> 2) & 1u) != 0) == true);
                bool v4785;
                double v4786;
                if (v4784)
                {
                    v4785 = false;
                    v4786 = double{};
                }
                else
                {
                    v4785 = true;
                    v4786 = input.m_sample.m_turnaround.m_value.m_phase;
                }

                v4787 = v4785;
                v4788 = v4786;
            }
            else
            {
                v4787 = false;
                v4788 = double{};
            }

            v4789 = false;
            v4790 = static_cast<unsigned short>(0);
            v4791 = false;
            v4792 = double{};
            v4793 = unsigned{};
            v4794 = false;
            v4795 = double{};
            v4796 = unsigned{};
            v4797 = false;
            v4798 = double{};
            v4799 = unsigned{};
            v4800 = bool{};
            v4801 = v4716;
            v4802 = v4718;
            v4803 = v4729;
            v4804 = v4733;
            v4805 = 1.0;
            v4806 = false;
            v4807 = 0.0;
            v4808 = v4747;
            v4809 = v4748;
            v4810 = v4749;
            v4811 = v4753;
            v4812 = 1.0;
            v4813 = false;
            v4814 = 0.0;
            v4815 = v4767;
            v4816 = v4768;
            v4817 = v4769;
            v4818 = v4773;
            v4819 = 1.0;
            v4820 = false;
            v4821 = 0.0;
            v4822 = v4787;
            v4823 = v4788;
        }

        Output output;
        output.m_change.m_present = v4789;
        output.m_change.m_value.m_noteStarted = v4790;
        output.m_change.m_value.m_crossings[0].m_present = v4791;
        output.m_change.m_value.m_crossings[0].m_value.m_phase = v4792;
        output.m_change.m_value.m_crossings[0].m_value.m_direction = v4793;
        output.m_change.m_value.m_crossings[1].m_present = v4794;
        output.m_change.m_value.m_crossings[1].m_value.m_phase = v4795;
        output.m_change.m_value.m_crossings[1].m_value.m_direction = v4796;
        output.m_change.m_value.m_crossings[2].m_present = v4797;
        output.m_change.m_value.m_crossings[2].m_value.m_phase = v4798;
        output.m_change.m_value.m_crossings[2].m_value.m_direction = v4799;
        output.m_change.m_value.m_started = v4800;
        output.m_controls.m_gate = v4801;
        output.m_controls.m_preGate = v4802;
        output.m_controls.m_ahd[0].m_events.m_trigger = v4803;
        output.m_controls.m_ahd[0].m_events.m_release = v4804;
        output.m_controls.m_ahd[0].m_events.m_holdFactor = v4805;
        output.m_controls.m_ahd[0].m_events.m_voiceCellCrossed = v4806;
        output.m_controls.m_ahd[0].m_events.m_subsampleTrigger = v4807;
        output.m_controls.m_ahd[0].m_deltas.m_deltaPhase = input.m_sample.m_deltas.m_deltaPhase;
        output.m_controls.m_ahd[0].m_deltas.m_releaseDelta = input.m_sample.m_deltas.m_releaseDelta;
        output.m_controls.m_ahd[0].m_turnaroundPhase.m_present = v4808;
        output.m_controls.m_ahd[0].m_turnaroundPhase.m_value = v4809;
        output.m_controls.m_ahd[1].m_events.m_trigger = v4810;
        output.m_controls.m_ahd[1].m_events.m_release = v4811;
        output.m_controls.m_ahd[1].m_events.m_holdFactor = v4812;
        output.m_controls.m_ahd[1].m_events.m_voiceCellCrossed = v4813;
        output.m_controls.m_ahd[1].m_events.m_subsampleTrigger = v4814;
        output.m_controls.m_ahd[1].m_deltas.m_deltaPhase = input.m_sample.m_deltas.m_deltaPhase;
        output.m_controls.m_ahd[1].m_deltas.m_releaseDelta = input.m_sample.m_deltas.m_releaseDelta;
        output.m_controls.m_ahd[1].m_turnaroundPhase.m_present = v4815;
        output.m_controls.m_ahd[1].m_turnaroundPhase.m_value = v4816;
        output.m_controls.m_ahd[2].m_events.m_trigger = v4817;
        output.m_controls.m_ahd[2].m_events.m_release = v4818;
        output.m_controls.m_ahd[2].m_events.m_holdFactor = v4819;
        output.m_controls.m_ahd[2].m_events.m_voiceCellCrossed = v4820;
        output.m_controls.m_ahd[2].m_events.m_subsampleTrigger = v4821;
        output.m_controls.m_ahd[2].m_deltas.m_deltaPhase = input.m_sample.m_deltas.m_deltaPhase;
        output.m_controls.m_ahd[2].m_deltas.m_releaseDelta = input.m_sample.m_deltas.m_releaseDelta;
        output.m_controls.m_ahd[2].m_turnaroundPhase.m_present = v4822;
        output.m_controls.m_ahd[2].m_turnaroundPhase.m_value = v4823;
        output.m_controls.m_phase = input.m_sample.m_modulatedPhase;
        output.m_controls.m_transportRunning = input.m_sample.m_transportRunning;
        return output;
    }

};
