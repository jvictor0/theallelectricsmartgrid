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
            struct m_preGateBounds_Element
            {
                bool m_present;
                struct
                {
                    double m_start;
                    double m_endExclusive;
                } m_value;

            };

            std::array<m_preGateBounds_Element, 9> m_preGateBounds{};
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
                const size_t v6 = (static_cast<size_t>(v5) % static_cast<size_t>(input.m_time.m_period[v1]));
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
                    const size_t v10 = (static_cast<size_t>(v5) / static_cast<size_t>(input.m_time.m_period[v1]));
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
                const std::int64_t v15 = CodegenInteger::FloorMod(v3, v14);
                v17 = v15;
            }
            else
            {
                v17 = v3;
            }

            const std::int64_t v18 = static_cast<std::int64_t>(input.m_time.m_rhythm[v1].m_gates.m_size);
            const std::int64_t v19 = CodegenInteger::FloorMod(v17, v18);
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

        [[maybe_unused]] unsigned char loop_v25;
        loop_v25 = static_cast<unsigned char>(0ULL);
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
            unsigned char v34;
            if (v30)
            {
                const size_t v31 = static_cast<size_t>(loop_v25);
                const size_t v32 = (static_cast<size_t>(v31) + static_cast<size_t>(1));
                const unsigned char v33 = static_cast<unsigned char>((static_cast<unsigned long long>(v32)) & 127ULL);
                v34 = v33;
            }
            else
            {
                v34 = loop_v25;
            }

            loop_v25 = v34;
        }

        const size_t v35 = static_cast<size_t>(loop_v25);
        unsigned char v36{};
        for (std::size_t v37 = 0; v37 < 6; ++v37)
        {
            bool v42;
            if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v37] == 0u)
            {
                const bool v38 = (((static_cast<unsigned long long>(loop_v0) >> v37) & 1u) != 0);
                const bool v39 = !v38;
                v42 = v39;
            }
            else
            {
                bool v41;
                if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v37] == 1u)
                {
                    v41 = false;
                }
                else
                {
                    const bool v40 = (((static_cast<unsigned long long>(loop_v0) >> v37) & 1u) != 0);
                    v41 = v40;
                }

                v42 = v41;
            }

            v36 |= static_cast<unsigned char>(static_cast<unsigned long long>(v42) << v37);
        }

        const bool v43 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[0] == 1u);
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
        bool v66;
        if (v45)
        {
            v66 = true;
        }
        else
        {
            const bool v46 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[1] == 1u);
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
            bool v65;
            if (v48)
            {
                v65 = true;
            }
            else
            {
                const bool v49 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[2] == 1u);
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
                bool v64;
                if (v51)
                {
                    v64 = true;
                }
                else
                {
                    const bool v52 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[3] == 1u);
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
                    bool v63;
                    if (v54)
                    {
                        v63 = true;
                    }
                    else
                    {
                        const bool v55 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[4] == 1u);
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
                        bool v62;
                        if (v57)
                        {
                            v62 = true;
                        }
                        else
                        {
                            const bool v58 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[5] == 1u);
                            bool v59;
                            if (v58)
                            {
                                v59 = true;
                            }
                            else
                            {
                                v59 = false;
                            }

                            const bool v60 = !v59;
                            bool v61;
                            if (v60)
                            {
                                v61 = true;
                            }
                            else
                            {
                                v61 = false;
                            }

                            v62 = v61;
                        }

                        v63 = v62;
                    }

                    v64 = v63;
                }

                v65 = v64;
            }

            v66 = v65;
        }

        const bool v67 = (v66 == true);
        bool v81;
        bool v83;
        if (v67)
        {
            [[maybe_unused]] unsigned char loop_v68;
            loop_v68 = static_cast<unsigned char>(0ULL);
            for (std::size_t v69 = 0; v69 < 6; ++v69)
            {
                bool v74;
                if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v69] == 0u)
                {
                    const bool v70 = (((static_cast<unsigned long long>(loop_v0) >> v69) & 1u) != 0);
                    const bool v71 = !v70;
                    v74 = v71;
                }
                else
                {
                    bool v73;
                    if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v69] == 1u)
                    {
                        v73 = false;
                    }
                    else
                    {
                        const bool v72 = (((static_cast<unsigned long long>(loop_v0) >> v69) & 1u) != 0);
                        v73 = v72;
                    }

                    v74 = v73;
                }

                const bool v75 = (v74 == true);
                unsigned char v79;
                if (v75)
                {
                    const size_t v76 = static_cast<size_t>(loop_v68);
                    const size_t v77 = (static_cast<size_t>(v76) + static_cast<size_t>(1));
                    const unsigned char v78 = static_cast<unsigned char>((static_cast<unsigned long long>(v77)) & 127ULL);
                    v79 = v78;
                }
                else
                {
                    v79 = loop_v68;
                }

                loop_v68 = v79;
            }

            const size_t v80 = static_cast<size_t>(loop_v68);
            v81 = true;
            v83 = ((((input.m_state.m_logic.m_fst.m_operations[0].m_rhs) >> v80) & 1u) != 0);
        }
        else
        {
            v81 = false;
            v83 = bool{};
        }

        bool v84;
        if (v81)
        {
            v84 = v83;
        }
        else
        {
            v84 = false;
        }

        [[maybe_unused]] unsigned char loop_v85;
        loop_v85 = static_cast<unsigned char>(0ULL);
        for (std::size_t v86 = 0; v86 < 6; ++v86)
        {
            const bool v87 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v86] == 1u);
            bool v88;
            if (v87)
            {
                v88 = true;
            }
            else
            {
                v88 = false;
            }

            const bool v89 = !v88;
            const bool v90 = (v89 == true);
            unsigned char v94;
            if (v90)
            {
                const size_t v91 = static_cast<size_t>(loop_v85);
                const size_t v92 = (static_cast<size_t>(v91) + static_cast<size_t>(1));
                const unsigned char v93 = static_cast<unsigned char>((static_cast<unsigned long long>(v92)) & 127ULL);
                v94 = v93;
            }
            else
            {
                v94 = loop_v85;
            }

            loop_v85 = v94;
        }

        const size_t v95 = static_cast<size_t>(loop_v85);
        unsigned char v96{};
        for (std::size_t v97 = 0; v97 < 6; ++v97)
        {
            bool v102;
            if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v97] == 0u)
            {
                const bool v98 = (((static_cast<unsigned long long>(loop_v0) >> v97) & 1u) != 0);
                const bool v99 = !v98;
                v102 = v99;
            }
            else
            {
                bool v101;
                if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v97] == 1u)
                {
                    v101 = false;
                }
                else
                {
                    const bool v100 = (((static_cast<unsigned long long>(loop_v0) >> v97) & 1u) != 0);
                    v101 = v100;
                }

                v102 = v101;
            }

            v96 |= static_cast<unsigned char>(static_cast<unsigned long long>(v102) << v97);
        }

        const bool v103 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[0] == 1u);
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
        bool v126;
        if (v105)
        {
            v126 = true;
        }
        else
        {
            const bool v106 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[1] == 1u);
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
            bool v125;
            if (v108)
            {
                v125 = true;
            }
            else
            {
                const bool v109 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[2] == 1u);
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
                bool v124;
                if (v111)
                {
                    v124 = true;
                }
                else
                {
                    const bool v112 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[3] == 1u);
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
                    bool v123;
                    if (v114)
                    {
                        v123 = true;
                    }
                    else
                    {
                        const bool v115 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[4] == 1u);
                        bool v116;
                        if (v115)
                        {
                            v116 = true;
                        }
                        else
                        {
                            v116 = false;
                        }

                        const bool v117 = !v116;
                        bool v122;
                        if (v117)
                        {
                            v122 = true;
                        }
                        else
                        {
                            const bool v118 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[5] == 1u);
                            bool v119;
                            if (v118)
                            {
                                v119 = true;
                            }
                            else
                            {
                                v119 = false;
                            }

                            const bool v120 = !v119;
                            bool v121;
                            if (v120)
                            {
                                v121 = true;
                            }
                            else
                            {
                                v121 = false;
                            }

                            v122 = v121;
                        }

                        v123 = v122;
                    }

                    v124 = v123;
                }

                v125 = v124;
            }

            v126 = v125;
        }

        const bool v127 = (v126 == true);
        bool v141;
        bool v143;
        if (v127)
        {
            [[maybe_unused]] unsigned char loop_v128;
            loop_v128 = static_cast<unsigned char>(0ULL);
            for (std::size_t v129 = 0; v129 < 6; ++v129)
            {
                bool v134;
                if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v129] == 0u)
                {
                    const bool v130 = (((static_cast<unsigned long long>(loop_v0) >> v129) & 1u) != 0);
                    const bool v131 = !v130;
                    v134 = v131;
                }
                else
                {
                    bool v133;
                    if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v129] == 1u)
                    {
                        v133 = false;
                    }
                    else
                    {
                        const bool v132 = (((static_cast<unsigned long long>(loop_v0) >> v129) & 1u) != 0);
                        v133 = v132;
                    }

                    v134 = v133;
                }

                const bool v135 = (v134 == true);
                unsigned char v139;
                if (v135)
                {
                    const size_t v136 = static_cast<size_t>(loop_v128);
                    const size_t v137 = (static_cast<size_t>(v136) + static_cast<size_t>(1));
                    const unsigned char v138 = static_cast<unsigned char>((static_cast<unsigned long long>(v137)) & 127ULL);
                    v139 = v138;
                }
                else
                {
                    v139 = loop_v128;
                }

                loop_v128 = v139;
            }

            const size_t v140 = static_cast<size_t>(loop_v128);
            v141 = true;
            v143 = ((((input.m_state.m_logic.m_fst.m_operations[1].m_rhs) >> v140) & 1u) != 0);
        }
        else
        {
            v141 = false;
            v143 = bool{};
        }

        bool v144;
        if (v141)
        {
            v144 = v143;
        }
        else
        {
            v144 = false;
        }

        [[maybe_unused]] unsigned char loop_v145;
        loop_v145 = static_cast<unsigned char>(0ULL);
        for (std::size_t v146 = 0; v146 < 6; ++v146)
        {
            const bool v147 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v146] == 1u);
            bool v148;
            if (v147)
            {
                v148 = true;
            }
            else
            {
                v148 = false;
            }

            const bool v149 = !v148;
            const bool v150 = (v149 == true);
            unsigned char v154;
            if (v150)
            {
                const size_t v151 = static_cast<size_t>(loop_v145);
                const size_t v152 = (static_cast<size_t>(v151) + static_cast<size_t>(1));
                const unsigned char v153 = static_cast<unsigned char>((static_cast<unsigned long long>(v152)) & 127ULL);
                v154 = v153;
            }
            else
            {
                v154 = loop_v145;
            }

            loop_v145 = v154;
        }

        const size_t v155 = static_cast<size_t>(loop_v145);
        unsigned char v156{};
        for (std::size_t v157 = 0; v157 < 6; ++v157)
        {
            bool v162;
            if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v157] == 0u)
            {
                const bool v158 = (((static_cast<unsigned long long>(loop_v0) >> v157) & 1u) != 0);
                const bool v159 = !v158;
                v162 = v159;
            }
            else
            {
                bool v161;
                if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v157] == 1u)
                {
                    v161 = false;
                }
                else
                {
                    const bool v160 = (((static_cast<unsigned long long>(loop_v0) >> v157) & 1u) != 0);
                    v161 = v160;
                }

                v162 = v161;
            }

            v156 |= static_cast<unsigned char>(static_cast<unsigned long long>(v162) << v157);
        }

        const bool v163 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[0] == 1u);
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
        bool v186;
        if (v165)
        {
            v186 = true;
        }
        else
        {
            const bool v166 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[1] == 1u);
            bool v167;
            if (v166)
            {
                v167 = true;
            }
            else
            {
                v167 = false;
            }

            const bool v168 = !v167;
            bool v185;
            if (v168)
            {
                v185 = true;
            }
            else
            {
                const bool v169 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[2] == 1u);
                bool v170;
                if (v169)
                {
                    v170 = true;
                }
                else
                {
                    v170 = false;
                }

                const bool v171 = !v170;
                bool v184;
                if (v171)
                {
                    v184 = true;
                }
                else
                {
                    const bool v172 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[3] == 1u);
                    bool v173;
                    if (v172)
                    {
                        v173 = true;
                    }
                    else
                    {
                        v173 = false;
                    }

                    const bool v174 = !v173;
                    bool v183;
                    if (v174)
                    {
                        v183 = true;
                    }
                    else
                    {
                        const bool v175 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[4] == 1u);
                        bool v176;
                        if (v175)
                        {
                            v176 = true;
                        }
                        else
                        {
                            v176 = false;
                        }

                        const bool v177 = !v176;
                        bool v182;
                        if (v177)
                        {
                            v182 = true;
                        }
                        else
                        {
                            const bool v178 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[5] == 1u);
                            bool v179;
                            if (v178)
                            {
                                v179 = true;
                            }
                            else
                            {
                                v179 = false;
                            }

                            const bool v180 = !v179;
                            bool v181;
                            if (v180)
                            {
                                v181 = true;
                            }
                            else
                            {
                                v181 = false;
                            }

                            v182 = v181;
                        }

                        v183 = v182;
                    }

                    v184 = v183;
                }

                v185 = v184;
            }

            v186 = v185;
        }

        const bool v187 = (v186 == true);
        bool v201;
        bool v203;
        if (v187)
        {
            [[maybe_unused]] unsigned char loop_v188;
            loop_v188 = static_cast<unsigned char>(0ULL);
            for (std::size_t v189 = 0; v189 < 6; ++v189)
            {
                bool v194;
                if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v189] == 0u)
                {
                    const bool v190 = (((static_cast<unsigned long long>(loop_v0) >> v189) & 1u) != 0);
                    const bool v191 = !v190;
                    v194 = v191;
                }
                else
                {
                    bool v193;
                    if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v189] == 1u)
                    {
                        v193 = false;
                    }
                    else
                    {
                        const bool v192 = (((static_cast<unsigned long long>(loop_v0) >> v189) & 1u) != 0);
                        v193 = v192;
                    }

                    v194 = v193;
                }

                const bool v195 = (v194 == true);
                unsigned char v199;
                if (v195)
                {
                    const size_t v196 = static_cast<size_t>(loop_v188);
                    const size_t v197 = (static_cast<size_t>(v196) + static_cast<size_t>(1));
                    const unsigned char v198 = static_cast<unsigned char>((static_cast<unsigned long long>(v197)) & 127ULL);
                    v199 = v198;
                }
                else
                {
                    v199 = loop_v188;
                }

                loop_v188 = v199;
            }

            const size_t v200 = static_cast<size_t>(loop_v188);
            v201 = true;
            v203 = ((((input.m_state.m_logic.m_fst.m_operations[2].m_rhs) >> v200) & 1u) != 0);
        }
        else
        {
            v201 = false;
            v203 = bool{};
        }

        bool v204;
        if (v201)
        {
            v204 = v203;
        }
        else
        {
            v204 = false;
        }

        [[maybe_unused]] unsigned char loop_v205;
        loop_v205 = static_cast<unsigned char>(0ULL);
        for (std::size_t v206 = 0; v206 < 6; ++v206)
        {
            const bool v207 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v206] == 1u);
            bool v208;
            if (v207)
            {
                v208 = true;
            }
            else
            {
                v208 = false;
            }

            const bool v209 = !v208;
            const bool v210 = (v209 == true);
            unsigned char v214;
            if (v210)
            {
                const size_t v211 = static_cast<size_t>(loop_v205);
                const size_t v212 = (static_cast<size_t>(v211) + static_cast<size_t>(1));
                const unsigned char v213 = static_cast<unsigned char>((static_cast<unsigned long long>(v212)) & 127ULL);
                v214 = v213;
            }
            else
            {
                v214 = loop_v205;
            }

            loop_v205 = v214;
        }

        const size_t v215 = static_cast<size_t>(loop_v205);
        unsigned char v216{};
        for (std::size_t v217 = 0; v217 < 6; ++v217)
        {
            bool v222;
            if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v217] == 0u)
            {
                const bool v218 = (((static_cast<unsigned long long>(loop_v0) >> v217) & 1u) != 0);
                const bool v219 = !v218;
                v222 = v219;
            }
            else
            {
                bool v221;
                if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v217] == 1u)
                {
                    v221 = false;
                }
                else
                {
                    const bool v220 = (((static_cast<unsigned long long>(loop_v0) >> v217) & 1u) != 0);
                    v221 = v220;
                }

                v222 = v221;
            }

            v216 |= static_cast<unsigned char>(static_cast<unsigned long long>(v222) << v217);
        }

        const bool v223 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[0] == 1u);
        bool v224;
        if (v223)
        {
            v224 = true;
        }
        else
        {
            v224 = false;
        }

        const bool v225 = !v224;
        bool v246;
        if (v225)
        {
            v246 = true;
        }
        else
        {
            const bool v226 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[1] == 1u);
            bool v227;
            if (v226)
            {
                v227 = true;
            }
            else
            {
                v227 = false;
            }

            const bool v228 = !v227;
            bool v245;
            if (v228)
            {
                v245 = true;
            }
            else
            {
                const bool v229 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[2] == 1u);
                bool v230;
                if (v229)
                {
                    v230 = true;
                }
                else
                {
                    v230 = false;
                }

                const bool v231 = !v230;
                bool v244;
                if (v231)
                {
                    v244 = true;
                }
                else
                {
                    const bool v232 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[3] == 1u);
                    bool v233;
                    if (v232)
                    {
                        v233 = true;
                    }
                    else
                    {
                        v233 = false;
                    }

                    const bool v234 = !v233;
                    bool v243;
                    if (v234)
                    {
                        v243 = true;
                    }
                    else
                    {
                        const bool v235 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[4] == 1u);
                        bool v236;
                        if (v235)
                        {
                            v236 = true;
                        }
                        else
                        {
                            v236 = false;
                        }

                        const bool v237 = !v236;
                        bool v242;
                        if (v237)
                        {
                            v242 = true;
                        }
                        else
                        {
                            const bool v238 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[5] == 1u);
                            bool v239;
                            if (v238)
                            {
                                v239 = true;
                            }
                            else
                            {
                                v239 = false;
                            }

                            const bool v240 = !v239;
                            bool v241;
                            if (v240)
                            {
                                v241 = true;
                            }
                            else
                            {
                                v241 = false;
                            }

                            v242 = v241;
                        }

                        v243 = v242;
                    }

                    v244 = v243;
                }

                v245 = v244;
            }

            v246 = v245;
        }

        const bool v247 = (v246 == true);
        bool v261;
        bool v263;
        if (v247)
        {
            [[maybe_unused]] unsigned char loop_v248;
            loop_v248 = static_cast<unsigned char>(0ULL);
            for (std::size_t v249 = 0; v249 < 6; ++v249)
            {
                bool v254;
                if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v249] == 0u)
                {
                    const bool v250 = (((static_cast<unsigned long long>(loop_v0) >> v249) & 1u) != 0);
                    const bool v251 = !v250;
                    v254 = v251;
                }
                else
                {
                    bool v253;
                    if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v249] == 1u)
                    {
                        v253 = false;
                    }
                    else
                    {
                        const bool v252 = (((static_cast<unsigned long long>(loop_v0) >> v249) & 1u) != 0);
                        v253 = v252;
                    }

                    v254 = v253;
                }

                const bool v255 = (v254 == true);
                unsigned char v259;
                if (v255)
                {
                    const size_t v256 = static_cast<size_t>(loop_v248);
                    const size_t v257 = (static_cast<size_t>(v256) + static_cast<size_t>(1));
                    const unsigned char v258 = static_cast<unsigned char>((static_cast<unsigned long long>(v257)) & 127ULL);
                    v259 = v258;
                }
                else
                {
                    v259 = loop_v248;
                }

                loop_v248 = v259;
            }

            const size_t v260 = static_cast<size_t>(loop_v248);
            v261 = true;
            v263 = ((((input.m_state.m_logic.m_fst.m_operations[3].m_rhs) >> v260) & 1u) != 0);
        }
        else
        {
            v261 = false;
            v263 = bool{};
        }

        bool v264;
        if (v261)
        {
            v264 = v263;
        }
        else
        {
            v264 = false;
        }

        [[maybe_unused]] unsigned char loop_v265;
        loop_v265 = static_cast<unsigned char>(0ULL);
        for (std::size_t v266 = 0; v266 < 6; ++v266)
        {
            const bool v267 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v266] == 1u);
            bool v268;
            if (v267)
            {
                v268 = true;
            }
            else
            {
                v268 = false;
            }

            const bool v269 = !v268;
            const bool v270 = (v269 == true);
            unsigned char v274;
            if (v270)
            {
                const size_t v271 = static_cast<size_t>(loop_v265);
                const size_t v272 = (static_cast<size_t>(v271) + static_cast<size_t>(1));
                const unsigned char v273 = static_cast<unsigned char>((static_cast<unsigned long long>(v272)) & 127ULL);
                v274 = v273;
            }
            else
            {
                v274 = loop_v265;
            }

            loop_v265 = v274;
        }

        const size_t v275 = static_cast<size_t>(loop_v265);
        unsigned char v276{};
        for (std::size_t v277 = 0; v277 < 6; ++v277)
        {
            bool v282;
            if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v277] == 0u)
            {
                const bool v278 = (((static_cast<unsigned long long>(loop_v0) >> v277) & 1u) != 0);
                const bool v279 = !v278;
                v282 = v279;
            }
            else
            {
                bool v281;
                if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v277] == 1u)
                {
                    v281 = false;
                }
                else
                {
                    const bool v280 = (((static_cast<unsigned long long>(loop_v0) >> v277) & 1u) != 0);
                    v281 = v280;
                }

                v282 = v281;
            }

            v276 |= static_cast<unsigned char>(static_cast<unsigned long long>(v282) << v277);
        }

        const bool v283 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[0] == 1u);
        bool v284;
        if (v283)
        {
            v284 = true;
        }
        else
        {
            v284 = false;
        }

        const bool v285 = !v284;
        bool v306;
        if (v285)
        {
            v306 = true;
        }
        else
        {
            const bool v286 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[1] == 1u);
            bool v287;
            if (v286)
            {
                v287 = true;
            }
            else
            {
                v287 = false;
            }

            const bool v288 = !v287;
            bool v305;
            if (v288)
            {
                v305 = true;
            }
            else
            {
                const bool v289 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[2] == 1u);
                bool v290;
                if (v289)
                {
                    v290 = true;
                }
                else
                {
                    v290 = false;
                }

                const bool v291 = !v290;
                bool v304;
                if (v291)
                {
                    v304 = true;
                }
                else
                {
                    const bool v292 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[3] == 1u);
                    bool v293;
                    if (v292)
                    {
                        v293 = true;
                    }
                    else
                    {
                        v293 = false;
                    }

                    const bool v294 = !v293;
                    bool v303;
                    if (v294)
                    {
                        v303 = true;
                    }
                    else
                    {
                        const bool v295 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[4] == 1u);
                        bool v296;
                        if (v295)
                        {
                            v296 = true;
                        }
                        else
                        {
                            v296 = false;
                        }

                        const bool v297 = !v296;
                        bool v302;
                        if (v297)
                        {
                            v302 = true;
                        }
                        else
                        {
                            const bool v298 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[5] == 1u);
                            bool v299;
                            if (v298)
                            {
                                v299 = true;
                            }
                            else
                            {
                                v299 = false;
                            }

                            const bool v300 = !v299;
                            bool v301;
                            if (v300)
                            {
                                v301 = true;
                            }
                            else
                            {
                                v301 = false;
                            }

                            v302 = v301;
                        }

                        v303 = v302;
                    }

                    v304 = v303;
                }

                v305 = v304;
            }

            v306 = v305;
        }

        const bool v307 = (v306 == true);
        bool v321;
        bool v323;
        if (v307)
        {
            [[maybe_unused]] unsigned char loop_v308;
            loop_v308 = static_cast<unsigned char>(0ULL);
            for (std::size_t v309 = 0; v309 < 6; ++v309)
            {
                bool v314;
                if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v309] == 0u)
                {
                    const bool v310 = (((static_cast<unsigned long long>(loop_v0) >> v309) & 1u) != 0);
                    const bool v311 = !v310;
                    v314 = v311;
                }
                else
                {
                    bool v313;
                    if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v309] == 1u)
                    {
                        v313 = false;
                    }
                    else
                    {
                        const bool v312 = (((static_cast<unsigned long long>(loop_v0) >> v309) & 1u) != 0);
                        v313 = v312;
                    }

                    v314 = v313;
                }

                const bool v315 = (v314 == true);
                unsigned char v319;
                if (v315)
                {
                    const size_t v316 = static_cast<size_t>(loop_v308);
                    const size_t v317 = (static_cast<size_t>(v316) + static_cast<size_t>(1));
                    const unsigned char v318 = static_cast<unsigned char>((static_cast<unsigned long long>(v317)) & 127ULL);
                    v319 = v318;
                }
                else
                {
                    v319 = loop_v308;
                }

                loop_v308 = v319;
            }

            const size_t v320 = static_cast<size_t>(loop_v308);
            v321 = true;
            v323 = ((((input.m_state.m_logic.m_fst.m_operations[4].m_rhs) >> v320) & 1u) != 0);
        }
        else
        {
            v321 = false;
            v323 = bool{};
        }

        bool v324;
        if (v321)
        {
            v324 = v323;
        }
        else
        {
            v324 = false;
        }

        [[maybe_unused]] unsigned char loop_v325;
        loop_v325 = static_cast<unsigned char>(0ULL);
        for (std::size_t v326 = 0; v326 < 6; ++v326)
        {
            const bool v327 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v326] == 1u);
            bool v328;
            if (v327)
            {
                v328 = true;
            }
            else
            {
                v328 = false;
            }

            const bool v329 = !v328;
            const bool v330 = (v329 == true);
            unsigned char v334;
            if (v330)
            {
                const size_t v331 = static_cast<size_t>(loop_v325);
                const size_t v332 = (static_cast<size_t>(v331) + static_cast<size_t>(1));
                const unsigned char v333 = static_cast<unsigned char>((static_cast<unsigned long long>(v332)) & 127ULL);
                v334 = v333;
            }
            else
            {
                v334 = loop_v325;
            }

            loop_v325 = v334;
        }

        const size_t v335 = static_cast<size_t>(loop_v325);
        unsigned char v336{};
        for (std::size_t v337 = 0; v337 < 6; ++v337)
        {
            bool v342;
            if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v337] == 0u)
            {
                const bool v338 = (((static_cast<unsigned long long>(loop_v0) >> v337) & 1u) != 0);
                const bool v339 = !v338;
                v342 = v339;
            }
            else
            {
                bool v341;
                if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v337] == 1u)
                {
                    v341 = false;
                }
                else
                {
                    const bool v340 = (((static_cast<unsigned long long>(loop_v0) >> v337) & 1u) != 0);
                    v341 = v340;
                }

                v342 = v341;
            }

            v336 |= static_cast<unsigned char>(static_cast<unsigned long long>(v342) << v337);
        }

        const bool v343 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[0] == 1u);
        bool v344;
        if (v343)
        {
            v344 = true;
        }
        else
        {
            v344 = false;
        }

        const bool v345 = !v344;
        bool v366;
        if (v345)
        {
            v366 = true;
        }
        else
        {
            const bool v346 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[1] == 1u);
            bool v347;
            if (v346)
            {
                v347 = true;
            }
            else
            {
                v347 = false;
            }

            const bool v348 = !v347;
            bool v365;
            if (v348)
            {
                v365 = true;
            }
            else
            {
                const bool v349 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[2] == 1u);
                bool v350;
                if (v349)
                {
                    v350 = true;
                }
                else
                {
                    v350 = false;
                }

                const bool v351 = !v350;
                bool v364;
                if (v351)
                {
                    v364 = true;
                }
                else
                {
                    const bool v352 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[3] == 1u);
                    bool v353;
                    if (v352)
                    {
                        v353 = true;
                    }
                    else
                    {
                        v353 = false;
                    }

                    const bool v354 = !v353;
                    bool v363;
                    if (v354)
                    {
                        v363 = true;
                    }
                    else
                    {
                        const bool v355 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[4] == 1u);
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
                        bool v362;
                        if (v357)
                        {
                            v362 = true;
                        }
                        else
                        {
                            const bool v358 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[5] == 1u);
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
                            bool v361;
                            if (v360)
                            {
                                v361 = true;
                            }
                            else
                            {
                                v361 = false;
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

        const bool v367 = (v366 == true);
        bool v381;
        bool v383;
        if (v367)
        {
            [[maybe_unused]] unsigned char loop_v368;
            loop_v368 = static_cast<unsigned char>(0ULL);
            for (std::size_t v369 = 0; v369 < 6; ++v369)
            {
                bool v374;
                if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v369] == 0u)
                {
                    const bool v370 = (((static_cast<unsigned long long>(loop_v0) >> v369) & 1u) != 0);
                    const bool v371 = !v370;
                    v374 = v371;
                }
                else
                {
                    bool v373;
                    if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v369] == 1u)
                    {
                        v373 = false;
                    }
                    else
                    {
                        const bool v372 = (((static_cast<unsigned long long>(loop_v0) >> v369) & 1u) != 0);
                        v373 = v372;
                    }

                    v374 = v373;
                }

                const bool v375 = (v374 == true);
                unsigned char v379;
                if (v375)
                {
                    const size_t v376 = static_cast<size_t>(loop_v368);
                    const size_t v377 = (static_cast<size_t>(v376) + static_cast<size_t>(1));
                    const unsigned char v378 = static_cast<unsigned char>((static_cast<unsigned long long>(v377)) & 127ULL);
                    v379 = v378;
                }
                else
                {
                    v379 = loop_v368;
                }

                loop_v368 = v379;
            }

            const size_t v380 = static_cast<size_t>(loop_v368);
            v381 = true;
            v383 = ((((input.m_state.m_logic.m_fst.m_operations[5].m_rhs) >> v380) & 1u) != 0);
        }
        else
        {
            v381 = false;
            v383 = bool{};
        }

        bool v384;
        if (v381)
        {
            v384 = v383;
        }
        else
        {
            v384 = false;
        }

        std::array<std::uint8_t, 3> v385;
        for (std::size_t v386 = 0; v386 < 3; ++v386)
        {
            [[maybe_unused]] unsigned char loop_v387;
            loop_v387 = static_cast<unsigned char>(0ULL);
            for (std::size_t v388 = 0; v388 < 6; ++v388)
            {
                std::array<std::tuple<bool, std::tuple<size_t, bool>>, 6> v389;
                for (std::size_t v390 = 0; v390 < 6; ++v390)
                {
                    const bool v391 = (input.m_state.m_logic.m_fst.m_operations[v390].m_inputs[0] == 1u);
                    bool v392;
                    if (v391)
                    {
                        v392 = true;
                    }
                    else
                    {
                        v392 = false;
                    }

                    const bool v393 = !v392;
                    bool v414;
                    if (v393)
                    {
                        v414 = true;
                    }
                    else
                    {
                        const bool v394 = (input.m_state.m_logic.m_fst.m_operations[v390].m_inputs[1] == 1u);
                        bool v395;
                        if (v394)
                        {
                            v395 = true;
                        }
                        else
                        {
                            v395 = false;
                        }

                        const bool v396 = !v395;
                        bool v413;
                        if (v396)
                        {
                            v413 = true;
                        }
                        else
                        {
                            const bool v397 = (input.m_state.m_logic.m_fst.m_operations[v390].m_inputs[2] == 1u);
                            bool v398;
                            if (v397)
                            {
                                v398 = true;
                            }
                            else
                            {
                                v398 = false;
                            }

                            const bool v399 = !v398;
                            bool v412;
                            if (v399)
                            {
                                v412 = true;
                            }
                            else
                            {
                                const bool v400 = (input.m_state.m_logic.m_fst.m_operations[v390].m_inputs[3] == 1u);
                                bool v401;
                                if (v400)
                                {
                                    v401 = true;
                                }
                                else
                                {
                                    v401 = false;
                                }

                                const bool v402 = !v401;
                                bool v411;
                                if (v402)
                                {
                                    v411 = true;
                                }
                                else
                                {
                                    const bool v403 = (input.m_state.m_logic.m_fst.m_operations[v390].m_inputs[4] == 1u);
                                    bool v404;
                                    if (v403)
                                    {
                                        v404 = true;
                                    }
                                    else
                                    {
                                        v404 = false;
                                    }

                                    const bool v405 = !v404;
                                    bool v410;
                                    if (v405)
                                    {
                                        v410 = true;
                                    }
                                    else
                                    {
                                        const bool v406 = (input.m_state.m_logic.m_fst.m_operations[v390].m_inputs[5] == 1u);
                                        bool v407;
                                        if (v406)
                                        {
                                            v407 = true;
                                        }
                                        else
                                        {
                                            v407 = false;
                                        }

                                        const bool v408 = !v407;
                                        bool v409;
                                        if (v408)
                                        {
                                            v409 = true;
                                        }
                                        else
                                        {
                                            v409 = false;
                                        }

                                        v410 = v409;
                                    }

                                    v411 = v410;
                                }

                                v412 = v411;
                            }

                            v413 = v412;
                        }

                        v414 = v413;
                    }

                    const bool v415 = (v414 == true);
                    bool v429;
                    size_t v430;
                    bool v431;
                    if (v415)
                    {
                        [[maybe_unused]] unsigned char loop_v416;
                        loop_v416 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v417 = 0; v417 < 6; ++v417)
                        {
                            bool v422;
                            if (input.m_state.m_logic.m_fst.m_operations[v390].m_inputs[v417] == 0u)
                            {
                                const bool v418 = (((static_cast<unsigned long long>(loop_v0) >> v417) & 1u) != 0);
                                const bool v419 = !v418;
                                v422 = v419;
                            }
                            else
                            {
                                bool v421;
                                if (input.m_state.m_logic.m_fst.m_operations[v390].m_inputs[v417] == 1u)
                                {
                                    v421 = false;
                                }
                                else
                                {
                                    const bool v420 = (((static_cast<unsigned long long>(loop_v0) >> v417) & 1u) != 0);
                                    v421 = v420;
                                }

                                v422 = v421;
                            }

                            const bool v423 = (v422 == true);
                            unsigned char v427;
                            if (v423)
                            {
                                const size_t v424 = static_cast<size_t>(loop_v416);
                                const size_t v425 = (static_cast<size_t>(v424) + static_cast<size_t>(1));
                                const unsigned char v426 = static_cast<unsigned char>((static_cast<unsigned long long>(v425)) & 127ULL);
                                v427 = v426;
                            }
                            else
                            {
                                v427 = loop_v416;
                            }

                            loop_v416 = v427;
                        }

                        const size_t v428 = static_cast<size_t>(loop_v416);
                        v429 = true;
                        v430 = input.m_state.m_logic.m_fst.m_operations[v390].m_target;
                        v431 = ((((input.m_state.m_logic.m_fst.m_operations[v390].m_rhs) >> v428) & 1u) != 0);
                    }
                    else
                    {
                        v429 = false;
                        v430 = size_t{};
                        v431 = bool{};
                    }

                    std::get<0>(v389[v390]) = v429;
                    std::get<0>(std::get<1>(v389[v390])) = v430;
                    std::get<1>(std::get<1>(v389[v390])) = v431;
                }

                bool v435;
                if (std::get<0>(v389[v388]))
                {
                    const bool v432 = (std::get<0>(std::get<1>(v389[v388])) == v386);
                    bool v433;
                    if (v432)
                    {
                        v433 = true;
                    }
                    else
                    {
                        v433 = false;
                    }

                    bool v434;
                    if (v433)
                    {
                        v434 = std::get<1>(std::get<1>(v389[v388]));
                    }
                    else
                    {
                        v434 = false;
                    }

                    v435 = v434;
                }
                else
                {
                    v435 = false;
                }

                const bool v436 = (v435 == true);
                unsigned char v440;
                if (v436)
                {
                    const size_t v437 = static_cast<size_t>(loop_v387);
                    const size_t v438 = (static_cast<size_t>(v437) + static_cast<size_t>(1));
                    const unsigned char v439 = static_cast<unsigned char>((static_cast<unsigned long long>(v438)) & 127ULL);
                    v440 = v439;
                }
                else
                {
                    v440 = loop_v387;
                }

                loop_v387 = v440;
            }

            const size_t v441 = static_cast<size_t>(loop_v387);
            const std::uint8_t v442 = static_cast<std::uint8_t>(v441);
            v385[v386] = v442;
        }

        std::array<std::uint8_t, 3> v443;
        for (std::size_t v444 = 0; v444 < 3; ++v444)
        {
            [[maybe_unused]] unsigned char loop_v445;
            loop_v445 = static_cast<unsigned char>(0ULL);
            for (std::size_t v446 = 0; v446 < 6; ++v446)
            {
                std::array<std::tuple<bool, std::tuple<size_t, bool>>, 6> v447;
                for (std::size_t v448 = 0; v448 < 6; ++v448)
                {
                    const bool v449 = (input.m_state.m_logic.m_fst.m_operations[v448].m_inputs[0] == 1u);
                    bool v450;
                    if (v449)
                    {
                        v450 = true;
                    }
                    else
                    {
                        v450 = false;
                    }

                    const bool v451 = !v450;
                    bool v472;
                    if (v451)
                    {
                        v472 = true;
                    }
                    else
                    {
                        const bool v452 = (input.m_state.m_logic.m_fst.m_operations[v448].m_inputs[1] == 1u);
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
                        bool v471;
                        if (v454)
                        {
                            v471 = true;
                        }
                        else
                        {
                            const bool v455 = (input.m_state.m_logic.m_fst.m_operations[v448].m_inputs[2] == 1u);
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
                            bool v470;
                            if (v457)
                            {
                                v470 = true;
                            }
                            else
                            {
                                const bool v458 = (input.m_state.m_logic.m_fst.m_operations[v448].m_inputs[3] == 1u);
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
                                bool v469;
                                if (v460)
                                {
                                    v469 = true;
                                }
                                else
                                {
                                    const bool v461 = (input.m_state.m_logic.m_fst.m_operations[v448].m_inputs[4] == 1u);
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
                                    bool v468;
                                    if (v463)
                                    {
                                        v468 = true;
                                    }
                                    else
                                    {
                                        const bool v464 = (input.m_state.m_logic.m_fst.m_operations[v448].m_inputs[5] == 1u);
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

                                    v469 = v468;
                                }

                                v470 = v469;
                            }

                            v471 = v470;
                        }

                        v472 = v471;
                    }

                    const bool v473 = (v472 == true);
                    bool v487;
                    size_t v488;
                    bool v489;
                    if (v473)
                    {
                        [[maybe_unused]] unsigned char loop_v474;
                        loop_v474 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v475 = 0; v475 < 6; ++v475)
                        {
                            bool v480;
                            if (input.m_state.m_logic.m_fst.m_operations[v448].m_inputs[v475] == 0u)
                            {
                                const bool v476 = (((static_cast<unsigned long long>(loop_v0) >> v475) & 1u) != 0);
                                const bool v477 = !v476;
                                v480 = v477;
                            }
                            else
                            {
                                bool v479;
                                if (input.m_state.m_logic.m_fst.m_operations[v448].m_inputs[v475] == 1u)
                                {
                                    v479 = false;
                                }
                                else
                                {
                                    const bool v478 = (((static_cast<unsigned long long>(loop_v0) >> v475) & 1u) != 0);
                                    v479 = v478;
                                }

                                v480 = v479;
                            }

                            const bool v481 = (v480 == true);
                            unsigned char v485;
                            if (v481)
                            {
                                const size_t v482 = static_cast<size_t>(loop_v474);
                                const size_t v483 = (static_cast<size_t>(v482) + static_cast<size_t>(1));
                                const unsigned char v484 = static_cast<unsigned char>((static_cast<unsigned long long>(v483)) & 127ULL);
                                v485 = v484;
                            }
                            else
                            {
                                v485 = loop_v474;
                            }

                            loop_v474 = v485;
                        }

                        const size_t v486 = static_cast<size_t>(loop_v474);
                        v487 = true;
                        v488 = input.m_state.m_logic.m_fst.m_operations[v448].m_target;
                        v489 = ((((input.m_state.m_logic.m_fst.m_operations[v448].m_rhs) >> v486) & 1u) != 0);
                    }
                    else
                    {
                        v487 = false;
                        v488 = size_t{};
                        v489 = bool{};
                    }

                    std::get<0>(v447[v448]) = v487;
                    std::get<0>(std::get<1>(v447[v448])) = v488;
                    std::get<1>(std::get<1>(v447[v448])) = v489;
                }

                bool v492;
                if (std::get<0>(v447[v446]))
                {
                    const bool v490 = (std::get<0>(std::get<1>(v447[v446])) == v444);
                    bool v491;
                    if (v490)
                    {
                        v491 = true;
                    }
                    else
                    {
                        v491 = false;
                    }

                    v492 = v491;
                }
                else
                {
                    v492 = false;
                }

                const bool v493 = (v492 == true);
                unsigned char v497;
                if (v493)
                {
                    const size_t v494 = static_cast<size_t>(loop_v445);
                    const size_t v495 = (static_cast<size_t>(v494) + static_cast<size_t>(1));
                    const unsigned char v496 = static_cast<unsigned char>((static_cast<unsigned long long>(v495)) & 127ULL);
                    v497 = v496;
                }
                else
                {
                    v497 = loop_v445;
                }

                loop_v445 = v497;
            }

            const size_t v498 = static_cast<size_t>(loop_v445);
            const std::uint8_t v499 = static_cast<std::uint8_t>(v498);
            v443[v444] = v499;
        }

        [[maybe_unused]] size_t loop_v500;
        loop_v500 = input.m_time.m_period[5];
        for (std::size_t v501 = 0; v501 < 6; ++v501)
        {
            const size_t v502 = (static_cast<size_t>(3) * static_cast<size_t>(0));
            const size_t v503 = (static_cast<size_t>(v502) + static_cast<size_t>(0));
            const bool v504 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v503].m_lens) >> v501) & 1u) != 0);
            bool v513;
            if (v504)
            {
                v513 = true;
            }
            else
            {
                const size_t v505 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                const size_t v506 = (static_cast<size_t>(v505) + static_cast<size_t>(1));
                const bool v507 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v506].m_lens) >> v501) & 1u) != 0);
                bool v512;
                if (v507)
                {
                    v512 = true;
                }
                else
                {
                    const size_t v508 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                    const size_t v509 = (static_cast<size_t>(v508) + static_cast<size_t>(2));
                    const bool v510 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v509].m_lens) >> v501) & 1u) != 0);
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

                v513 = v512;
            }

            bool v516;
            if (input.m_arp.m_clock[0].m_present)
            {
                const bool v514 = (input.m_arp.m_clock[0].m_value == v501);
                bool v515;
                if (v514)
                {
                    v515 = true;
                }
                else
                {
                    v515 = false;
                }

                v516 = v515;
            }
            else
            {
                v516 = false;
            }

            bool v517;
            if (v516)
            {
                v517 = true;
            }
            else
            {
                v517 = v513;
            }

            const bool v518 = (v517 == true);
            size_t v520;
            if (v518)
            {
                const size_t v519 = std::gcd<size_t, size_t>(loop_v500, input.m_time.m_period[v501]);
                v520 = v519;
            }
            else
            {
                v520 = loop_v500;
            }

            loop_v500 = v520;
        }

        const size_t v521 = (static_cast<size_t>(input.m_time.m_period[5]) / static_cast<size_t>(loop_v500));
        [[maybe_unused]] size_t loop_v522;
        loop_v522 = input.m_time.m_period[5];
        for (std::size_t v523 = 0; v523 < 6; ++v523)
        {
            const size_t v524 = (static_cast<size_t>(3) * static_cast<size_t>(1));
            const size_t v525 = (static_cast<size_t>(v524) + static_cast<size_t>(0));
            const bool v526 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v525].m_lens) >> v523) & 1u) != 0);
            bool v535;
            if (v526)
            {
                v535 = true;
            }
            else
            {
                const size_t v527 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                const size_t v528 = (static_cast<size_t>(v527) + static_cast<size_t>(1));
                const bool v529 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v528].m_lens) >> v523) & 1u) != 0);
                bool v534;
                if (v529)
                {
                    v534 = true;
                }
                else
                {
                    const size_t v530 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                    const size_t v531 = (static_cast<size_t>(v530) + static_cast<size_t>(2));
                    const bool v532 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v531].m_lens) >> v523) & 1u) != 0);
                    bool v533;
                    if (v532)
                    {
                        v533 = true;
                    }
                    else
                    {
                        v533 = false;
                    }

                    v534 = v533;
                }

                v535 = v534;
            }

            bool v538;
            if (input.m_arp.m_clock[1].m_present)
            {
                const bool v536 = (input.m_arp.m_clock[1].m_value == v523);
                bool v537;
                if (v536)
                {
                    v537 = true;
                }
                else
                {
                    v537 = false;
                }

                v538 = v537;
            }
            else
            {
                v538 = false;
            }

            bool v539;
            if (v538)
            {
                v539 = true;
            }
            else
            {
                v539 = v535;
            }

            const bool v540 = (v539 == true);
            size_t v542;
            if (v540)
            {
                const size_t v541 = std::gcd<size_t, size_t>(loop_v522, input.m_time.m_period[v523]);
                v542 = v541;
            }
            else
            {
                v542 = loop_v522;
            }

            loop_v522 = v542;
        }

        const size_t v543 = (static_cast<size_t>(input.m_time.m_period[5]) / static_cast<size_t>(loop_v522));
        [[maybe_unused]] size_t loop_v544;
        loop_v544 = input.m_time.m_period[5];
        for (std::size_t v545 = 0; v545 < 6; ++v545)
        {
            const size_t v546 = (static_cast<size_t>(3) * static_cast<size_t>(2));
            const size_t v547 = (static_cast<size_t>(v546) + static_cast<size_t>(0));
            const bool v548 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v547].m_lens) >> v545) & 1u) != 0);
            bool v557;
            if (v548)
            {
                v557 = true;
            }
            else
            {
                const size_t v549 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                const size_t v550 = (static_cast<size_t>(v549) + static_cast<size_t>(1));
                const bool v551 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v550].m_lens) >> v545) & 1u) != 0);
                bool v556;
                if (v551)
                {
                    v556 = true;
                }
                else
                {
                    const size_t v552 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                    const size_t v553 = (static_cast<size_t>(v552) + static_cast<size_t>(2));
                    const bool v554 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_snd.m_chooser[v553].m_lens) >> v545) & 1u) != 0);
                    bool v555;
                    if (v554)
                    {
                        v555 = true;
                    }
                    else
                    {
                        v555 = false;
                    }

                    v556 = v555;
                }

                v557 = v556;
            }

            bool v560;
            if (input.m_arp.m_clock[2].m_present)
            {
                const bool v558 = (input.m_arp.m_clock[2].m_value == v545);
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
            else
            {
                v560 = false;
            }

            bool v561;
            if (v560)
            {
                v561 = true;
            }
            else
            {
                v561 = v557;
            }

            const bool v562 = (v561 == true);
            size_t v564;
            if (v562)
            {
                const size_t v563 = std::gcd<size_t, size_t>(loop_v544, input.m_time.m_period[v545]);
                v564 = v563;
            }
            else
            {
                v564 = loop_v544;
            }

            loop_v544 = v564;
        }

        const size_t v565 = (static_cast<size_t>(input.m_time.m_period[5]) / static_cast<size_t>(loop_v544));
        const size_t v566 = (static_cast<size_t>(0) / static_cast<size_t>(3));
        bool v587;
        size_t v588;
        if (input.m_arp.m_clock[v566].m_present)
        {
            const std::int64_t v567 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v566].m_value]);
            const std::int64_t v568 = CodegenInteger::FloorDiv(input.m_tick, v567);
            const size_t v569 = (static_cast<size_t>(0) / static_cast<size_t>(3));
            bool v570;
            size_t v571;
            if (input.m_arp.m_reset[v569].m_present)
            {
                v570 = true;
                v571 = input.m_time.m_period[input.m_arp.m_reset[v569].m_value];
            }
            else
            {
                v570 = false;
                v571 = size_t{};
            }

            size_t v578;
            if (v570)
            {
                const size_t v572 = (static_cast<size_t>(v571) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v566].m_value]));
                const bool v573 = (v572 == 0);
                bool v574;
                if (v573)
                {
                    v574 = true;
                }
                else
                {
                    v574 = false;
                }

                const bool v575 = (v574 == true);
                size_t v577;
                if (v575)
                {
                    const size_t v576 = (static_cast<size_t>(v571) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v566].m_value]));
                    v577 = v576;
                }
                else
                {
                    v577 = 0;
                }

                v578 = v577;
            }
            else
            {
                v578 = 0;
            }

            const bool v579 = (0 < v578);
            std::int64_t v583;
            if (v579)
            {
                const std::int64_t v580 = static_cast<std::int64_t>(v578);
                const std::int64_t v581 = CodegenInteger::FloorMod(v568, v580);
                v583 = v581;
            }
            else
            {
                v583 = v568;
            }

            const std::int64_t v584 = static_cast<std::int64_t>(input.m_arp.m_settings[0].m_rhythm.m_size);
            const std::int64_t v585 = CodegenInteger::FloorMod(v583, v584);
            const size_t v586 = static_cast<size_t>(v585);
            v587 = true;
            v588 = v586;
        }
        else
        {
            v587 = false;
            v588 = size_t{};
        }

        const size_t v589 = (static_cast<size_t>(1) / static_cast<size_t>(3));
        bool v610;
        size_t v611;
        if (input.m_arp.m_clock[v589].m_present)
        {
            const std::int64_t v590 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v589].m_value]);
            const std::int64_t v591 = CodegenInteger::FloorDiv(input.m_tick, v590);
            const size_t v592 = (static_cast<size_t>(1) / static_cast<size_t>(3));
            bool v593;
            size_t v594;
            if (input.m_arp.m_reset[v592].m_present)
            {
                v593 = true;
                v594 = input.m_time.m_period[input.m_arp.m_reset[v592].m_value];
            }
            else
            {
                v593 = false;
                v594 = size_t{};
            }

            size_t v601;
            if (v593)
            {
                const size_t v595 = (static_cast<size_t>(v594) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v589].m_value]));
                const bool v596 = (v595 == 0);
                bool v597;
                if (v596)
                {
                    v597 = true;
                }
                else
                {
                    v597 = false;
                }

                const bool v598 = (v597 == true);
                size_t v600;
                if (v598)
                {
                    const size_t v599 = (static_cast<size_t>(v594) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v589].m_value]));
                    v600 = v599;
                }
                else
                {
                    v600 = 0;
                }

                v601 = v600;
            }
            else
            {
                v601 = 0;
            }

            const bool v602 = (0 < v601);
            std::int64_t v606;
            if (v602)
            {
                const std::int64_t v603 = static_cast<std::int64_t>(v601);
                const std::int64_t v604 = CodegenInteger::FloorMod(v591, v603);
                v606 = v604;
            }
            else
            {
                v606 = v591;
            }

            const std::int64_t v607 = static_cast<std::int64_t>(input.m_arp.m_settings[1].m_rhythm.m_size);
            const std::int64_t v608 = CodegenInteger::FloorMod(v606, v607);
            const size_t v609 = static_cast<size_t>(v608);
            v610 = true;
            v611 = v609;
        }
        else
        {
            v610 = false;
            v611 = size_t{};
        }

        const size_t v612 = (static_cast<size_t>(2) / static_cast<size_t>(3));
        bool v633;
        size_t v634;
        if (input.m_arp.m_clock[v612].m_present)
        {
            const std::int64_t v613 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v612].m_value]);
            const std::int64_t v614 = CodegenInteger::FloorDiv(input.m_tick, v613);
            const size_t v615 = (static_cast<size_t>(2) / static_cast<size_t>(3));
            bool v616;
            size_t v617;
            if (input.m_arp.m_reset[v615].m_present)
            {
                v616 = true;
                v617 = input.m_time.m_period[input.m_arp.m_reset[v615].m_value];
            }
            else
            {
                v616 = false;
                v617 = size_t{};
            }

            size_t v624;
            if (v616)
            {
                const size_t v618 = (static_cast<size_t>(v617) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v612].m_value]));
                const bool v619 = (v618 == 0);
                bool v620;
                if (v619)
                {
                    v620 = true;
                }
                else
                {
                    v620 = false;
                }

                const bool v621 = (v620 == true);
                size_t v623;
                if (v621)
                {
                    const size_t v622 = (static_cast<size_t>(v617) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v612].m_value]));
                    v623 = v622;
                }
                else
                {
                    v623 = 0;
                }

                v624 = v623;
            }
            else
            {
                v624 = 0;
            }

            const bool v625 = (0 < v624);
            std::int64_t v629;
            if (v625)
            {
                const std::int64_t v626 = static_cast<std::int64_t>(v624);
                const std::int64_t v627 = CodegenInteger::FloorMod(v614, v626);
                v629 = v627;
            }
            else
            {
                v629 = v614;
            }

            const std::int64_t v630 = static_cast<std::int64_t>(input.m_arp.m_settings[2].m_rhythm.m_size);
            const std::int64_t v631 = CodegenInteger::FloorMod(v629, v630);
            const size_t v632 = static_cast<size_t>(v631);
            v633 = true;
            v634 = v632;
        }
        else
        {
            v633 = false;
            v634 = size_t{};
        }

        const size_t v635 = (static_cast<size_t>(3) / static_cast<size_t>(3));
        bool v656;
        size_t v657;
        if (input.m_arp.m_clock[v635].m_present)
        {
            const std::int64_t v636 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v635].m_value]);
            const std::int64_t v637 = CodegenInteger::FloorDiv(input.m_tick, v636);
            const size_t v638 = (static_cast<size_t>(3) / static_cast<size_t>(3));
            bool v639;
            size_t v640;
            if (input.m_arp.m_reset[v638].m_present)
            {
                v639 = true;
                v640 = input.m_time.m_period[input.m_arp.m_reset[v638].m_value];
            }
            else
            {
                v639 = false;
                v640 = size_t{};
            }

            size_t v647;
            if (v639)
            {
                const size_t v641 = (static_cast<size_t>(v640) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v635].m_value]));
                const bool v642 = (v641 == 0);
                bool v643;
                if (v642)
                {
                    v643 = true;
                }
                else
                {
                    v643 = false;
                }

                const bool v644 = (v643 == true);
                size_t v646;
                if (v644)
                {
                    const size_t v645 = (static_cast<size_t>(v640) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v635].m_value]));
                    v646 = v645;
                }
                else
                {
                    v646 = 0;
                }

                v647 = v646;
            }
            else
            {
                v647 = 0;
            }

            const bool v648 = (0 < v647);
            std::int64_t v652;
            if (v648)
            {
                const std::int64_t v649 = static_cast<std::int64_t>(v647);
                const std::int64_t v650 = CodegenInteger::FloorMod(v637, v649);
                v652 = v650;
            }
            else
            {
                v652 = v637;
            }

            const std::int64_t v653 = static_cast<std::int64_t>(input.m_arp.m_settings[3].m_rhythm.m_size);
            const std::int64_t v654 = CodegenInteger::FloorMod(v652, v653);
            const size_t v655 = static_cast<size_t>(v654);
            v656 = true;
            v657 = v655;
        }
        else
        {
            v656 = false;
            v657 = size_t{};
        }

        const size_t v658 = (static_cast<size_t>(4) / static_cast<size_t>(3));
        bool v679;
        size_t v680;
        if (input.m_arp.m_clock[v658].m_present)
        {
            const std::int64_t v659 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v658].m_value]);
            const std::int64_t v660 = CodegenInteger::FloorDiv(input.m_tick, v659);
            const size_t v661 = (static_cast<size_t>(4) / static_cast<size_t>(3));
            bool v662;
            size_t v663;
            if (input.m_arp.m_reset[v661].m_present)
            {
                v662 = true;
                v663 = input.m_time.m_period[input.m_arp.m_reset[v661].m_value];
            }
            else
            {
                v662 = false;
                v663 = size_t{};
            }

            size_t v670;
            if (v662)
            {
                const size_t v664 = (static_cast<size_t>(v663) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v658].m_value]));
                const bool v665 = (v664 == 0);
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
                size_t v669;
                if (v667)
                {
                    const size_t v668 = (static_cast<size_t>(v663) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v658].m_value]));
                    v669 = v668;
                }
                else
                {
                    v669 = 0;
                }

                v670 = v669;
            }
            else
            {
                v670 = 0;
            }

            const bool v671 = (0 < v670);
            std::int64_t v675;
            if (v671)
            {
                const std::int64_t v672 = static_cast<std::int64_t>(v670);
                const std::int64_t v673 = CodegenInteger::FloorMod(v660, v672);
                v675 = v673;
            }
            else
            {
                v675 = v660;
            }

            const std::int64_t v676 = static_cast<std::int64_t>(input.m_arp.m_settings[4].m_rhythm.m_size);
            const std::int64_t v677 = CodegenInteger::FloorMod(v675, v676);
            const size_t v678 = static_cast<size_t>(v677);
            v679 = true;
            v680 = v678;
        }
        else
        {
            v679 = false;
            v680 = size_t{};
        }

        const size_t v681 = (static_cast<size_t>(5) / static_cast<size_t>(3));
        bool v702;
        size_t v703;
        if (input.m_arp.m_clock[v681].m_present)
        {
            const std::int64_t v682 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v681].m_value]);
            const std::int64_t v683 = CodegenInteger::FloorDiv(input.m_tick, v682);
            const size_t v684 = (static_cast<size_t>(5) / static_cast<size_t>(3));
            bool v685;
            size_t v686;
            if (input.m_arp.m_reset[v684].m_present)
            {
                v685 = true;
                v686 = input.m_time.m_period[input.m_arp.m_reset[v684].m_value];
            }
            else
            {
                v685 = false;
                v686 = size_t{};
            }

            size_t v693;
            if (v685)
            {
                const size_t v687 = (static_cast<size_t>(v686) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v681].m_value]));
                const bool v688 = (v687 == 0);
                bool v689;
                if (v688)
                {
                    v689 = true;
                }
                else
                {
                    v689 = false;
                }

                const bool v690 = (v689 == true);
                size_t v692;
                if (v690)
                {
                    const size_t v691 = (static_cast<size_t>(v686) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v681].m_value]));
                    v692 = v691;
                }
                else
                {
                    v692 = 0;
                }

                v693 = v692;
            }
            else
            {
                v693 = 0;
            }

            const bool v694 = (0 < v693);
            std::int64_t v698;
            if (v694)
            {
                const std::int64_t v695 = static_cast<std::int64_t>(v693);
                const std::int64_t v696 = CodegenInteger::FloorMod(v683, v695);
                v698 = v696;
            }
            else
            {
                v698 = v683;
            }

            const std::int64_t v699 = static_cast<std::int64_t>(input.m_arp.m_settings[5].m_rhythm.m_size);
            const std::int64_t v700 = CodegenInteger::FloorMod(v698, v699);
            const size_t v701 = static_cast<size_t>(v700);
            v702 = true;
            v703 = v701;
        }
        else
        {
            v702 = false;
            v703 = size_t{};
        }

        const size_t v704 = (static_cast<size_t>(6) / static_cast<size_t>(3));
        bool v725;
        size_t v726;
        if (input.m_arp.m_clock[v704].m_present)
        {
            const std::int64_t v705 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v704].m_value]);
            const std::int64_t v706 = CodegenInteger::FloorDiv(input.m_tick, v705);
            const size_t v707 = (static_cast<size_t>(6) / static_cast<size_t>(3));
            bool v708;
            size_t v709;
            if (input.m_arp.m_reset[v707].m_present)
            {
                v708 = true;
                v709 = input.m_time.m_period[input.m_arp.m_reset[v707].m_value];
            }
            else
            {
                v708 = false;
                v709 = size_t{};
            }

            size_t v716;
            if (v708)
            {
                const size_t v710 = (static_cast<size_t>(v709) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v704].m_value]));
                const bool v711 = (v710 == 0);
                bool v712;
                if (v711)
                {
                    v712 = true;
                }
                else
                {
                    v712 = false;
                }

                const bool v713 = (v712 == true);
                size_t v715;
                if (v713)
                {
                    const size_t v714 = (static_cast<size_t>(v709) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v704].m_value]));
                    v715 = v714;
                }
                else
                {
                    v715 = 0;
                }

                v716 = v715;
            }
            else
            {
                v716 = 0;
            }

            const bool v717 = (0 < v716);
            std::int64_t v721;
            if (v717)
            {
                const std::int64_t v718 = static_cast<std::int64_t>(v716);
                const std::int64_t v719 = CodegenInteger::FloorMod(v706, v718);
                v721 = v719;
            }
            else
            {
                v721 = v706;
            }

            const std::int64_t v722 = static_cast<std::int64_t>(input.m_arp.m_settings[6].m_rhythm.m_size);
            const std::int64_t v723 = CodegenInteger::FloorMod(v721, v722);
            const size_t v724 = static_cast<size_t>(v723);
            v725 = true;
            v726 = v724;
        }
        else
        {
            v725 = false;
            v726 = size_t{};
        }

        const size_t v727 = (static_cast<size_t>(7) / static_cast<size_t>(3));
        bool v748;
        size_t v749;
        if (input.m_arp.m_clock[v727].m_present)
        {
            const std::int64_t v728 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v727].m_value]);
            const std::int64_t v729 = CodegenInteger::FloorDiv(input.m_tick, v728);
            const size_t v730 = (static_cast<size_t>(7) / static_cast<size_t>(3));
            bool v731;
            size_t v732;
            if (input.m_arp.m_reset[v730].m_present)
            {
                v731 = true;
                v732 = input.m_time.m_period[input.m_arp.m_reset[v730].m_value];
            }
            else
            {
                v731 = false;
                v732 = size_t{};
            }

            size_t v739;
            if (v731)
            {
                const size_t v733 = (static_cast<size_t>(v732) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v727].m_value]));
                const bool v734 = (v733 == 0);
                bool v735;
                if (v734)
                {
                    v735 = true;
                }
                else
                {
                    v735 = false;
                }

                const bool v736 = (v735 == true);
                size_t v738;
                if (v736)
                {
                    const size_t v737 = (static_cast<size_t>(v732) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v727].m_value]));
                    v738 = v737;
                }
                else
                {
                    v738 = 0;
                }

                v739 = v738;
            }
            else
            {
                v739 = 0;
            }

            const bool v740 = (0 < v739);
            std::int64_t v744;
            if (v740)
            {
                const std::int64_t v741 = static_cast<std::int64_t>(v739);
                const std::int64_t v742 = CodegenInteger::FloorMod(v729, v741);
                v744 = v742;
            }
            else
            {
                v744 = v729;
            }

            const std::int64_t v745 = static_cast<std::int64_t>(input.m_arp.m_settings[7].m_rhythm.m_size);
            const std::int64_t v746 = CodegenInteger::FloorMod(v744, v745);
            const size_t v747 = static_cast<size_t>(v746);
            v748 = true;
            v749 = v747;
        }
        else
        {
            v748 = false;
            v749 = size_t{};
        }

        const size_t v750 = (static_cast<size_t>(8) / static_cast<size_t>(3));
        bool v771;
        size_t v772;
        if (input.m_arp.m_clock[v750].m_present)
        {
            const std::int64_t v751 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v750].m_value]);
            const std::int64_t v752 = CodegenInteger::FloorDiv(input.m_tick, v751);
            const size_t v753 = (static_cast<size_t>(8) / static_cast<size_t>(3));
            bool v754;
            size_t v755;
            if (input.m_arp.m_reset[v753].m_present)
            {
                v754 = true;
                v755 = input.m_time.m_period[input.m_arp.m_reset[v753].m_value];
            }
            else
            {
                v754 = false;
                v755 = size_t{};
            }

            size_t v762;
            if (v754)
            {
                const size_t v756 = (static_cast<size_t>(v755) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v750].m_value]));
                const bool v757 = (v756 == 0);
                bool v758;
                if (v757)
                {
                    v758 = true;
                }
                else
                {
                    v758 = false;
                }

                const bool v759 = (v758 == true);
                size_t v761;
                if (v759)
                {
                    const size_t v760 = (static_cast<size_t>(v755) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v750].m_value]));
                    v761 = v760;
                }
                else
                {
                    v761 = 0;
                }

                v762 = v761;
            }
            else
            {
                v762 = 0;
            }

            const bool v763 = (0 < v762);
            std::int64_t v767;
            if (v763)
            {
                const std::int64_t v764 = static_cast<std::int64_t>(v762);
                const std::int64_t v765 = CodegenInteger::FloorMod(v752, v764);
                v767 = v765;
            }
            else
            {
                v767 = v752;
            }

            const std::int64_t v768 = static_cast<std::int64_t>(input.m_arp.m_settings[8].m_rhythm.m_size);
            const std::int64_t v769 = CodegenInteger::FloorMod(v767, v768);
            const size_t v770 = static_cast<size_t>(v769);
            v771 = true;
            v772 = v770;
        }
        else
        {
            v771 = false;
            v772 = size_t{};
        }

        unsigned char v773{};
        for (std::size_t v774 = 0; v774 < 7; ++v774)
        {
            [[maybe_unused]] unsigned char loop_v775;
            loop_v775 = static_cast<unsigned char>(0ULL);
            for (std::size_t v776 = 0; v776 < 6; ++v776)
            {
                const bool v777 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v776) & 1u) != 0);
                bool v783;
                if (v777)
                {
                    bool v782;
                    if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v776] == 0u)
                    {
                        const bool v778 = (((static_cast<unsigned long long>(loop_v0) >> v776) & 1u) != 0);
                        const bool v779 = !v778;
                        v782 = v779;
                    }
                    else
                    {
                        bool v781;
                        if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v776] == 1u)
                        {
                            v781 = false;
                        }
                        else
                        {
                            const bool v780 = (((static_cast<unsigned long long>(loop_v0) >> v776) & 1u) != 0);
                            v781 = v780;
                        }

                        v782 = v781;
                    }

                    v783 = v782;
                }
                else
                {
                    v783 = false;
                }

                const bool v784 = (v783 == true);
                unsigned char v788;
                if (v784)
                {
                    const size_t v785 = static_cast<size_t>(loop_v775);
                    const size_t v786 = (static_cast<size_t>(v785) + static_cast<size_t>(1));
                    const unsigned char v787 = static_cast<unsigned char>((static_cast<unsigned long long>(v786)) & 127ULL);
                    v788 = v787;
                }
                else
                {
                    v788 = loop_v775;
                }

                loop_v775 = v788;
            }

            const size_t v789 = static_cast<size_t>(loop_v775);
            [[maybe_unused]] unsigned char loop_v790;
            loop_v790 = static_cast<unsigned char>(0ULL);
            for (std::size_t v791 = 0; v791 < 6; ++v791)
            {
                const bool v792 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v791) & 1u) != 0);
                const bool v793 = !v792;
                bool v797;
                if (v793)
                {
                    const bool v794 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v791] == 1u);
                    bool v795;
                    if (v794)
                    {
                        v795 = true;
                    }
                    else
                    {
                        v795 = false;
                    }

                    const bool v796 = !v795;
                    v797 = v796;
                }
                else
                {
                    v797 = false;
                }

                const bool v798 = (v797 == true);
                unsigned char v802;
                if (v798)
                {
                    const size_t v799 = static_cast<size_t>(loop_v790);
                    const size_t v800 = (static_cast<size_t>(v799) + static_cast<size_t>(1));
                    const unsigned char v801 = static_cast<unsigned char>((static_cast<unsigned long long>(v800)) & 127ULL);
                    v802 = v801;
                }
                else
                {
                    v802 = loop_v790;
                }

                loop_v790 = v802;
            }

            const size_t v803 = static_cast<size_t>(loop_v790);
            const size_t v804 = (static_cast<size_t>(v789) + static_cast<size_t>(v803));
            const bool v805 = (v789 <= v774);
            bool v808;
            if (v805)
            {
                const bool v806 = (v774 <= v804);
                bool v807;
                if (v806)
                {
                    v807 = true;
                }
                else
                {
                    v807 = false;
                }

                v808 = v807;
            }
            else
            {
                v808 = false;
            }

            v773 |= static_cast<unsigned char>(static_cast<unsigned long long>(v808) << v774);
        }

        unsigned char v809{};
        for (std::size_t v810 = 0; v810 < 7; ++v810)
        {
            [[maybe_unused]] unsigned char loop_v811;
            loop_v811 = static_cast<unsigned char>(0ULL);
            for (std::size_t v812 = 0; v812 < 6; ++v812)
            {
                const bool v813 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v812) & 1u) != 0);
                bool v819;
                if (v813)
                {
                    bool v818;
                    if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v812] == 0u)
                    {
                        const bool v814 = (((static_cast<unsigned long long>(loop_v0) >> v812) & 1u) != 0);
                        const bool v815 = !v814;
                        v818 = v815;
                    }
                    else
                    {
                        bool v817;
                        if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v812] == 1u)
                        {
                            v817 = false;
                        }
                        else
                        {
                            const bool v816 = (((static_cast<unsigned long long>(loop_v0) >> v812) & 1u) != 0);
                            v817 = v816;
                        }

                        v818 = v817;
                    }

                    v819 = v818;
                }
                else
                {
                    v819 = false;
                }

                const bool v820 = (v819 == true);
                unsigned char v824;
                if (v820)
                {
                    const size_t v821 = static_cast<size_t>(loop_v811);
                    const size_t v822 = (static_cast<size_t>(v821) + static_cast<size_t>(1));
                    const unsigned char v823 = static_cast<unsigned char>((static_cast<unsigned long long>(v822)) & 127ULL);
                    v824 = v823;
                }
                else
                {
                    v824 = loop_v811;
                }

                loop_v811 = v824;
            }

            const size_t v825 = static_cast<size_t>(loop_v811);
            [[maybe_unused]] unsigned char loop_v826;
            loop_v826 = static_cast<unsigned char>(0ULL);
            for (std::size_t v827 = 0; v827 < 6; ++v827)
            {
                const bool v828 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v827) & 1u) != 0);
                const bool v829 = !v828;
                bool v833;
                if (v829)
                {
                    const bool v830 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v827] == 1u);
                    bool v831;
                    if (v830)
                    {
                        v831 = true;
                    }
                    else
                    {
                        v831 = false;
                    }

                    const bool v832 = !v831;
                    v833 = v832;
                }
                else
                {
                    v833 = false;
                }

                const bool v834 = (v833 == true);
                unsigned char v838;
                if (v834)
                {
                    const size_t v835 = static_cast<size_t>(loop_v826);
                    const size_t v836 = (static_cast<size_t>(v835) + static_cast<size_t>(1));
                    const unsigned char v837 = static_cast<unsigned char>((static_cast<unsigned long long>(v836)) & 127ULL);
                    v838 = v837;
                }
                else
                {
                    v838 = loop_v826;
                }

                loop_v826 = v838;
            }

            const size_t v839 = static_cast<size_t>(loop_v826);
            const size_t v840 = (static_cast<size_t>(v825) + static_cast<size_t>(v839));
            const bool v841 = (v825 <= v810);
            bool v844;
            if (v841)
            {
                const bool v842 = (v810 <= v840);
                bool v843;
                if (v842)
                {
                    v843 = true;
                }
                else
                {
                    v843 = false;
                }

                v844 = v843;
            }
            else
            {
                v844 = false;
            }

            v809 |= static_cast<unsigned char>(static_cast<unsigned long long>(v844) << v810);
        }

        unsigned char v845{};
        for (std::size_t v846 = 0; v846 < 7; ++v846)
        {
            [[maybe_unused]] unsigned char loop_v847;
            loop_v847 = static_cast<unsigned char>(0ULL);
            for (std::size_t v848 = 0; v848 < 6; ++v848)
            {
                const bool v849 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v848) & 1u) != 0);
                bool v855;
                if (v849)
                {
                    bool v854;
                    if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v848] == 0u)
                    {
                        const bool v850 = (((static_cast<unsigned long long>(loop_v0) >> v848) & 1u) != 0);
                        const bool v851 = !v850;
                        v854 = v851;
                    }
                    else
                    {
                        bool v853;
                        if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v848] == 1u)
                        {
                            v853 = false;
                        }
                        else
                        {
                            const bool v852 = (((static_cast<unsigned long long>(loop_v0) >> v848) & 1u) != 0);
                            v853 = v852;
                        }

                        v854 = v853;
                    }

                    v855 = v854;
                }
                else
                {
                    v855 = false;
                }

                const bool v856 = (v855 == true);
                unsigned char v860;
                if (v856)
                {
                    const size_t v857 = static_cast<size_t>(loop_v847);
                    const size_t v858 = (static_cast<size_t>(v857) + static_cast<size_t>(1));
                    const unsigned char v859 = static_cast<unsigned char>((static_cast<unsigned long long>(v858)) & 127ULL);
                    v860 = v859;
                }
                else
                {
                    v860 = loop_v847;
                }

                loop_v847 = v860;
            }

            const size_t v861 = static_cast<size_t>(loop_v847);
            [[maybe_unused]] unsigned char loop_v862;
            loop_v862 = static_cast<unsigned char>(0ULL);
            for (std::size_t v863 = 0; v863 < 6; ++v863)
            {
                const bool v864 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v863) & 1u) != 0);
                const bool v865 = !v864;
                bool v869;
                if (v865)
                {
                    const bool v866 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v863] == 1u);
                    bool v867;
                    if (v866)
                    {
                        v867 = true;
                    }
                    else
                    {
                        v867 = false;
                    }

                    const bool v868 = !v867;
                    v869 = v868;
                }
                else
                {
                    v869 = false;
                }

                const bool v870 = (v869 == true);
                unsigned char v874;
                if (v870)
                {
                    const size_t v871 = static_cast<size_t>(loop_v862);
                    const size_t v872 = (static_cast<size_t>(v871) + static_cast<size_t>(1));
                    const unsigned char v873 = static_cast<unsigned char>((static_cast<unsigned long long>(v872)) & 127ULL);
                    v874 = v873;
                }
                else
                {
                    v874 = loop_v862;
                }

                loop_v862 = v874;
            }

            const size_t v875 = static_cast<size_t>(loop_v862);
            const size_t v876 = (static_cast<size_t>(v861) + static_cast<size_t>(v875));
            const bool v877 = (v861 <= v846);
            bool v880;
            if (v877)
            {
                const bool v878 = (v846 <= v876);
                bool v879;
                if (v878)
                {
                    v879 = true;
                }
                else
                {
                    v879 = false;
                }

                v880 = v879;
            }
            else
            {
                v880 = false;
            }

            v845 |= static_cast<unsigned char>(static_cast<unsigned long long>(v880) << v846);
        }

        unsigned char v881{};
        for (std::size_t v882 = 0; v882 < 7; ++v882)
        {
            [[maybe_unused]] unsigned char loop_v883;
            loop_v883 = static_cast<unsigned char>(0ULL);
            for (std::size_t v884 = 0; v884 < 6; ++v884)
            {
                const bool v885 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v884) & 1u) != 0);
                bool v891;
                if (v885)
                {
                    bool v890;
                    if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v884] == 0u)
                    {
                        const bool v886 = (((static_cast<unsigned long long>(loop_v0) >> v884) & 1u) != 0);
                        const bool v887 = !v886;
                        v890 = v887;
                    }
                    else
                    {
                        bool v889;
                        if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v884] == 1u)
                        {
                            v889 = false;
                        }
                        else
                        {
                            const bool v888 = (((static_cast<unsigned long long>(loop_v0) >> v884) & 1u) != 0);
                            v889 = v888;
                        }

                        v890 = v889;
                    }

                    v891 = v890;
                }
                else
                {
                    v891 = false;
                }

                const bool v892 = (v891 == true);
                unsigned char v896;
                if (v892)
                {
                    const size_t v893 = static_cast<size_t>(loop_v883);
                    const size_t v894 = (static_cast<size_t>(v893) + static_cast<size_t>(1));
                    const unsigned char v895 = static_cast<unsigned char>((static_cast<unsigned long long>(v894)) & 127ULL);
                    v896 = v895;
                }
                else
                {
                    v896 = loop_v883;
                }

                loop_v883 = v896;
            }

            const size_t v897 = static_cast<size_t>(loop_v883);
            [[maybe_unused]] unsigned char loop_v898;
            loop_v898 = static_cast<unsigned char>(0ULL);
            for (std::size_t v899 = 0; v899 < 6; ++v899)
            {
                const bool v900 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v899) & 1u) != 0);
                const bool v901 = !v900;
                bool v905;
                if (v901)
                {
                    const bool v902 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v899] == 1u);
                    bool v903;
                    if (v902)
                    {
                        v903 = true;
                    }
                    else
                    {
                        v903 = false;
                    }

                    const bool v904 = !v903;
                    v905 = v904;
                }
                else
                {
                    v905 = false;
                }

                const bool v906 = (v905 == true);
                unsigned char v910;
                if (v906)
                {
                    const size_t v907 = static_cast<size_t>(loop_v898);
                    const size_t v908 = (static_cast<size_t>(v907) + static_cast<size_t>(1));
                    const unsigned char v909 = static_cast<unsigned char>((static_cast<unsigned long long>(v908)) & 127ULL);
                    v910 = v909;
                }
                else
                {
                    v910 = loop_v898;
                }

                loop_v898 = v910;
            }

            const size_t v911 = static_cast<size_t>(loop_v898);
            const size_t v912 = (static_cast<size_t>(v897) + static_cast<size_t>(v911));
            const bool v913 = (v897 <= v882);
            bool v916;
            if (v913)
            {
                const bool v914 = (v882 <= v912);
                bool v915;
                if (v914)
                {
                    v915 = true;
                }
                else
                {
                    v915 = false;
                }

                v916 = v915;
            }
            else
            {
                v916 = false;
            }

            v881 |= static_cast<unsigned char>(static_cast<unsigned long long>(v916) << v882);
        }

        unsigned char v917{};
        for (std::size_t v918 = 0; v918 < 7; ++v918)
        {
            [[maybe_unused]] unsigned char loop_v919;
            loop_v919 = static_cast<unsigned char>(0ULL);
            for (std::size_t v920 = 0; v920 < 6; ++v920)
            {
                const bool v921 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v920) & 1u) != 0);
                bool v927;
                if (v921)
                {
                    bool v926;
                    if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v920] == 0u)
                    {
                        const bool v922 = (((static_cast<unsigned long long>(loop_v0) >> v920) & 1u) != 0);
                        const bool v923 = !v922;
                        v926 = v923;
                    }
                    else
                    {
                        bool v925;
                        if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v920] == 1u)
                        {
                            v925 = false;
                        }
                        else
                        {
                            const bool v924 = (((static_cast<unsigned long long>(loop_v0) >> v920) & 1u) != 0);
                            v925 = v924;
                        }

                        v926 = v925;
                    }

                    v927 = v926;
                }
                else
                {
                    v927 = false;
                }

                const bool v928 = (v927 == true);
                unsigned char v932;
                if (v928)
                {
                    const size_t v929 = static_cast<size_t>(loop_v919);
                    const size_t v930 = (static_cast<size_t>(v929) + static_cast<size_t>(1));
                    const unsigned char v931 = static_cast<unsigned char>((static_cast<unsigned long long>(v930)) & 127ULL);
                    v932 = v931;
                }
                else
                {
                    v932 = loop_v919;
                }

                loop_v919 = v932;
            }

            const size_t v933 = static_cast<size_t>(loop_v919);
            [[maybe_unused]] unsigned char loop_v934;
            loop_v934 = static_cast<unsigned char>(0ULL);
            for (std::size_t v935 = 0; v935 < 6; ++v935)
            {
                const bool v936 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v935) & 1u) != 0);
                const bool v937 = !v936;
                bool v941;
                if (v937)
                {
                    const bool v938 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v935] == 1u);
                    bool v939;
                    if (v938)
                    {
                        v939 = true;
                    }
                    else
                    {
                        v939 = false;
                    }

                    const bool v940 = !v939;
                    v941 = v940;
                }
                else
                {
                    v941 = false;
                }

                const bool v942 = (v941 == true);
                unsigned char v946;
                if (v942)
                {
                    const size_t v943 = static_cast<size_t>(loop_v934);
                    const size_t v944 = (static_cast<size_t>(v943) + static_cast<size_t>(1));
                    const unsigned char v945 = static_cast<unsigned char>((static_cast<unsigned long long>(v944)) & 127ULL);
                    v946 = v945;
                }
                else
                {
                    v946 = loop_v934;
                }

                loop_v934 = v946;
            }

            const size_t v947 = static_cast<size_t>(loop_v934);
            const size_t v948 = (static_cast<size_t>(v933) + static_cast<size_t>(v947));
            const bool v949 = (v933 <= v918);
            bool v952;
            if (v949)
            {
                const bool v950 = (v918 <= v948);
                bool v951;
                if (v950)
                {
                    v951 = true;
                }
                else
                {
                    v951 = false;
                }

                v952 = v951;
            }
            else
            {
                v952 = false;
            }

            v917 |= static_cast<unsigned char>(static_cast<unsigned long long>(v952) << v918);
        }

        unsigned char v953{};
        for (std::size_t v954 = 0; v954 < 7; ++v954)
        {
            [[maybe_unused]] unsigned char loop_v955;
            loop_v955 = static_cast<unsigned char>(0ULL);
            for (std::size_t v956 = 0; v956 < 6; ++v956)
            {
                const bool v957 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v956) & 1u) != 0);
                bool v963;
                if (v957)
                {
                    bool v962;
                    if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v956] == 0u)
                    {
                        const bool v958 = (((static_cast<unsigned long long>(loop_v0) >> v956) & 1u) != 0);
                        const bool v959 = !v958;
                        v962 = v959;
                    }
                    else
                    {
                        bool v961;
                        if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v956] == 1u)
                        {
                            v961 = false;
                        }
                        else
                        {
                            const bool v960 = (((static_cast<unsigned long long>(loop_v0) >> v956) & 1u) != 0);
                            v961 = v960;
                        }

                        v962 = v961;
                    }

                    v963 = v962;
                }
                else
                {
                    v963 = false;
                }

                const bool v964 = (v963 == true);
                unsigned char v968;
                if (v964)
                {
                    const size_t v965 = static_cast<size_t>(loop_v955);
                    const size_t v966 = (static_cast<size_t>(v965) + static_cast<size_t>(1));
                    const unsigned char v967 = static_cast<unsigned char>((static_cast<unsigned long long>(v966)) & 127ULL);
                    v968 = v967;
                }
                else
                {
                    v968 = loop_v955;
                }

                loop_v955 = v968;
            }

            const size_t v969 = static_cast<size_t>(loop_v955);
            [[maybe_unused]] unsigned char loop_v970;
            loop_v970 = static_cast<unsigned char>(0ULL);
            for (std::size_t v971 = 0; v971 < 6; ++v971)
            {
                const bool v972 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v971) & 1u) != 0);
                const bool v973 = !v972;
                bool v977;
                if (v973)
                {
                    const bool v974 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v971] == 1u);
                    bool v975;
                    if (v974)
                    {
                        v975 = true;
                    }
                    else
                    {
                        v975 = false;
                    }

                    const bool v976 = !v975;
                    v977 = v976;
                }
                else
                {
                    v977 = false;
                }

                const bool v978 = (v977 == true);
                unsigned char v982;
                if (v978)
                {
                    const size_t v979 = static_cast<size_t>(loop_v970);
                    const size_t v980 = (static_cast<size_t>(v979) + static_cast<size_t>(1));
                    const unsigned char v981 = static_cast<unsigned char>((static_cast<unsigned long long>(v980)) & 127ULL);
                    v982 = v981;
                }
                else
                {
                    v982 = loop_v970;
                }

                loop_v970 = v982;
            }

            const size_t v983 = static_cast<size_t>(loop_v970);
            const size_t v984 = (static_cast<size_t>(v969) + static_cast<size_t>(v983));
            const bool v985 = (v969 <= v954);
            bool v988;
            if (v985)
            {
                const bool v986 = (v954 <= v984);
                bool v987;
                if (v986)
                {
                    v987 = true;
                }
                else
                {
                    v987 = false;
                }

                v988 = v987;
            }
            else
            {
                v988 = false;
            }

            v953 |= static_cast<unsigned char>(static_cast<unsigned long long>(v988) << v954);
        }

        unsigned char v989{};
        for (std::size_t v990 = 0; v990 < 7; ++v990)
        {
            [[maybe_unused]] unsigned char loop_v991;
            loop_v991 = static_cast<unsigned char>(0ULL);
            for (std::size_t v992 = 0; v992 < 6; ++v992)
            {
                const bool v993 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v992) & 1u) != 0);
                bool v999;
                if (v993)
                {
                    bool v998;
                    if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v992] == 0u)
                    {
                        const bool v994 = (((static_cast<unsigned long long>(loop_v0) >> v992) & 1u) != 0);
                        const bool v995 = !v994;
                        v998 = v995;
                    }
                    else
                    {
                        bool v997;
                        if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v992] == 1u)
                        {
                            v997 = false;
                        }
                        else
                        {
                            const bool v996 = (((static_cast<unsigned long long>(loop_v0) >> v992) & 1u) != 0);
                            v997 = v996;
                        }

                        v998 = v997;
                    }

                    v999 = v998;
                }
                else
                {
                    v999 = false;
                }

                const bool v1000 = (v999 == true);
                unsigned char v1004;
                if (v1000)
                {
                    const size_t v1001 = static_cast<size_t>(loop_v991);
                    const size_t v1002 = (static_cast<size_t>(v1001) + static_cast<size_t>(1));
                    const unsigned char v1003 = static_cast<unsigned char>((static_cast<unsigned long long>(v1002)) & 127ULL);
                    v1004 = v1003;
                }
                else
                {
                    v1004 = loop_v991;
                }

                loop_v991 = v1004;
            }

            const size_t v1005 = static_cast<size_t>(loop_v991);
            [[maybe_unused]] unsigned char loop_v1006;
            loop_v1006 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1007 = 0; v1007 < 6; ++v1007)
            {
                const bool v1008 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1007) & 1u) != 0);
                const bool v1009 = !v1008;
                bool v1013;
                if (v1009)
                {
                    const bool v1010 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1007] == 1u);
                    bool v1011;
                    if (v1010)
                    {
                        v1011 = true;
                    }
                    else
                    {
                        v1011 = false;
                    }

                    const bool v1012 = !v1011;
                    v1013 = v1012;
                }
                else
                {
                    v1013 = false;
                }

                const bool v1014 = (v1013 == true);
                unsigned char v1018;
                if (v1014)
                {
                    const size_t v1015 = static_cast<size_t>(loop_v1006);
                    const size_t v1016 = (static_cast<size_t>(v1015) + static_cast<size_t>(1));
                    const unsigned char v1017 = static_cast<unsigned char>((static_cast<unsigned long long>(v1016)) & 127ULL);
                    v1018 = v1017;
                }
                else
                {
                    v1018 = loop_v1006;
                }

                loop_v1006 = v1018;
            }

            const size_t v1019 = static_cast<size_t>(loop_v1006);
            const size_t v1020 = (static_cast<size_t>(v1005) + static_cast<size_t>(v1019));
            const bool v1021 = (v1005 <= v990);
            bool v1024;
            if (v1021)
            {
                const bool v1022 = (v990 <= v1020);
                bool v1023;
                if (v1022)
                {
                    v1023 = true;
                }
                else
                {
                    v1023 = false;
                }

                v1024 = v1023;
            }
            else
            {
                v1024 = false;
            }

            v989 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1024) << v990);
        }

        unsigned char v1025{};
        for (std::size_t v1026 = 0; v1026 < 7; ++v1026)
        {
            [[maybe_unused]] unsigned char loop_v1027;
            loop_v1027 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1028 = 0; v1028 < 6; ++v1028)
            {
                const bool v1029 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1028) & 1u) != 0);
                bool v1035;
                if (v1029)
                {
                    bool v1034;
                    if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1028] == 0u)
                    {
                        const bool v1030 = (((static_cast<unsigned long long>(loop_v0) >> v1028) & 1u) != 0);
                        const bool v1031 = !v1030;
                        v1034 = v1031;
                    }
                    else
                    {
                        bool v1033;
                        if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1028] == 1u)
                        {
                            v1033 = false;
                        }
                        else
                        {
                            const bool v1032 = (((static_cast<unsigned long long>(loop_v0) >> v1028) & 1u) != 0);
                            v1033 = v1032;
                        }

                        v1034 = v1033;
                    }

                    v1035 = v1034;
                }
                else
                {
                    v1035 = false;
                }

                const bool v1036 = (v1035 == true);
                unsigned char v1040;
                if (v1036)
                {
                    const size_t v1037 = static_cast<size_t>(loop_v1027);
                    const size_t v1038 = (static_cast<size_t>(v1037) + static_cast<size_t>(1));
                    const unsigned char v1039 = static_cast<unsigned char>((static_cast<unsigned long long>(v1038)) & 127ULL);
                    v1040 = v1039;
                }
                else
                {
                    v1040 = loop_v1027;
                }

                loop_v1027 = v1040;
            }

            const size_t v1041 = static_cast<size_t>(loop_v1027);
            [[maybe_unused]] unsigned char loop_v1042;
            loop_v1042 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1043 = 0; v1043 < 6; ++v1043)
            {
                const bool v1044 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1043) & 1u) != 0);
                const bool v1045 = !v1044;
                bool v1049;
                if (v1045)
                {
                    const bool v1046 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1043] == 1u);
                    bool v1047;
                    if (v1046)
                    {
                        v1047 = true;
                    }
                    else
                    {
                        v1047 = false;
                    }

                    const bool v1048 = !v1047;
                    v1049 = v1048;
                }
                else
                {
                    v1049 = false;
                }

                const bool v1050 = (v1049 == true);
                unsigned char v1054;
                if (v1050)
                {
                    const size_t v1051 = static_cast<size_t>(loop_v1042);
                    const size_t v1052 = (static_cast<size_t>(v1051) + static_cast<size_t>(1));
                    const unsigned char v1053 = static_cast<unsigned char>((static_cast<unsigned long long>(v1052)) & 127ULL);
                    v1054 = v1053;
                }
                else
                {
                    v1054 = loop_v1042;
                }

                loop_v1042 = v1054;
            }

            const size_t v1055 = static_cast<size_t>(loop_v1042);
            const size_t v1056 = (static_cast<size_t>(v1041) + static_cast<size_t>(v1055));
            const bool v1057 = (v1041 <= v1026);
            bool v1060;
            if (v1057)
            {
                const bool v1058 = (v1026 <= v1056);
                bool v1059;
                if (v1058)
                {
                    v1059 = true;
                }
                else
                {
                    v1059 = false;
                }

                v1060 = v1059;
            }
            else
            {
                v1060 = false;
            }

            v1025 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1060) << v1026);
        }

        unsigned char v1061{};
        for (std::size_t v1062 = 0; v1062 < 7; ++v1062)
        {
            [[maybe_unused]] unsigned char loop_v1063;
            loop_v1063 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1064 = 0; v1064 < 6; ++v1064)
            {
                const bool v1065 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1064) & 1u) != 0);
                bool v1071;
                if (v1065)
                {
                    bool v1070;
                    if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1064] == 0u)
                    {
                        const bool v1066 = (((static_cast<unsigned long long>(loop_v0) >> v1064) & 1u) != 0);
                        const bool v1067 = !v1066;
                        v1070 = v1067;
                    }
                    else
                    {
                        bool v1069;
                        if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1064] == 1u)
                        {
                            v1069 = false;
                        }
                        else
                        {
                            const bool v1068 = (((static_cast<unsigned long long>(loop_v0) >> v1064) & 1u) != 0);
                            v1069 = v1068;
                        }

                        v1070 = v1069;
                    }

                    v1071 = v1070;
                }
                else
                {
                    v1071 = false;
                }

                const bool v1072 = (v1071 == true);
                unsigned char v1076;
                if (v1072)
                {
                    const size_t v1073 = static_cast<size_t>(loop_v1063);
                    const size_t v1074 = (static_cast<size_t>(v1073) + static_cast<size_t>(1));
                    const unsigned char v1075 = static_cast<unsigned char>((static_cast<unsigned long long>(v1074)) & 127ULL);
                    v1076 = v1075;
                }
                else
                {
                    v1076 = loop_v1063;
                }

                loop_v1063 = v1076;
            }

            const size_t v1077 = static_cast<size_t>(loop_v1063);
            [[maybe_unused]] unsigned char loop_v1078;
            loop_v1078 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1079 = 0; v1079 < 6; ++v1079)
            {
                const bool v1080 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1079) & 1u) != 0);
                const bool v1081 = !v1080;
                bool v1085;
                if (v1081)
                {
                    const bool v1082 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1079] == 1u);
                    bool v1083;
                    if (v1082)
                    {
                        v1083 = true;
                    }
                    else
                    {
                        v1083 = false;
                    }

                    const bool v1084 = !v1083;
                    v1085 = v1084;
                }
                else
                {
                    v1085 = false;
                }

                const bool v1086 = (v1085 == true);
                unsigned char v1090;
                if (v1086)
                {
                    const size_t v1087 = static_cast<size_t>(loop_v1078);
                    const size_t v1088 = (static_cast<size_t>(v1087) + static_cast<size_t>(1));
                    const unsigned char v1089 = static_cast<unsigned char>((static_cast<unsigned long long>(v1088)) & 127ULL);
                    v1090 = v1089;
                }
                else
                {
                    v1090 = loop_v1078;
                }

                loop_v1078 = v1090;
            }

            const size_t v1091 = static_cast<size_t>(loop_v1078);
            const size_t v1092 = (static_cast<size_t>(v1077) + static_cast<size_t>(v1091));
            const bool v1093 = (v1077 <= v1062);
            bool v1096;
            if (v1093)
            {
                const bool v1094 = (v1062 <= v1092);
                bool v1095;
                if (v1094)
                {
                    v1095 = true;
                }
                else
                {
                    v1095 = false;
                }

                v1096 = v1095;
            }
            else
            {
                v1096 = false;
            }

            v1061 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1096) << v1062);
        }

        unsigned char v1097{};
        for (std::size_t v1098 = 0; v1098 < 7; ++v1098)
        {
            [[maybe_unused]] unsigned char loop_v1099;
            loop_v1099 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1100 = 0; v1100 < 6; ++v1100)
            {
                const bool v1101 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1100) & 1u) != 0);
                bool v1107;
                if (v1101)
                {
                    bool v1106;
                    if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1100] == 0u)
                    {
                        const bool v1102 = (((static_cast<unsigned long long>(loop_v0) >> v1100) & 1u) != 0);
                        const bool v1103 = !v1102;
                        v1106 = v1103;
                    }
                    else
                    {
                        bool v1105;
                        if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1100] == 1u)
                        {
                            v1105 = false;
                        }
                        else
                        {
                            const bool v1104 = (((static_cast<unsigned long long>(loop_v0) >> v1100) & 1u) != 0);
                            v1105 = v1104;
                        }

                        v1106 = v1105;
                    }

                    v1107 = v1106;
                }
                else
                {
                    v1107 = false;
                }

                const bool v1108 = (v1107 == true);
                unsigned char v1112;
                if (v1108)
                {
                    const size_t v1109 = static_cast<size_t>(loop_v1099);
                    const size_t v1110 = (static_cast<size_t>(v1109) + static_cast<size_t>(1));
                    const unsigned char v1111 = static_cast<unsigned char>((static_cast<unsigned long long>(v1110)) & 127ULL);
                    v1112 = v1111;
                }
                else
                {
                    v1112 = loop_v1099;
                }

                loop_v1099 = v1112;
            }

            const size_t v1113 = static_cast<size_t>(loop_v1099);
            [[maybe_unused]] unsigned char loop_v1114;
            loop_v1114 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1115 = 0; v1115 < 6; ++v1115)
            {
                const bool v1116 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1115) & 1u) != 0);
                const bool v1117 = !v1116;
                bool v1121;
                if (v1117)
                {
                    const bool v1118 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1115] == 1u);
                    bool v1119;
                    if (v1118)
                    {
                        v1119 = true;
                    }
                    else
                    {
                        v1119 = false;
                    }

                    const bool v1120 = !v1119;
                    v1121 = v1120;
                }
                else
                {
                    v1121 = false;
                }

                const bool v1122 = (v1121 == true);
                unsigned char v1126;
                if (v1122)
                {
                    const size_t v1123 = static_cast<size_t>(loop_v1114);
                    const size_t v1124 = (static_cast<size_t>(v1123) + static_cast<size_t>(1));
                    const unsigned char v1125 = static_cast<unsigned char>((static_cast<unsigned long long>(v1124)) & 127ULL);
                    v1126 = v1125;
                }
                else
                {
                    v1126 = loop_v1114;
                }

                loop_v1114 = v1126;
            }

            const size_t v1127 = static_cast<size_t>(loop_v1114);
            const size_t v1128 = (static_cast<size_t>(v1113) + static_cast<size_t>(v1127));
            const bool v1129 = (v1113 <= v1098);
            bool v1132;
            if (v1129)
            {
                const bool v1130 = (v1098 <= v1128);
                bool v1131;
                if (v1130)
                {
                    v1131 = true;
                }
                else
                {
                    v1131 = false;
                }

                v1132 = v1131;
            }
            else
            {
                v1132 = false;
            }

            v1097 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1132) << v1098);
        }

        unsigned char v1133{};
        for (std::size_t v1134 = 0; v1134 < 7; ++v1134)
        {
            [[maybe_unused]] unsigned char loop_v1135;
            loop_v1135 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1136 = 0; v1136 < 6; ++v1136)
            {
                const bool v1137 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1136) & 1u) != 0);
                bool v1143;
                if (v1137)
                {
                    bool v1142;
                    if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1136] == 0u)
                    {
                        const bool v1138 = (((static_cast<unsigned long long>(loop_v0) >> v1136) & 1u) != 0);
                        const bool v1139 = !v1138;
                        v1142 = v1139;
                    }
                    else
                    {
                        bool v1141;
                        if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1136] == 1u)
                        {
                            v1141 = false;
                        }
                        else
                        {
                            const bool v1140 = (((static_cast<unsigned long long>(loop_v0) >> v1136) & 1u) != 0);
                            v1141 = v1140;
                        }

                        v1142 = v1141;
                    }

                    v1143 = v1142;
                }
                else
                {
                    v1143 = false;
                }

                const bool v1144 = (v1143 == true);
                unsigned char v1148;
                if (v1144)
                {
                    const size_t v1145 = static_cast<size_t>(loop_v1135);
                    const size_t v1146 = (static_cast<size_t>(v1145) + static_cast<size_t>(1));
                    const unsigned char v1147 = static_cast<unsigned char>((static_cast<unsigned long long>(v1146)) & 127ULL);
                    v1148 = v1147;
                }
                else
                {
                    v1148 = loop_v1135;
                }

                loop_v1135 = v1148;
            }

            const size_t v1149 = static_cast<size_t>(loop_v1135);
            [[maybe_unused]] unsigned char loop_v1150;
            loop_v1150 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1151 = 0; v1151 < 6; ++v1151)
            {
                const bool v1152 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1151) & 1u) != 0);
                const bool v1153 = !v1152;
                bool v1157;
                if (v1153)
                {
                    const bool v1154 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1151] == 1u);
                    bool v1155;
                    if (v1154)
                    {
                        v1155 = true;
                    }
                    else
                    {
                        v1155 = false;
                    }

                    const bool v1156 = !v1155;
                    v1157 = v1156;
                }
                else
                {
                    v1157 = false;
                }

                const bool v1158 = (v1157 == true);
                unsigned char v1162;
                if (v1158)
                {
                    const size_t v1159 = static_cast<size_t>(loop_v1150);
                    const size_t v1160 = (static_cast<size_t>(v1159) + static_cast<size_t>(1));
                    const unsigned char v1161 = static_cast<unsigned char>((static_cast<unsigned long long>(v1160)) & 127ULL);
                    v1162 = v1161;
                }
                else
                {
                    v1162 = loop_v1150;
                }

                loop_v1150 = v1162;
            }

            const size_t v1163 = static_cast<size_t>(loop_v1150);
            const size_t v1164 = (static_cast<size_t>(v1149) + static_cast<size_t>(v1163));
            const bool v1165 = (v1149 <= v1134);
            bool v1168;
            if (v1165)
            {
                const bool v1166 = (v1134 <= v1164);
                bool v1167;
                if (v1166)
                {
                    v1167 = true;
                }
                else
                {
                    v1167 = false;
                }

                v1168 = v1167;
            }
            else
            {
                v1168 = false;
            }

            v1133 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1168) << v1134);
        }

        unsigned char v1169{};
        for (std::size_t v1170 = 0; v1170 < 7; ++v1170)
        {
            [[maybe_unused]] unsigned char loop_v1171;
            loop_v1171 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1172 = 0; v1172 < 6; ++v1172)
            {
                const bool v1173 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1172) & 1u) != 0);
                bool v1179;
                if (v1173)
                {
                    bool v1178;
                    if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1172] == 0u)
                    {
                        const bool v1174 = (((static_cast<unsigned long long>(loop_v0) >> v1172) & 1u) != 0);
                        const bool v1175 = !v1174;
                        v1178 = v1175;
                    }
                    else
                    {
                        bool v1177;
                        if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1172] == 1u)
                        {
                            v1177 = false;
                        }
                        else
                        {
                            const bool v1176 = (((static_cast<unsigned long long>(loop_v0) >> v1172) & 1u) != 0);
                            v1177 = v1176;
                        }

                        v1178 = v1177;
                    }

                    v1179 = v1178;
                }
                else
                {
                    v1179 = false;
                }

                const bool v1180 = (v1179 == true);
                unsigned char v1184;
                if (v1180)
                {
                    const size_t v1181 = static_cast<size_t>(loop_v1171);
                    const size_t v1182 = (static_cast<size_t>(v1181) + static_cast<size_t>(1));
                    const unsigned char v1183 = static_cast<unsigned char>((static_cast<unsigned long long>(v1182)) & 127ULL);
                    v1184 = v1183;
                }
                else
                {
                    v1184 = loop_v1171;
                }

                loop_v1171 = v1184;
            }

            const size_t v1185 = static_cast<size_t>(loop_v1171);
            [[maybe_unused]] unsigned char loop_v1186;
            loop_v1186 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1187 = 0; v1187 < 6; ++v1187)
            {
                const bool v1188 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1187) & 1u) != 0);
                const bool v1189 = !v1188;
                bool v1193;
                if (v1189)
                {
                    const bool v1190 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1187] == 1u);
                    bool v1191;
                    if (v1190)
                    {
                        v1191 = true;
                    }
                    else
                    {
                        v1191 = false;
                    }

                    const bool v1192 = !v1191;
                    v1193 = v1192;
                }
                else
                {
                    v1193 = false;
                }

                const bool v1194 = (v1193 == true);
                unsigned char v1198;
                if (v1194)
                {
                    const size_t v1195 = static_cast<size_t>(loop_v1186);
                    const size_t v1196 = (static_cast<size_t>(v1195) + static_cast<size_t>(1));
                    const unsigned char v1197 = static_cast<unsigned char>((static_cast<unsigned long long>(v1196)) & 127ULL);
                    v1198 = v1197;
                }
                else
                {
                    v1198 = loop_v1186;
                }

                loop_v1186 = v1198;
            }

            const size_t v1199 = static_cast<size_t>(loop_v1186);
            const size_t v1200 = (static_cast<size_t>(v1185) + static_cast<size_t>(v1199));
            const bool v1201 = (v1185 <= v1170);
            bool v1204;
            if (v1201)
            {
                const bool v1202 = (v1170 <= v1200);
                bool v1203;
                if (v1202)
                {
                    v1203 = true;
                }
                else
                {
                    v1203 = false;
                }

                v1204 = v1203;
            }
            else
            {
                v1204 = false;
            }

            v1169 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1204) << v1170);
        }

        unsigned char v1205{};
        for (std::size_t v1206 = 0; v1206 < 7; ++v1206)
        {
            [[maybe_unused]] unsigned char loop_v1207;
            loop_v1207 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1208 = 0; v1208 < 6; ++v1208)
            {
                const bool v1209 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1208) & 1u) != 0);
                bool v1215;
                if (v1209)
                {
                    bool v1214;
                    if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1208] == 0u)
                    {
                        const bool v1210 = (((static_cast<unsigned long long>(loop_v0) >> v1208) & 1u) != 0);
                        const bool v1211 = !v1210;
                        v1214 = v1211;
                    }
                    else
                    {
                        bool v1213;
                        if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1208] == 1u)
                        {
                            v1213 = false;
                        }
                        else
                        {
                            const bool v1212 = (((static_cast<unsigned long long>(loop_v0) >> v1208) & 1u) != 0);
                            v1213 = v1212;
                        }

                        v1214 = v1213;
                    }

                    v1215 = v1214;
                }
                else
                {
                    v1215 = false;
                }

                const bool v1216 = (v1215 == true);
                unsigned char v1220;
                if (v1216)
                {
                    const size_t v1217 = static_cast<size_t>(loop_v1207);
                    const size_t v1218 = (static_cast<size_t>(v1217) + static_cast<size_t>(1));
                    const unsigned char v1219 = static_cast<unsigned char>((static_cast<unsigned long long>(v1218)) & 127ULL);
                    v1220 = v1219;
                }
                else
                {
                    v1220 = loop_v1207;
                }

                loop_v1207 = v1220;
            }

            const size_t v1221 = static_cast<size_t>(loop_v1207);
            [[maybe_unused]] unsigned char loop_v1222;
            loop_v1222 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1223 = 0; v1223 < 6; ++v1223)
            {
                const bool v1224 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1223) & 1u) != 0);
                const bool v1225 = !v1224;
                bool v1229;
                if (v1225)
                {
                    const bool v1226 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1223] == 1u);
                    bool v1227;
                    if (v1226)
                    {
                        v1227 = true;
                    }
                    else
                    {
                        v1227 = false;
                    }

                    const bool v1228 = !v1227;
                    v1229 = v1228;
                }
                else
                {
                    v1229 = false;
                }

                const bool v1230 = (v1229 == true);
                unsigned char v1234;
                if (v1230)
                {
                    const size_t v1231 = static_cast<size_t>(loop_v1222);
                    const size_t v1232 = (static_cast<size_t>(v1231) + static_cast<size_t>(1));
                    const unsigned char v1233 = static_cast<unsigned char>((static_cast<unsigned long long>(v1232)) & 127ULL);
                    v1234 = v1233;
                }
                else
                {
                    v1234 = loop_v1222;
                }

                loop_v1222 = v1234;
            }

            const size_t v1235 = static_cast<size_t>(loop_v1222);
            const size_t v1236 = (static_cast<size_t>(v1221) + static_cast<size_t>(v1235));
            const bool v1237 = (v1221 <= v1206);
            bool v1240;
            if (v1237)
            {
                const bool v1238 = (v1206 <= v1236);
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
            else
            {
                v1240 = false;
            }

            v1205 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1240) << v1206);
        }

        unsigned char v1241{};
        for (std::size_t v1242 = 0; v1242 < 7; ++v1242)
        {
            [[maybe_unused]] unsigned char loop_v1243;
            loop_v1243 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1244 = 0; v1244 < 6; ++v1244)
            {
                const bool v1245 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1244) & 1u) != 0);
                bool v1251;
                if (v1245)
                {
                    bool v1250;
                    if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1244] == 0u)
                    {
                        const bool v1246 = (((static_cast<unsigned long long>(loop_v0) >> v1244) & 1u) != 0);
                        const bool v1247 = !v1246;
                        v1250 = v1247;
                    }
                    else
                    {
                        bool v1249;
                        if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1244] == 1u)
                        {
                            v1249 = false;
                        }
                        else
                        {
                            const bool v1248 = (((static_cast<unsigned long long>(loop_v0) >> v1244) & 1u) != 0);
                            v1249 = v1248;
                        }

                        v1250 = v1249;
                    }

                    v1251 = v1250;
                }
                else
                {
                    v1251 = false;
                }

                const bool v1252 = (v1251 == true);
                unsigned char v1256;
                if (v1252)
                {
                    const size_t v1253 = static_cast<size_t>(loop_v1243);
                    const size_t v1254 = (static_cast<size_t>(v1253) + static_cast<size_t>(1));
                    const unsigned char v1255 = static_cast<unsigned char>((static_cast<unsigned long long>(v1254)) & 127ULL);
                    v1256 = v1255;
                }
                else
                {
                    v1256 = loop_v1243;
                }

                loop_v1243 = v1256;
            }

            const size_t v1257 = static_cast<size_t>(loop_v1243);
            [[maybe_unused]] unsigned char loop_v1258;
            loop_v1258 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1259 = 0; v1259 < 6; ++v1259)
            {
                const bool v1260 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1259) & 1u) != 0);
                const bool v1261 = !v1260;
                bool v1265;
                if (v1261)
                {
                    const bool v1262 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1259] == 1u);
                    bool v1263;
                    if (v1262)
                    {
                        v1263 = true;
                    }
                    else
                    {
                        v1263 = false;
                    }

                    const bool v1264 = !v1263;
                    v1265 = v1264;
                }
                else
                {
                    v1265 = false;
                }

                const bool v1266 = (v1265 == true);
                unsigned char v1270;
                if (v1266)
                {
                    const size_t v1267 = static_cast<size_t>(loop_v1258);
                    const size_t v1268 = (static_cast<size_t>(v1267) + static_cast<size_t>(1));
                    const unsigned char v1269 = static_cast<unsigned char>((static_cast<unsigned long long>(v1268)) & 127ULL);
                    v1270 = v1269;
                }
                else
                {
                    v1270 = loop_v1258;
                }

                loop_v1258 = v1270;
            }

            const size_t v1271 = static_cast<size_t>(loop_v1258);
            const size_t v1272 = (static_cast<size_t>(v1257) + static_cast<size_t>(v1271));
            const bool v1273 = (v1257 <= v1242);
            bool v1276;
            if (v1273)
            {
                const bool v1274 = (v1242 <= v1272);
                bool v1275;
                if (v1274)
                {
                    v1275 = true;
                }
                else
                {
                    v1275 = false;
                }

                v1276 = v1275;
            }
            else
            {
                v1276 = false;
            }

            v1241 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1276) << v1242);
        }

        unsigned char v1277{};
        for (std::size_t v1278 = 0; v1278 < 7; ++v1278)
        {
            [[maybe_unused]] unsigned char loop_v1279;
            loop_v1279 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1280 = 0; v1280 < 6; ++v1280)
            {
                const bool v1281 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1280) & 1u) != 0);
                bool v1287;
                if (v1281)
                {
                    bool v1286;
                    if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1280] == 0u)
                    {
                        const bool v1282 = (((static_cast<unsigned long long>(loop_v0) >> v1280) & 1u) != 0);
                        const bool v1283 = !v1282;
                        v1286 = v1283;
                    }
                    else
                    {
                        bool v1285;
                        if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1280] == 1u)
                        {
                            v1285 = false;
                        }
                        else
                        {
                            const bool v1284 = (((static_cast<unsigned long long>(loop_v0) >> v1280) & 1u) != 0);
                            v1285 = v1284;
                        }

                        v1286 = v1285;
                    }

                    v1287 = v1286;
                }
                else
                {
                    v1287 = false;
                }

                const bool v1288 = (v1287 == true);
                unsigned char v1292;
                if (v1288)
                {
                    const size_t v1289 = static_cast<size_t>(loop_v1279);
                    const size_t v1290 = (static_cast<size_t>(v1289) + static_cast<size_t>(1));
                    const unsigned char v1291 = static_cast<unsigned char>((static_cast<unsigned long long>(v1290)) & 127ULL);
                    v1292 = v1291;
                }
                else
                {
                    v1292 = loop_v1279;
                }

                loop_v1279 = v1292;
            }

            const size_t v1293 = static_cast<size_t>(loop_v1279);
            [[maybe_unused]] unsigned char loop_v1294;
            loop_v1294 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1295 = 0; v1295 < 6; ++v1295)
            {
                const bool v1296 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1295) & 1u) != 0);
                const bool v1297 = !v1296;
                bool v1301;
                if (v1297)
                {
                    const bool v1298 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1295] == 1u);
                    bool v1299;
                    if (v1298)
                    {
                        v1299 = true;
                    }
                    else
                    {
                        v1299 = false;
                    }

                    const bool v1300 = !v1299;
                    v1301 = v1300;
                }
                else
                {
                    v1301 = false;
                }

                const bool v1302 = (v1301 == true);
                unsigned char v1306;
                if (v1302)
                {
                    const size_t v1303 = static_cast<size_t>(loop_v1294);
                    const size_t v1304 = (static_cast<size_t>(v1303) + static_cast<size_t>(1));
                    const unsigned char v1305 = static_cast<unsigned char>((static_cast<unsigned long long>(v1304)) & 127ULL);
                    v1306 = v1305;
                }
                else
                {
                    v1306 = loop_v1294;
                }

                loop_v1294 = v1306;
            }

            const size_t v1307 = static_cast<size_t>(loop_v1294);
            const size_t v1308 = (static_cast<size_t>(v1293) + static_cast<size_t>(v1307));
            const bool v1309 = (v1293 <= v1278);
            bool v1312;
            if (v1309)
            {
                const bool v1310 = (v1278 <= v1308);
                bool v1311;
                if (v1310)
                {
                    v1311 = true;
                }
                else
                {
                    v1311 = false;
                }

                v1312 = v1311;
            }
            else
            {
                v1312 = false;
            }

            v1277 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1312) << v1278);
        }

        unsigned char v1313{};
        for (std::size_t v1314 = 0; v1314 < 7; ++v1314)
        {
            [[maybe_unused]] unsigned char loop_v1315;
            loop_v1315 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1316 = 0; v1316 < 6; ++v1316)
            {
                const bool v1317 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1316) & 1u) != 0);
                bool v1323;
                if (v1317)
                {
                    bool v1322;
                    if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1316] == 0u)
                    {
                        const bool v1318 = (((static_cast<unsigned long long>(loop_v0) >> v1316) & 1u) != 0);
                        const bool v1319 = !v1318;
                        v1322 = v1319;
                    }
                    else
                    {
                        bool v1321;
                        if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1316] == 1u)
                        {
                            v1321 = false;
                        }
                        else
                        {
                            const bool v1320 = (((static_cast<unsigned long long>(loop_v0) >> v1316) & 1u) != 0);
                            v1321 = v1320;
                        }

                        v1322 = v1321;
                    }

                    v1323 = v1322;
                }
                else
                {
                    v1323 = false;
                }

                const bool v1324 = (v1323 == true);
                unsigned char v1328;
                if (v1324)
                {
                    const size_t v1325 = static_cast<size_t>(loop_v1315);
                    const size_t v1326 = (static_cast<size_t>(v1325) + static_cast<size_t>(1));
                    const unsigned char v1327 = static_cast<unsigned char>((static_cast<unsigned long long>(v1326)) & 127ULL);
                    v1328 = v1327;
                }
                else
                {
                    v1328 = loop_v1315;
                }

                loop_v1315 = v1328;
            }

            const size_t v1329 = static_cast<size_t>(loop_v1315);
            [[maybe_unused]] unsigned char loop_v1330;
            loop_v1330 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1331 = 0; v1331 < 6; ++v1331)
            {
                const bool v1332 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1331) & 1u) != 0);
                const bool v1333 = !v1332;
                bool v1337;
                if (v1333)
                {
                    const bool v1334 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1331] == 1u);
                    bool v1335;
                    if (v1334)
                    {
                        v1335 = true;
                    }
                    else
                    {
                        v1335 = false;
                    }

                    const bool v1336 = !v1335;
                    v1337 = v1336;
                }
                else
                {
                    v1337 = false;
                }

                const bool v1338 = (v1337 == true);
                unsigned char v1342;
                if (v1338)
                {
                    const size_t v1339 = static_cast<size_t>(loop_v1330);
                    const size_t v1340 = (static_cast<size_t>(v1339) + static_cast<size_t>(1));
                    const unsigned char v1341 = static_cast<unsigned char>((static_cast<unsigned long long>(v1340)) & 127ULL);
                    v1342 = v1341;
                }
                else
                {
                    v1342 = loop_v1330;
                }

                loop_v1330 = v1342;
            }

            const size_t v1343 = static_cast<size_t>(loop_v1330);
            const size_t v1344 = (static_cast<size_t>(v1329) + static_cast<size_t>(v1343));
            const bool v1345 = (v1329 <= v1314);
            bool v1348;
            if (v1345)
            {
                const bool v1346 = (v1314 <= v1344);
                bool v1347;
                if (v1346)
                {
                    v1347 = true;
                }
                else
                {
                    v1347 = false;
                }

                v1348 = v1347;
            }
            else
            {
                v1348 = false;
            }

            v1313 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1348) << v1314);
        }

        unsigned char v1349{};
        for (std::size_t v1350 = 0; v1350 < 7; ++v1350)
        {
            [[maybe_unused]] unsigned char loop_v1351;
            loop_v1351 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1352 = 0; v1352 < 6; ++v1352)
            {
                const bool v1353 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1352) & 1u) != 0);
                bool v1359;
                if (v1353)
                {
                    bool v1358;
                    if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1352] == 0u)
                    {
                        const bool v1354 = (((static_cast<unsigned long long>(loop_v0) >> v1352) & 1u) != 0);
                        const bool v1355 = !v1354;
                        v1358 = v1355;
                    }
                    else
                    {
                        bool v1357;
                        if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1352] == 1u)
                        {
                            v1357 = false;
                        }
                        else
                        {
                            const bool v1356 = (((static_cast<unsigned long long>(loop_v0) >> v1352) & 1u) != 0);
                            v1357 = v1356;
                        }

                        v1358 = v1357;
                    }

                    v1359 = v1358;
                }
                else
                {
                    v1359 = false;
                }

                const bool v1360 = (v1359 == true);
                unsigned char v1364;
                if (v1360)
                {
                    const size_t v1361 = static_cast<size_t>(loop_v1351);
                    const size_t v1362 = (static_cast<size_t>(v1361) + static_cast<size_t>(1));
                    const unsigned char v1363 = static_cast<unsigned char>((static_cast<unsigned long long>(v1362)) & 127ULL);
                    v1364 = v1363;
                }
                else
                {
                    v1364 = loop_v1351;
                }

                loop_v1351 = v1364;
            }

            const size_t v1365 = static_cast<size_t>(loop_v1351);
            [[maybe_unused]] unsigned char loop_v1366;
            loop_v1366 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1367 = 0; v1367 < 6; ++v1367)
            {
                const bool v1368 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1367) & 1u) != 0);
                const bool v1369 = !v1368;
                bool v1373;
                if (v1369)
                {
                    const bool v1370 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1367] == 1u);
                    bool v1371;
                    if (v1370)
                    {
                        v1371 = true;
                    }
                    else
                    {
                        v1371 = false;
                    }

                    const bool v1372 = !v1371;
                    v1373 = v1372;
                }
                else
                {
                    v1373 = false;
                }

                const bool v1374 = (v1373 == true);
                unsigned char v1378;
                if (v1374)
                {
                    const size_t v1375 = static_cast<size_t>(loop_v1366);
                    const size_t v1376 = (static_cast<size_t>(v1375) + static_cast<size_t>(1));
                    const unsigned char v1377 = static_cast<unsigned char>((static_cast<unsigned long long>(v1376)) & 127ULL);
                    v1378 = v1377;
                }
                else
                {
                    v1378 = loop_v1366;
                }

                loop_v1366 = v1378;
            }

            const size_t v1379 = static_cast<size_t>(loop_v1366);
            const size_t v1380 = (static_cast<size_t>(v1365) + static_cast<size_t>(v1379));
            const bool v1381 = (v1365 <= v1350);
            bool v1384;
            if (v1381)
            {
                const bool v1382 = (v1350 <= v1380);
                bool v1383;
                if (v1382)
                {
                    v1383 = true;
                }
                else
                {
                    v1383 = false;
                }

                v1384 = v1383;
            }
            else
            {
                v1384 = false;
            }

            v1349 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1384) << v1350);
        }

        unsigned char v1385{};
        for (std::size_t v1386 = 0; v1386 < 7; ++v1386)
        {
            [[maybe_unused]] unsigned char loop_v1387;
            loop_v1387 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1388 = 0; v1388 < 6; ++v1388)
            {
                const bool v1389 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1388) & 1u) != 0);
                bool v1395;
                if (v1389)
                {
                    bool v1394;
                    if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1388] == 0u)
                    {
                        const bool v1390 = (((static_cast<unsigned long long>(loop_v0) >> v1388) & 1u) != 0);
                        const bool v1391 = !v1390;
                        v1394 = v1391;
                    }
                    else
                    {
                        bool v1393;
                        if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1388] == 1u)
                        {
                            v1393 = false;
                        }
                        else
                        {
                            const bool v1392 = (((static_cast<unsigned long long>(loop_v0) >> v1388) & 1u) != 0);
                            v1393 = v1392;
                        }

                        v1394 = v1393;
                    }

                    v1395 = v1394;
                }
                else
                {
                    v1395 = false;
                }

                const bool v1396 = (v1395 == true);
                unsigned char v1400;
                if (v1396)
                {
                    const size_t v1397 = static_cast<size_t>(loop_v1387);
                    const size_t v1398 = (static_cast<size_t>(v1397) + static_cast<size_t>(1));
                    const unsigned char v1399 = static_cast<unsigned char>((static_cast<unsigned long long>(v1398)) & 127ULL);
                    v1400 = v1399;
                }
                else
                {
                    v1400 = loop_v1387;
                }

                loop_v1387 = v1400;
            }

            const size_t v1401 = static_cast<size_t>(loop_v1387);
            [[maybe_unused]] unsigned char loop_v1402;
            loop_v1402 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1403 = 0; v1403 < 6; ++v1403)
            {
                const bool v1404 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1403) & 1u) != 0);
                const bool v1405 = !v1404;
                bool v1409;
                if (v1405)
                {
                    const bool v1406 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1403] == 1u);
                    bool v1407;
                    if (v1406)
                    {
                        v1407 = true;
                    }
                    else
                    {
                        v1407 = false;
                    }

                    const bool v1408 = !v1407;
                    v1409 = v1408;
                }
                else
                {
                    v1409 = false;
                }

                const bool v1410 = (v1409 == true);
                unsigned char v1414;
                if (v1410)
                {
                    const size_t v1411 = static_cast<size_t>(loop_v1402);
                    const size_t v1412 = (static_cast<size_t>(v1411) + static_cast<size_t>(1));
                    const unsigned char v1413 = static_cast<unsigned char>((static_cast<unsigned long long>(v1412)) & 127ULL);
                    v1414 = v1413;
                }
                else
                {
                    v1414 = loop_v1402;
                }

                loop_v1402 = v1414;
            }

            const size_t v1415 = static_cast<size_t>(loop_v1402);
            const size_t v1416 = (static_cast<size_t>(v1401) + static_cast<size_t>(v1415));
            const bool v1417 = (v1401 <= v1386);
            bool v1420;
            if (v1417)
            {
                const bool v1418 = (v1386 <= v1416);
                bool v1419;
                if (v1418)
                {
                    v1419 = true;
                }
                else
                {
                    v1419 = false;
                }

                v1420 = v1419;
            }
            else
            {
                v1420 = false;
            }

            v1385 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1420) << v1386);
        }

        Output output;
        output.m_slice = loop_v0;
        output.m_rows[0].m_activeCount = v35;
        output.m_rows[0].m_high = v36;
        output.m_rows[0].m_gate = v84;
        output.m_rows[1].m_activeCount = v95;
        output.m_rows[1].m_high = v96;
        output.m_rows[1].m_gate = v144;
        output.m_rows[2].m_activeCount = v155;
        output.m_rows[2].m_high = v156;
        output.m_rows[2].m_gate = v204;
        output.m_rows[3].m_activeCount = v215;
        output.m_rows[3].m_high = v216;
        output.m_rows[3].m_gate = v264;
        output.m_rows[4].m_activeCount = v275;
        output.m_rows[4].m_high = v276;
        output.m_rows[4].m_gate = v324;
        output.m_rows[5].m_activeCount = v335;
        output.m_rows[5].m_high = v336;
        output.m_rows[5].m_gate = v384;
        output.m_dimensions[0] = v443[0];
        output.m_dimensions[1] = v443[1];
        output.m_dimensions[2] = v443[2];
        output.m_cellRatios[0] = v521;
        output.m_cellRatios[1] = v543;
        output.m_cellRatios[2] = v565;
        output.m_arpSlots[0].m_present = v587;
        output.m_arpSlots[0].m_value = v588;
        output.m_arpSlots[1].m_present = v610;
        output.m_arpSlots[1].m_value = v611;
        output.m_arpSlots[2].m_present = v633;
        output.m_arpSlots[2].m_value = v634;
        output.m_arpSlots[3].m_present = v656;
        output.m_arpSlots[3].m_value = v657;
        output.m_arpSlots[4].m_present = v679;
        output.m_arpSlots[4].m_value = v680;
        output.m_arpSlots[5].m_present = v702;
        output.m_arpSlots[5].m_value = v703;
        output.m_arpSlots[6].m_present = v725;
        output.m_arpSlots[6].m_value = v726;
        output.m_arpSlots[7].m_present = v748;
        output.m_arpSlots[7].m_value = v749;
        output.m_arpSlots[8].m_present = v771;
        output.m_arpSlots[8].m_value = v772;
        output.m_reachable[0][0] = v773;
        output.m_reachable[0][1] = v809;
        output.m_reachable[0][2] = v845;
        output.m_reachable[0][3] = v881;
        output.m_reachable[0][4] = v917;
        output.m_reachable[0][5] = v953;
        output.m_reachable[1][0] = v989;
        output.m_reachable[1][1] = v1025;
        output.m_reachable[1][2] = v1061;
        output.m_reachable[1][3] = v1097;
        output.m_reachable[1][4] = v1133;
        output.m_reachable[1][5] = v1169;
        output.m_reachable[2][0] = v1205;
        output.m_reachable[2][1] = v1241;
        output.m_reachable[2][2] = v1277;
        output.m_reachable[2][3] = v1313;
        output.m_reachable[2][4] = v1349;
        output.m_reachable[2][5] = v1385;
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
