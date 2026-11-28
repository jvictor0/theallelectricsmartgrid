#pragma once

// Generated from Nonagon.Runtime.readIndicators. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct NonagonIndicators
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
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
                } m_fst;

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
                } m_snd;

            } m_logic;

            struct m_heldNote_Element
            {
                struct
                {
                    struct
                    {
                        std::array<std::uint8_t, 3> m_high;
                        std::array<std::uint8_t, 3> m_total;
                    } m_selectedSection;

                    struct
                    {
                        struct
                        {
                            size_t m_numerator;
                            size_t m_denominator;
                        } m_fraction;

                        std::int64_t m_octave;
                        double m_fractionOctaves;
                    } m_value;

                } m_pitch;

                std::int64_t m_octave;
                size_t m_sourceVoice;
            };

            std::array<m_heldNote_Element, 9> m_heldNote;
            struct m_gateBounds_Element
            {
                bool m_present;
                struct
                {
                    double m_start;
                    double m_endExclusive;
                } m_value;

            };

            std::array<m_gateBounds_Element, 9> m_gateBounds{};
        } m_state;

        std::int64_t m_tick;
    };

    struct Output
    {
        unsigned char m_slice;
        struct m_rows_Element
        {
            size_t m_activeCount;
            unsigned char m_high;
            bool m_gate;
        };

        std::array<m_rows_Element, 6> m_rows;
        std::array<std::uint8_t, 3> m_dimensions;
        std::array<size_t, 3> m_cellRatios;
        struct m_arpSlots_Element
        {
            bool m_present;
            size_t m_value;
        };

        std::array<m_arpSlots_Element, 9> m_arpSlots{};
        std::array<std::array<unsigned char, 6>, 3> m_reachable;
    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        [[maybe_unused]] unsigned char loop_v0;
        loop_v0 = static_cast<unsigned char>(0ULL);
        for (std::size_t v1 = 0; v1 < 6; ++v1)
        {
            const std::int64_t v2 = static_cast<std::int64_t>(input.m_time.m_period[v1]);
            const std::int64_t v3 = CodegenInteger::FloorDiv(input.m_tick, v2);
            bool v4;
            size_t v5;
            if (input.m_time.m_rhythm[v1].m_reset.m_present)
            {
                v4 = true;
                v5 = input.m_time.m_period[input.m_time.m_rhythm[v1].m_reset.m_value];
            }
            else
            {
                v4 = false;
                v5 = size_t{};
            }

            size_t v12;
            if (v4)
            {
                const size_t v6 = CodegenInteger::NatMod(v5, input.m_time.m_period[v1]);
                const bool v7 = (v6 == 0);
                bool v8;
                if (v7)
                {
                    v8 = true;
                }
                else
                {
                    v8 = false;
                }

                const bool v9 = (v8 == true);
                size_t v11;
                if (v9)
                {
                    const size_t v10 = CodegenInteger::NatDiv(v5, input.m_time.m_period[v1]);
                    v11 = v10;
                }
                else
                {
                    v11 = 0;
                }

                v12 = v11;
            }
            else
            {
                v12 = 0;
            }

            const bool v13 = (0 < v12);
            std::int64_t v17;
            if (v13)
            {
                const std::int64_t v14 = static_cast<std::int64_t>(v12);
                const std::int64_t v15 = CodegenInteger::EuclideanMod(v3, v14);
                v17 = v15;
            }
            else
            {
                v17 = v3;
            }

            const std::int64_t v18 = CodegenInteger::FromIndex(input.m_time.m_rhythm[v1].m_gates.m_size);
            const std::int64_t v19 = CodegenInteger::EuclideanMod(v17, v18);
            const size_t v20 = static_cast<size_t>(v19);
            const bool v21 = (((((input.m_time.m_rhythm[v1].m_gates.m_gate) >> v20) & 1u) != 0) == true);
            unsigned char v24;
            if (v21)
            {
                const unsigned char v22 = static_cast<unsigned char>((v1 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v1 : 0ULL) & 63ULL);
                const unsigned char v23 = (loop_v0 | v22);
                v24 = v23;
            }
            else
            {
                v24 = loop_v0;
            }

            loop_v0 = v24;
        }

        [[maybe_unused]] size_t loop_v25;
        loop_v25 = 0;
        for (std::size_t v26 = 0; v26 < 6; ++v26)
        {
            const bool v27 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v26] == 1u);
            bool v28;
            if (v27)
            {
                v28 = true;
            }
            else
            {
                v28 = false;
            }

            const bool v29 = !v28;
            const bool v30 = (v29 == true);
            size_t v32;
            if (v30)
            {
                const size_t v31 = CodegenInteger::Add<size_t>(loop_v25, 1);
                v32 = v31;
            }
            else
            {
                v32 = loop_v25;
            }

            loop_v25 = v32;
        }

        unsigned char v33{};
        for (std::size_t v34 = 0; v34 < 6; ++v34)
        {
            bool v39;
            if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v34] == 0u)
            {
                const bool v35 = (((static_cast<unsigned long long>(loop_v0) >> v34) & 1u) != 0);
                const bool v36 = !v35;
                v39 = v36;
            }
            else
            {
                bool v38;
                if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v34] == 1u)
                {
                    v38 = false;
                }
                else
                {
                    const bool v37 = (((static_cast<unsigned long long>(loop_v0) >> v34) & 1u) != 0);
                    v38 = v37;
                }

                v39 = v38;
            }

            v33 |= static_cast<unsigned char>(static_cast<unsigned long long>(v39) << v34);
        }

        const bool v40 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[0] == 1u);
        bool v41;
        if (v40)
        {
            v41 = true;
        }
        else
        {
            v41 = false;
        }

        const bool v42 = !v41;
        bool v63;
        if (v42)
        {
            v63 = true;
        }
        else
        {
            const bool v43 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[1] == 1u);
            bool v44;
            if (v43)
            {
                v44 = true;
            }
            else
            {
                v44 = false;
            }

            const bool v45 = !v44;
            bool v62;
            if (v45)
            {
                v62 = true;
            }
            else
            {
                const bool v46 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[2] == 1u);
                bool v47;
                if (v46)
                {
                    v47 = true;
                }
                else
                {
                    v47 = false;
                }

                const bool v48 = !v47;
                bool v61;
                if (v48)
                {
                    v61 = true;
                }
                else
                {
                    const bool v49 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[3] == 1u);
                    bool v50;
                    if (v49)
                    {
                        v50 = true;
                    }
                    else
                    {
                        v50 = false;
                    }

                    const bool v51 = !v50;
                    bool v60;
                    if (v51)
                    {
                        v60 = true;
                    }
                    else
                    {
                        const bool v52 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[4] == 1u);
                        bool v53;
                        if (v52)
                        {
                            v53 = true;
                        }
                        else
                        {
                            v53 = false;
                        }

                        const bool v54 = !v53;
                        bool v59;
                        if (v54)
                        {
                            v59 = true;
                        }
                        else
                        {
                            const bool v55 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[5] == 1u);
                            bool v56;
                            if (v55)
                            {
                                v56 = true;
                            }
                            else
                            {
                                v56 = false;
                            }

                            const bool v57 = !v56;
                            bool v58;
                            if (v57)
                            {
                                v58 = true;
                            }
                            else
                            {
                                v58 = false;
                            }

                            v59 = v58;
                        }

                        v60 = v59;
                    }

                    v61 = v60;
                }

                v62 = v61;
            }

            v63 = v62;
        }

        const bool v64 = (v63 == true);
        bool v75;
        bool v77;
        if (v64)
        {
            [[maybe_unused]] size_t loop_v65;
            loop_v65 = 0;
            for (std::size_t v66 = 0; v66 < 6; ++v66)
            {
                bool v71;
                if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v66] == 0u)
                {
                    const bool v67 = (((static_cast<unsigned long long>(loop_v0) >> v66) & 1u) != 0);
                    const bool v68 = !v67;
                    v71 = v68;
                }
                else
                {
                    bool v70;
                    if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v66] == 1u)
                    {
                        v70 = false;
                    }
                    else
                    {
                        const bool v69 = (((static_cast<unsigned long long>(loop_v0) >> v66) & 1u) != 0);
                        v70 = v69;
                    }

                    v71 = v70;
                }

                const bool v72 = (v71 == true);
                size_t v74;
                if (v72)
                {
                    const size_t v73 = CodegenInteger::Add<size_t>(loop_v65, 1);
                    v74 = v73;
                }
                else
                {
                    v74 = loop_v65;
                }

                loop_v65 = v74;
            }

            v75 = true;
            v77 = ((((input.m_state.m_logic.m_fst.m_operations[0].m_rhs) >> loop_v65) & 1u) != 0);
        }
        else
        {
            v75 = false;
            v77 = bool{};
        }

        bool v78;
        if (v75)
        {
            v78 = v77;
        }
        else
        {
            v78 = false;
        }

        [[maybe_unused]] size_t loop_v79;
        loop_v79 = 0;
        for (std::size_t v80 = 0; v80 < 6; ++v80)
        {
            const bool v81 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v80] == 1u);
            bool v82;
            if (v81)
            {
                v82 = true;
            }
            else
            {
                v82 = false;
            }

            const bool v83 = !v82;
            const bool v84 = (v83 == true);
            size_t v86;
            if (v84)
            {
                const size_t v85 = CodegenInteger::Add<size_t>(loop_v79, 1);
                v86 = v85;
            }
            else
            {
                v86 = loop_v79;
            }

            loop_v79 = v86;
        }

        unsigned char v87{};
        for (std::size_t v88 = 0; v88 < 6; ++v88)
        {
            bool v93;
            if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v88] == 0u)
            {
                const bool v89 = (((static_cast<unsigned long long>(loop_v0) >> v88) & 1u) != 0);
                const bool v90 = !v89;
                v93 = v90;
            }
            else
            {
                bool v92;
                if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v88] == 1u)
                {
                    v92 = false;
                }
                else
                {
                    const bool v91 = (((static_cast<unsigned long long>(loop_v0) >> v88) & 1u) != 0);
                    v92 = v91;
                }

                v93 = v92;
            }

            v87 |= static_cast<unsigned char>(static_cast<unsigned long long>(v93) << v88);
        }

        const bool v94 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[0] == 1u);
        bool v95;
        if (v94)
        {
            v95 = true;
        }
        else
        {
            v95 = false;
        }

        const bool v96 = !v95;
        bool v117;
        if (v96)
        {
            v117 = true;
        }
        else
        {
            const bool v97 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[1] == 1u);
            bool v98;
            if (v97)
            {
                v98 = true;
            }
            else
            {
                v98 = false;
            }

            const bool v99 = !v98;
            bool v116;
            if (v99)
            {
                v116 = true;
            }
            else
            {
                const bool v100 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[2] == 1u);
                bool v101;
                if (v100)
                {
                    v101 = true;
                }
                else
                {
                    v101 = false;
                }

                const bool v102 = !v101;
                bool v115;
                if (v102)
                {
                    v115 = true;
                }
                else
                {
                    const bool v103 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[3] == 1u);
                    bool v104;
                    if (v103)
                    {
                        v104 = true;
                    }
                    else
                    {
                        v104 = false;
                    }

                    const bool v105 = !v104;
                    bool v114;
                    if (v105)
                    {
                        v114 = true;
                    }
                    else
                    {
                        const bool v106 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[4] == 1u);
                        bool v107;
                        if (v106)
                        {
                            v107 = true;
                        }
                        else
                        {
                            v107 = false;
                        }

                        const bool v108 = !v107;
                        bool v113;
                        if (v108)
                        {
                            v113 = true;
                        }
                        else
                        {
                            const bool v109 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[5] == 1u);
                            bool v110;
                            if (v109)
                            {
                                v110 = true;
                            }
                            else
                            {
                                v110 = false;
                            }

                            const bool v111 = !v110;
                            bool v112;
                            if (v111)
                            {
                                v112 = true;
                            }
                            else
                            {
                                v112 = false;
                            }

                            v113 = v112;
                        }

                        v114 = v113;
                    }

                    v115 = v114;
                }

                v116 = v115;
            }

            v117 = v116;
        }

        const bool v118 = (v117 == true);
        bool v129;
        bool v131;
        if (v118)
        {
            [[maybe_unused]] size_t loop_v119;
            loop_v119 = 0;
            for (std::size_t v120 = 0; v120 < 6; ++v120)
            {
                bool v125;
                if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v120] == 0u)
                {
                    const bool v121 = (((static_cast<unsigned long long>(loop_v0) >> v120) & 1u) != 0);
                    const bool v122 = !v121;
                    v125 = v122;
                }
                else
                {
                    bool v124;
                    if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v120] == 1u)
                    {
                        v124 = false;
                    }
                    else
                    {
                        const bool v123 = (((static_cast<unsigned long long>(loop_v0) >> v120) & 1u) != 0);
                        v124 = v123;
                    }

                    v125 = v124;
                }

                const bool v126 = (v125 == true);
                size_t v128;
                if (v126)
                {
                    const size_t v127 = CodegenInteger::Add<size_t>(loop_v119, 1);
                    v128 = v127;
                }
                else
                {
                    v128 = loop_v119;
                }

                loop_v119 = v128;
            }

            v129 = true;
            v131 = ((((input.m_state.m_logic.m_fst.m_operations[1].m_rhs) >> loop_v119) & 1u) != 0);
        }
        else
        {
            v129 = false;
            v131 = bool{};
        }

        bool v132;
        if (v129)
        {
            v132 = v131;
        }
        else
        {
            v132 = false;
        }

        [[maybe_unused]] size_t loop_v133;
        loop_v133 = 0;
        for (std::size_t v134 = 0; v134 < 6; ++v134)
        {
            const bool v135 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v134] == 1u);
            bool v136;
            if (v135)
            {
                v136 = true;
            }
            else
            {
                v136 = false;
            }

            const bool v137 = !v136;
            const bool v138 = (v137 == true);
            size_t v140;
            if (v138)
            {
                const size_t v139 = CodegenInteger::Add<size_t>(loop_v133, 1);
                v140 = v139;
            }
            else
            {
                v140 = loop_v133;
            }

            loop_v133 = v140;
        }

        unsigned char v141{};
        for (std::size_t v142 = 0; v142 < 6; ++v142)
        {
            bool v147;
            if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v142] == 0u)
            {
                const bool v143 = (((static_cast<unsigned long long>(loop_v0) >> v142) & 1u) != 0);
                const bool v144 = !v143;
                v147 = v144;
            }
            else
            {
                bool v146;
                if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v142] == 1u)
                {
                    v146 = false;
                }
                else
                {
                    const bool v145 = (((static_cast<unsigned long long>(loop_v0) >> v142) & 1u) != 0);
                    v146 = v145;
                }

                v147 = v146;
            }

            v141 |= static_cast<unsigned char>(static_cast<unsigned long long>(v147) << v142);
        }

        const bool v148 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[0] == 1u);
        bool v149;
        if (v148)
        {
            v149 = true;
        }
        else
        {
            v149 = false;
        }

        const bool v150 = !v149;
        bool v171;
        if (v150)
        {
            v171 = true;
        }
        else
        {
            const bool v151 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[1] == 1u);
            bool v152;
            if (v151)
            {
                v152 = true;
            }
            else
            {
                v152 = false;
            }

            const bool v153 = !v152;
            bool v170;
            if (v153)
            {
                v170 = true;
            }
            else
            {
                const bool v154 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[2] == 1u);
                bool v155;
                if (v154)
                {
                    v155 = true;
                }
                else
                {
                    v155 = false;
                }

                const bool v156 = !v155;
                bool v169;
                if (v156)
                {
                    v169 = true;
                }
                else
                {
                    const bool v157 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[3] == 1u);
                    bool v158;
                    if (v157)
                    {
                        v158 = true;
                    }
                    else
                    {
                        v158 = false;
                    }

                    const bool v159 = !v158;
                    bool v168;
                    if (v159)
                    {
                        v168 = true;
                    }
                    else
                    {
                        const bool v160 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[4] == 1u);
                        bool v161;
                        if (v160)
                        {
                            v161 = true;
                        }
                        else
                        {
                            v161 = false;
                        }

                        const bool v162 = !v161;
                        bool v167;
                        if (v162)
                        {
                            v167 = true;
                        }
                        else
                        {
                            const bool v163 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[5] == 1u);
                            bool v164;
                            if (v163)
                            {
                                v164 = true;
                            }
                            else
                            {
                                v164 = false;
                            }

                            const bool v165 = !v164;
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

                        v168 = v167;
                    }

                    v169 = v168;
                }

                v170 = v169;
            }

            v171 = v170;
        }

        const bool v172 = (v171 == true);
        bool v183;
        bool v185;
        if (v172)
        {
            [[maybe_unused]] size_t loop_v173;
            loop_v173 = 0;
            for (std::size_t v174 = 0; v174 < 6; ++v174)
            {
                bool v179;
                if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v174] == 0u)
                {
                    const bool v175 = (((static_cast<unsigned long long>(loop_v0) >> v174) & 1u) != 0);
                    const bool v176 = !v175;
                    v179 = v176;
                }
                else
                {
                    bool v178;
                    if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v174] == 1u)
                    {
                        v178 = false;
                    }
                    else
                    {
                        const bool v177 = (((static_cast<unsigned long long>(loop_v0) >> v174) & 1u) != 0);
                        v178 = v177;
                    }

                    v179 = v178;
                }

                const bool v180 = (v179 == true);
                size_t v182;
                if (v180)
                {
                    const size_t v181 = CodegenInteger::Add<size_t>(loop_v173, 1);
                    v182 = v181;
                }
                else
                {
                    v182 = loop_v173;
                }

                loop_v173 = v182;
            }

            v183 = true;
            v185 = ((((input.m_state.m_logic.m_fst.m_operations[2].m_rhs) >> loop_v173) & 1u) != 0);
        }
        else
        {
            v183 = false;
            v185 = bool{};
        }

        bool v186;
        if (v183)
        {
            v186 = v185;
        }
        else
        {
            v186 = false;
        }

        [[maybe_unused]] size_t loop_v187;
        loop_v187 = 0;
        for (std::size_t v188 = 0; v188 < 6; ++v188)
        {
            const bool v189 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v188] == 1u);
            bool v190;
            if (v189)
            {
                v190 = true;
            }
            else
            {
                v190 = false;
            }

            const bool v191 = !v190;
            const bool v192 = (v191 == true);
            size_t v194;
            if (v192)
            {
                const size_t v193 = CodegenInteger::Add<size_t>(loop_v187, 1);
                v194 = v193;
            }
            else
            {
                v194 = loop_v187;
            }

            loop_v187 = v194;
        }

        unsigned char v195{};
        for (std::size_t v196 = 0; v196 < 6; ++v196)
        {
            bool v201;
            if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v196] == 0u)
            {
                const bool v197 = (((static_cast<unsigned long long>(loop_v0) >> v196) & 1u) != 0);
                const bool v198 = !v197;
                v201 = v198;
            }
            else
            {
                bool v200;
                if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v196] == 1u)
                {
                    v200 = false;
                }
                else
                {
                    const bool v199 = (((static_cast<unsigned long long>(loop_v0) >> v196) & 1u) != 0);
                    v200 = v199;
                }

                v201 = v200;
            }

            v195 |= static_cast<unsigned char>(static_cast<unsigned long long>(v201) << v196);
        }

        const bool v202 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[0] == 1u);
        bool v203;
        if (v202)
        {
            v203 = true;
        }
        else
        {
            v203 = false;
        }

        const bool v204 = !v203;
        bool v225;
        if (v204)
        {
            v225 = true;
        }
        else
        {
            const bool v205 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[1] == 1u);
            bool v206;
            if (v205)
            {
                v206 = true;
            }
            else
            {
                v206 = false;
            }

            const bool v207 = !v206;
            bool v224;
            if (v207)
            {
                v224 = true;
            }
            else
            {
                const bool v208 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[2] == 1u);
                bool v209;
                if (v208)
                {
                    v209 = true;
                }
                else
                {
                    v209 = false;
                }

                const bool v210 = !v209;
                bool v223;
                if (v210)
                {
                    v223 = true;
                }
                else
                {
                    const bool v211 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[3] == 1u);
                    bool v212;
                    if (v211)
                    {
                        v212 = true;
                    }
                    else
                    {
                        v212 = false;
                    }

                    const bool v213 = !v212;
                    bool v222;
                    if (v213)
                    {
                        v222 = true;
                    }
                    else
                    {
                        const bool v214 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[4] == 1u);
                        bool v215;
                        if (v214)
                        {
                            v215 = true;
                        }
                        else
                        {
                            v215 = false;
                        }

                        const bool v216 = !v215;
                        bool v221;
                        if (v216)
                        {
                            v221 = true;
                        }
                        else
                        {
                            const bool v217 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[5] == 1u);
                            bool v218;
                            if (v217)
                            {
                                v218 = true;
                            }
                            else
                            {
                                v218 = false;
                            }

                            const bool v219 = !v218;
                            bool v220;
                            if (v219)
                            {
                                v220 = true;
                            }
                            else
                            {
                                v220 = false;
                            }

                            v221 = v220;
                        }

                        v222 = v221;
                    }

                    v223 = v222;
                }

                v224 = v223;
            }

            v225 = v224;
        }

        const bool v226 = (v225 == true);
        bool v237;
        bool v239;
        if (v226)
        {
            [[maybe_unused]] size_t loop_v227;
            loop_v227 = 0;
            for (std::size_t v228 = 0; v228 < 6; ++v228)
            {
                bool v233;
                if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v228] == 0u)
                {
                    const bool v229 = (((static_cast<unsigned long long>(loop_v0) >> v228) & 1u) != 0);
                    const bool v230 = !v229;
                    v233 = v230;
                }
                else
                {
                    bool v232;
                    if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v228] == 1u)
                    {
                        v232 = false;
                    }
                    else
                    {
                        const bool v231 = (((static_cast<unsigned long long>(loop_v0) >> v228) & 1u) != 0);
                        v232 = v231;
                    }

                    v233 = v232;
                }

                const bool v234 = (v233 == true);
                size_t v236;
                if (v234)
                {
                    const size_t v235 = CodegenInteger::Add<size_t>(loop_v227, 1);
                    v236 = v235;
                }
                else
                {
                    v236 = loop_v227;
                }

                loop_v227 = v236;
            }

            v237 = true;
            v239 = ((((input.m_state.m_logic.m_fst.m_operations[3].m_rhs) >> loop_v227) & 1u) != 0);
        }
        else
        {
            v237 = false;
            v239 = bool{};
        }

        bool v240;
        if (v237)
        {
            v240 = v239;
        }
        else
        {
            v240 = false;
        }

        [[maybe_unused]] size_t loop_v241;
        loop_v241 = 0;
        for (std::size_t v242 = 0; v242 < 6; ++v242)
        {
            const bool v243 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v242] == 1u);
            bool v244;
            if (v243)
            {
                v244 = true;
            }
            else
            {
                v244 = false;
            }

            const bool v245 = !v244;
            const bool v246 = (v245 == true);
            size_t v248;
            if (v246)
            {
                const size_t v247 = CodegenInteger::Add<size_t>(loop_v241, 1);
                v248 = v247;
            }
            else
            {
                v248 = loop_v241;
            }

            loop_v241 = v248;
        }

        unsigned char v249{};
        for (std::size_t v250 = 0; v250 < 6; ++v250)
        {
            bool v255;
            if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v250] == 0u)
            {
                const bool v251 = (((static_cast<unsigned long long>(loop_v0) >> v250) & 1u) != 0);
                const bool v252 = !v251;
                v255 = v252;
            }
            else
            {
                bool v254;
                if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v250] == 1u)
                {
                    v254 = false;
                }
                else
                {
                    const bool v253 = (((static_cast<unsigned long long>(loop_v0) >> v250) & 1u) != 0);
                    v254 = v253;
                }

                v255 = v254;
            }

            v249 |= static_cast<unsigned char>(static_cast<unsigned long long>(v255) << v250);
        }

        const bool v256 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[0] == 1u);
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
            const bool v259 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[1] == 1u);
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
                const bool v262 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[2] == 1u);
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
                    const bool v265 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[3] == 1u);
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
                        const bool v268 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[4] == 1u);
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
                            const bool v271 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[5] == 1u);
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

        const bool v280 = (v279 == true);
        bool v291;
        bool v293;
        if (v280)
        {
            [[maybe_unused]] size_t loop_v281;
            loop_v281 = 0;
            for (std::size_t v282 = 0; v282 < 6; ++v282)
            {
                bool v287;
                if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v282] == 0u)
                {
                    const bool v283 = (((static_cast<unsigned long long>(loop_v0) >> v282) & 1u) != 0);
                    const bool v284 = !v283;
                    v287 = v284;
                }
                else
                {
                    bool v286;
                    if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v282] == 1u)
                    {
                        v286 = false;
                    }
                    else
                    {
                        const bool v285 = (((static_cast<unsigned long long>(loop_v0) >> v282) & 1u) != 0);
                        v286 = v285;
                    }

                    v287 = v286;
                }

                const bool v288 = (v287 == true);
                size_t v290;
                if (v288)
                {
                    const size_t v289 = CodegenInteger::Add<size_t>(loop_v281, 1);
                    v290 = v289;
                }
                else
                {
                    v290 = loop_v281;
                }

                loop_v281 = v290;
            }

            v291 = true;
            v293 = ((((input.m_state.m_logic.m_fst.m_operations[4].m_rhs) >> loop_v281) & 1u) != 0);
        }
        else
        {
            v291 = false;
            v293 = bool{};
        }

        bool v294;
        if (v291)
        {
            v294 = v293;
        }
        else
        {
            v294 = false;
        }

        [[maybe_unused]] size_t loop_v295;
        loop_v295 = 0;
        for (std::size_t v296 = 0; v296 < 6; ++v296)
        {
            const bool v297 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v296] == 1u);
            bool v298;
            if (v297)
            {
                v298 = true;
            }
            else
            {
                v298 = false;
            }

            const bool v299 = !v298;
            const bool v300 = (v299 == true);
            size_t v302;
            if (v300)
            {
                const size_t v301 = CodegenInteger::Add<size_t>(loop_v295, 1);
                v302 = v301;
            }
            else
            {
                v302 = loop_v295;
            }

            loop_v295 = v302;
        }

        unsigned char v303{};
        for (std::size_t v304 = 0; v304 < 6; ++v304)
        {
            bool v309;
            if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v304] == 0u)
            {
                const bool v305 = (((static_cast<unsigned long long>(loop_v0) >> v304) & 1u) != 0);
                const bool v306 = !v305;
                v309 = v306;
            }
            else
            {
                bool v308;
                if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v304] == 1u)
                {
                    v308 = false;
                }
                else
                {
                    const bool v307 = (((static_cast<unsigned long long>(loop_v0) >> v304) & 1u) != 0);
                    v308 = v307;
                }

                v309 = v308;
            }

            v303 |= static_cast<unsigned char>(static_cast<unsigned long long>(v309) << v304);
        }

        const bool v310 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[0] == 1u);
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
        bool v333;
        if (v312)
        {
            v333 = true;
        }
        else
        {
            const bool v313 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[1] == 1u);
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
            bool v332;
            if (v315)
            {
                v332 = true;
            }
            else
            {
                const bool v316 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[2] == 1u);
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
                bool v331;
                if (v318)
                {
                    v331 = true;
                }
                else
                {
                    const bool v319 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[3] == 1u);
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
                    bool v330;
                    if (v321)
                    {
                        v330 = true;
                    }
                    else
                    {
                        const bool v322 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[4] == 1u);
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
                        bool v329;
                        if (v324)
                        {
                            v329 = true;
                        }
                        else
                        {
                            const bool v325 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[5] == 1u);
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
                            bool v328;
                            if (v327)
                            {
                                v328 = true;
                            }
                            else
                            {
                                v328 = false;
                            }

                            v329 = v328;
                        }

                        v330 = v329;
                    }

                    v331 = v330;
                }

                v332 = v331;
            }

            v333 = v332;
        }

        const bool v334 = (v333 == true);
        bool v345;
        bool v347;
        if (v334)
        {
            [[maybe_unused]] size_t loop_v335;
            loop_v335 = 0;
            for (std::size_t v336 = 0; v336 < 6; ++v336)
            {
                bool v341;
                if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v336] == 0u)
                {
                    const bool v337 = (((static_cast<unsigned long long>(loop_v0) >> v336) & 1u) != 0);
                    const bool v338 = !v337;
                    v341 = v338;
                }
                else
                {
                    bool v340;
                    if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v336] == 1u)
                    {
                        v340 = false;
                    }
                    else
                    {
                        const bool v339 = (((static_cast<unsigned long long>(loop_v0) >> v336) & 1u) != 0);
                        v340 = v339;
                    }

                    v341 = v340;
                }

                const bool v342 = (v341 == true);
                size_t v344;
                if (v342)
                {
                    const size_t v343 = CodegenInteger::Add<size_t>(loop_v335, 1);
                    v344 = v343;
                }
                else
                {
                    v344 = loop_v335;
                }

                loop_v335 = v344;
            }

            v345 = true;
            v347 = ((((input.m_state.m_logic.m_fst.m_operations[5].m_rhs) >> loop_v335) & 1u) != 0);
        }
        else
        {
            v345 = false;
            v347 = bool{};
        }

        bool v348;
        if (v345)
        {
            v348 = v347;
        }
        else
        {
            v348 = false;
        }

        std::array<std::uint8_t, 3> v349;
        for (std::size_t v350 = 0; v350 < 3; ++v350)
        {
            [[maybe_unused]] size_t loop_v351;
            loop_v351 = 0;
            for (std::size_t v352 = 0; v352 < 6; ++v352)
            {
                std::array<std::tuple<bool, std::tuple<size_t, bool>>, 6> v353;
                for (std::size_t v354 = 0; v354 < 6; ++v354)
                {
                    const bool v355 = (input.m_state.m_logic.m_fst.m_operations[v354].m_inputs[0] == 1u);
                    bool v356;
                    if (v355)
                    {
                        v356 = true;
                    }
                    else
                    {
                        v356 = false;
                    }

                    const bool v357 = !v356;
                    bool v378;
                    if (v357)
                    {
                        v378 = true;
                    }
                    else
                    {
                        const bool v358 = (input.m_state.m_logic.m_fst.m_operations[v354].m_inputs[1] == 1u);
                        bool v359;
                        if (v358)
                        {
                            v359 = true;
                        }
                        else
                        {
                            v359 = false;
                        }

                        const bool v360 = !v359;
                        bool v377;
                        if (v360)
                        {
                            v377 = true;
                        }
                        else
                        {
                            const bool v361 = (input.m_state.m_logic.m_fst.m_operations[v354].m_inputs[2] == 1u);
                            bool v362;
                            if (v361)
                            {
                                v362 = true;
                            }
                            else
                            {
                                v362 = false;
                            }

                            const bool v363 = !v362;
                            bool v376;
                            if (v363)
                            {
                                v376 = true;
                            }
                            else
                            {
                                const bool v364 = (input.m_state.m_logic.m_fst.m_operations[v354].m_inputs[3] == 1u);
                                bool v365;
                                if (v364)
                                {
                                    v365 = true;
                                }
                                else
                                {
                                    v365 = false;
                                }

                                const bool v366 = !v365;
                                bool v375;
                                if (v366)
                                {
                                    v375 = true;
                                }
                                else
                                {
                                    const bool v367 = (input.m_state.m_logic.m_fst.m_operations[v354].m_inputs[4] == 1u);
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
                                    bool v374;
                                    if (v369)
                                    {
                                        v374 = true;
                                    }
                                    else
                                    {
                                        const bool v370 = (input.m_state.m_logic.m_fst.m_operations[v354].m_inputs[5] == 1u);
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
                                        bool v373;
                                        if (v372)
                                        {
                                            v373 = true;
                                        }
                                        else
                                        {
                                            v373 = false;
                                        }

                                        v374 = v373;
                                    }

                                    v375 = v374;
                                }

                                v376 = v375;
                            }

                            v377 = v376;
                        }

                        v378 = v377;
                    }

                    const bool v379 = (v378 == true);
                    bool v390;
                    size_t v391;
                    bool v392;
                    if (v379)
                    {
                        [[maybe_unused]] size_t loop_v380;
                        loop_v380 = 0;
                        for (std::size_t v381 = 0; v381 < 6; ++v381)
                        {
                            bool v386;
                            if (input.m_state.m_logic.m_fst.m_operations[v354].m_inputs[v381] == 0u)
                            {
                                const bool v382 = (((static_cast<unsigned long long>(loop_v0) >> v381) & 1u) != 0);
                                const bool v383 = !v382;
                                v386 = v383;
                            }
                            else
                            {
                                bool v385;
                                if (input.m_state.m_logic.m_fst.m_operations[v354].m_inputs[v381] == 1u)
                                {
                                    v385 = false;
                                }
                                else
                                {
                                    const bool v384 = (((static_cast<unsigned long long>(loop_v0) >> v381) & 1u) != 0);
                                    v385 = v384;
                                }

                                v386 = v385;
                            }

                            const bool v387 = (v386 == true);
                            size_t v389;
                            if (v387)
                            {
                                const size_t v388 = CodegenInteger::Add<size_t>(loop_v380, 1);
                                v389 = v388;
                            }
                            else
                            {
                                v389 = loop_v380;
                            }

                            loop_v380 = v389;
                        }

                        v390 = true;
                        v391 = input.m_state.m_logic.m_fst.m_operations[v354].m_target;
                        v392 = ((((input.m_state.m_logic.m_fst.m_operations[v354].m_rhs) >> loop_v380) & 1u) != 0);
                    }
                    else
                    {
                        v390 = false;
                        v391 = size_t{};
                        v392 = bool{};
                    }

                    std::get<0>(v353[v354]) = v390;
                    std::get<0>(std::get<1>(v353[v354])) = v391;
                    std::get<1>(std::get<1>(v353[v354])) = v392;
                }

                bool v396;
                if (std::get<0>(v353[v352]))
                {
                    const bool v393 = (std::get<0>(std::get<1>(v353[v352])) == v350);
                    bool v394;
                    if (v393)
                    {
                        v394 = true;
                    }
                    else
                    {
                        v394 = false;
                    }

                    bool v395;
                    if (v394)
                    {
                        v395 = std::get<1>(std::get<1>(v353[v352]));
                    }
                    else
                    {
                        v395 = false;
                    }

                    v396 = v395;
                }
                else
                {
                    v396 = false;
                }

                const bool v397 = (v396 == true);
                size_t v399;
                if (v397)
                {
                    const size_t v398 = CodegenInteger::Add<size_t>(loop_v351, 1);
                    v399 = v398;
                }
                else
                {
                    v399 = loop_v351;
                }

                loop_v351 = v399;
            }

            const std::uint8_t v400 = static_cast<std::uint8_t>(loop_v351);
            v349[v350] = v400;
        }

        std::array<std::uint8_t, 3> v401;
        for (std::size_t v402 = 0; v402 < 3; ++v402)
        {
            [[maybe_unused]] size_t loop_v403;
            loop_v403 = 0;
            for (std::size_t v404 = 0; v404 < 6; ++v404)
            {
                std::array<std::tuple<bool, std::tuple<size_t, bool>>, 6> v405;
                for (std::size_t v406 = 0; v406 < 6; ++v406)
                {
                    const bool v407 = (input.m_state.m_logic.m_fst.m_operations[v406].m_inputs[0] == 1u);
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
                    bool v430;
                    if (v409)
                    {
                        v430 = true;
                    }
                    else
                    {
                        const bool v410 = (input.m_state.m_logic.m_fst.m_operations[v406].m_inputs[1] == 1u);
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
                        bool v429;
                        if (v412)
                        {
                            v429 = true;
                        }
                        else
                        {
                            const bool v413 = (input.m_state.m_logic.m_fst.m_operations[v406].m_inputs[2] == 1u);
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
                            bool v428;
                            if (v415)
                            {
                                v428 = true;
                            }
                            else
                            {
                                const bool v416 = (input.m_state.m_logic.m_fst.m_operations[v406].m_inputs[3] == 1u);
                                bool v417;
                                if (v416)
                                {
                                    v417 = true;
                                }
                                else
                                {
                                    v417 = false;
                                }

                                const bool v418 = !v417;
                                bool v427;
                                if (v418)
                                {
                                    v427 = true;
                                }
                                else
                                {
                                    const bool v419 = (input.m_state.m_logic.m_fst.m_operations[v406].m_inputs[4] == 1u);
                                    bool v420;
                                    if (v419)
                                    {
                                        v420 = true;
                                    }
                                    else
                                    {
                                        v420 = false;
                                    }

                                    const bool v421 = !v420;
                                    bool v426;
                                    if (v421)
                                    {
                                        v426 = true;
                                    }
                                    else
                                    {
                                        const bool v422 = (input.m_state.m_logic.m_fst.m_operations[v406].m_inputs[5] == 1u);
                                        bool v423;
                                        if (v422)
                                        {
                                            v423 = true;
                                        }
                                        else
                                        {
                                            v423 = false;
                                        }

                                        const bool v424 = !v423;
                                        bool v425;
                                        if (v424)
                                        {
                                            v425 = true;
                                        }
                                        else
                                        {
                                            v425 = false;
                                        }

                                        v426 = v425;
                                    }

                                    v427 = v426;
                                }

                                v428 = v427;
                            }

                            v429 = v428;
                        }

                        v430 = v429;
                    }

                    const bool v431 = (v430 == true);
                    bool v442;
                    size_t v443;
                    bool v444;
                    if (v431)
                    {
                        [[maybe_unused]] size_t loop_v432;
                        loop_v432 = 0;
                        for (std::size_t v433 = 0; v433 < 6; ++v433)
                        {
                            bool v438;
                            if (input.m_state.m_logic.m_fst.m_operations[v406].m_inputs[v433] == 0u)
                            {
                                const bool v434 = (((static_cast<unsigned long long>(loop_v0) >> v433) & 1u) != 0);
                                const bool v435 = !v434;
                                v438 = v435;
                            }
                            else
                            {
                                bool v437;
                                if (input.m_state.m_logic.m_fst.m_operations[v406].m_inputs[v433] == 1u)
                                {
                                    v437 = false;
                                }
                                else
                                {
                                    const bool v436 = (((static_cast<unsigned long long>(loop_v0) >> v433) & 1u) != 0);
                                    v437 = v436;
                                }

                                v438 = v437;
                            }

                            const bool v439 = (v438 == true);
                            size_t v441;
                            if (v439)
                            {
                                const size_t v440 = CodegenInteger::Add<size_t>(loop_v432, 1);
                                v441 = v440;
                            }
                            else
                            {
                                v441 = loop_v432;
                            }

                            loop_v432 = v441;
                        }

                        v442 = true;
                        v443 = input.m_state.m_logic.m_fst.m_operations[v406].m_target;
                        v444 = ((((input.m_state.m_logic.m_fst.m_operations[v406].m_rhs) >> loop_v432) & 1u) != 0);
                    }
                    else
                    {
                        v442 = false;
                        v443 = size_t{};
                        v444 = bool{};
                    }

                    std::get<0>(v405[v406]) = v442;
                    std::get<0>(std::get<1>(v405[v406])) = v443;
                    std::get<1>(std::get<1>(v405[v406])) = v444;
                }

                bool v447;
                if (std::get<0>(v405[v404]))
                {
                    const bool v445 = (std::get<0>(std::get<1>(v405[v404])) == v402);
                    bool v446;
                    if (v445)
                    {
                        v446 = true;
                    }
                    else
                    {
                        v446 = false;
                    }

                    v447 = v446;
                }
                else
                {
                    v447 = false;
                }

                const bool v448 = (v447 == true);
                size_t v450;
                if (v448)
                {
                    const size_t v449 = CodegenInteger::Add<size_t>(loop_v403, 1);
                    v450 = v449;
                }
                else
                {
                    v450 = loop_v403;
                }

                loop_v403 = v450;
            }

            const std::uint8_t v451 = static_cast<std::uint8_t>(loop_v403);
            v401[v402] = v451;
        }

        [[maybe_unused]] size_t loop_v452;
        loop_v452 = input.m_time.m_period[5];
        for (std::size_t v453 = 0; v453 < 6; ++v453)
        {
            const size_t v454 = (static_cast<size_t>(3) * static_cast<size_t>(0));
            const size_t v455 = (v454 + 0);
            const bool v456 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v455].m_lens) >> v453) & 1u) != 0);
            bool v465;
            if (v456)
            {
                v465 = true;
            }
            else
            {
                const size_t v457 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                const size_t v458 = (v457 + 1);
                const bool v459 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v458].m_lens) >> v453) & 1u) != 0);
                bool v464;
                if (v459)
                {
                    v464 = true;
                }
                else
                {
                    const size_t v460 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v461 = (v460 + 2);
                    const bool v462 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v461].m_lens) >> v453) & 1u) != 0);
                    bool v463;
                    if (v462)
                    {
                        v463 = true;
                    }
                    else
                    {
                        v463 = false;
                    }

                    v464 = v463;
                }

                v465 = v464;
            }

            bool v468;
            if (input.m_arp.m_clock[0].m_present)
            {
                const bool v466 = (input.m_arp.m_clock[0].m_value == v453);
                bool v467;
                if (v466)
                {
                    v467 = true;
                }
                else
                {
                    v467 = false;
                }

                v468 = v467;
            }
            else
            {
                v468 = false;
            }

            bool v469;
            if (v468)
            {
                v469 = true;
            }
            else
            {
                v469 = v465;
            }

            const bool v470 = (v469 == true);
            size_t v472;
            if (v470)
            {
                const size_t v471 = std::gcd<size_t, size_t>(loop_v452, input.m_time.m_period[v453]);
                v472 = v471;
            }
            else
            {
                v472 = loop_v452;
            }

            loop_v452 = v472;
        }

        const size_t v473 = CodegenInteger::NatDiv(input.m_time.m_period[5], loop_v452);
        [[maybe_unused]] size_t loop_v474;
        loop_v474 = input.m_time.m_period[5];
        for (std::size_t v475 = 0; v475 < 6; ++v475)
        {
            const size_t v476 = (static_cast<size_t>(3) * static_cast<size_t>(1));
            const size_t v477 = (v476 + 0);
            const bool v478 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v477].m_lens) >> v475) & 1u) != 0);
            bool v487;
            if (v478)
            {
                v487 = true;
            }
            else
            {
                const size_t v479 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                const size_t v480 = (v479 + 1);
                const bool v481 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v480].m_lens) >> v475) & 1u) != 0);
                bool v486;
                if (v481)
                {
                    v486 = true;
                }
                else
                {
                    const size_t v482 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v483 = (v482 + 2);
                    const bool v484 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v483].m_lens) >> v475) & 1u) != 0);
                    bool v485;
                    if (v484)
                    {
                        v485 = true;
                    }
                    else
                    {
                        v485 = false;
                    }

                    v486 = v485;
                }

                v487 = v486;
            }

            bool v490;
            if (input.m_arp.m_clock[1].m_present)
            {
                const bool v488 = (input.m_arp.m_clock[1].m_value == v475);
                bool v489;
                if (v488)
                {
                    v489 = true;
                }
                else
                {
                    v489 = false;
                }

                v490 = v489;
            }
            else
            {
                v490 = false;
            }

            bool v491;
            if (v490)
            {
                v491 = true;
            }
            else
            {
                v491 = v487;
            }

            const bool v492 = (v491 == true);
            size_t v494;
            if (v492)
            {
                const size_t v493 = std::gcd<size_t, size_t>(loop_v474, input.m_time.m_period[v475]);
                v494 = v493;
            }
            else
            {
                v494 = loop_v474;
            }

            loop_v474 = v494;
        }

        const size_t v495 = CodegenInteger::NatDiv(input.m_time.m_period[5], loop_v474);
        [[maybe_unused]] size_t loop_v496;
        loop_v496 = input.m_time.m_period[5];
        for (std::size_t v497 = 0; v497 < 6; ++v497)
        {
            const size_t v498 = (static_cast<size_t>(3) * static_cast<size_t>(2));
            const size_t v499 = (v498 + 0);
            const bool v500 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v499].m_lens) >> v497) & 1u) != 0);
            bool v509;
            if (v500)
            {
                v509 = true;
            }
            else
            {
                const size_t v501 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                const size_t v502 = (v501 + 1);
                const bool v503 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v502].m_lens) >> v497) & 1u) != 0);
                bool v508;
                if (v503)
                {
                    v508 = true;
                }
                else
                {
                    const size_t v504 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v505 = (v504 + 2);
                    const bool v506 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v505].m_lens) >> v497) & 1u) != 0);
                    bool v507;
                    if (v506)
                    {
                        v507 = true;
                    }
                    else
                    {
                        v507 = false;
                    }

                    v508 = v507;
                }

                v509 = v508;
            }

            bool v512;
            if (input.m_arp.m_clock[2].m_present)
            {
                const bool v510 = (input.m_arp.m_clock[2].m_value == v497);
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
            else
            {
                v512 = false;
            }

            bool v513;
            if (v512)
            {
                v513 = true;
            }
            else
            {
                v513 = v509;
            }

            const bool v514 = (v513 == true);
            size_t v516;
            if (v514)
            {
                const size_t v515 = std::gcd<size_t, size_t>(loop_v496, input.m_time.m_period[v497]);
                v516 = v515;
            }
            else
            {
                v516 = loop_v496;
            }

            loop_v496 = v516;
        }

        const size_t v517 = CodegenInteger::NatDiv(input.m_time.m_period[5], loop_v496);
        bool v608;
        size_t v609;
        if (input.m_arp.m_clock[0].m_present)
        {
            const std::int64_t v518 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[0].m_value]);
            const std::int64_t v519 = CodegenInteger::FloorDiv(input.m_tick, v518);
            bool v520;
            size_t v521;
            if (input.m_arp.m_reset[0].m_present)
            {
                v520 = true;
                v521 = input.m_time.m_period[input.m_arp.m_reset[0].m_value];
            }
            else
            {
                v520 = false;
                v521 = size_t{};
            }

            size_t v528;
            if (v520)
            {
                const size_t v522 = CodegenInteger::NatMod(v521, input.m_time.m_period[input.m_arp.m_clock[0].m_value]);
                const bool v523 = (v522 == 0);
                bool v524;
                if (v523)
                {
                    v524 = true;
                }
                else
                {
                    v524 = false;
                }

                const bool v525 = (v524 == true);
                size_t v527;
                if (v525)
                {
                    const size_t v526 = CodegenInteger::NatDiv(v521, input.m_time.m_period[input.m_arp.m_clock[0].m_value]);
                    v527 = v526;
                }
                else
                {
                    v527 = 0;
                }

                v528 = v527;
            }
            else
            {
                v528 = 0;
            }

            const bool v529 = (0 < v528);
            size_t v532;
            std::int64_t v533;
            if (v529)
            {
                const std::int64_t v530 = static_cast<std::int64_t>(v528);
                const std::int64_t v531 = CodegenInteger::EuclideanMod(v519, v530);
                v532 = v528;
                v533 = v531;
            }
            else
            {
                v532 = v528;
                v533 = v519;
            }

            const std::int64_t v534 = CodegenInteger::FromIndex(input.m_arp.m_settings[0].m_rhythm.m_size);
            const std::int64_t v535 = CodegenInteger::EuclideanMod(v533, v534);
            const size_t v536 = static_cast<size_t>(v535);
            [[maybe_unused]] size_t loop_v539;
            loop_v539 = 0;
            for (std::size_t v540 = 0; v540 < 8; ++v540)
            {
                const bool v541 = (v540 <= v536);
                bool v542;
                if (v541)
                {
                    v542 = true;
                }
                else
                {
                    v542 = false;
                }

                bool v543;
                if (v542)
                {
                    v543 = ((((input.m_arp.m_settings[0].m_rhythm.m_gate) >> v540) & 1u) != 0);
                }
                else
                {
                    v543 = false;
                }

                const bool v544 = (v543 == true);
                size_t v546;
                if (v544)
                {
                    const size_t v545 = CodegenInteger::Add<size_t>(loop_v539, 1);
                    v546 = v545;
                }
                else
                {
                    v546 = loop_v539;
                }

                loop_v539 = v546;
            }

            const bool v550 = (((((input.m_arp.m_settings[0].m_rhythm.m_gate) >> v536) & 1u) != 0) == true);
            size_t v605;
            if (v550)
            {
                v605 = v536;
            }
            else
            {
                const size_t v551 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[0].m_rhythm.m_size));
                const bool v552 = (v532 == 0);
                bool v553;
                if (v552)
                {
                    v553 = true;
                }
                else
                {
                    v553 = false;
                }

                const bool v554 = (v553 == true);
                size_t v557;
                if (v554)
                {
                    v557 = input.m_arp.m_settings[0].m_rhythm.m_size;
                }
                else
                {
                    const bool v555 = (v551 <= v532);
                    size_t v556;
                    if (v555)
                    {
                        v556 = v551;
                    }
                    else
                    {
                        v556 = v532;
                    }

                    v557 = v556;
                }

                const std::int64_t v558 = CodegenInteger::FromIndex(0);
                const std::int64_t v559 = CodegenInteger::FromIndex(0);
                struct loop_v560_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v560_Type loop_v560;
                loop_v560.m_rhythmSlot = v536;
                loop_v560.m_motivePosition = v558;
                loop_v560.m_noteIndex = v559;
                for (std::size_t v561 = 0; v561 < 15; ++v561)
                {
                    const size_t v562 = (15 < v561 ? 0 : 15 - v561);
                    const bool v563 = (v562 < v557);
                    size_t v602;
                    std::int64_t v603;
                    std::int64_t v604;
                    if (v563)
                    {
                        const std::int64_t v564 = static_cast<std::int64_t>(v562);
                        const std::int64_t v565 = (v533 - v564);
                        const bool v566 = (0 < v532);
                        std::int64_t v572;
                        if (v566)
                        {
                            const std::int64_t v567 = CodegenInteger::FromIndex(0);
                            const bool v568 = (v565 < v567);
                            std::int64_t v571;
                            if (v568)
                            {
                                const std::int64_t v569 = static_cast<std::int64_t>(v532);
                                const std::int64_t v570 = (v565 + v569);
                                v571 = v570;
                            }
                            else
                            {
                                v571 = v565;
                            }

                            v572 = v571;
                        }
                        else
                        {
                            v572 = v565;
                        }

                        const std::int64_t v573 = CodegenInteger::FromIndex(input.m_arp.m_settings[0].m_rhythm.m_size);
                        const std::int64_t v574 = CodegenInteger::EuclideanMod(v572, v573);
                        const size_t v575 = static_cast<size_t>(v574);
                        const std::int64_t v576 = static_cast<std::int64_t>(v562);
                        const std::int64_t v577 = (v533 - v576);
                        const bool v578 = (0 < v532);
                        std::int64_t v584;
                        if (v578)
                        {
                            const std::int64_t v579 = CodegenInteger::FromIndex(0);
                            const bool v580 = (v577 < v579);
                            std::int64_t v583;
                            if (v580)
                            {
                                const std::int64_t v581 = static_cast<std::int64_t>(v532);
                                const std::int64_t v582 = (v577 + v581);
                                v583 = v582;
                            }
                            else
                            {
                                v583 = v577;
                            }

                            v584 = v583;
                        }
                        else
                        {
                            v584 = v577;
                        }

                        const std::int64_t v585 = CodegenInteger::FromIndex(input.m_arp.m_settings[0].m_rhythm.m_size);
                        const std::int64_t v586 = CodegenInteger::EuclideanDiv(v584, v585);
                        [[maybe_unused]] size_t loop_v587;
                        loop_v587 = 0;
                        for (std::size_t v588 = 0; v588 < 8; ++v588)
                        {
                            const bool v589 = (v588 <= v575);
                            bool v590;
                            if (v589)
                            {
                                v590 = true;
                            }
                            else
                            {
                                v590 = false;
                            }

                            bool v591;
                            if (v590)
                            {
                                v591 = ((((input.m_arp.m_settings[0].m_rhythm.m_gate) >> v588) & 1u) != 0);
                            }
                            else
                            {
                                v591 = false;
                            }

                            const bool v592 = (v591 == true);
                            size_t v594;
                            if (v592)
                            {
                                const size_t v593 = CodegenInteger::Add<size_t>(loop_v587, 1);
                                v594 = v593;
                            }
                            else
                            {
                                v594 = loop_v587;
                            }

                            loop_v587 = v594;
                        }

                        const std::int64_t v595 = CodegenInteger::FromIndex(loop_v587);
                        const std::int64_t v596 = CodegenInteger::FromIndex(1);
                        const std::int64_t v597 = CodegenInteger::Subtract(v595, v596);
                        const bool v598 = (((((input.m_arp.m_settings[0].m_rhythm.m_gate) >> v575) & 1u) != 0) == true);
                        size_t v599;
                        std::int64_t v600;
                        std::int64_t v601;
                        if (v598)
                        {
                            v599 = v575;
                            v600 = v586;
                            v601 = v597;
                        }
                        else
                        {
                            v599 = loop_v560.m_rhythmSlot;
                            v600 = loop_v560.m_motivePosition;
                            v601 = loop_v560.m_noteIndex;
                        }

                        v602 = v599;
                        v603 = v600;
                        v604 = v601;
                    }
                    else
                    {
                        v602 = loop_v560.m_rhythmSlot;
                        v603 = loop_v560.m_motivePosition;
                        v604 = loop_v560.m_noteIndex;
                    }

                    loop_v560.m_rhythmSlot = v602;
                    loop_v560.m_motivePosition = v603;
                    loop_v560.m_noteIndex = v604;
                }

                v605 = loop_v560.m_rhythmSlot;
            }

            v608 = true;
            v609 = v605;
        }
        else
        {
            v608 = false;
            v609 = size_t{};
        }

        bool v700;
        size_t v701;
        if (input.m_arp.m_clock[0].m_present)
        {
            const std::int64_t v610 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[0].m_value]);
            const std::int64_t v611 = CodegenInteger::FloorDiv(input.m_tick, v610);
            bool v612;
            size_t v613;
            if (input.m_arp.m_reset[0].m_present)
            {
                v612 = true;
                v613 = input.m_time.m_period[input.m_arp.m_reset[0].m_value];
            }
            else
            {
                v612 = false;
                v613 = size_t{};
            }

            size_t v620;
            if (v612)
            {
                const size_t v614 = CodegenInteger::NatMod(v613, input.m_time.m_period[input.m_arp.m_clock[0].m_value]);
                const bool v615 = (v614 == 0);
                bool v616;
                if (v615)
                {
                    v616 = true;
                }
                else
                {
                    v616 = false;
                }

                const bool v617 = (v616 == true);
                size_t v619;
                if (v617)
                {
                    const size_t v618 = CodegenInteger::NatDiv(v613, input.m_time.m_period[input.m_arp.m_clock[0].m_value]);
                    v619 = v618;
                }
                else
                {
                    v619 = 0;
                }

                v620 = v619;
            }
            else
            {
                v620 = 0;
            }

            const bool v621 = (0 < v620);
            size_t v624;
            std::int64_t v625;
            if (v621)
            {
                const std::int64_t v622 = static_cast<std::int64_t>(v620);
                const std::int64_t v623 = CodegenInteger::EuclideanMod(v611, v622);
                v624 = v620;
                v625 = v623;
            }
            else
            {
                v624 = v620;
                v625 = v611;
            }

            const std::int64_t v626 = CodegenInteger::FromIndex(input.m_arp.m_settings[1].m_rhythm.m_size);
            const std::int64_t v627 = CodegenInteger::EuclideanMod(v625, v626);
            const size_t v628 = static_cast<size_t>(v627);
            [[maybe_unused]] size_t loop_v631;
            loop_v631 = 0;
            for (std::size_t v632 = 0; v632 < 8; ++v632)
            {
                const bool v633 = (v632 <= v628);
                bool v634;
                if (v633)
                {
                    v634 = true;
                }
                else
                {
                    v634 = false;
                }

                bool v635;
                if (v634)
                {
                    v635 = ((((input.m_arp.m_settings[1].m_rhythm.m_gate) >> v632) & 1u) != 0);
                }
                else
                {
                    v635 = false;
                }

                const bool v636 = (v635 == true);
                size_t v638;
                if (v636)
                {
                    const size_t v637 = CodegenInteger::Add<size_t>(loop_v631, 1);
                    v638 = v637;
                }
                else
                {
                    v638 = loop_v631;
                }

                loop_v631 = v638;
            }

            const bool v642 = (((((input.m_arp.m_settings[1].m_rhythm.m_gate) >> v628) & 1u) != 0) == true);
            size_t v697;
            if (v642)
            {
                v697 = v628;
            }
            else
            {
                const size_t v643 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[1].m_rhythm.m_size));
                const bool v644 = (v624 == 0);
                bool v645;
                if (v644)
                {
                    v645 = true;
                }
                else
                {
                    v645 = false;
                }

                const bool v646 = (v645 == true);
                size_t v649;
                if (v646)
                {
                    v649 = input.m_arp.m_settings[1].m_rhythm.m_size;
                }
                else
                {
                    const bool v647 = (v643 <= v624);
                    size_t v648;
                    if (v647)
                    {
                        v648 = v643;
                    }
                    else
                    {
                        v648 = v624;
                    }

                    v649 = v648;
                }

                const std::int64_t v650 = CodegenInteger::FromIndex(0);
                const std::int64_t v651 = CodegenInteger::FromIndex(0);
                struct loop_v652_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v652_Type loop_v652;
                loop_v652.m_rhythmSlot = v628;
                loop_v652.m_motivePosition = v650;
                loop_v652.m_noteIndex = v651;
                for (std::size_t v653 = 0; v653 < 15; ++v653)
                {
                    const size_t v654 = (15 < v653 ? 0 : 15 - v653);
                    const bool v655 = (v654 < v649);
                    size_t v694;
                    std::int64_t v695;
                    std::int64_t v696;
                    if (v655)
                    {
                        const std::int64_t v656 = static_cast<std::int64_t>(v654);
                        const std::int64_t v657 = (v625 - v656);
                        const bool v658 = (0 < v624);
                        std::int64_t v664;
                        if (v658)
                        {
                            const std::int64_t v659 = CodegenInteger::FromIndex(0);
                            const bool v660 = (v657 < v659);
                            std::int64_t v663;
                            if (v660)
                            {
                                const std::int64_t v661 = static_cast<std::int64_t>(v624);
                                const std::int64_t v662 = (v657 + v661);
                                v663 = v662;
                            }
                            else
                            {
                                v663 = v657;
                            }

                            v664 = v663;
                        }
                        else
                        {
                            v664 = v657;
                        }

                        const std::int64_t v665 = CodegenInteger::FromIndex(input.m_arp.m_settings[1].m_rhythm.m_size);
                        const std::int64_t v666 = CodegenInteger::EuclideanMod(v664, v665);
                        const size_t v667 = static_cast<size_t>(v666);
                        const std::int64_t v668 = static_cast<std::int64_t>(v654);
                        const std::int64_t v669 = (v625 - v668);
                        const bool v670 = (0 < v624);
                        std::int64_t v676;
                        if (v670)
                        {
                            const std::int64_t v671 = CodegenInteger::FromIndex(0);
                            const bool v672 = (v669 < v671);
                            std::int64_t v675;
                            if (v672)
                            {
                                const std::int64_t v673 = static_cast<std::int64_t>(v624);
                                const std::int64_t v674 = (v669 + v673);
                                v675 = v674;
                            }
                            else
                            {
                                v675 = v669;
                            }

                            v676 = v675;
                        }
                        else
                        {
                            v676 = v669;
                        }

                        const std::int64_t v677 = CodegenInteger::FromIndex(input.m_arp.m_settings[1].m_rhythm.m_size);
                        const std::int64_t v678 = CodegenInteger::EuclideanDiv(v676, v677);
                        [[maybe_unused]] size_t loop_v679;
                        loop_v679 = 0;
                        for (std::size_t v680 = 0; v680 < 8; ++v680)
                        {
                            const bool v681 = (v680 <= v667);
                            bool v682;
                            if (v681)
                            {
                                v682 = true;
                            }
                            else
                            {
                                v682 = false;
                            }

                            bool v683;
                            if (v682)
                            {
                                v683 = ((((input.m_arp.m_settings[1].m_rhythm.m_gate) >> v680) & 1u) != 0);
                            }
                            else
                            {
                                v683 = false;
                            }

                            const bool v684 = (v683 == true);
                            size_t v686;
                            if (v684)
                            {
                                const size_t v685 = CodegenInteger::Add<size_t>(loop_v679, 1);
                                v686 = v685;
                            }
                            else
                            {
                                v686 = loop_v679;
                            }

                            loop_v679 = v686;
                        }

                        const std::int64_t v687 = CodegenInteger::FromIndex(loop_v679);
                        const std::int64_t v688 = CodegenInteger::FromIndex(1);
                        const std::int64_t v689 = CodegenInteger::Subtract(v687, v688);
                        const bool v690 = (((((input.m_arp.m_settings[1].m_rhythm.m_gate) >> v667) & 1u) != 0) == true);
                        size_t v691;
                        std::int64_t v692;
                        std::int64_t v693;
                        if (v690)
                        {
                            v691 = v667;
                            v692 = v678;
                            v693 = v689;
                        }
                        else
                        {
                            v691 = loop_v652.m_rhythmSlot;
                            v692 = loop_v652.m_motivePosition;
                            v693 = loop_v652.m_noteIndex;
                        }

                        v694 = v691;
                        v695 = v692;
                        v696 = v693;
                    }
                    else
                    {
                        v694 = loop_v652.m_rhythmSlot;
                        v695 = loop_v652.m_motivePosition;
                        v696 = loop_v652.m_noteIndex;
                    }

                    loop_v652.m_rhythmSlot = v694;
                    loop_v652.m_motivePosition = v695;
                    loop_v652.m_noteIndex = v696;
                }

                v697 = loop_v652.m_rhythmSlot;
            }

            v700 = true;
            v701 = v697;
        }
        else
        {
            v700 = false;
            v701 = size_t{};
        }

        bool v792;
        size_t v793;
        if (input.m_arp.m_clock[0].m_present)
        {
            const std::int64_t v702 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[0].m_value]);
            const std::int64_t v703 = CodegenInteger::FloorDiv(input.m_tick, v702);
            bool v704;
            size_t v705;
            if (input.m_arp.m_reset[0].m_present)
            {
                v704 = true;
                v705 = input.m_time.m_period[input.m_arp.m_reset[0].m_value];
            }
            else
            {
                v704 = false;
                v705 = size_t{};
            }

            size_t v712;
            if (v704)
            {
                const size_t v706 = CodegenInteger::NatMod(v705, input.m_time.m_period[input.m_arp.m_clock[0].m_value]);
                const bool v707 = (v706 == 0);
                bool v708;
                if (v707)
                {
                    v708 = true;
                }
                else
                {
                    v708 = false;
                }

                const bool v709 = (v708 == true);
                size_t v711;
                if (v709)
                {
                    const size_t v710 = CodegenInteger::NatDiv(v705, input.m_time.m_period[input.m_arp.m_clock[0].m_value]);
                    v711 = v710;
                }
                else
                {
                    v711 = 0;
                }

                v712 = v711;
            }
            else
            {
                v712 = 0;
            }

            const bool v713 = (0 < v712);
            size_t v716;
            std::int64_t v717;
            if (v713)
            {
                const std::int64_t v714 = static_cast<std::int64_t>(v712);
                const std::int64_t v715 = CodegenInteger::EuclideanMod(v703, v714);
                v716 = v712;
                v717 = v715;
            }
            else
            {
                v716 = v712;
                v717 = v703;
            }

            const std::int64_t v718 = CodegenInteger::FromIndex(input.m_arp.m_settings[2].m_rhythm.m_size);
            const std::int64_t v719 = CodegenInteger::EuclideanMod(v717, v718);
            const size_t v720 = static_cast<size_t>(v719);
            [[maybe_unused]] size_t loop_v723;
            loop_v723 = 0;
            for (std::size_t v724 = 0; v724 < 8; ++v724)
            {
                const bool v725 = (v724 <= v720);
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
                    v727 = ((((input.m_arp.m_settings[2].m_rhythm.m_gate) >> v724) & 1u) != 0);
                }
                else
                {
                    v727 = false;
                }

                const bool v728 = (v727 == true);
                size_t v730;
                if (v728)
                {
                    const size_t v729 = CodegenInteger::Add<size_t>(loop_v723, 1);
                    v730 = v729;
                }
                else
                {
                    v730 = loop_v723;
                }

                loop_v723 = v730;
            }

            const bool v734 = (((((input.m_arp.m_settings[2].m_rhythm.m_gate) >> v720) & 1u) != 0) == true);
            size_t v789;
            if (v734)
            {
                v789 = v720;
            }
            else
            {
                const size_t v735 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[2].m_rhythm.m_size));
                const bool v736 = (v716 == 0);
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
                size_t v741;
                if (v738)
                {
                    v741 = input.m_arp.m_settings[2].m_rhythm.m_size;
                }
                else
                {
                    const bool v739 = (v735 <= v716);
                    size_t v740;
                    if (v739)
                    {
                        v740 = v735;
                    }
                    else
                    {
                        v740 = v716;
                    }

                    v741 = v740;
                }

                const std::int64_t v742 = CodegenInteger::FromIndex(0);
                const std::int64_t v743 = CodegenInteger::FromIndex(0);
                struct loop_v744_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v744_Type loop_v744;
                loop_v744.m_rhythmSlot = v720;
                loop_v744.m_motivePosition = v742;
                loop_v744.m_noteIndex = v743;
                for (std::size_t v745 = 0; v745 < 15; ++v745)
                {
                    const size_t v746 = (15 < v745 ? 0 : 15 - v745);
                    const bool v747 = (v746 < v741);
                    size_t v786;
                    std::int64_t v787;
                    std::int64_t v788;
                    if (v747)
                    {
                        const std::int64_t v748 = static_cast<std::int64_t>(v746);
                        const std::int64_t v749 = (v717 - v748);
                        const bool v750 = (0 < v716);
                        std::int64_t v756;
                        if (v750)
                        {
                            const std::int64_t v751 = CodegenInteger::FromIndex(0);
                            const bool v752 = (v749 < v751);
                            std::int64_t v755;
                            if (v752)
                            {
                                const std::int64_t v753 = static_cast<std::int64_t>(v716);
                                const std::int64_t v754 = (v749 + v753);
                                v755 = v754;
                            }
                            else
                            {
                                v755 = v749;
                            }

                            v756 = v755;
                        }
                        else
                        {
                            v756 = v749;
                        }

                        const std::int64_t v757 = CodegenInteger::FromIndex(input.m_arp.m_settings[2].m_rhythm.m_size);
                        const std::int64_t v758 = CodegenInteger::EuclideanMod(v756, v757);
                        const size_t v759 = static_cast<size_t>(v758);
                        const std::int64_t v760 = static_cast<std::int64_t>(v746);
                        const std::int64_t v761 = (v717 - v760);
                        const bool v762 = (0 < v716);
                        std::int64_t v768;
                        if (v762)
                        {
                            const std::int64_t v763 = CodegenInteger::FromIndex(0);
                            const bool v764 = (v761 < v763);
                            std::int64_t v767;
                            if (v764)
                            {
                                const std::int64_t v765 = static_cast<std::int64_t>(v716);
                                const std::int64_t v766 = (v761 + v765);
                                v767 = v766;
                            }
                            else
                            {
                                v767 = v761;
                            }

                            v768 = v767;
                        }
                        else
                        {
                            v768 = v761;
                        }

                        const std::int64_t v769 = CodegenInteger::FromIndex(input.m_arp.m_settings[2].m_rhythm.m_size);
                        const std::int64_t v770 = CodegenInteger::EuclideanDiv(v768, v769);
                        [[maybe_unused]] size_t loop_v771;
                        loop_v771 = 0;
                        for (std::size_t v772 = 0; v772 < 8; ++v772)
                        {
                            const bool v773 = (v772 <= v759);
                            bool v774;
                            if (v773)
                            {
                                v774 = true;
                            }
                            else
                            {
                                v774 = false;
                            }

                            bool v775;
                            if (v774)
                            {
                                v775 = ((((input.m_arp.m_settings[2].m_rhythm.m_gate) >> v772) & 1u) != 0);
                            }
                            else
                            {
                                v775 = false;
                            }

                            const bool v776 = (v775 == true);
                            size_t v778;
                            if (v776)
                            {
                                const size_t v777 = CodegenInteger::Add<size_t>(loop_v771, 1);
                                v778 = v777;
                            }
                            else
                            {
                                v778 = loop_v771;
                            }

                            loop_v771 = v778;
                        }

                        const std::int64_t v779 = CodegenInteger::FromIndex(loop_v771);
                        const std::int64_t v780 = CodegenInteger::FromIndex(1);
                        const std::int64_t v781 = CodegenInteger::Subtract(v779, v780);
                        const bool v782 = (((((input.m_arp.m_settings[2].m_rhythm.m_gate) >> v759) & 1u) != 0) == true);
                        size_t v783;
                        std::int64_t v784;
                        std::int64_t v785;
                        if (v782)
                        {
                            v783 = v759;
                            v784 = v770;
                            v785 = v781;
                        }
                        else
                        {
                            v783 = loop_v744.m_rhythmSlot;
                            v784 = loop_v744.m_motivePosition;
                            v785 = loop_v744.m_noteIndex;
                        }

                        v786 = v783;
                        v787 = v784;
                        v788 = v785;
                    }
                    else
                    {
                        v786 = loop_v744.m_rhythmSlot;
                        v787 = loop_v744.m_motivePosition;
                        v788 = loop_v744.m_noteIndex;
                    }

                    loop_v744.m_rhythmSlot = v786;
                    loop_v744.m_motivePosition = v787;
                    loop_v744.m_noteIndex = v788;
                }

                v789 = loop_v744.m_rhythmSlot;
            }

            v792 = true;
            v793 = v789;
        }
        else
        {
            v792 = false;
            v793 = size_t{};
        }

        bool v884;
        size_t v885;
        if (input.m_arp.m_clock[1].m_present)
        {
            const std::int64_t v794 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[1].m_value]);
            const std::int64_t v795 = CodegenInteger::FloorDiv(input.m_tick, v794);
            bool v796;
            size_t v797;
            if (input.m_arp.m_reset[1].m_present)
            {
                v796 = true;
                v797 = input.m_time.m_period[input.m_arp.m_reset[1].m_value];
            }
            else
            {
                v796 = false;
                v797 = size_t{};
            }

            size_t v804;
            if (v796)
            {
                const size_t v798 = CodegenInteger::NatMod(v797, input.m_time.m_period[input.m_arp.m_clock[1].m_value]);
                const bool v799 = (v798 == 0);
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
                size_t v803;
                if (v801)
                {
                    const size_t v802 = CodegenInteger::NatDiv(v797, input.m_time.m_period[input.m_arp.m_clock[1].m_value]);
                    v803 = v802;
                }
                else
                {
                    v803 = 0;
                }

                v804 = v803;
            }
            else
            {
                v804 = 0;
            }

            const bool v805 = (0 < v804);
            size_t v808;
            std::int64_t v809;
            if (v805)
            {
                const std::int64_t v806 = static_cast<std::int64_t>(v804);
                const std::int64_t v807 = CodegenInteger::EuclideanMod(v795, v806);
                v808 = v804;
                v809 = v807;
            }
            else
            {
                v808 = v804;
                v809 = v795;
            }

            const std::int64_t v810 = CodegenInteger::FromIndex(input.m_arp.m_settings[3].m_rhythm.m_size);
            const std::int64_t v811 = CodegenInteger::EuclideanMod(v809, v810);
            const size_t v812 = static_cast<size_t>(v811);
            [[maybe_unused]] size_t loop_v815;
            loop_v815 = 0;
            for (std::size_t v816 = 0; v816 < 8; ++v816)
            {
                const bool v817 = (v816 <= v812);
                bool v818;
                if (v817)
                {
                    v818 = true;
                }
                else
                {
                    v818 = false;
                }

                bool v819;
                if (v818)
                {
                    v819 = ((((input.m_arp.m_settings[3].m_rhythm.m_gate) >> v816) & 1u) != 0);
                }
                else
                {
                    v819 = false;
                }

                const bool v820 = (v819 == true);
                size_t v822;
                if (v820)
                {
                    const size_t v821 = CodegenInteger::Add<size_t>(loop_v815, 1);
                    v822 = v821;
                }
                else
                {
                    v822 = loop_v815;
                }

                loop_v815 = v822;
            }

            const bool v826 = (((((input.m_arp.m_settings[3].m_rhythm.m_gate) >> v812) & 1u) != 0) == true);
            size_t v881;
            if (v826)
            {
                v881 = v812;
            }
            else
            {
                const size_t v827 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[3].m_rhythm.m_size));
                const bool v828 = (v808 == 0);
                bool v829;
                if (v828)
                {
                    v829 = true;
                }
                else
                {
                    v829 = false;
                }

                const bool v830 = (v829 == true);
                size_t v833;
                if (v830)
                {
                    v833 = input.m_arp.m_settings[3].m_rhythm.m_size;
                }
                else
                {
                    const bool v831 = (v827 <= v808);
                    size_t v832;
                    if (v831)
                    {
                        v832 = v827;
                    }
                    else
                    {
                        v832 = v808;
                    }

                    v833 = v832;
                }

                const std::int64_t v834 = CodegenInteger::FromIndex(0);
                const std::int64_t v835 = CodegenInteger::FromIndex(0);
                struct loop_v836_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v836_Type loop_v836;
                loop_v836.m_rhythmSlot = v812;
                loop_v836.m_motivePosition = v834;
                loop_v836.m_noteIndex = v835;
                for (std::size_t v837 = 0; v837 < 15; ++v837)
                {
                    const size_t v838 = (15 < v837 ? 0 : 15 - v837);
                    const bool v839 = (v838 < v833);
                    size_t v878;
                    std::int64_t v879;
                    std::int64_t v880;
                    if (v839)
                    {
                        const std::int64_t v840 = static_cast<std::int64_t>(v838);
                        const std::int64_t v841 = (v809 - v840);
                        const bool v842 = (0 < v808);
                        std::int64_t v848;
                        if (v842)
                        {
                            const std::int64_t v843 = CodegenInteger::FromIndex(0);
                            const bool v844 = (v841 < v843);
                            std::int64_t v847;
                            if (v844)
                            {
                                const std::int64_t v845 = static_cast<std::int64_t>(v808);
                                const std::int64_t v846 = (v841 + v845);
                                v847 = v846;
                            }
                            else
                            {
                                v847 = v841;
                            }

                            v848 = v847;
                        }
                        else
                        {
                            v848 = v841;
                        }

                        const std::int64_t v849 = CodegenInteger::FromIndex(input.m_arp.m_settings[3].m_rhythm.m_size);
                        const std::int64_t v850 = CodegenInteger::EuclideanMod(v848, v849);
                        const size_t v851 = static_cast<size_t>(v850);
                        const std::int64_t v852 = static_cast<std::int64_t>(v838);
                        const std::int64_t v853 = (v809 - v852);
                        const bool v854 = (0 < v808);
                        std::int64_t v860;
                        if (v854)
                        {
                            const std::int64_t v855 = CodegenInteger::FromIndex(0);
                            const bool v856 = (v853 < v855);
                            std::int64_t v859;
                            if (v856)
                            {
                                const std::int64_t v857 = static_cast<std::int64_t>(v808);
                                const std::int64_t v858 = (v853 + v857);
                                v859 = v858;
                            }
                            else
                            {
                                v859 = v853;
                            }

                            v860 = v859;
                        }
                        else
                        {
                            v860 = v853;
                        }

                        const std::int64_t v861 = CodegenInteger::FromIndex(input.m_arp.m_settings[3].m_rhythm.m_size);
                        const std::int64_t v862 = CodegenInteger::EuclideanDiv(v860, v861);
                        [[maybe_unused]] size_t loop_v863;
                        loop_v863 = 0;
                        for (std::size_t v864 = 0; v864 < 8; ++v864)
                        {
                            const bool v865 = (v864 <= v851);
                            bool v866;
                            if (v865)
                            {
                                v866 = true;
                            }
                            else
                            {
                                v866 = false;
                            }

                            bool v867;
                            if (v866)
                            {
                                v867 = ((((input.m_arp.m_settings[3].m_rhythm.m_gate) >> v864) & 1u) != 0);
                            }
                            else
                            {
                                v867 = false;
                            }

                            const bool v868 = (v867 == true);
                            size_t v870;
                            if (v868)
                            {
                                const size_t v869 = CodegenInteger::Add<size_t>(loop_v863, 1);
                                v870 = v869;
                            }
                            else
                            {
                                v870 = loop_v863;
                            }

                            loop_v863 = v870;
                        }

                        const std::int64_t v871 = CodegenInteger::FromIndex(loop_v863);
                        const std::int64_t v872 = CodegenInteger::FromIndex(1);
                        const std::int64_t v873 = CodegenInteger::Subtract(v871, v872);
                        const bool v874 = (((((input.m_arp.m_settings[3].m_rhythm.m_gate) >> v851) & 1u) != 0) == true);
                        size_t v875;
                        std::int64_t v876;
                        std::int64_t v877;
                        if (v874)
                        {
                            v875 = v851;
                            v876 = v862;
                            v877 = v873;
                        }
                        else
                        {
                            v875 = loop_v836.m_rhythmSlot;
                            v876 = loop_v836.m_motivePosition;
                            v877 = loop_v836.m_noteIndex;
                        }

                        v878 = v875;
                        v879 = v876;
                        v880 = v877;
                    }
                    else
                    {
                        v878 = loop_v836.m_rhythmSlot;
                        v879 = loop_v836.m_motivePosition;
                        v880 = loop_v836.m_noteIndex;
                    }

                    loop_v836.m_rhythmSlot = v878;
                    loop_v836.m_motivePosition = v879;
                    loop_v836.m_noteIndex = v880;
                }

                v881 = loop_v836.m_rhythmSlot;
            }

            v884 = true;
            v885 = v881;
        }
        else
        {
            v884 = false;
            v885 = size_t{};
        }

        bool v976;
        size_t v977;
        if (input.m_arp.m_clock[1].m_present)
        {
            const std::int64_t v886 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[1].m_value]);
            const std::int64_t v887 = CodegenInteger::FloorDiv(input.m_tick, v886);
            bool v888;
            size_t v889;
            if (input.m_arp.m_reset[1].m_present)
            {
                v888 = true;
                v889 = input.m_time.m_period[input.m_arp.m_reset[1].m_value];
            }
            else
            {
                v888 = false;
                v889 = size_t{};
            }

            size_t v896;
            if (v888)
            {
                const size_t v890 = CodegenInteger::NatMod(v889, input.m_time.m_period[input.m_arp.m_clock[1].m_value]);
                const bool v891 = (v890 == 0);
                bool v892;
                if (v891)
                {
                    v892 = true;
                }
                else
                {
                    v892 = false;
                }

                const bool v893 = (v892 == true);
                size_t v895;
                if (v893)
                {
                    const size_t v894 = CodegenInteger::NatDiv(v889, input.m_time.m_period[input.m_arp.m_clock[1].m_value]);
                    v895 = v894;
                }
                else
                {
                    v895 = 0;
                }

                v896 = v895;
            }
            else
            {
                v896 = 0;
            }

            const bool v897 = (0 < v896);
            size_t v900;
            std::int64_t v901;
            if (v897)
            {
                const std::int64_t v898 = static_cast<std::int64_t>(v896);
                const std::int64_t v899 = CodegenInteger::EuclideanMod(v887, v898);
                v900 = v896;
                v901 = v899;
            }
            else
            {
                v900 = v896;
                v901 = v887;
            }

            const std::int64_t v902 = CodegenInteger::FromIndex(input.m_arp.m_settings[4].m_rhythm.m_size);
            const std::int64_t v903 = CodegenInteger::EuclideanMod(v901, v902);
            const size_t v904 = static_cast<size_t>(v903);
            [[maybe_unused]] size_t loop_v907;
            loop_v907 = 0;
            for (std::size_t v908 = 0; v908 < 8; ++v908)
            {
                const bool v909 = (v908 <= v904);
                bool v910;
                if (v909)
                {
                    v910 = true;
                }
                else
                {
                    v910 = false;
                }

                bool v911;
                if (v910)
                {
                    v911 = ((((input.m_arp.m_settings[4].m_rhythm.m_gate) >> v908) & 1u) != 0);
                }
                else
                {
                    v911 = false;
                }

                const bool v912 = (v911 == true);
                size_t v914;
                if (v912)
                {
                    const size_t v913 = CodegenInteger::Add<size_t>(loop_v907, 1);
                    v914 = v913;
                }
                else
                {
                    v914 = loop_v907;
                }

                loop_v907 = v914;
            }

            const bool v918 = (((((input.m_arp.m_settings[4].m_rhythm.m_gate) >> v904) & 1u) != 0) == true);
            size_t v973;
            if (v918)
            {
                v973 = v904;
            }
            else
            {
                const size_t v919 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[4].m_rhythm.m_size));
                const bool v920 = (v900 == 0);
                bool v921;
                if (v920)
                {
                    v921 = true;
                }
                else
                {
                    v921 = false;
                }

                const bool v922 = (v921 == true);
                size_t v925;
                if (v922)
                {
                    v925 = input.m_arp.m_settings[4].m_rhythm.m_size;
                }
                else
                {
                    const bool v923 = (v919 <= v900);
                    size_t v924;
                    if (v923)
                    {
                        v924 = v919;
                    }
                    else
                    {
                        v924 = v900;
                    }

                    v925 = v924;
                }

                const std::int64_t v926 = CodegenInteger::FromIndex(0);
                const std::int64_t v927 = CodegenInteger::FromIndex(0);
                struct loop_v928_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v928_Type loop_v928;
                loop_v928.m_rhythmSlot = v904;
                loop_v928.m_motivePosition = v926;
                loop_v928.m_noteIndex = v927;
                for (std::size_t v929 = 0; v929 < 15; ++v929)
                {
                    const size_t v930 = (15 < v929 ? 0 : 15 - v929);
                    const bool v931 = (v930 < v925);
                    size_t v970;
                    std::int64_t v971;
                    std::int64_t v972;
                    if (v931)
                    {
                        const std::int64_t v932 = static_cast<std::int64_t>(v930);
                        const std::int64_t v933 = (v901 - v932);
                        const bool v934 = (0 < v900);
                        std::int64_t v940;
                        if (v934)
                        {
                            const std::int64_t v935 = CodegenInteger::FromIndex(0);
                            const bool v936 = (v933 < v935);
                            std::int64_t v939;
                            if (v936)
                            {
                                const std::int64_t v937 = static_cast<std::int64_t>(v900);
                                const std::int64_t v938 = (v933 + v937);
                                v939 = v938;
                            }
                            else
                            {
                                v939 = v933;
                            }

                            v940 = v939;
                        }
                        else
                        {
                            v940 = v933;
                        }

                        const std::int64_t v941 = CodegenInteger::FromIndex(input.m_arp.m_settings[4].m_rhythm.m_size);
                        const std::int64_t v942 = CodegenInteger::EuclideanMod(v940, v941);
                        const size_t v943 = static_cast<size_t>(v942);
                        const std::int64_t v944 = static_cast<std::int64_t>(v930);
                        const std::int64_t v945 = (v901 - v944);
                        const bool v946 = (0 < v900);
                        std::int64_t v952;
                        if (v946)
                        {
                            const std::int64_t v947 = CodegenInteger::FromIndex(0);
                            const bool v948 = (v945 < v947);
                            std::int64_t v951;
                            if (v948)
                            {
                                const std::int64_t v949 = static_cast<std::int64_t>(v900);
                                const std::int64_t v950 = (v945 + v949);
                                v951 = v950;
                            }
                            else
                            {
                                v951 = v945;
                            }

                            v952 = v951;
                        }
                        else
                        {
                            v952 = v945;
                        }

                        const std::int64_t v953 = CodegenInteger::FromIndex(input.m_arp.m_settings[4].m_rhythm.m_size);
                        const std::int64_t v954 = CodegenInteger::EuclideanDiv(v952, v953);
                        [[maybe_unused]] size_t loop_v955;
                        loop_v955 = 0;
                        for (std::size_t v956 = 0; v956 < 8; ++v956)
                        {
                            const bool v957 = (v956 <= v943);
                            bool v958;
                            if (v957)
                            {
                                v958 = true;
                            }
                            else
                            {
                                v958 = false;
                            }

                            bool v959;
                            if (v958)
                            {
                                v959 = ((((input.m_arp.m_settings[4].m_rhythm.m_gate) >> v956) & 1u) != 0);
                            }
                            else
                            {
                                v959 = false;
                            }

                            const bool v960 = (v959 == true);
                            size_t v962;
                            if (v960)
                            {
                                const size_t v961 = CodegenInteger::Add<size_t>(loop_v955, 1);
                                v962 = v961;
                            }
                            else
                            {
                                v962 = loop_v955;
                            }

                            loop_v955 = v962;
                        }

                        const std::int64_t v963 = CodegenInteger::FromIndex(loop_v955);
                        const std::int64_t v964 = CodegenInteger::FromIndex(1);
                        const std::int64_t v965 = CodegenInteger::Subtract(v963, v964);
                        const bool v966 = (((((input.m_arp.m_settings[4].m_rhythm.m_gate) >> v943) & 1u) != 0) == true);
                        size_t v967;
                        std::int64_t v968;
                        std::int64_t v969;
                        if (v966)
                        {
                            v967 = v943;
                            v968 = v954;
                            v969 = v965;
                        }
                        else
                        {
                            v967 = loop_v928.m_rhythmSlot;
                            v968 = loop_v928.m_motivePosition;
                            v969 = loop_v928.m_noteIndex;
                        }

                        v970 = v967;
                        v971 = v968;
                        v972 = v969;
                    }
                    else
                    {
                        v970 = loop_v928.m_rhythmSlot;
                        v971 = loop_v928.m_motivePosition;
                        v972 = loop_v928.m_noteIndex;
                    }

                    loop_v928.m_rhythmSlot = v970;
                    loop_v928.m_motivePosition = v971;
                    loop_v928.m_noteIndex = v972;
                }

                v973 = loop_v928.m_rhythmSlot;
            }

            v976 = true;
            v977 = v973;
        }
        else
        {
            v976 = false;
            v977 = size_t{};
        }

        bool v1068;
        size_t v1069;
        if (input.m_arp.m_clock[1].m_present)
        {
            const std::int64_t v978 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[1].m_value]);
            const std::int64_t v979 = CodegenInteger::FloorDiv(input.m_tick, v978);
            bool v980;
            size_t v981;
            if (input.m_arp.m_reset[1].m_present)
            {
                v980 = true;
                v981 = input.m_time.m_period[input.m_arp.m_reset[1].m_value];
            }
            else
            {
                v980 = false;
                v981 = size_t{};
            }

            size_t v988;
            if (v980)
            {
                const size_t v982 = CodegenInteger::NatMod(v981, input.m_time.m_period[input.m_arp.m_clock[1].m_value]);
                const bool v983 = (v982 == 0);
                bool v984;
                if (v983)
                {
                    v984 = true;
                }
                else
                {
                    v984 = false;
                }

                const bool v985 = (v984 == true);
                size_t v987;
                if (v985)
                {
                    const size_t v986 = CodegenInteger::NatDiv(v981, input.m_time.m_period[input.m_arp.m_clock[1].m_value]);
                    v987 = v986;
                }
                else
                {
                    v987 = 0;
                }

                v988 = v987;
            }
            else
            {
                v988 = 0;
            }

            const bool v989 = (0 < v988);
            size_t v992;
            std::int64_t v993;
            if (v989)
            {
                const std::int64_t v990 = static_cast<std::int64_t>(v988);
                const std::int64_t v991 = CodegenInteger::EuclideanMod(v979, v990);
                v992 = v988;
                v993 = v991;
            }
            else
            {
                v992 = v988;
                v993 = v979;
            }

            const std::int64_t v994 = CodegenInteger::FromIndex(input.m_arp.m_settings[5].m_rhythm.m_size);
            const std::int64_t v995 = CodegenInteger::EuclideanMod(v993, v994);
            const size_t v996 = static_cast<size_t>(v995);
            [[maybe_unused]] size_t loop_v999;
            loop_v999 = 0;
            for (std::size_t v1000 = 0; v1000 < 8; ++v1000)
            {
                const bool v1001 = (v1000 <= v996);
                bool v1002;
                if (v1001)
                {
                    v1002 = true;
                }
                else
                {
                    v1002 = false;
                }

                bool v1003;
                if (v1002)
                {
                    v1003 = ((((input.m_arp.m_settings[5].m_rhythm.m_gate) >> v1000) & 1u) != 0);
                }
                else
                {
                    v1003 = false;
                }

                const bool v1004 = (v1003 == true);
                size_t v1006;
                if (v1004)
                {
                    const size_t v1005 = CodegenInteger::Add<size_t>(loop_v999, 1);
                    v1006 = v1005;
                }
                else
                {
                    v1006 = loop_v999;
                }

                loop_v999 = v1006;
            }

            const bool v1010 = (((((input.m_arp.m_settings[5].m_rhythm.m_gate) >> v996) & 1u) != 0) == true);
            size_t v1065;
            if (v1010)
            {
                v1065 = v996;
            }
            else
            {
                const size_t v1011 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[5].m_rhythm.m_size));
                const bool v1012 = (v992 == 0);
                bool v1013;
                if (v1012)
                {
                    v1013 = true;
                }
                else
                {
                    v1013 = false;
                }

                const bool v1014 = (v1013 == true);
                size_t v1017;
                if (v1014)
                {
                    v1017 = input.m_arp.m_settings[5].m_rhythm.m_size;
                }
                else
                {
                    const bool v1015 = (v1011 <= v992);
                    size_t v1016;
                    if (v1015)
                    {
                        v1016 = v1011;
                    }
                    else
                    {
                        v1016 = v992;
                    }

                    v1017 = v1016;
                }

                const std::int64_t v1018 = CodegenInteger::FromIndex(0);
                const std::int64_t v1019 = CodegenInteger::FromIndex(0);
                struct loop_v1020_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v1020_Type loop_v1020;
                loop_v1020.m_rhythmSlot = v996;
                loop_v1020.m_motivePosition = v1018;
                loop_v1020.m_noteIndex = v1019;
                for (std::size_t v1021 = 0; v1021 < 15; ++v1021)
                {
                    const size_t v1022 = (15 < v1021 ? 0 : 15 - v1021);
                    const bool v1023 = (v1022 < v1017);
                    size_t v1062;
                    std::int64_t v1063;
                    std::int64_t v1064;
                    if (v1023)
                    {
                        const std::int64_t v1024 = static_cast<std::int64_t>(v1022);
                        const std::int64_t v1025 = (v993 - v1024);
                        const bool v1026 = (0 < v992);
                        std::int64_t v1032;
                        if (v1026)
                        {
                            const std::int64_t v1027 = CodegenInteger::FromIndex(0);
                            const bool v1028 = (v1025 < v1027);
                            std::int64_t v1031;
                            if (v1028)
                            {
                                const std::int64_t v1029 = static_cast<std::int64_t>(v992);
                                const std::int64_t v1030 = (v1025 + v1029);
                                v1031 = v1030;
                            }
                            else
                            {
                                v1031 = v1025;
                            }

                            v1032 = v1031;
                        }
                        else
                        {
                            v1032 = v1025;
                        }

                        const std::int64_t v1033 = CodegenInteger::FromIndex(input.m_arp.m_settings[5].m_rhythm.m_size);
                        const std::int64_t v1034 = CodegenInteger::EuclideanMod(v1032, v1033);
                        const size_t v1035 = static_cast<size_t>(v1034);
                        const std::int64_t v1036 = static_cast<std::int64_t>(v1022);
                        const std::int64_t v1037 = (v993 - v1036);
                        const bool v1038 = (0 < v992);
                        std::int64_t v1044;
                        if (v1038)
                        {
                            const std::int64_t v1039 = CodegenInteger::FromIndex(0);
                            const bool v1040 = (v1037 < v1039);
                            std::int64_t v1043;
                            if (v1040)
                            {
                                const std::int64_t v1041 = static_cast<std::int64_t>(v992);
                                const std::int64_t v1042 = (v1037 + v1041);
                                v1043 = v1042;
                            }
                            else
                            {
                                v1043 = v1037;
                            }

                            v1044 = v1043;
                        }
                        else
                        {
                            v1044 = v1037;
                        }

                        const std::int64_t v1045 = CodegenInteger::FromIndex(input.m_arp.m_settings[5].m_rhythm.m_size);
                        const std::int64_t v1046 = CodegenInteger::EuclideanDiv(v1044, v1045);
                        [[maybe_unused]] size_t loop_v1047;
                        loop_v1047 = 0;
                        for (std::size_t v1048 = 0; v1048 < 8; ++v1048)
                        {
                            const bool v1049 = (v1048 <= v1035);
                            bool v1050;
                            if (v1049)
                            {
                                v1050 = true;
                            }
                            else
                            {
                                v1050 = false;
                            }

                            bool v1051;
                            if (v1050)
                            {
                                v1051 = ((((input.m_arp.m_settings[5].m_rhythm.m_gate) >> v1048) & 1u) != 0);
                            }
                            else
                            {
                                v1051 = false;
                            }

                            const bool v1052 = (v1051 == true);
                            size_t v1054;
                            if (v1052)
                            {
                                const size_t v1053 = CodegenInteger::Add<size_t>(loop_v1047, 1);
                                v1054 = v1053;
                            }
                            else
                            {
                                v1054 = loop_v1047;
                            }

                            loop_v1047 = v1054;
                        }

                        const std::int64_t v1055 = CodegenInteger::FromIndex(loop_v1047);
                        const std::int64_t v1056 = CodegenInteger::FromIndex(1);
                        const std::int64_t v1057 = CodegenInteger::Subtract(v1055, v1056);
                        const bool v1058 = (((((input.m_arp.m_settings[5].m_rhythm.m_gate) >> v1035) & 1u) != 0) == true);
                        size_t v1059;
                        std::int64_t v1060;
                        std::int64_t v1061;
                        if (v1058)
                        {
                            v1059 = v1035;
                            v1060 = v1046;
                            v1061 = v1057;
                        }
                        else
                        {
                            v1059 = loop_v1020.m_rhythmSlot;
                            v1060 = loop_v1020.m_motivePosition;
                            v1061 = loop_v1020.m_noteIndex;
                        }

                        v1062 = v1059;
                        v1063 = v1060;
                        v1064 = v1061;
                    }
                    else
                    {
                        v1062 = loop_v1020.m_rhythmSlot;
                        v1063 = loop_v1020.m_motivePosition;
                        v1064 = loop_v1020.m_noteIndex;
                    }

                    loop_v1020.m_rhythmSlot = v1062;
                    loop_v1020.m_motivePosition = v1063;
                    loop_v1020.m_noteIndex = v1064;
                }

                v1065 = loop_v1020.m_rhythmSlot;
            }

            v1068 = true;
            v1069 = v1065;
        }
        else
        {
            v1068 = false;
            v1069 = size_t{};
        }

        bool v1160;
        size_t v1161;
        if (input.m_arp.m_clock[2].m_present)
        {
            const std::int64_t v1070 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[2].m_value]);
            const std::int64_t v1071 = CodegenInteger::FloorDiv(input.m_tick, v1070);
            bool v1072;
            size_t v1073;
            if (input.m_arp.m_reset[2].m_present)
            {
                v1072 = true;
                v1073 = input.m_time.m_period[input.m_arp.m_reset[2].m_value];
            }
            else
            {
                v1072 = false;
                v1073 = size_t{};
            }

            size_t v1080;
            if (v1072)
            {
                const size_t v1074 = CodegenInteger::NatMod(v1073, input.m_time.m_period[input.m_arp.m_clock[2].m_value]);
                const bool v1075 = (v1074 == 0);
                bool v1076;
                if (v1075)
                {
                    v1076 = true;
                }
                else
                {
                    v1076 = false;
                }

                const bool v1077 = (v1076 == true);
                size_t v1079;
                if (v1077)
                {
                    const size_t v1078 = CodegenInteger::NatDiv(v1073, input.m_time.m_period[input.m_arp.m_clock[2].m_value]);
                    v1079 = v1078;
                }
                else
                {
                    v1079 = 0;
                }

                v1080 = v1079;
            }
            else
            {
                v1080 = 0;
            }

            const bool v1081 = (0 < v1080);
            size_t v1084;
            std::int64_t v1085;
            if (v1081)
            {
                const std::int64_t v1082 = static_cast<std::int64_t>(v1080);
                const std::int64_t v1083 = CodegenInteger::EuclideanMod(v1071, v1082);
                v1084 = v1080;
                v1085 = v1083;
            }
            else
            {
                v1084 = v1080;
                v1085 = v1071;
            }

            const std::int64_t v1086 = CodegenInteger::FromIndex(input.m_arp.m_settings[6].m_rhythm.m_size);
            const std::int64_t v1087 = CodegenInteger::EuclideanMod(v1085, v1086);
            const size_t v1088 = static_cast<size_t>(v1087);
            [[maybe_unused]] size_t loop_v1091;
            loop_v1091 = 0;
            for (std::size_t v1092 = 0; v1092 < 8; ++v1092)
            {
                const bool v1093 = (v1092 <= v1088);
                bool v1094;
                if (v1093)
                {
                    v1094 = true;
                }
                else
                {
                    v1094 = false;
                }

                bool v1095;
                if (v1094)
                {
                    v1095 = ((((input.m_arp.m_settings[6].m_rhythm.m_gate) >> v1092) & 1u) != 0);
                }
                else
                {
                    v1095 = false;
                }

                const bool v1096 = (v1095 == true);
                size_t v1098;
                if (v1096)
                {
                    const size_t v1097 = CodegenInteger::Add<size_t>(loop_v1091, 1);
                    v1098 = v1097;
                }
                else
                {
                    v1098 = loop_v1091;
                }

                loop_v1091 = v1098;
            }

            const bool v1102 = (((((input.m_arp.m_settings[6].m_rhythm.m_gate) >> v1088) & 1u) != 0) == true);
            size_t v1157;
            if (v1102)
            {
                v1157 = v1088;
            }
            else
            {
                const size_t v1103 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[6].m_rhythm.m_size));
                const bool v1104 = (v1084 == 0);
                bool v1105;
                if (v1104)
                {
                    v1105 = true;
                }
                else
                {
                    v1105 = false;
                }

                const bool v1106 = (v1105 == true);
                size_t v1109;
                if (v1106)
                {
                    v1109 = input.m_arp.m_settings[6].m_rhythm.m_size;
                }
                else
                {
                    const bool v1107 = (v1103 <= v1084);
                    size_t v1108;
                    if (v1107)
                    {
                        v1108 = v1103;
                    }
                    else
                    {
                        v1108 = v1084;
                    }

                    v1109 = v1108;
                }

                const std::int64_t v1110 = CodegenInteger::FromIndex(0);
                const std::int64_t v1111 = CodegenInteger::FromIndex(0);
                struct loop_v1112_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v1112_Type loop_v1112;
                loop_v1112.m_rhythmSlot = v1088;
                loop_v1112.m_motivePosition = v1110;
                loop_v1112.m_noteIndex = v1111;
                for (std::size_t v1113 = 0; v1113 < 15; ++v1113)
                {
                    const size_t v1114 = (15 < v1113 ? 0 : 15 - v1113);
                    const bool v1115 = (v1114 < v1109);
                    size_t v1154;
                    std::int64_t v1155;
                    std::int64_t v1156;
                    if (v1115)
                    {
                        const std::int64_t v1116 = static_cast<std::int64_t>(v1114);
                        const std::int64_t v1117 = (v1085 - v1116);
                        const bool v1118 = (0 < v1084);
                        std::int64_t v1124;
                        if (v1118)
                        {
                            const std::int64_t v1119 = CodegenInteger::FromIndex(0);
                            const bool v1120 = (v1117 < v1119);
                            std::int64_t v1123;
                            if (v1120)
                            {
                                const std::int64_t v1121 = static_cast<std::int64_t>(v1084);
                                const std::int64_t v1122 = (v1117 + v1121);
                                v1123 = v1122;
                            }
                            else
                            {
                                v1123 = v1117;
                            }

                            v1124 = v1123;
                        }
                        else
                        {
                            v1124 = v1117;
                        }

                        const std::int64_t v1125 = CodegenInteger::FromIndex(input.m_arp.m_settings[6].m_rhythm.m_size);
                        const std::int64_t v1126 = CodegenInteger::EuclideanMod(v1124, v1125);
                        const size_t v1127 = static_cast<size_t>(v1126);
                        const std::int64_t v1128 = static_cast<std::int64_t>(v1114);
                        const std::int64_t v1129 = (v1085 - v1128);
                        const bool v1130 = (0 < v1084);
                        std::int64_t v1136;
                        if (v1130)
                        {
                            const std::int64_t v1131 = CodegenInteger::FromIndex(0);
                            const bool v1132 = (v1129 < v1131);
                            std::int64_t v1135;
                            if (v1132)
                            {
                                const std::int64_t v1133 = static_cast<std::int64_t>(v1084);
                                const std::int64_t v1134 = (v1129 + v1133);
                                v1135 = v1134;
                            }
                            else
                            {
                                v1135 = v1129;
                            }

                            v1136 = v1135;
                        }
                        else
                        {
                            v1136 = v1129;
                        }

                        const std::int64_t v1137 = CodegenInteger::FromIndex(input.m_arp.m_settings[6].m_rhythm.m_size);
                        const std::int64_t v1138 = CodegenInteger::EuclideanDiv(v1136, v1137);
                        [[maybe_unused]] size_t loop_v1139;
                        loop_v1139 = 0;
                        for (std::size_t v1140 = 0; v1140 < 8; ++v1140)
                        {
                            const bool v1141 = (v1140 <= v1127);
                            bool v1142;
                            if (v1141)
                            {
                                v1142 = true;
                            }
                            else
                            {
                                v1142 = false;
                            }

                            bool v1143;
                            if (v1142)
                            {
                                v1143 = ((((input.m_arp.m_settings[6].m_rhythm.m_gate) >> v1140) & 1u) != 0);
                            }
                            else
                            {
                                v1143 = false;
                            }

                            const bool v1144 = (v1143 == true);
                            size_t v1146;
                            if (v1144)
                            {
                                const size_t v1145 = CodegenInteger::Add<size_t>(loop_v1139, 1);
                                v1146 = v1145;
                            }
                            else
                            {
                                v1146 = loop_v1139;
                            }

                            loop_v1139 = v1146;
                        }

                        const std::int64_t v1147 = CodegenInteger::FromIndex(loop_v1139);
                        const std::int64_t v1148 = CodegenInteger::FromIndex(1);
                        const std::int64_t v1149 = CodegenInteger::Subtract(v1147, v1148);
                        const bool v1150 = (((((input.m_arp.m_settings[6].m_rhythm.m_gate) >> v1127) & 1u) != 0) == true);
                        size_t v1151;
                        std::int64_t v1152;
                        std::int64_t v1153;
                        if (v1150)
                        {
                            v1151 = v1127;
                            v1152 = v1138;
                            v1153 = v1149;
                        }
                        else
                        {
                            v1151 = loop_v1112.m_rhythmSlot;
                            v1152 = loop_v1112.m_motivePosition;
                            v1153 = loop_v1112.m_noteIndex;
                        }

                        v1154 = v1151;
                        v1155 = v1152;
                        v1156 = v1153;
                    }
                    else
                    {
                        v1154 = loop_v1112.m_rhythmSlot;
                        v1155 = loop_v1112.m_motivePosition;
                        v1156 = loop_v1112.m_noteIndex;
                    }

                    loop_v1112.m_rhythmSlot = v1154;
                    loop_v1112.m_motivePosition = v1155;
                    loop_v1112.m_noteIndex = v1156;
                }

                v1157 = loop_v1112.m_rhythmSlot;
            }

            v1160 = true;
            v1161 = v1157;
        }
        else
        {
            v1160 = false;
            v1161 = size_t{};
        }

        bool v1252;
        size_t v1253;
        if (input.m_arp.m_clock[2].m_present)
        {
            const std::int64_t v1162 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[2].m_value]);
            const std::int64_t v1163 = CodegenInteger::FloorDiv(input.m_tick, v1162);
            bool v1164;
            size_t v1165;
            if (input.m_arp.m_reset[2].m_present)
            {
                v1164 = true;
                v1165 = input.m_time.m_period[input.m_arp.m_reset[2].m_value];
            }
            else
            {
                v1164 = false;
                v1165 = size_t{};
            }

            size_t v1172;
            if (v1164)
            {
                const size_t v1166 = CodegenInteger::NatMod(v1165, input.m_time.m_period[input.m_arp.m_clock[2].m_value]);
                const bool v1167 = (v1166 == 0);
                bool v1168;
                if (v1167)
                {
                    v1168 = true;
                }
                else
                {
                    v1168 = false;
                }

                const bool v1169 = (v1168 == true);
                size_t v1171;
                if (v1169)
                {
                    const size_t v1170 = CodegenInteger::NatDiv(v1165, input.m_time.m_period[input.m_arp.m_clock[2].m_value]);
                    v1171 = v1170;
                }
                else
                {
                    v1171 = 0;
                }

                v1172 = v1171;
            }
            else
            {
                v1172 = 0;
            }

            const bool v1173 = (0 < v1172);
            size_t v1176;
            std::int64_t v1177;
            if (v1173)
            {
                const std::int64_t v1174 = static_cast<std::int64_t>(v1172);
                const std::int64_t v1175 = CodegenInteger::EuclideanMod(v1163, v1174);
                v1176 = v1172;
                v1177 = v1175;
            }
            else
            {
                v1176 = v1172;
                v1177 = v1163;
            }

            const std::int64_t v1178 = CodegenInteger::FromIndex(input.m_arp.m_settings[7].m_rhythm.m_size);
            const std::int64_t v1179 = CodegenInteger::EuclideanMod(v1177, v1178);
            const size_t v1180 = static_cast<size_t>(v1179);
            [[maybe_unused]] size_t loop_v1183;
            loop_v1183 = 0;
            for (std::size_t v1184 = 0; v1184 < 8; ++v1184)
            {
                const bool v1185 = (v1184 <= v1180);
                bool v1186;
                if (v1185)
                {
                    v1186 = true;
                }
                else
                {
                    v1186 = false;
                }

                bool v1187;
                if (v1186)
                {
                    v1187 = ((((input.m_arp.m_settings[7].m_rhythm.m_gate) >> v1184) & 1u) != 0);
                }
                else
                {
                    v1187 = false;
                }

                const bool v1188 = (v1187 == true);
                size_t v1190;
                if (v1188)
                {
                    const size_t v1189 = CodegenInteger::Add<size_t>(loop_v1183, 1);
                    v1190 = v1189;
                }
                else
                {
                    v1190 = loop_v1183;
                }

                loop_v1183 = v1190;
            }

            const bool v1194 = (((((input.m_arp.m_settings[7].m_rhythm.m_gate) >> v1180) & 1u) != 0) == true);
            size_t v1249;
            if (v1194)
            {
                v1249 = v1180;
            }
            else
            {
                const size_t v1195 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[7].m_rhythm.m_size));
                const bool v1196 = (v1176 == 0);
                bool v1197;
                if (v1196)
                {
                    v1197 = true;
                }
                else
                {
                    v1197 = false;
                }

                const bool v1198 = (v1197 == true);
                size_t v1201;
                if (v1198)
                {
                    v1201 = input.m_arp.m_settings[7].m_rhythm.m_size;
                }
                else
                {
                    const bool v1199 = (v1195 <= v1176);
                    size_t v1200;
                    if (v1199)
                    {
                        v1200 = v1195;
                    }
                    else
                    {
                        v1200 = v1176;
                    }

                    v1201 = v1200;
                }

                const std::int64_t v1202 = CodegenInteger::FromIndex(0);
                const std::int64_t v1203 = CodegenInteger::FromIndex(0);
                struct loop_v1204_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v1204_Type loop_v1204;
                loop_v1204.m_rhythmSlot = v1180;
                loop_v1204.m_motivePosition = v1202;
                loop_v1204.m_noteIndex = v1203;
                for (std::size_t v1205 = 0; v1205 < 15; ++v1205)
                {
                    const size_t v1206 = (15 < v1205 ? 0 : 15 - v1205);
                    const bool v1207 = (v1206 < v1201);
                    size_t v1246;
                    std::int64_t v1247;
                    std::int64_t v1248;
                    if (v1207)
                    {
                        const std::int64_t v1208 = static_cast<std::int64_t>(v1206);
                        const std::int64_t v1209 = (v1177 - v1208);
                        const bool v1210 = (0 < v1176);
                        std::int64_t v1216;
                        if (v1210)
                        {
                            const std::int64_t v1211 = CodegenInteger::FromIndex(0);
                            const bool v1212 = (v1209 < v1211);
                            std::int64_t v1215;
                            if (v1212)
                            {
                                const std::int64_t v1213 = static_cast<std::int64_t>(v1176);
                                const std::int64_t v1214 = (v1209 + v1213);
                                v1215 = v1214;
                            }
                            else
                            {
                                v1215 = v1209;
                            }

                            v1216 = v1215;
                        }
                        else
                        {
                            v1216 = v1209;
                        }

                        const std::int64_t v1217 = CodegenInteger::FromIndex(input.m_arp.m_settings[7].m_rhythm.m_size);
                        const std::int64_t v1218 = CodegenInteger::EuclideanMod(v1216, v1217);
                        const size_t v1219 = static_cast<size_t>(v1218);
                        const std::int64_t v1220 = static_cast<std::int64_t>(v1206);
                        const std::int64_t v1221 = (v1177 - v1220);
                        const bool v1222 = (0 < v1176);
                        std::int64_t v1228;
                        if (v1222)
                        {
                            const std::int64_t v1223 = CodegenInteger::FromIndex(0);
                            const bool v1224 = (v1221 < v1223);
                            std::int64_t v1227;
                            if (v1224)
                            {
                                const std::int64_t v1225 = static_cast<std::int64_t>(v1176);
                                const std::int64_t v1226 = (v1221 + v1225);
                                v1227 = v1226;
                            }
                            else
                            {
                                v1227 = v1221;
                            }

                            v1228 = v1227;
                        }
                        else
                        {
                            v1228 = v1221;
                        }

                        const std::int64_t v1229 = CodegenInteger::FromIndex(input.m_arp.m_settings[7].m_rhythm.m_size);
                        const std::int64_t v1230 = CodegenInteger::EuclideanDiv(v1228, v1229);
                        [[maybe_unused]] size_t loop_v1231;
                        loop_v1231 = 0;
                        for (std::size_t v1232 = 0; v1232 < 8; ++v1232)
                        {
                            const bool v1233 = (v1232 <= v1219);
                            bool v1234;
                            if (v1233)
                            {
                                v1234 = true;
                            }
                            else
                            {
                                v1234 = false;
                            }

                            bool v1235;
                            if (v1234)
                            {
                                v1235 = ((((input.m_arp.m_settings[7].m_rhythm.m_gate) >> v1232) & 1u) != 0);
                            }
                            else
                            {
                                v1235 = false;
                            }

                            const bool v1236 = (v1235 == true);
                            size_t v1238;
                            if (v1236)
                            {
                                const size_t v1237 = CodegenInteger::Add<size_t>(loop_v1231, 1);
                                v1238 = v1237;
                            }
                            else
                            {
                                v1238 = loop_v1231;
                            }

                            loop_v1231 = v1238;
                        }

                        const std::int64_t v1239 = CodegenInteger::FromIndex(loop_v1231);
                        const std::int64_t v1240 = CodegenInteger::FromIndex(1);
                        const std::int64_t v1241 = CodegenInteger::Subtract(v1239, v1240);
                        const bool v1242 = (((((input.m_arp.m_settings[7].m_rhythm.m_gate) >> v1219) & 1u) != 0) == true);
                        size_t v1243;
                        std::int64_t v1244;
                        std::int64_t v1245;
                        if (v1242)
                        {
                            v1243 = v1219;
                            v1244 = v1230;
                            v1245 = v1241;
                        }
                        else
                        {
                            v1243 = loop_v1204.m_rhythmSlot;
                            v1244 = loop_v1204.m_motivePosition;
                            v1245 = loop_v1204.m_noteIndex;
                        }

                        v1246 = v1243;
                        v1247 = v1244;
                        v1248 = v1245;
                    }
                    else
                    {
                        v1246 = loop_v1204.m_rhythmSlot;
                        v1247 = loop_v1204.m_motivePosition;
                        v1248 = loop_v1204.m_noteIndex;
                    }

                    loop_v1204.m_rhythmSlot = v1246;
                    loop_v1204.m_motivePosition = v1247;
                    loop_v1204.m_noteIndex = v1248;
                }

                v1249 = loop_v1204.m_rhythmSlot;
            }

            v1252 = true;
            v1253 = v1249;
        }
        else
        {
            v1252 = false;
            v1253 = size_t{};
        }

        bool v1344;
        size_t v1345;
        if (input.m_arp.m_clock[2].m_present)
        {
            const std::int64_t v1254 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[2].m_value]);
            const std::int64_t v1255 = CodegenInteger::FloorDiv(input.m_tick, v1254);
            bool v1256;
            size_t v1257;
            if (input.m_arp.m_reset[2].m_present)
            {
                v1256 = true;
                v1257 = input.m_time.m_period[input.m_arp.m_reset[2].m_value];
            }
            else
            {
                v1256 = false;
                v1257 = size_t{};
            }

            size_t v1264;
            if (v1256)
            {
                const size_t v1258 = CodegenInteger::NatMod(v1257, input.m_time.m_period[input.m_arp.m_clock[2].m_value]);
                const bool v1259 = (v1258 == 0);
                bool v1260;
                if (v1259)
                {
                    v1260 = true;
                }
                else
                {
                    v1260 = false;
                }

                const bool v1261 = (v1260 == true);
                size_t v1263;
                if (v1261)
                {
                    const size_t v1262 = CodegenInteger::NatDiv(v1257, input.m_time.m_period[input.m_arp.m_clock[2].m_value]);
                    v1263 = v1262;
                }
                else
                {
                    v1263 = 0;
                }

                v1264 = v1263;
            }
            else
            {
                v1264 = 0;
            }

            const bool v1265 = (0 < v1264);
            size_t v1268;
            std::int64_t v1269;
            if (v1265)
            {
                const std::int64_t v1266 = static_cast<std::int64_t>(v1264);
                const std::int64_t v1267 = CodegenInteger::EuclideanMod(v1255, v1266);
                v1268 = v1264;
                v1269 = v1267;
            }
            else
            {
                v1268 = v1264;
                v1269 = v1255;
            }

            const std::int64_t v1270 = CodegenInteger::FromIndex(input.m_arp.m_settings[8].m_rhythm.m_size);
            const std::int64_t v1271 = CodegenInteger::EuclideanMod(v1269, v1270);
            const size_t v1272 = static_cast<size_t>(v1271);
            [[maybe_unused]] size_t loop_v1275;
            loop_v1275 = 0;
            for (std::size_t v1276 = 0; v1276 < 8; ++v1276)
            {
                const bool v1277 = (v1276 <= v1272);
                bool v1278;
                if (v1277)
                {
                    v1278 = true;
                }
                else
                {
                    v1278 = false;
                }

                bool v1279;
                if (v1278)
                {
                    v1279 = ((((input.m_arp.m_settings[8].m_rhythm.m_gate) >> v1276) & 1u) != 0);
                }
                else
                {
                    v1279 = false;
                }

                const bool v1280 = (v1279 == true);
                size_t v1282;
                if (v1280)
                {
                    const size_t v1281 = CodegenInteger::Add<size_t>(loop_v1275, 1);
                    v1282 = v1281;
                }
                else
                {
                    v1282 = loop_v1275;
                }

                loop_v1275 = v1282;
            }

            const bool v1286 = (((((input.m_arp.m_settings[8].m_rhythm.m_gate) >> v1272) & 1u) != 0) == true);
            size_t v1341;
            if (v1286)
            {
                v1341 = v1272;
            }
            else
            {
                const size_t v1287 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[8].m_rhythm.m_size));
                const bool v1288 = (v1268 == 0);
                bool v1289;
                if (v1288)
                {
                    v1289 = true;
                }
                else
                {
                    v1289 = false;
                }

                const bool v1290 = (v1289 == true);
                size_t v1293;
                if (v1290)
                {
                    v1293 = input.m_arp.m_settings[8].m_rhythm.m_size;
                }
                else
                {
                    const bool v1291 = (v1287 <= v1268);
                    size_t v1292;
                    if (v1291)
                    {
                        v1292 = v1287;
                    }
                    else
                    {
                        v1292 = v1268;
                    }

                    v1293 = v1292;
                }

                const std::int64_t v1294 = CodegenInteger::FromIndex(0);
                const std::int64_t v1295 = CodegenInteger::FromIndex(0);
                struct loop_v1296_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v1296_Type loop_v1296;
                loop_v1296.m_rhythmSlot = v1272;
                loop_v1296.m_motivePosition = v1294;
                loop_v1296.m_noteIndex = v1295;
                for (std::size_t v1297 = 0; v1297 < 15; ++v1297)
                {
                    const size_t v1298 = (15 < v1297 ? 0 : 15 - v1297);
                    const bool v1299 = (v1298 < v1293);
                    size_t v1338;
                    std::int64_t v1339;
                    std::int64_t v1340;
                    if (v1299)
                    {
                        const std::int64_t v1300 = static_cast<std::int64_t>(v1298);
                        const std::int64_t v1301 = (v1269 - v1300);
                        const bool v1302 = (0 < v1268);
                        std::int64_t v1308;
                        if (v1302)
                        {
                            const std::int64_t v1303 = CodegenInteger::FromIndex(0);
                            const bool v1304 = (v1301 < v1303);
                            std::int64_t v1307;
                            if (v1304)
                            {
                                const std::int64_t v1305 = static_cast<std::int64_t>(v1268);
                                const std::int64_t v1306 = (v1301 + v1305);
                                v1307 = v1306;
                            }
                            else
                            {
                                v1307 = v1301;
                            }

                            v1308 = v1307;
                        }
                        else
                        {
                            v1308 = v1301;
                        }

                        const std::int64_t v1309 = CodegenInteger::FromIndex(input.m_arp.m_settings[8].m_rhythm.m_size);
                        const std::int64_t v1310 = CodegenInteger::EuclideanMod(v1308, v1309);
                        const size_t v1311 = static_cast<size_t>(v1310);
                        const std::int64_t v1312 = static_cast<std::int64_t>(v1298);
                        const std::int64_t v1313 = (v1269 - v1312);
                        const bool v1314 = (0 < v1268);
                        std::int64_t v1320;
                        if (v1314)
                        {
                            const std::int64_t v1315 = CodegenInteger::FromIndex(0);
                            const bool v1316 = (v1313 < v1315);
                            std::int64_t v1319;
                            if (v1316)
                            {
                                const std::int64_t v1317 = static_cast<std::int64_t>(v1268);
                                const std::int64_t v1318 = (v1313 + v1317);
                                v1319 = v1318;
                            }
                            else
                            {
                                v1319 = v1313;
                            }

                            v1320 = v1319;
                        }
                        else
                        {
                            v1320 = v1313;
                        }

                        const std::int64_t v1321 = CodegenInteger::FromIndex(input.m_arp.m_settings[8].m_rhythm.m_size);
                        const std::int64_t v1322 = CodegenInteger::EuclideanDiv(v1320, v1321);
                        [[maybe_unused]] size_t loop_v1323;
                        loop_v1323 = 0;
                        for (std::size_t v1324 = 0; v1324 < 8; ++v1324)
                        {
                            const bool v1325 = (v1324 <= v1311);
                            bool v1326;
                            if (v1325)
                            {
                                v1326 = true;
                            }
                            else
                            {
                                v1326 = false;
                            }

                            bool v1327;
                            if (v1326)
                            {
                                v1327 = ((((input.m_arp.m_settings[8].m_rhythm.m_gate) >> v1324) & 1u) != 0);
                            }
                            else
                            {
                                v1327 = false;
                            }

                            const bool v1328 = (v1327 == true);
                            size_t v1330;
                            if (v1328)
                            {
                                const size_t v1329 = CodegenInteger::Add<size_t>(loop_v1323, 1);
                                v1330 = v1329;
                            }
                            else
                            {
                                v1330 = loop_v1323;
                            }

                            loop_v1323 = v1330;
                        }

                        const std::int64_t v1331 = CodegenInteger::FromIndex(loop_v1323);
                        const std::int64_t v1332 = CodegenInteger::FromIndex(1);
                        const std::int64_t v1333 = CodegenInteger::Subtract(v1331, v1332);
                        const bool v1334 = (((((input.m_arp.m_settings[8].m_rhythm.m_gate) >> v1311) & 1u) != 0) == true);
                        size_t v1335;
                        std::int64_t v1336;
                        std::int64_t v1337;
                        if (v1334)
                        {
                            v1335 = v1311;
                            v1336 = v1322;
                            v1337 = v1333;
                        }
                        else
                        {
                            v1335 = loop_v1296.m_rhythmSlot;
                            v1336 = loop_v1296.m_motivePosition;
                            v1337 = loop_v1296.m_noteIndex;
                        }

                        v1338 = v1335;
                        v1339 = v1336;
                        v1340 = v1337;
                    }
                    else
                    {
                        v1338 = loop_v1296.m_rhythmSlot;
                        v1339 = loop_v1296.m_motivePosition;
                        v1340 = loop_v1296.m_noteIndex;
                    }

                    loop_v1296.m_rhythmSlot = v1338;
                    loop_v1296.m_motivePosition = v1339;
                    loop_v1296.m_noteIndex = v1340;
                }

                v1341 = loop_v1296.m_rhythmSlot;
            }

            v1344 = true;
            v1345 = v1341;
        }
        else
        {
            v1344 = false;
            v1345 = size_t{};
        }

        unsigned char v1346{};
        for (std::size_t v1347 = 0; v1347 < 7; ++v1347)
        {
            [[maybe_unused]] size_t loop_v1348;
            loop_v1348 = 0;
            for (std::size_t v1349 = 0; v1349 < 6; ++v1349)
            {
                const bool v1350 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1349) & 1u) != 0);
                bool v1356;
                if (v1350)
                {
                    bool v1355;
                    if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1349] == 0u)
                    {
                        const bool v1351 = (((static_cast<unsigned long long>(loop_v0) >> v1349) & 1u) != 0);
                        const bool v1352 = !v1351;
                        v1355 = v1352;
                    }
                    else
                    {
                        bool v1354;
                        if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1349] == 1u)
                        {
                            v1354 = false;
                        }
                        else
                        {
                            const bool v1353 = (((static_cast<unsigned long long>(loop_v0) >> v1349) & 1u) != 0);
                            v1354 = v1353;
                        }

                        v1355 = v1354;
                    }

                    v1356 = v1355;
                }
                else
                {
                    v1356 = false;
                }

                const bool v1357 = (v1356 == true);
                size_t v1359;
                if (v1357)
                {
                    const size_t v1358 = CodegenInteger::Add<size_t>(loop_v1348, 1);
                    v1359 = v1358;
                }
                else
                {
                    v1359 = loop_v1348;
                }

                loop_v1348 = v1359;
            }

            [[maybe_unused]] size_t loop_v1360;
            loop_v1360 = 0;
            for (std::size_t v1361 = 0; v1361 < 6; ++v1361)
            {
                const bool v1362 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1361) & 1u) != 0);
                const bool v1363 = !v1362;
                bool v1367;
                if (v1363)
                {
                    const bool v1364 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1361] == 1u);
                    bool v1365;
                    if (v1364)
                    {
                        v1365 = true;
                    }
                    else
                    {
                        v1365 = false;
                    }

                    const bool v1366 = !v1365;
                    v1367 = v1366;
                }
                else
                {
                    v1367 = false;
                }

                const bool v1368 = (v1367 == true);
                size_t v1370;
                if (v1368)
                {
                    const size_t v1369 = CodegenInteger::Add<size_t>(loop_v1360, 1);
                    v1370 = v1369;
                }
                else
                {
                    v1370 = loop_v1360;
                }

                loop_v1360 = v1370;
            }

            const size_t v1371 = (loop_v1348 + loop_v1360);
            const bool v1372 = (loop_v1348 <= v1347);
            bool v1375;
            if (v1372)
            {
                const bool v1373 = (v1347 <= v1371);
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

            v1346 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1375) << v1347);
        }

        unsigned char v1376{};
        for (std::size_t v1377 = 0; v1377 < 7; ++v1377)
        {
            [[maybe_unused]] size_t loop_v1378;
            loop_v1378 = 0;
            for (std::size_t v1379 = 0; v1379 < 6; ++v1379)
            {
                const bool v1380 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1379) & 1u) != 0);
                bool v1386;
                if (v1380)
                {
                    bool v1385;
                    if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1379] == 0u)
                    {
                        const bool v1381 = (((static_cast<unsigned long long>(loop_v0) >> v1379) & 1u) != 0);
                        const bool v1382 = !v1381;
                        v1385 = v1382;
                    }
                    else
                    {
                        bool v1384;
                        if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1379] == 1u)
                        {
                            v1384 = false;
                        }
                        else
                        {
                            const bool v1383 = (((static_cast<unsigned long long>(loop_v0) >> v1379) & 1u) != 0);
                            v1384 = v1383;
                        }

                        v1385 = v1384;
                    }

                    v1386 = v1385;
                }
                else
                {
                    v1386 = false;
                }

                const bool v1387 = (v1386 == true);
                size_t v1389;
                if (v1387)
                {
                    const size_t v1388 = CodegenInteger::Add<size_t>(loop_v1378, 1);
                    v1389 = v1388;
                }
                else
                {
                    v1389 = loop_v1378;
                }

                loop_v1378 = v1389;
            }

            [[maybe_unused]] size_t loop_v1390;
            loop_v1390 = 0;
            for (std::size_t v1391 = 0; v1391 < 6; ++v1391)
            {
                const bool v1392 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1391) & 1u) != 0);
                const bool v1393 = !v1392;
                bool v1397;
                if (v1393)
                {
                    const bool v1394 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1391] == 1u);
                    bool v1395;
                    if (v1394)
                    {
                        v1395 = true;
                    }
                    else
                    {
                        v1395 = false;
                    }

                    const bool v1396 = !v1395;
                    v1397 = v1396;
                }
                else
                {
                    v1397 = false;
                }

                const bool v1398 = (v1397 == true);
                size_t v1400;
                if (v1398)
                {
                    const size_t v1399 = CodegenInteger::Add<size_t>(loop_v1390, 1);
                    v1400 = v1399;
                }
                else
                {
                    v1400 = loop_v1390;
                }

                loop_v1390 = v1400;
            }

            const size_t v1401 = (loop_v1378 + loop_v1390);
            const bool v1402 = (loop_v1378 <= v1377);
            bool v1405;
            if (v1402)
            {
                const bool v1403 = (v1377 <= v1401);
                bool v1404;
                if (v1403)
                {
                    v1404 = true;
                }
                else
                {
                    v1404 = false;
                }

                v1405 = v1404;
            }
            else
            {
                v1405 = false;
            }

            v1376 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1405) << v1377);
        }

        unsigned char v1406{};
        for (std::size_t v1407 = 0; v1407 < 7; ++v1407)
        {
            [[maybe_unused]] size_t loop_v1408;
            loop_v1408 = 0;
            for (std::size_t v1409 = 0; v1409 < 6; ++v1409)
            {
                const bool v1410 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1409) & 1u) != 0);
                bool v1416;
                if (v1410)
                {
                    bool v1415;
                    if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1409] == 0u)
                    {
                        const bool v1411 = (((static_cast<unsigned long long>(loop_v0) >> v1409) & 1u) != 0);
                        const bool v1412 = !v1411;
                        v1415 = v1412;
                    }
                    else
                    {
                        bool v1414;
                        if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1409] == 1u)
                        {
                            v1414 = false;
                        }
                        else
                        {
                            const bool v1413 = (((static_cast<unsigned long long>(loop_v0) >> v1409) & 1u) != 0);
                            v1414 = v1413;
                        }

                        v1415 = v1414;
                    }

                    v1416 = v1415;
                }
                else
                {
                    v1416 = false;
                }

                const bool v1417 = (v1416 == true);
                size_t v1419;
                if (v1417)
                {
                    const size_t v1418 = CodegenInteger::Add<size_t>(loop_v1408, 1);
                    v1419 = v1418;
                }
                else
                {
                    v1419 = loop_v1408;
                }

                loop_v1408 = v1419;
            }

            [[maybe_unused]] size_t loop_v1420;
            loop_v1420 = 0;
            for (std::size_t v1421 = 0; v1421 < 6; ++v1421)
            {
                const bool v1422 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1421) & 1u) != 0);
                const bool v1423 = !v1422;
                bool v1427;
                if (v1423)
                {
                    const bool v1424 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1421] == 1u);
                    bool v1425;
                    if (v1424)
                    {
                        v1425 = true;
                    }
                    else
                    {
                        v1425 = false;
                    }

                    const bool v1426 = !v1425;
                    v1427 = v1426;
                }
                else
                {
                    v1427 = false;
                }

                const bool v1428 = (v1427 == true);
                size_t v1430;
                if (v1428)
                {
                    const size_t v1429 = CodegenInteger::Add<size_t>(loop_v1420, 1);
                    v1430 = v1429;
                }
                else
                {
                    v1430 = loop_v1420;
                }

                loop_v1420 = v1430;
            }

            const size_t v1431 = (loop_v1408 + loop_v1420);
            const bool v1432 = (loop_v1408 <= v1407);
            bool v1435;
            if (v1432)
            {
                const bool v1433 = (v1407 <= v1431);
                bool v1434;
                if (v1433)
                {
                    v1434 = true;
                }
                else
                {
                    v1434 = false;
                }

                v1435 = v1434;
            }
            else
            {
                v1435 = false;
            }

            v1406 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1435) << v1407);
        }

        unsigned char v1436{};
        for (std::size_t v1437 = 0; v1437 < 7; ++v1437)
        {
            [[maybe_unused]] size_t loop_v1438;
            loop_v1438 = 0;
            for (std::size_t v1439 = 0; v1439 < 6; ++v1439)
            {
                const bool v1440 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1439) & 1u) != 0);
                bool v1446;
                if (v1440)
                {
                    bool v1445;
                    if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1439] == 0u)
                    {
                        const bool v1441 = (((static_cast<unsigned long long>(loop_v0) >> v1439) & 1u) != 0);
                        const bool v1442 = !v1441;
                        v1445 = v1442;
                    }
                    else
                    {
                        bool v1444;
                        if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1439] == 1u)
                        {
                            v1444 = false;
                        }
                        else
                        {
                            const bool v1443 = (((static_cast<unsigned long long>(loop_v0) >> v1439) & 1u) != 0);
                            v1444 = v1443;
                        }

                        v1445 = v1444;
                    }

                    v1446 = v1445;
                }
                else
                {
                    v1446 = false;
                }

                const bool v1447 = (v1446 == true);
                size_t v1449;
                if (v1447)
                {
                    const size_t v1448 = CodegenInteger::Add<size_t>(loop_v1438, 1);
                    v1449 = v1448;
                }
                else
                {
                    v1449 = loop_v1438;
                }

                loop_v1438 = v1449;
            }

            [[maybe_unused]] size_t loop_v1450;
            loop_v1450 = 0;
            for (std::size_t v1451 = 0; v1451 < 6; ++v1451)
            {
                const bool v1452 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1451) & 1u) != 0);
                const bool v1453 = !v1452;
                bool v1457;
                if (v1453)
                {
                    const bool v1454 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1451] == 1u);
                    bool v1455;
                    if (v1454)
                    {
                        v1455 = true;
                    }
                    else
                    {
                        v1455 = false;
                    }

                    const bool v1456 = !v1455;
                    v1457 = v1456;
                }
                else
                {
                    v1457 = false;
                }

                const bool v1458 = (v1457 == true);
                size_t v1460;
                if (v1458)
                {
                    const size_t v1459 = CodegenInteger::Add<size_t>(loop_v1450, 1);
                    v1460 = v1459;
                }
                else
                {
                    v1460 = loop_v1450;
                }

                loop_v1450 = v1460;
            }

            const size_t v1461 = (loop_v1438 + loop_v1450);
            const bool v1462 = (loop_v1438 <= v1437);
            bool v1465;
            if (v1462)
            {
                const bool v1463 = (v1437 <= v1461);
                bool v1464;
                if (v1463)
                {
                    v1464 = true;
                }
                else
                {
                    v1464 = false;
                }

                v1465 = v1464;
            }
            else
            {
                v1465 = false;
            }

            v1436 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1465) << v1437);
        }

        unsigned char v1466{};
        for (std::size_t v1467 = 0; v1467 < 7; ++v1467)
        {
            [[maybe_unused]] size_t loop_v1468;
            loop_v1468 = 0;
            for (std::size_t v1469 = 0; v1469 < 6; ++v1469)
            {
                const bool v1470 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1469) & 1u) != 0);
                bool v1476;
                if (v1470)
                {
                    bool v1475;
                    if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1469] == 0u)
                    {
                        const bool v1471 = (((static_cast<unsigned long long>(loop_v0) >> v1469) & 1u) != 0);
                        const bool v1472 = !v1471;
                        v1475 = v1472;
                    }
                    else
                    {
                        bool v1474;
                        if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1469] == 1u)
                        {
                            v1474 = false;
                        }
                        else
                        {
                            const bool v1473 = (((static_cast<unsigned long long>(loop_v0) >> v1469) & 1u) != 0);
                            v1474 = v1473;
                        }

                        v1475 = v1474;
                    }

                    v1476 = v1475;
                }
                else
                {
                    v1476 = false;
                }

                const bool v1477 = (v1476 == true);
                size_t v1479;
                if (v1477)
                {
                    const size_t v1478 = CodegenInteger::Add<size_t>(loop_v1468, 1);
                    v1479 = v1478;
                }
                else
                {
                    v1479 = loop_v1468;
                }

                loop_v1468 = v1479;
            }

            [[maybe_unused]] size_t loop_v1480;
            loop_v1480 = 0;
            for (std::size_t v1481 = 0; v1481 < 6; ++v1481)
            {
                const bool v1482 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1481) & 1u) != 0);
                const bool v1483 = !v1482;
                bool v1487;
                if (v1483)
                {
                    const bool v1484 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1481] == 1u);
                    bool v1485;
                    if (v1484)
                    {
                        v1485 = true;
                    }
                    else
                    {
                        v1485 = false;
                    }

                    const bool v1486 = !v1485;
                    v1487 = v1486;
                }
                else
                {
                    v1487 = false;
                }

                const bool v1488 = (v1487 == true);
                size_t v1490;
                if (v1488)
                {
                    const size_t v1489 = CodegenInteger::Add<size_t>(loop_v1480, 1);
                    v1490 = v1489;
                }
                else
                {
                    v1490 = loop_v1480;
                }

                loop_v1480 = v1490;
            }

            const size_t v1491 = (loop_v1468 + loop_v1480);
            const bool v1492 = (loop_v1468 <= v1467);
            bool v1495;
            if (v1492)
            {
                const bool v1493 = (v1467 <= v1491);
                bool v1494;
                if (v1493)
                {
                    v1494 = true;
                }
                else
                {
                    v1494 = false;
                }

                v1495 = v1494;
            }
            else
            {
                v1495 = false;
            }

            v1466 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1495) << v1467);
        }

        unsigned char v1496{};
        for (std::size_t v1497 = 0; v1497 < 7; ++v1497)
        {
            [[maybe_unused]] size_t loop_v1498;
            loop_v1498 = 0;
            for (std::size_t v1499 = 0; v1499 < 6; ++v1499)
            {
                const bool v1500 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1499) & 1u) != 0);
                bool v1506;
                if (v1500)
                {
                    bool v1505;
                    if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1499] == 0u)
                    {
                        const bool v1501 = (((static_cast<unsigned long long>(loop_v0) >> v1499) & 1u) != 0);
                        const bool v1502 = !v1501;
                        v1505 = v1502;
                    }
                    else
                    {
                        bool v1504;
                        if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1499] == 1u)
                        {
                            v1504 = false;
                        }
                        else
                        {
                            const bool v1503 = (((static_cast<unsigned long long>(loop_v0) >> v1499) & 1u) != 0);
                            v1504 = v1503;
                        }

                        v1505 = v1504;
                    }

                    v1506 = v1505;
                }
                else
                {
                    v1506 = false;
                }

                const bool v1507 = (v1506 == true);
                size_t v1509;
                if (v1507)
                {
                    const size_t v1508 = CodegenInteger::Add<size_t>(loop_v1498, 1);
                    v1509 = v1508;
                }
                else
                {
                    v1509 = loop_v1498;
                }

                loop_v1498 = v1509;
            }

            [[maybe_unused]] size_t loop_v1510;
            loop_v1510 = 0;
            for (std::size_t v1511 = 0; v1511 < 6; ++v1511)
            {
                const bool v1512 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1511) & 1u) != 0);
                const bool v1513 = !v1512;
                bool v1517;
                if (v1513)
                {
                    const bool v1514 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1511] == 1u);
                    bool v1515;
                    if (v1514)
                    {
                        v1515 = true;
                    }
                    else
                    {
                        v1515 = false;
                    }

                    const bool v1516 = !v1515;
                    v1517 = v1516;
                }
                else
                {
                    v1517 = false;
                }

                const bool v1518 = (v1517 == true);
                size_t v1520;
                if (v1518)
                {
                    const size_t v1519 = CodegenInteger::Add<size_t>(loop_v1510, 1);
                    v1520 = v1519;
                }
                else
                {
                    v1520 = loop_v1510;
                }

                loop_v1510 = v1520;
            }

            const size_t v1521 = (loop_v1498 + loop_v1510);
            const bool v1522 = (loop_v1498 <= v1497);
            bool v1525;
            if (v1522)
            {
                const bool v1523 = (v1497 <= v1521);
                bool v1524;
                if (v1523)
                {
                    v1524 = true;
                }
                else
                {
                    v1524 = false;
                }

                v1525 = v1524;
            }
            else
            {
                v1525 = false;
            }

            v1496 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1525) << v1497);
        }

        unsigned char v1526{};
        for (std::size_t v1527 = 0; v1527 < 7; ++v1527)
        {
            [[maybe_unused]] size_t loop_v1528;
            loop_v1528 = 0;
            for (std::size_t v1529 = 0; v1529 < 6; ++v1529)
            {
                const bool v1530 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1529) & 1u) != 0);
                bool v1536;
                if (v1530)
                {
                    bool v1535;
                    if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1529] == 0u)
                    {
                        const bool v1531 = (((static_cast<unsigned long long>(loop_v0) >> v1529) & 1u) != 0);
                        const bool v1532 = !v1531;
                        v1535 = v1532;
                    }
                    else
                    {
                        bool v1534;
                        if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1529] == 1u)
                        {
                            v1534 = false;
                        }
                        else
                        {
                            const bool v1533 = (((static_cast<unsigned long long>(loop_v0) >> v1529) & 1u) != 0);
                            v1534 = v1533;
                        }

                        v1535 = v1534;
                    }

                    v1536 = v1535;
                }
                else
                {
                    v1536 = false;
                }

                const bool v1537 = (v1536 == true);
                size_t v1539;
                if (v1537)
                {
                    const size_t v1538 = CodegenInteger::Add<size_t>(loop_v1528, 1);
                    v1539 = v1538;
                }
                else
                {
                    v1539 = loop_v1528;
                }

                loop_v1528 = v1539;
            }

            [[maybe_unused]] size_t loop_v1540;
            loop_v1540 = 0;
            for (std::size_t v1541 = 0; v1541 < 6; ++v1541)
            {
                const bool v1542 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1541) & 1u) != 0);
                const bool v1543 = !v1542;
                bool v1547;
                if (v1543)
                {
                    const bool v1544 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1541] == 1u);
                    bool v1545;
                    if (v1544)
                    {
                        v1545 = true;
                    }
                    else
                    {
                        v1545 = false;
                    }

                    const bool v1546 = !v1545;
                    v1547 = v1546;
                }
                else
                {
                    v1547 = false;
                }

                const bool v1548 = (v1547 == true);
                size_t v1550;
                if (v1548)
                {
                    const size_t v1549 = CodegenInteger::Add<size_t>(loop_v1540, 1);
                    v1550 = v1549;
                }
                else
                {
                    v1550 = loop_v1540;
                }

                loop_v1540 = v1550;
            }

            const size_t v1551 = (loop_v1528 + loop_v1540);
            const bool v1552 = (loop_v1528 <= v1527);
            bool v1555;
            if (v1552)
            {
                const bool v1553 = (v1527 <= v1551);
                bool v1554;
                if (v1553)
                {
                    v1554 = true;
                }
                else
                {
                    v1554 = false;
                }

                v1555 = v1554;
            }
            else
            {
                v1555 = false;
            }

            v1526 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1555) << v1527);
        }

        unsigned char v1556{};
        for (std::size_t v1557 = 0; v1557 < 7; ++v1557)
        {
            [[maybe_unused]] size_t loop_v1558;
            loop_v1558 = 0;
            for (std::size_t v1559 = 0; v1559 < 6; ++v1559)
            {
                const bool v1560 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1559) & 1u) != 0);
                bool v1566;
                if (v1560)
                {
                    bool v1565;
                    if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1559] == 0u)
                    {
                        const bool v1561 = (((static_cast<unsigned long long>(loop_v0) >> v1559) & 1u) != 0);
                        const bool v1562 = !v1561;
                        v1565 = v1562;
                    }
                    else
                    {
                        bool v1564;
                        if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1559] == 1u)
                        {
                            v1564 = false;
                        }
                        else
                        {
                            const bool v1563 = (((static_cast<unsigned long long>(loop_v0) >> v1559) & 1u) != 0);
                            v1564 = v1563;
                        }

                        v1565 = v1564;
                    }

                    v1566 = v1565;
                }
                else
                {
                    v1566 = false;
                }

                const bool v1567 = (v1566 == true);
                size_t v1569;
                if (v1567)
                {
                    const size_t v1568 = CodegenInteger::Add<size_t>(loop_v1558, 1);
                    v1569 = v1568;
                }
                else
                {
                    v1569 = loop_v1558;
                }

                loop_v1558 = v1569;
            }

            [[maybe_unused]] size_t loop_v1570;
            loop_v1570 = 0;
            for (std::size_t v1571 = 0; v1571 < 6; ++v1571)
            {
                const bool v1572 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1571) & 1u) != 0);
                const bool v1573 = !v1572;
                bool v1577;
                if (v1573)
                {
                    const bool v1574 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1571] == 1u);
                    bool v1575;
                    if (v1574)
                    {
                        v1575 = true;
                    }
                    else
                    {
                        v1575 = false;
                    }

                    const bool v1576 = !v1575;
                    v1577 = v1576;
                }
                else
                {
                    v1577 = false;
                }

                const bool v1578 = (v1577 == true);
                size_t v1580;
                if (v1578)
                {
                    const size_t v1579 = CodegenInteger::Add<size_t>(loop_v1570, 1);
                    v1580 = v1579;
                }
                else
                {
                    v1580 = loop_v1570;
                }

                loop_v1570 = v1580;
            }

            const size_t v1581 = (loop_v1558 + loop_v1570);
            const bool v1582 = (loop_v1558 <= v1557);
            bool v1585;
            if (v1582)
            {
                const bool v1583 = (v1557 <= v1581);
                bool v1584;
                if (v1583)
                {
                    v1584 = true;
                }
                else
                {
                    v1584 = false;
                }

                v1585 = v1584;
            }
            else
            {
                v1585 = false;
            }

            v1556 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1585) << v1557);
        }

        unsigned char v1586{};
        for (std::size_t v1587 = 0; v1587 < 7; ++v1587)
        {
            [[maybe_unused]] size_t loop_v1588;
            loop_v1588 = 0;
            for (std::size_t v1589 = 0; v1589 < 6; ++v1589)
            {
                const bool v1590 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1589) & 1u) != 0);
                bool v1596;
                if (v1590)
                {
                    bool v1595;
                    if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1589] == 0u)
                    {
                        const bool v1591 = (((static_cast<unsigned long long>(loop_v0) >> v1589) & 1u) != 0);
                        const bool v1592 = !v1591;
                        v1595 = v1592;
                    }
                    else
                    {
                        bool v1594;
                        if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1589] == 1u)
                        {
                            v1594 = false;
                        }
                        else
                        {
                            const bool v1593 = (((static_cast<unsigned long long>(loop_v0) >> v1589) & 1u) != 0);
                            v1594 = v1593;
                        }

                        v1595 = v1594;
                    }

                    v1596 = v1595;
                }
                else
                {
                    v1596 = false;
                }

                const bool v1597 = (v1596 == true);
                size_t v1599;
                if (v1597)
                {
                    const size_t v1598 = CodegenInteger::Add<size_t>(loop_v1588, 1);
                    v1599 = v1598;
                }
                else
                {
                    v1599 = loop_v1588;
                }

                loop_v1588 = v1599;
            }

            [[maybe_unused]] size_t loop_v1600;
            loop_v1600 = 0;
            for (std::size_t v1601 = 0; v1601 < 6; ++v1601)
            {
                const bool v1602 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1601) & 1u) != 0);
                const bool v1603 = !v1602;
                bool v1607;
                if (v1603)
                {
                    const bool v1604 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1601] == 1u);
                    bool v1605;
                    if (v1604)
                    {
                        v1605 = true;
                    }
                    else
                    {
                        v1605 = false;
                    }

                    const bool v1606 = !v1605;
                    v1607 = v1606;
                }
                else
                {
                    v1607 = false;
                }

                const bool v1608 = (v1607 == true);
                size_t v1610;
                if (v1608)
                {
                    const size_t v1609 = CodegenInteger::Add<size_t>(loop_v1600, 1);
                    v1610 = v1609;
                }
                else
                {
                    v1610 = loop_v1600;
                }

                loop_v1600 = v1610;
            }

            const size_t v1611 = (loop_v1588 + loop_v1600);
            const bool v1612 = (loop_v1588 <= v1587);
            bool v1615;
            if (v1612)
            {
                const bool v1613 = (v1587 <= v1611);
                bool v1614;
                if (v1613)
                {
                    v1614 = true;
                }
                else
                {
                    v1614 = false;
                }

                v1615 = v1614;
            }
            else
            {
                v1615 = false;
            }

            v1586 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1615) << v1587);
        }

        unsigned char v1616{};
        for (std::size_t v1617 = 0; v1617 < 7; ++v1617)
        {
            [[maybe_unused]] size_t loop_v1618;
            loop_v1618 = 0;
            for (std::size_t v1619 = 0; v1619 < 6; ++v1619)
            {
                const bool v1620 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1619) & 1u) != 0);
                bool v1626;
                if (v1620)
                {
                    bool v1625;
                    if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1619] == 0u)
                    {
                        const bool v1621 = (((static_cast<unsigned long long>(loop_v0) >> v1619) & 1u) != 0);
                        const bool v1622 = !v1621;
                        v1625 = v1622;
                    }
                    else
                    {
                        bool v1624;
                        if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1619] == 1u)
                        {
                            v1624 = false;
                        }
                        else
                        {
                            const bool v1623 = (((static_cast<unsigned long long>(loop_v0) >> v1619) & 1u) != 0);
                            v1624 = v1623;
                        }

                        v1625 = v1624;
                    }

                    v1626 = v1625;
                }
                else
                {
                    v1626 = false;
                }

                const bool v1627 = (v1626 == true);
                size_t v1629;
                if (v1627)
                {
                    const size_t v1628 = CodegenInteger::Add<size_t>(loop_v1618, 1);
                    v1629 = v1628;
                }
                else
                {
                    v1629 = loop_v1618;
                }

                loop_v1618 = v1629;
            }

            [[maybe_unused]] size_t loop_v1630;
            loop_v1630 = 0;
            for (std::size_t v1631 = 0; v1631 < 6; ++v1631)
            {
                const bool v1632 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1631) & 1u) != 0);
                const bool v1633 = !v1632;
                bool v1637;
                if (v1633)
                {
                    const bool v1634 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1631] == 1u);
                    bool v1635;
                    if (v1634)
                    {
                        v1635 = true;
                    }
                    else
                    {
                        v1635 = false;
                    }

                    const bool v1636 = !v1635;
                    v1637 = v1636;
                }
                else
                {
                    v1637 = false;
                }

                const bool v1638 = (v1637 == true);
                size_t v1640;
                if (v1638)
                {
                    const size_t v1639 = CodegenInteger::Add<size_t>(loop_v1630, 1);
                    v1640 = v1639;
                }
                else
                {
                    v1640 = loop_v1630;
                }

                loop_v1630 = v1640;
            }

            const size_t v1641 = (loop_v1618 + loop_v1630);
            const bool v1642 = (loop_v1618 <= v1617);
            bool v1645;
            if (v1642)
            {
                const bool v1643 = (v1617 <= v1641);
                bool v1644;
                if (v1643)
                {
                    v1644 = true;
                }
                else
                {
                    v1644 = false;
                }

                v1645 = v1644;
            }
            else
            {
                v1645 = false;
            }

            v1616 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1645) << v1617);
        }

        unsigned char v1646{};
        for (std::size_t v1647 = 0; v1647 < 7; ++v1647)
        {
            [[maybe_unused]] size_t loop_v1648;
            loop_v1648 = 0;
            for (std::size_t v1649 = 0; v1649 < 6; ++v1649)
            {
                const bool v1650 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1649) & 1u) != 0);
                bool v1656;
                if (v1650)
                {
                    bool v1655;
                    if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1649] == 0u)
                    {
                        const bool v1651 = (((static_cast<unsigned long long>(loop_v0) >> v1649) & 1u) != 0);
                        const bool v1652 = !v1651;
                        v1655 = v1652;
                    }
                    else
                    {
                        bool v1654;
                        if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1649] == 1u)
                        {
                            v1654 = false;
                        }
                        else
                        {
                            const bool v1653 = (((static_cast<unsigned long long>(loop_v0) >> v1649) & 1u) != 0);
                            v1654 = v1653;
                        }

                        v1655 = v1654;
                    }

                    v1656 = v1655;
                }
                else
                {
                    v1656 = false;
                }

                const bool v1657 = (v1656 == true);
                size_t v1659;
                if (v1657)
                {
                    const size_t v1658 = CodegenInteger::Add<size_t>(loop_v1648, 1);
                    v1659 = v1658;
                }
                else
                {
                    v1659 = loop_v1648;
                }

                loop_v1648 = v1659;
            }

            [[maybe_unused]] size_t loop_v1660;
            loop_v1660 = 0;
            for (std::size_t v1661 = 0; v1661 < 6; ++v1661)
            {
                const bool v1662 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1661) & 1u) != 0);
                const bool v1663 = !v1662;
                bool v1667;
                if (v1663)
                {
                    const bool v1664 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1661] == 1u);
                    bool v1665;
                    if (v1664)
                    {
                        v1665 = true;
                    }
                    else
                    {
                        v1665 = false;
                    }

                    const bool v1666 = !v1665;
                    v1667 = v1666;
                }
                else
                {
                    v1667 = false;
                }

                const bool v1668 = (v1667 == true);
                size_t v1670;
                if (v1668)
                {
                    const size_t v1669 = CodegenInteger::Add<size_t>(loop_v1660, 1);
                    v1670 = v1669;
                }
                else
                {
                    v1670 = loop_v1660;
                }

                loop_v1660 = v1670;
            }

            const size_t v1671 = (loop_v1648 + loop_v1660);
            const bool v1672 = (loop_v1648 <= v1647);
            bool v1675;
            if (v1672)
            {
                const bool v1673 = (v1647 <= v1671);
                bool v1674;
                if (v1673)
                {
                    v1674 = true;
                }
                else
                {
                    v1674 = false;
                }

                v1675 = v1674;
            }
            else
            {
                v1675 = false;
            }

            v1646 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1675) << v1647);
        }

        unsigned char v1676{};
        for (std::size_t v1677 = 0; v1677 < 7; ++v1677)
        {
            [[maybe_unused]] size_t loop_v1678;
            loop_v1678 = 0;
            for (std::size_t v1679 = 0; v1679 < 6; ++v1679)
            {
                const bool v1680 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1679) & 1u) != 0);
                bool v1686;
                if (v1680)
                {
                    bool v1685;
                    if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1679] == 0u)
                    {
                        const bool v1681 = (((static_cast<unsigned long long>(loop_v0) >> v1679) & 1u) != 0);
                        const bool v1682 = !v1681;
                        v1685 = v1682;
                    }
                    else
                    {
                        bool v1684;
                        if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1679] == 1u)
                        {
                            v1684 = false;
                        }
                        else
                        {
                            const bool v1683 = (((static_cast<unsigned long long>(loop_v0) >> v1679) & 1u) != 0);
                            v1684 = v1683;
                        }

                        v1685 = v1684;
                    }

                    v1686 = v1685;
                }
                else
                {
                    v1686 = false;
                }

                const bool v1687 = (v1686 == true);
                size_t v1689;
                if (v1687)
                {
                    const size_t v1688 = CodegenInteger::Add<size_t>(loop_v1678, 1);
                    v1689 = v1688;
                }
                else
                {
                    v1689 = loop_v1678;
                }

                loop_v1678 = v1689;
            }

            [[maybe_unused]] size_t loop_v1690;
            loop_v1690 = 0;
            for (std::size_t v1691 = 0; v1691 < 6; ++v1691)
            {
                const bool v1692 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1691) & 1u) != 0);
                const bool v1693 = !v1692;
                bool v1697;
                if (v1693)
                {
                    const bool v1694 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1691] == 1u);
                    bool v1695;
                    if (v1694)
                    {
                        v1695 = true;
                    }
                    else
                    {
                        v1695 = false;
                    }

                    const bool v1696 = !v1695;
                    v1697 = v1696;
                }
                else
                {
                    v1697 = false;
                }

                const bool v1698 = (v1697 == true);
                size_t v1700;
                if (v1698)
                {
                    const size_t v1699 = CodegenInteger::Add<size_t>(loop_v1690, 1);
                    v1700 = v1699;
                }
                else
                {
                    v1700 = loop_v1690;
                }

                loop_v1690 = v1700;
            }

            const size_t v1701 = (loop_v1678 + loop_v1690);
            const bool v1702 = (loop_v1678 <= v1677);
            bool v1705;
            if (v1702)
            {
                const bool v1703 = (v1677 <= v1701);
                bool v1704;
                if (v1703)
                {
                    v1704 = true;
                }
                else
                {
                    v1704 = false;
                }

                v1705 = v1704;
            }
            else
            {
                v1705 = false;
            }

            v1676 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1705) << v1677);
        }

        unsigned char v1706{};
        for (std::size_t v1707 = 0; v1707 < 7; ++v1707)
        {
            [[maybe_unused]] size_t loop_v1708;
            loop_v1708 = 0;
            for (std::size_t v1709 = 0; v1709 < 6; ++v1709)
            {
                const bool v1710 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1709) & 1u) != 0);
                bool v1716;
                if (v1710)
                {
                    bool v1715;
                    if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1709] == 0u)
                    {
                        const bool v1711 = (((static_cast<unsigned long long>(loop_v0) >> v1709) & 1u) != 0);
                        const bool v1712 = !v1711;
                        v1715 = v1712;
                    }
                    else
                    {
                        bool v1714;
                        if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1709] == 1u)
                        {
                            v1714 = false;
                        }
                        else
                        {
                            const bool v1713 = (((static_cast<unsigned long long>(loop_v0) >> v1709) & 1u) != 0);
                            v1714 = v1713;
                        }

                        v1715 = v1714;
                    }

                    v1716 = v1715;
                }
                else
                {
                    v1716 = false;
                }

                const bool v1717 = (v1716 == true);
                size_t v1719;
                if (v1717)
                {
                    const size_t v1718 = CodegenInteger::Add<size_t>(loop_v1708, 1);
                    v1719 = v1718;
                }
                else
                {
                    v1719 = loop_v1708;
                }

                loop_v1708 = v1719;
            }

            [[maybe_unused]] size_t loop_v1720;
            loop_v1720 = 0;
            for (std::size_t v1721 = 0; v1721 < 6; ++v1721)
            {
                const bool v1722 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1721) & 1u) != 0);
                const bool v1723 = !v1722;
                bool v1727;
                if (v1723)
                {
                    const bool v1724 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1721] == 1u);
                    bool v1725;
                    if (v1724)
                    {
                        v1725 = true;
                    }
                    else
                    {
                        v1725 = false;
                    }

                    const bool v1726 = !v1725;
                    v1727 = v1726;
                }
                else
                {
                    v1727 = false;
                }

                const bool v1728 = (v1727 == true);
                size_t v1730;
                if (v1728)
                {
                    const size_t v1729 = CodegenInteger::Add<size_t>(loop_v1720, 1);
                    v1730 = v1729;
                }
                else
                {
                    v1730 = loop_v1720;
                }

                loop_v1720 = v1730;
            }

            const size_t v1731 = (loop_v1708 + loop_v1720);
            const bool v1732 = (loop_v1708 <= v1707);
            bool v1735;
            if (v1732)
            {
                const bool v1733 = (v1707 <= v1731);
                bool v1734;
                if (v1733)
                {
                    v1734 = true;
                }
                else
                {
                    v1734 = false;
                }

                v1735 = v1734;
            }
            else
            {
                v1735 = false;
            }

            v1706 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1735) << v1707);
        }

        unsigned char v1736{};
        for (std::size_t v1737 = 0; v1737 < 7; ++v1737)
        {
            [[maybe_unused]] size_t loop_v1738;
            loop_v1738 = 0;
            for (std::size_t v1739 = 0; v1739 < 6; ++v1739)
            {
                const bool v1740 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1739) & 1u) != 0);
                bool v1746;
                if (v1740)
                {
                    bool v1745;
                    if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1739] == 0u)
                    {
                        const bool v1741 = (((static_cast<unsigned long long>(loop_v0) >> v1739) & 1u) != 0);
                        const bool v1742 = !v1741;
                        v1745 = v1742;
                    }
                    else
                    {
                        bool v1744;
                        if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1739] == 1u)
                        {
                            v1744 = false;
                        }
                        else
                        {
                            const bool v1743 = (((static_cast<unsigned long long>(loop_v0) >> v1739) & 1u) != 0);
                            v1744 = v1743;
                        }

                        v1745 = v1744;
                    }

                    v1746 = v1745;
                }
                else
                {
                    v1746 = false;
                }

                const bool v1747 = (v1746 == true);
                size_t v1749;
                if (v1747)
                {
                    const size_t v1748 = CodegenInteger::Add<size_t>(loop_v1738, 1);
                    v1749 = v1748;
                }
                else
                {
                    v1749 = loop_v1738;
                }

                loop_v1738 = v1749;
            }

            [[maybe_unused]] size_t loop_v1750;
            loop_v1750 = 0;
            for (std::size_t v1751 = 0; v1751 < 6; ++v1751)
            {
                const bool v1752 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1751) & 1u) != 0);
                const bool v1753 = !v1752;
                bool v1757;
                if (v1753)
                {
                    const bool v1754 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1751] == 1u);
                    bool v1755;
                    if (v1754)
                    {
                        v1755 = true;
                    }
                    else
                    {
                        v1755 = false;
                    }

                    const bool v1756 = !v1755;
                    v1757 = v1756;
                }
                else
                {
                    v1757 = false;
                }

                const bool v1758 = (v1757 == true);
                size_t v1760;
                if (v1758)
                {
                    const size_t v1759 = CodegenInteger::Add<size_t>(loop_v1750, 1);
                    v1760 = v1759;
                }
                else
                {
                    v1760 = loop_v1750;
                }

                loop_v1750 = v1760;
            }

            const size_t v1761 = (loop_v1738 + loop_v1750);
            const bool v1762 = (loop_v1738 <= v1737);
            bool v1765;
            if (v1762)
            {
                const bool v1763 = (v1737 <= v1761);
                bool v1764;
                if (v1763)
                {
                    v1764 = true;
                }
                else
                {
                    v1764 = false;
                }

                v1765 = v1764;
            }
            else
            {
                v1765 = false;
            }

            v1736 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1765) << v1737);
        }

        unsigned char v1766{};
        for (std::size_t v1767 = 0; v1767 < 7; ++v1767)
        {
            [[maybe_unused]] size_t loop_v1768;
            loop_v1768 = 0;
            for (std::size_t v1769 = 0; v1769 < 6; ++v1769)
            {
                const bool v1770 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1769) & 1u) != 0);
                bool v1776;
                if (v1770)
                {
                    bool v1775;
                    if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1769] == 0u)
                    {
                        const bool v1771 = (((static_cast<unsigned long long>(loop_v0) >> v1769) & 1u) != 0);
                        const bool v1772 = !v1771;
                        v1775 = v1772;
                    }
                    else
                    {
                        bool v1774;
                        if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1769] == 1u)
                        {
                            v1774 = false;
                        }
                        else
                        {
                            const bool v1773 = (((static_cast<unsigned long long>(loop_v0) >> v1769) & 1u) != 0);
                            v1774 = v1773;
                        }

                        v1775 = v1774;
                    }

                    v1776 = v1775;
                }
                else
                {
                    v1776 = false;
                }

                const bool v1777 = (v1776 == true);
                size_t v1779;
                if (v1777)
                {
                    const size_t v1778 = CodegenInteger::Add<size_t>(loop_v1768, 1);
                    v1779 = v1778;
                }
                else
                {
                    v1779 = loop_v1768;
                }

                loop_v1768 = v1779;
            }

            [[maybe_unused]] size_t loop_v1780;
            loop_v1780 = 0;
            for (std::size_t v1781 = 0; v1781 < 6; ++v1781)
            {
                const bool v1782 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1781) & 1u) != 0);
                const bool v1783 = !v1782;
                bool v1787;
                if (v1783)
                {
                    const bool v1784 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1781] == 1u);
                    bool v1785;
                    if (v1784)
                    {
                        v1785 = true;
                    }
                    else
                    {
                        v1785 = false;
                    }

                    const bool v1786 = !v1785;
                    v1787 = v1786;
                }
                else
                {
                    v1787 = false;
                }

                const bool v1788 = (v1787 == true);
                size_t v1790;
                if (v1788)
                {
                    const size_t v1789 = CodegenInteger::Add<size_t>(loop_v1780, 1);
                    v1790 = v1789;
                }
                else
                {
                    v1790 = loop_v1780;
                }

                loop_v1780 = v1790;
            }

            const size_t v1791 = (loop_v1768 + loop_v1780);
            const bool v1792 = (loop_v1768 <= v1767);
            bool v1795;
            if (v1792)
            {
                const bool v1793 = (v1767 <= v1791);
                bool v1794;
                if (v1793)
                {
                    v1794 = true;
                }
                else
                {
                    v1794 = false;
                }

                v1795 = v1794;
            }
            else
            {
                v1795 = false;
            }

            v1766 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1795) << v1767);
        }

        unsigned char v1796{};
        for (std::size_t v1797 = 0; v1797 < 7; ++v1797)
        {
            [[maybe_unused]] size_t loop_v1798;
            loop_v1798 = 0;
            for (std::size_t v1799 = 0; v1799 < 6; ++v1799)
            {
                const bool v1800 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1799) & 1u) != 0);
                bool v1806;
                if (v1800)
                {
                    bool v1805;
                    if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1799] == 0u)
                    {
                        const bool v1801 = (((static_cast<unsigned long long>(loop_v0) >> v1799) & 1u) != 0);
                        const bool v1802 = !v1801;
                        v1805 = v1802;
                    }
                    else
                    {
                        bool v1804;
                        if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1799] == 1u)
                        {
                            v1804 = false;
                        }
                        else
                        {
                            const bool v1803 = (((static_cast<unsigned long long>(loop_v0) >> v1799) & 1u) != 0);
                            v1804 = v1803;
                        }

                        v1805 = v1804;
                    }

                    v1806 = v1805;
                }
                else
                {
                    v1806 = false;
                }

                const bool v1807 = (v1806 == true);
                size_t v1809;
                if (v1807)
                {
                    const size_t v1808 = CodegenInteger::Add<size_t>(loop_v1798, 1);
                    v1809 = v1808;
                }
                else
                {
                    v1809 = loop_v1798;
                }

                loop_v1798 = v1809;
            }

            [[maybe_unused]] size_t loop_v1810;
            loop_v1810 = 0;
            for (std::size_t v1811 = 0; v1811 < 6; ++v1811)
            {
                const bool v1812 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1811) & 1u) != 0);
                const bool v1813 = !v1812;
                bool v1817;
                if (v1813)
                {
                    const bool v1814 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1811] == 1u);
                    bool v1815;
                    if (v1814)
                    {
                        v1815 = true;
                    }
                    else
                    {
                        v1815 = false;
                    }

                    const bool v1816 = !v1815;
                    v1817 = v1816;
                }
                else
                {
                    v1817 = false;
                }

                const bool v1818 = (v1817 == true);
                size_t v1820;
                if (v1818)
                {
                    const size_t v1819 = CodegenInteger::Add<size_t>(loop_v1810, 1);
                    v1820 = v1819;
                }
                else
                {
                    v1820 = loop_v1810;
                }

                loop_v1810 = v1820;
            }

            const size_t v1821 = (loop_v1798 + loop_v1810);
            const bool v1822 = (loop_v1798 <= v1797);
            bool v1825;
            if (v1822)
            {
                const bool v1823 = (v1797 <= v1821);
                bool v1824;
                if (v1823)
                {
                    v1824 = true;
                }
                else
                {
                    v1824 = false;
                }

                v1825 = v1824;
            }
            else
            {
                v1825 = false;
            }

            v1796 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1825) << v1797);
        }

        unsigned char v1826{};
        for (std::size_t v1827 = 0; v1827 < 7; ++v1827)
        {
            [[maybe_unused]] size_t loop_v1828;
            loop_v1828 = 0;
            for (std::size_t v1829 = 0; v1829 < 6; ++v1829)
            {
                const bool v1830 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1829) & 1u) != 0);
                bool v1836;
                if (v1830)
                {
                    bool v1835;
                    if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1829] == 0u)
                    {
                        const bool v1831 = (((static_cast<unsigned long long>(loop_v0) >> v1829) & 1u) != 0);
                        const bool v1832 = !v1831;
                        v1835 = v1832;
                    }
                    else
                    {
                        bool v1834;
                        if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1829] == 1u)
                        {
                            v1834 = false;
                        }
                        else
                        {
                            const bool v1833 = (((static_cast<unsigned long long>(loop_v0) >> v1829) & 1u) != 0);
                            v1834 = v1833;
                        }

                        v1835 = v1834;
                    }

                    v1836 = v1835;
                }
                else
                {
                    v1836 = false;
                }

                const bool v1837 = (v1836 == true);
                size_t v1839;
                if (v1837)
                {
                    const size_t v1838 = CodegenInteger::Add<size_t>(loop_v1828, 1);
                    v1839 = v1838;
                }
                else
                {
                    v1839 = loop_v1828;
                }

                loop_v1828 = v1839;
            }

            [[maybe_unused]] size_t loop_v1840;
            loop_v1840 = 0;
            for (std::size_t v1841 = 0; v1841 < 6; ++v1841)
            {
                const bool v1842 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1841) & 1u) != 0);
                const bool v1843 = !v1842;
                bool v1847;
                if (v1843)
                {
                    const bool v1844 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1841] == 1u);
                    bool v1845;
                    if (v1844)
                    {
                        v1845 = true;
                    }
                    else
                    {
                        v1845 = false;
                    }

                    const bool v1846 = !v1845;
                    v1847 = v1846;
                }
                else
                {
                    v1847 = false;
                }

                const bool v1848 = (v1847 == true);
                size_t v1850;
                if (v1848)
                {
                    const size_t v1849 = CodegenInteger::Add<size_t>(loop_v1840, 1);
                    v1850 = v1849;
                }
                else
                {
                    v1850 = loop_v1840;
                }

                loop_v1840 = v1850;
            }

            const size_t v1851 = (loop_v1828 + loop_v1840);
            const bool v1852 = (loop_v1828 <= v1827);
            bool v1855;
            if (v1852)
            {
                const bool v1853 = (v1827 <= v1851);
                bool v1854;
                if (v1853)
                {
                    v1854 = true;
                }
                else
                {
                    v1854 = false;
                }

                v1855 = v1854;
            }
            else
            {
                v1855 = false;
            }

            v1826 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1855) << v1827);
        }

        unsigned char v1856{};
        for (std::size_t v1857 = 0; v1857 < 7; ++v1857)
        {
            [[maybe_unused]] size_t loop_v1858;
            loop_v1858 = 0;
            for (std::size_t v1859 = 0; v1859 < 6; ++v1859)
            {
                const bool v1860 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1859) & 1u) != 0);
                bool v1866;
                if (v1860)
                {
                    bool v1865;
                    if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1859] == 0u)
                    {
                        const bool v1861 = (((static_cast<unsigned long long>(loop_v0) >> v1859) & 1u) != 0);
                        const bool v1862 = !v1861;
                        v1865 = v1862;
                    }
                    else
                    {
                        bool v1864;
                        if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1859] == 1u)
                        {
                            v1864 = false;
                        }
                        else
                        {
                            const bool v1863 = (((static_cast<unsigned long long>(loop_v0) >> v1859) & 1u) != 0);
                            v1864 = v1863;
                        }

                        v1865 = v1864;
                    }

                    v1866 = v1865;
                }
                else
                {
                    v1866 = false;
                }

                const bool v1867 = (v1866 == true);
                size_t v1869;
                if (v1867)
                {
                    const size_t v1868 = CodegenInteger::Add<size_t>(loop_v1858, 1);
                    v1869 = v1868;
                }
                else
                {
                    v1869 = loop_v1858;
                }

                loop_v1858 = v1869;
            }

            [[maybe_unused]] size_t loop_v1870;
            loop_v1870 = 0;
            for (std::size_t v1871 = 0; v1871 < 6; ++v1871)
            {
                const bool v1872 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1871) & 1u) != 0);
                const bool v1873 = !v1872;
                bool v1877;
                if (v1873)
                {
                    const bool v1874 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1871] == 1u);
                    bool v1875;
                    if (v1874)
                    {
                        v1875 = true;
                    }
                    else
                    {
                        v1875 = false;
                    }

                    const bool v1876 = !v1875;
                    v1877 = v1876;
                }
                else
                {
                    v1877 = false;
                }

                const bool v1878 = (v1877 == true);
                size_t v1880;
                if (v1878)
                {
                    const size_t v1879 = CodegenInteger::Add<size_t>(loop_v1870, 1);
                    v1880 = v1879;
                }
                else
                {
                    v1880 = loop_v1870;
                }

                loop_v1870 = v1880;
            }

            const size_t v1881 = (loop_v1858 + loop_v1870);
            const bool v1882 = (loop_v1858 <= v1857);
            bool v1885;
            if (v1882)
            {
                const bool v1883 = (v1857 <= v1881);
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
            else
            {
                v1885 = false;
            }

            v1856 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1885) << v1857);
        }

        Output output;
        output.m_slice = loop_v0;
        output.m_rows[0].m_activeCount = loop_v25;
        output.m_rows[0].m_high = v33;
        output.m_rows[0].m_gate = v78;
        output.m_rows[1].m_activeCount = loop_v79;
        output.m_rows[1].m_high = v87;
        output.m_rows[1].m_gate = v132;
        output.m_rows[2].m_activeCount = loop_v133;
        output.m_rows[2].m_high = v141;
        output.m_rows[2].m_gate = v186;
        output.m_rows[3].m_activeCount = loop_v187;
        output.m_rows[3].m_high = v195;
        output.m_rows[3].m_gate = v240;
        output.m_rows[4].m_activeCount = loop_v241;
        output.m_rows[4].m_high = v249;
        output.m_rows[4].m_gate = v294;
        output.m_rows[5].m_activeCount = loop_v295;
        output.m_rows[5].m_high = v303;
        output.m_rows[5].m_gate = v348;
        output.m_dimensions[0] = v401[0];
        output.m_dimensions[1] = v401[1];
        output.m_dimensions[2] = v401[2];
        output.m_cellRatios[0] = v473;
        output.m_cellRatios[1] = v495;
        output.m_cellRatios[2] = v517;
        output.m_arpSlots[0].m_present = v608;
        output.m_arpSlots[0].m_value = v609;
        output.m_arpSlots[1].m_present = v700;
        output.m_arpSlots[1].m_value = v701;
        output.m_arpSlots[2].m_present = v792;
        output.m_arpSlots[2].m_value = v793;
        output.m_arpSlots[3].m_present = v884;
        output.m_arpSlots[3].m_value = v885;
        output.m_arpSlots[4].m_present = v976;
        output.m_arpSlots[4].m_value = v977;
        output.m_arpSlots[5].m_present = v1068;
        output.m_arpSlots[5].m_value = v1069;
        output.m_arpSlots[6].m_present = v1160;
        output.m_arpSlots[6].m_value = v1161;
        output.m_arpSlots[7].m_present = v1252;
        output.m_arpSlots[7].m_value = v1253;
        output.m_arpSlots[8].m_present = v1344;
        output.m_arpSlots[8].m_value = v1345;
        output.m_reachable[0][0] = v1346;
        output.m_reachable[0][1] = v1376;
        output.m_reachable[0][2] = v1406;
        output.m_reachable[0][3] = v1436;
        output.m_reachable[0][4] = v1466;
        output.m_reachable[0][5] = v1496;
        output.m_reachable[1][0] = v1526;
        output.m_reachable[1][1] = v1556;
        output.m_reachable[1][2] = v1586;
        output.m_reachable[1][3] = v1616;
        output.m_reachable[1][4] = v1646;
        output.m_reachable[1][5] = v1676;
        output.m_reachable[2][0] = v1706;
        output.m_reachable[2][1] = v1736;
        output.m_reachable[2][2] = v1766;
        output.m_reachable[2][3] = v1796;
        output.m_reachable[2][4] = v1826;
        output.m_reachable[2][5] = v1856;
        return output;
    }

    template<typename Field0, typename Field1, typename Field2>
    struct InputView
    {
        const Field0& m_time;
        const Field1& m_arp;
        const Field2& m_state;
        std::int64_t m_tick;
    };

    template<typename Field0, typename Field1, typename Field2>
    static Output EvaluateFields(const Field0& field0, const Field1& field1, const Field2& field2, std::int64_t field3)
    {
        return Evaluate(InputView<Field0, Field1, Field2>{field0, field1, field2, field3});
    }

};
