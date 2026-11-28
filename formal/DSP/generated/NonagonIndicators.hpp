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
        bool v658;
        size_t v659;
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
            size_t v582;
            std::int64_t v583;
            if (v579)
            {
                const std::int64_t v580 = static_cast<std::int64_t>(v578);
                const std::int64_t v581 = CodegenInteger::FloorMod(v568, v580);
                v582 = v578;
                v583 = v581;
            }
            else
            {
                v582 = v578;
                v583 = v568;
            }

            const std::int64_t v584 = static_cast<std::int64_t>(input.m_arp.m_settings[0].m_rhythm.m_size);
            const std::int64_t v585 = CodegenInteger::FloorMod(v583, v584);
            const size_t v586 = static_cast<size_t>(v585);
            [[maybe_unused]] unsigned char loop_v589;
            loop_v589 = static_cast<unsigned char>(0ULL);
            for (std::size_t v590 = 0; v590 < 8; ++v590)
            {
                const bool v591 = (v590 <= v586);
                bool v592;
                if (v591)
                {
                    v592 = true;
                }
                else
                {
                    v592 = false;
                }

                bool v593;
                if (v592)
                {
                    v593 = ((((input.m_arp.m_settings[0].m_rhythm.m_gate) >> v590) & 1u) != 0);
                }
                else
                {
                    v593 = false;
                }

                const bool v594 = (v593 == true);
                unsigned char v598;
                if (v594)
                {
                    const size_t v595 = static_cast<size_t>(loop_v589);
                    const size_t v596 = (static_cast<size_t>(v595) + static_cast<size_t>(1));
                    const unsigned char v597 = static_cast<unsigned char>((static_cast<unsigned long long>(v596)) & 127ULL);
                    v598 = v597;
                }
                else
                {
                    v598 = loop_v589;
                }

                loop_v589 = v598;
            }

            const bool v602 = (((((input.m_arp.m_settings[0].m_rhythm.m_gate) >> v586) & 1u) != 0) == true);
            size_t v655;
            if (v602)
            {
                v655 = v586;
            }
            else
            {
                const size_t v603 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[0].m_rhythm.m_size));
                const bool v604 = (v582 == 0);
                bool v605;
                if (v604)
                {
                    v605 = true;
                }
                else
                {
                    v605 = false;
                }

                const bool v606 = (v605 == true);
                size_t v609;
                if (v606)
                {
                    v609 = input.m_arp.m_settings[0].m_rhythm.m_size;
                }
                else
                {
                    const bool v607 = (v603 <= v582);
                    size_t v608;
                    if (v607)
                    {
                        v608 = v603;
                    }
                    else
                    {
                        v608 = v582;
                    }

                    v609 = v608;
                }

                struct loop_v610_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v610_Type loop_v610;
                loop_v610.m_rhythmSlot = v586;
                loop_v610.m_motivePosition = static_cast<std::int64_t>(0LL);
                loop_v610.m_noteIndex = static_cast<std::int64_t>(0LL);
                for (std::size_t v611 = 0; v611 < 15; ++v611)
                {
                    const size_t v612 = (static_cast<size_t>(15) - static_cast<size_t>(v611));
                    const bool v613 = (v612 < v609);
                    size_t v652;
                    std::int64_t v653;
                    std::int64_t v654;
                    if (v613)
                    {
                        const std::int64_t v614 = static_cast<std::int64_t>(input.m_arp.m_settings[0].m_rhythm.m_size);
                        const std::int64_t v615 = static_cast<std::int64_t>(v612);
                        const std::int64_t v616 = (static_cast<std::int64_t>(v583) - static_cast<std::int64_t>(v615));
                        const bool v617 = (0 < v582);
                        std::int64_t v622;
                        if (v617)
                        {
                            const bool v618 = (v616 < static_cast<std::int64_t>(0LL));
                            std::int64_t v621;
                            if (v618)
                            {
                                const std::int64_t v619 = static_cast<std::int64_t>(v582);
                                const std::int64_t v620 = (static_cast<std::int64_t>(v616) + static_cast<std::int64_t>(v619));
                                v621 = v620;
                            }
                            else
                            {
                                v621 = v616;
                            }

                            v622 = v621;
                        }
                        else
                        {
                            v622 = v616;
                        }

                        const std::int64_t v623 = CodegenInteger::FloorMod(v622, v614);
                        const size_t v624 = static_cast<size_t>(v623);
                        const std::int64_t v625 = static_cast<std::int64_t>(input.m_arp.m_settings[0].m_rhythm.m_size);
                        const std::int64_t v626 = static_cast<std::int64_t>(v612);
                        const std::int64_t v627 = (static_cast<std::int64_t>(v583) - static_cast<std::int64_t>(v626));
                        const bool v628 = (0 < v582);
                        std::int64_t v633;
                        if (v628)
                        {
                            const bool v629 = (v627 < static_cast<std::int64_t>(0LL));
                            std::int64_t v632;
                            if (v629)
                            {
                                const std::int64_t v630 = static_cast<std::int64_t>(v582);
                                const std::int64_t v631 = (static_cast<std::int64_t>(v627) + static_cast<std::int64_t>(v630));
                                v632 = v631;
                            }
                            else
                            {
                                v632 = v627;
                            }

                            v633 = v632;
                        }
                        else
                        {
                            v633 = v627;
                        }

                        const std::int64_t v634 = CodegenInteger::FloorDiv(v633, v625);
                        [[maybe_unused]] unsigned char loop_v635;
                        loop_v635 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v636 = 0; v636 < 8; ++v636)
                        {
                            const bool v637 = (v636 <= v624);
                            bool v638;
                            if (v637)
                            {
                                v638 = true;
                            }
                            else
                            {
                                v638 = false;
                            }

                            bool v639;
                            if (v638)
                            {
                                v639 = ((((input.m_arp.m_settings[0].m_rhythm.m_gate) >> v636) & 1u) != 0);
                            }
                            else
                            {
                                v639 = false;
                            }

                            const bool v640 = (v639 == true);
                            unsigned char v644;
                            if (v640)
                            {
                                const size_t v641 = static_cast<size_t>(loop_v635);
                                const size_t v642 = (static_cast<size_t>(v641) + static_cast<size_t>(1));
                                const unsigned char v643 = static_cast<unsigned char>((static_cast<unsigned long long>(v642)) & 127ULL);
                                v644 = v643;
                            }
                            else
                            {
                                v644 = loop_v635;
                            }

                            loop_v635 = v644;
                        }

                        const size_t v645 = static_cast<size_t>(loop_v635);
                        const std::int64_t v646 = static_cast<std::int64_t>(v645);
                        const std::int64_t v647 = (static_cast<std::int64_t>(v646) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v648 = (((((input.m_arp.m_settings[0].m_rhythm.m_gate) >> v624) & 1u) != 0) == true);
                        size_t v649;
                        std::int64_t v650;
                        std::int64_t v651;
                        if (v648)
                        {
                            v649 = v624;
                            v650 = v634;
                            v651 = v647;
                        }
                        else
                        {
                            v649 = loop_v610.m_rhythmSlot;
                            v650 = loop_v610.m_motivePosition;
                            v651 = loop_v610.m_noteIndex;
                        }

                        v652 = v649;
                        v653 = v650;
                        v654 = v651;
                    }
                    else
                    {
                        v652 = loop_v610.m_rhythmSlot;
                        v653 = loop_v610.m_motivePosition;
                        v654 = loop_v610.m_noteIndex;
                    }

                    loop_v610.m_rhythmSlot = v652;
                    loop_v610.m_motivePosition = v653;
                    loop_v610.m_noteIndex = v654;
                }

                v655 = loop_v610.m_rhythmSlot;
            }

            v658 = true;
            v659 = v655;
        }
        else
        {
            v658 = false;
            v659 = size_t{};
        }

        const size_t v660 = (static_cast<size_t>(1) / static_cast<size_t>(3));
        bool v752;
        size_t v753;
        if (input.m_arp.m_clock[v660].m_present)
        {
            const std::int64_t v661 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v660].m_value]);
            const std::int64_t v662 = CodegenInteger::FloorDiv(input.m_tick, v661);
            const size_t v663 = (static_cast<size_t>(1) / static_cast<size_t>(3));
            bool v664;
            size_t v665;
            if (input.m_arp.m_reset[v663].m_present)
            {
                v664 = true;
                v665 = input.m_time.m_period[input.m_arp.m_reset[v663].m_value];
            }
            else
            {
                v664 = false;
                v665 = size_t{};
            }

            size_t v672;
            if (v664)
            {
                const size_t v666 = (static_cast<size_t>(v665) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v660].m_value]));
                const bool v667 = (v666 == 0);
                bool v668;
                if (v667)
                {
                    v668 = true;
                }
                else
                {
                    v668 = false;
                }

                const bool v669 = (v668 == true);
                size_t v671;
                if (v669)
                {
                    const size_t v670 = (static_cast<size_t>(v665) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v660].m_value]));
                    v671 = v670;
                }
                else
                {
                    v671 = 0;
                }

                v672 = v671;
            }
            else
            {
                v672 = 0;
            }

            const bool v673 = (0 < v672);
            size_t v676;
            std::int64_t v677;
            if (v673)
            {
                const std::int64_t v674 = static_cast<std::int64_t>(v672);
                const std::int64_t v675 = CodegenInteger::FloorMod(v662, v674);
                v676 = v672;
                v677 = v675;
            }
            else
            {
                v676 = v672;
                v677 = v662;
            }

            const std::int64_t v678 = static_cast<std::int64_t>(input.m_arp.m_settings[1].m_rhythm.m_size);
            const std::int64_t v679 = CodegenInteger::FloorMod(v677, v678);
            const size_t v680 = static_cast<size_t>(v679);
            [[maybe_unused]] unsigned char loop_v683;
            loop_v683 = static_cast<unsigned char>(0ULL);
            for (std::size_t v684 = 0; v684 < 8; ++v684)
            {
                const bool v685 = (v684 <= v680);
                bool v686;
                if (v685)
                {
                    v686 = true;
                }
                else
                {
                    v686 = false;
                }

                bool v687;
                if (v686)
                {
                    v687 = ((((input.m_arp.m_settings[1].m_rhythm.m_gate) >> v684) & 1u) != 0);
                }
                else
                {
                    v687 = false;
                }

                const bool v688 = (v687 == true);
                unsigned char v692;
                if (v688)
                {
                    const size_t v689 = static_cast<size_t>(loop_v683);
                    const size_t v690 = (static_cast<size_t>(v689) + static_cast<size_t>(1));
                    const unsigned char v691 = static_cast<unsigned char>((static_cast<unsigned long long>(v690)) & 127ULL);
                    v692 = v691;
                }
                else
                {
                    v692 = loop_v683;
                }

                loop_v683 = v692;
            }

            const bool v696 = (((((input.m_arp.m_settings[1].m_rhythm.m_gate) >> v680) & 1u) != 0) == true);
            size_t v749;
            if (v696)
            {
                v749 = v680;
            }
            else
            {
                const size_t v697 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[1].m_rhythm.m_size));
                const bool v698 = (v676 == 0);
                bool v699;
                if (v698)
                {
                    v699 = true;
                }
                else
                {
                    v699 = false;
                }

                const bool v700 = (v699 == true);
                size_t v703;
                if (v700)
                {
                    v703 = input.m_arp.m_settings[1].m_rhythm.m_size;
                }
                else
                {
                    const bool v701 = (v697 <= v676);
                    size_t v702;
                    if (v701)
                    {
                        v702 = v697;
                    }
                    else
                    {
                        v702 = v676;
                    }

                    v703 = v702;
                }

                struct loop_v704_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v704_Type loop_v704;
                loop_v704.m_rhythmSlot = v680;
                loop_v704.m_motivePosition = static_cast<std::int64_t>(0LL);
                loop_v704.m_noteIndex = static_cast<std::int64_t>(0LL);
                for (std::size_t v705 = 0; v705 < 15; ++v705)
                {
                    const size_t v706 = (static_cast<size_t>(15) - static_cast<size_t>(v705));
                    const bool v707 = (v706 < v703);
                    size_t v746;
                    std::int64_t v747;
                    std::int64_t v748;
                    if (v707)
                    {
                        const std::int64_t v708 = static_cast<std::int64_t>(input.m_arp.m_settings[1].m_rhythm.m_size);
                        const std::int64_t v709 = static_cast<std::int64_t>(v706);
                        const std::int64_t v710 = (static_cast<std::int64_t>(v677) - static_cast<std::int64_t>(v709));
                        const bool v711 = (0 < v676);
                        std::int64_t v716;
                        if (v711)
                        {
                            const bool v712 = (v710 < static_cast<std::int64_t>(0LL));
                            std::int64_t v715;
                            if (v712)
                            {
                                const std::int64_t v713 = static_cast<std::int64_t>(v676);
                                const std::int64_t v714 = (static_cast<std::int64_t>(v710) + static_cast<std::int64_t>(v713));
                                v715 = v714;
                            }
                            else
                            {
                                v715 = v710;
                            }

                            v716 = v715;
                        }
                        else
                        {
                            v716 = v710;
                        }

                        const std::int64_t v717 = CodegenInteger::FloorMod(v716, v708);
                        const size_t v718 = static_cast<size_t>(v717);
                        const std::int64_t v719 = static_cast<std::int64_t>(input.m_arp.m_settings[1].m_rhythm.m_size);
                        const std::int64_t v720 = static_cast<std::int64_t>(v706);
                        const std::int64_t v721 = (static_cast<std::int64_t>(v677) - static_cast<std::int64_t>(v720));
                        const bool v722 = (0 < v676);
                        std::int64_t v727;
                        if (v722)
                        {
                            const bool v723 = (v721 < static_cast<std::int64_t>(0LL));
                            std::int64_t v726;
                            if (v723)
                            {
                                const std::int64_t v724 = static_cast<std::int64_t>(v676);
                                const std::int64_t v725 = (static_cast<std::int64_t>(v721) + static_cast<std::int64_t>(v724));
                                v726 = v725;
                            }
                            else
                            {
                                v726 = v721;
                            }

                            v727 = v726;
                        }
                        else
                        {
                            v727 = v721;
                        }

                        const std::int64_t v728 = CodegenInteger::FloorDiv(v727, v719);
                        [[maybe_unused]] unsigned char loop_v729;
                        loop_v729 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v730 = 0; v730 < 8; ++v730)
                        {
                            const bool v731 = (v730 <= v718);
                            bool v732;
                            if (v731)
                            {
                                v732 = true;
                            }
                            else
                            {
                                v732 = false;
                            }

                            bool v733;
                            if (v732)
                            {
                                v733 = ((((input.m_arp.m_settings[1].m_rhythm.m_gate) >> v730) & 1u) != 0);
                            }
                            else
                            {
                                v733 = false;
                            }

                            const bool v734 = (v733 == true);
                            unsigned char v738;
                            if (v734)
                            {
                                const size_t v735 = static_cast<size_t>(loop_v729);
                                const size_t v736 = (static_cast<size_t>(v735) + static_cast<size_t>(1));
                                const unsigned char v737 = static_cast<unsigned char>((static_cast<unsigned long long>(v736)) & 127ULL);
                                v738 = v737;
                            }
                            else
                            {
                                v738 = loop_v729;
                            }

                            loop_v729 = v738;
                        }

                        const size_t v739 = static_cast<size_t>(loop_v729);
                        const std::int64_t v740 = static_cast<std::int64_t>(v739);
                        const std::int64_t v741 = (static_cast<std::int64_t>(v740) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v742 = (((((input.m_arp.m_settings[1].m_rhythm.m_gate) >> v718) & 1u) != 0) == true);
                        size_t v743;
                        std::int64_t v744;
                        std::int64_t v745;
                        if (v742)
                        {
                            v743 = v718;
                            v744 = v728;
                            v745 = v741;
                        }
                        else
                        {
                            v743 = loop_v704.m_rhythmSlot;
                            v744 = loop_v704.m_motivePosition;
                            v745 = loop_v704.m_noteIndex;
                        }

                        v746 = v743;
                        v747 = v744;
                        v748 = v745;
                    }
                    else
                    {
                        v746 = loop_v704.m_rhythmSlot;
                        v747 = loop_v704.m_motivePosition;
                        v748 = loop_v704.m_noteIndex;
                    }

                    loop_v704.m_rhythmSlot = v746;
                    loop_v704.m_motivePosition = v747;
                    loop_v704.m_noteIndex = v748;
                }

                v749 = loop_v704.m_rhythmSlot;
            }

            v752 = true;
            v753 = v749;
        }
        else
        {
            v752 = false;
            v753 = size_t{};
        }

        const size_t v754 = (static_cast<size_t>(2) / static_cast<size_t>(3));
        bool v846;
        size_t v847;
        if (input.m_arp.m_clock[v754].m_present)
        {
            const std::int64_t v755 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v754].m_value]);
            const std::int64_t v756 = CodegenInteger::FloorDiv(input.m_tick, v755);
            const size_t v757 = (static_cast<size_t>(2) / static_cast<size_t>(3));
            bool v758;
            size_t v759;
            if (input.m_arp.m_reset[v757].m_present)
            {
                v758 = true;
                v759 = input.m_time.m_period[input.m_arp.m_reset[v757].m_value];
            }
            else
            {
                v758 = false;
                v759 = size_t{};
            }

            size_t v766;
            if (v758)
            {
                const size_t v760 = (static_cast<size_t>(v759) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v754].m_value]));
                const bool v761 = (v760 == 0);
                bool v762;
                if (v761)
                {
                    v762 = true;
                }
                else
                {
                    v762 = false;
                }

                const bool v763 = (v762 == true);
                size_t v765;
                if (v763)
                {
                    const size_t v764 = (static_cast<size_t>(v759) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v754].m_value]));
                    v765 = v764;
                }
                else
                {
                    v765 = 0;
                }

                v766 = v765;
            }
            else
            {
                v766 = 0;
            }

            const bool v767 = (0 < v766);
            size_t v770;
            std::int64_t v771;
            if (v767)
            {
                const std::int64_t v768 = static_cast<std::int64_t>(v766);
                const std::int64_t v769 = CodegenInteger::FloorMod(v756, v768);
                v770 = v766;
                v771 = v769;
            }
            else
            {
                v770 = v766;
                v771 = v756;
            }

            const std::int64_t v772 = static_cast<std::int64_t>(input.m_arp.m_settings[2].m_rhythm.m_size);
            const std::int64_t v773 = CodegenInteger::FloorMod(v771, v772);
            const size_t v774 = static_cast<size_t>(v773);
            [[maybe_unused]] unsigned char loop_v777;
            loop_v777 = static_cast<unsigned char>(0ULL);
            for (std::size_t v778 = 0; v778 < 8; ++v778)
            {
                const bool v779 = (v778 <= v774);
                bool v780;
                if (v779)
                {
                    v780 = true;
                }
                else
                {
                    v780 = false;
                }

                bool v781;
                if (v780)
                {
                    v781 = ((((input.m_arp.m_settings[2].m_rhythm.m_gate) >> v778) & 1u) != 0);
                }
                else
                {
                    v781 = false;
                }

                const bool v782 = (v781 == true);
                unsigned char v786;
                if (v782)
                {
                    const size_t v783 = static_cast<size_t>(loop_v777);
                    const size_t v784 = (static_cast<size_t>(v783) + static_cast<size_t>(1));
                    const unsigned char v785 = static_cast<unsigned char>((static_cast<unsigned long long>(v784)) & 127ULL);
                    v786 = v785;
                }
                else
                {
                    v786 = loop_v777;
                }

                loop_v777 = v786;
            }

            const bool v790 = (((((input.m_arp.m_settings[2].m_rhythm.m_gate) >> v774) & 1u) != 0) == true);
            size_t v843;
            if (v790)
            {
                v843 = v774;
            }
            else
            {
                const size_t v791 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[2].m_rhythm.m_size));
                const bool v792 = (v770 == 0);
                bool v793;
                if (v792)
                {
                    v793 = true;
                }
                else
                {
                    v793 = false;
                }

                const bool v794 = (v793 == true);
                size_t v797;
                if (v794)
                {
                    v797 = input.m_arp.m_settings[2].m_rhythm.m_size;
                }
                else
                {
                    const bool v795 = (v791 <= v770);
                    size_t v796;
                    if (v795)
                    {
                        v796 = v791;
                    }
                    else
                    {
                        v796 = v770;
                    }

                    v797 = v796;
                }

                struct loop_v798_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v798_Type loop_v798;
                loop_v798.m_rhythmSlot = v774;
                loop_v798.m_motivePosition = static_cast<std::int64_t>(0LL);
                loop_v798.m_noteIndex = static_cast<std::int64_t>(0LL);
                for (std::size_t v799 = 0; v799 < 15; ++v799)
                {
                    const size_t v800 = (static_cast<size_t>(15) - static_cast<size_t>(v799));
                    const bool v801 = (v800 < v797);
                    size_t v840;
                    std::int64_t v841;
                    std::int64_t v842;
                    if (v801)
                    {
                        const std::int64_t v802 = static_cast<std::int64_t>(input.m_arp.m_settings[2].m_rhythm.m_size);
                        const std::int64_t v803 = static_cast<std::int64_t>(v800);
                        const std::int64_t v804 = (static_cast<std::int64_t>(v771) - static_cast<std::int64_t>(v803));
                        const bool v805 = (0 < v770);
                        std::int64_t v810;
                        if (v805)
                        {
                            const bool v806 = (v804 < static_cast<std::int64_t>(0LL));
                            std::int64_t v809;
                            if (v806)
                            {
                                const std::int64_t v807 = static_cast<std::int64_t>(v770);
                                const std::int64_t v808 = (static_cast<std::int64_t>(v804) + static_cast<std::int64_t>(v807));
                                v809 = v808;
                            }
                            else
                            {
                                v809 = v804;
                            }

                            v810 = v809;
                        }
                        else
                        {
                            v810 = v804;
                        }

                        const std::int64_t v811 = CodegenInteger::FloorMod(v810, v802);
                        const size_t v812 = static_cast<size_t>(v811);
                        const std::int64_t v813 = static_cast<std::int64_t>(input.m_arp.m_settings[2].m_rhythm.m_size);
                        const std::int64_t v814 = static_cast<std::int64_t>(v800);
                        const std::int64_t v815 = (static_cast<std::int64_t>(v771) - static_cast<std::int64_t>(v814));
                        const bool v816 = (0 < v770);
                        std::int64_t v821;
                        if (v816)
                        {
                            const bool v817 = (v815 < static_cast<std::int64_t>(0LL));
                            std::int64_t v820;
                            if (v817)
                            {
                                const std::int64_t v818 = static_cast<std::int64_t>(v770);
                                const std::int64_t v819 = (static_cast<std::int64_t>(v815) + static_cast<std::int64_t>(v818));
                                v820 = v819;
                            }
                            else
                            {
                                v820 = v815;
                            }

                            v821 = v820;
                        }
                        else
                        {
                            v821 = v815;
                        }

                        const std::int64_t v822 = CodegenInteger::FloorDiv(v821, v813);
                        [[maybe_unused]] unsigned char loop_v823;
                        loop_v823 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v824 = 0; v824 < 8; ++v824)
                        {
                            const bool v825 = (v824 <= v812);
                            bool v826;
                            if (v825)
                            {
                                v826 = true;
                            }
                            else
                            {
                                v826 = false;
                            }

                            bool v827;
                            if (v826)
                            {
                                v827 = ((((input.m_arp.m_settings[2].m_rhythm.m_gate) >> v824) & 1u) != 0);
                            }
                            else
                            {
                                v827 = false;
                            }

                            const bool v828 = (v827 == true);
                            unsigned char v832;
                            if (v828)
                            {
                                const size_t v829 = static_cast<size_t>(loop_v823);
                                const size_t v830 = (static_cast<size_t>(v829) + static_cast<size_t>(1));
                                const unsigned char v831 = static_cast<unsigned char>((static_cast<unsigned long long>(v830)) & 127ULL);
                                v832 = v831;
                            }
                            else
                            {
                                v832 = loop_v823;
                            }

                            loop_v823 = v832;
                        }

                        const size_t v833 = static_cast<size_t>(loop_v823);
                        const std::int64_t v834 = static_cast<std::int64_t>(v833);
                        const std::int64_t v835 = (static_cast<std::int64_t>(v834) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v836 = (((((input.m_arp.m_settings[2].m_rhythm.m_gate) >> v812) & 1u) != 0) == true);
                        size_t v837;
                        std::int64_t v838;
                        std::int64_t v839;
                        if (v836)
                        {
                            v837 = v812;
                            v838 = v822;
                            v839 = v835;
                        }
                        else
                        {
                            v837 = loop_v798.m_rhythmSlot;
                            v838 = loop_v798.m_motivePosition;
                            v839 = loop_v798.m_noteIndex;
                        }

                        v840 = v837;
                        v841 = v838;
                        v842 = v839;
                    }
                    else
                    {
                        v840 = loop_v798.m_rhythmSlot;
                        v841 = loop_v798.m_motivePosition;
                        v842 = loop_v798.m_noteIndex;
                    }

                    loop_v798.m_rhythmSlot = v840;
                    loop_v798.m_motivePosition = v841;
                    loop_v798.m_noteIndex = v842;
                }

                v843 = loop_v798.m_rhythmSlot;
            }

            v846 = true;
            v847 = v843;
        }
        else
        {
            v846 = false;
            v847 = size_t{};
        }

        const size_t v848 = (static_cast<size_t>(3) / static_cast<size_t>(3));
        bool v940;
        size_t v941;
        if (input.m_arp.m_clock[v848].m_present)
        {
            const std::int64_t v849 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v848].m_value]);
            const std::int64_t v850 = CodegenInteger::FloorDiv(input.m_tick, v849);
            const size_t v851 = (static_cast<size_t>(3) / static_cast<size_t>(3));
            bool v852;
            size_t v853;
            if (input.m_arp.m_reset[v851].m_present)
            {
                v852 = true;
                v853 = input.m_time.m_period[input.m_arp.m_reset[v851].m_value];
            }
            else
            {
                v852 = false;
                v853 = size_t{};
            }

            size_t v860;
            if (v852)
            {
                const size_t v854 = (static_cast<size_t>(v853) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v848].m_value]));
                const bool v855 = (v854 == 0);
                bool v856;
                if (v855)
                {
                    v856 = true;
                }
                else
                {
                    v856 = false;
                }

                const bool v857 = (v856 == true);
                size_t v859;
                if (v857)
                {
                    const size_t v858 = (static_cast<size_t>(v853) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v848].m_value]));
                    v859 = v858;
                }
                else
                {
                    v859 = 0;
                }

                v860 = v859;
            }
            else
            {
                v860 = 0;
            }

            const bool v861 = (0 < v860);
            size_t v864;
            std::int64_t v865;
            if (v861)
            {
                const std::int64_t v862 = static_cast<std::int64_t>(v860);
                const std::int64_t v863 = CodegenInteger::FloorMod(v850, v862);
                v864 = v860;
                v865 = v863;
            }
            else
            {
                v864 = v860;
                v865 = v850;
            }

            const std::int64_t v866 = static_cast<std::int64_t>(input.m_arp.m_settings[3].m_rhythm.m_size);
            const std::int64_t v867 = CodegenInteger::FloorMod(v865, v866);
            const size_t v868 = static_cast<size_t>(v867);
            [[maybe_unused]] unsigned char loop_v871;
            loop_v871 = static_cast<unsigned char>(0ULL);
            for (std::size_t v872 = 0; v872 < 8; ++v872)
            {
                const bool v873 = (v872 <= v868);
                bool v874;
                if (v873)
                {
                    v874 = true;
                }
                else
                {
                    v874 = false;
                }

                bool v875;
                if (v874)
                {
                    v875 = ((((input.m_arp.m_settings[3].m_rhythm.m_gate) >> v872) & 1u) != 0);
                }
                else
                {
                    v875 = false;
                }

                const bool v876 = (v875 == true);
                unsigned char v880;
                if (v876)
                {
                    const size_t v877 = static_cast<size_t>(loop_v871);
                    const size_t v878 = (static_cast<size_t>(v877) + static_cast<size_t>(1));
                    const unsigned char v879 = static_cast<unsigned char>((static_cast<unsigned long long>(v878)) & 127ULL);
                    v880 = v879;
                }
                else
                {
                    v880 = loop_v871;
                }

                loop_v871 = v880;
            }

            const bool v884 = (((((input.m_arp.m_settings[3].m_rhythm.m_gate) >> v868) & 1u) != 0) == true);
            size_t v937;
            if (v884)
            {
                v937 = v868;
            }
            else
            {
                const size_t v885 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[3].m_rhythm.m_size));
                const bool v886 = (v864 == 0);
                bool v887;
                if (v886)
                {
                    v887 = true;
                }
                else
                {
                    v887 = false;
                }

                const bool v888 = (v887 == true);
                size_t v891;
                if (v888)
                {
                    v891 = input.m_arp.m_settings[3].m_rhythm.m_size;
                }
                else
                {
                    const bool v889 = (v885 <= v864);
                    size_t v890;
                    if (v889)
                    {
                        v890 = v885;
                    }
                    else
                    {
                        v890 = v864;
                    }

                    v891 = v890;
                }

                struct loop_v892_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v892_Type loop_v892;
                loop_v892.m_rhythmSlot = v868;
                loop_v892.m_motivePosition = static_cast<std::int64_t>(0LL);
                loop_v892.m_noteIndex = static_cast<std::int64_t>(0LL);
                for (std::size_t v893 = 0; v893 < 15; ++v893)
                {
                    const size_t v894 = (static_cast<size_t>(15) - static_cast<size_t>(v893));
                    const bool v895 = (v894 < v891);
                    size_t v934;
                    std::int64_t v935;
                    std::int64_t v936;
                    if (v895)
                    {
                        const std::int64_t v896 = static_cast<std::int64_t>(input.m_arp.m_settings[3].m_rhythm.m_size);
                        const std::int64_t v897 = static_cast<std::int64_t>(v894);
                        const std::int64_t v898 = (static_cast<std::int64_t>(v865) - static_cast<std::int64_t>(v897));
                        const bool v899 = (0 < v864);
                        std::int64_t v904;
                        if (v899)
                        {
                            const bool v900 = (v898 < static_cast<std::int64_t>(0LL));
                            std::int64_t v903;
                            if (v900)
                            {
                                const std::int64_t v901 = static_cast<std::int64_t>(v864);
                                const std::int64_t v902 = (static_cast<std::int64_t>(v898) + static_cast<std::int64_t>(v901));
                                v903 = v902;
                            }
                            else
                            {
                                v903 = v898;
                            }

                            v904 = v903;
                        }
                        else
                        {
                            v904 = v898;
                        }

                        const std::int64_t v905 = CodegenInteger::FloorMod(v904, v896);
                        const size_t v906 = static_cast<size_t>(v905);
                        const std::int64_t v907 = static_cast<std::int64_t>(input.m_arp.m_settings[3].m_rhythm.m_size);
                        const std::int64_t v908 = static_cast<std::int64_t>(v894);
                        const std::int64_t v909 = (static_cast<std::int64_t>(v865) - static_cast<std::int64_t>(v908));
                        const bool v910 = (0 < v864);
                        std::int64_t v915;
                        if (v910)
                        {
                            const bool v911 = (v909 < static_cast<std::int64_t>(0LL));
                            std::int64_t v914;
                            if (v911)
                            {
                                const std::int64_t v912 = static_cast<std::int64_t>(v864);
                                const std::int64_t v913 = (static_cast<std::int64_t>(v909) + static_cast<std::int64_t>(v912));
                                v914 = v913;
                            }
                            else
                            {
                                v914 = v909;
                            }

                            v915 = v914;
                        }
                        else
                        {
                            v915 = v909;
                        }

                        const std::int64_t v916 = CodegenInteger::FloorDiv(v915, v907);
                        [[maybe_unused]] unsigned char loop_v917;
                        loop_v917 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v918 = 0; v918 < 8; ++v918)
                        {
                            const bool v919 = (v918 <= v906);
                            bool v920;
                            if (v919)
                            {
                                v920 = true;
                            }
                            else
                            {
                                v920 = false;
                            }

                            bool v921;
                            if (v920)
                            {
                                v921 = ((((input.m_arp.m_settings[3].m_rhythm.m_gate) >> v918) & 1u) != 0);
                            }
                            else
                            {
                                v921 = false;
                            }

                            const bool v922 = (v921 == true);
                            unsigned char v926;
                            if (v922)
                            {
                                const size_t v923 = static_cast<size_t>(loop_v917);
                                const size_t v924 = (static_cast<size_t>(v923) + static_cast<size_t>(1));
                                const unsigned char v925 = static_cast<unsigned char>((static_cast<unsigned long long>(v924)) & 127ULL);
                                v926 = v925;
                            }
                            else
                            {
                                v926 = loop_v917;
                            }

                            loop_v917 = v926;
                        }

                        const size_t v927 = static_cast<size_t>(loop_v917);
                        const std::int64_t v928 = static_cast<std::int64_t>(v927);
                        const std::int64_t v929 = (static_cast<std::int64_t>(v928) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v930 = (((((input.m_arp.m_settings[3].m_rhythm.m_gate) >> v906) & 1u) != 0) == true);
                        size_t v931;
                        std::int64_t v932;
                        std::int64_t v933;
                        if (v930)
                        {
                            v931 = v906;
                            v932 = v916;
                            v933 = v929;
                        }
                        else
                        {
                            v931 = loop_v892.m_rhythmSlot;
                            v932 = loop_v892.m_motivePosition;
                            v933 = loop_v892.m_noteIndex;
                        }

                        v934 = v931;
                        v935 = v932;
                        v936 = v933;
                    }
                    else
                    {
                        v934 = loop_v892.m_rhythmSlot;
                        v935 = loop_v892.m_motivePosition;
                        v936 = loop_v892.m_noteIndex;
                    }

                    loop_v892.m_rhythmSlot = v934;
                    loop_v892.m_motivePosition = v935;
                    loop_v892.m_noteIndex = v936;
                }

                v937 = loop_v892.m_rhythmSlot;
            }

            v940 = true;
            v941 = v937;
        }
        else
        {
            v940 = false;
            v941 = size_t{};
        }

        const size_t v942 = (static_cast<size_t>(4) / static_cast<size_t>(3));
        bool v1034;
        size_t v1035;
        if (input.m_arp.m_clock[v942].m_present)
        {
            const std::int64_t v943 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v942].m_value]);
            const std::int64_t v944 = CodegenInteger::FloorDiv(input.m_tick, v943);
            const size_t v945 = (static_cast<size_t>(4) / static_cast<size_t>(3));
            bool v946;
            size_t v947;
            if (input.m_arp.m_reset[v945].m_present)
            {
                v946 = true;
                v947 = input.m_time.m_period[input.m_arp.m_reset[v945].m_value];
            }
            else
            {
                v946 = false;
                v947 = size_t{};
            }

            size_t v954;
            if (v946)
            {
                const size_t v948 = (static_cast<size_t>(v947) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v942].m_value]));
                const bool v949 = (v948 == 0);
                bool v950;
                if (v949)
                {
                    v950 = true;
                }
                else
                {
                    v950 = false;
                }

                const bool v951 = (v950 == true);
                size_t v953;
                if (v951)
                {
                    const size_t v952 = (static_cast<size_t>(v947) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v942].m_value]));
                    v953 = v952;
                }
                else
                {
                    v953 = 0;
                }

                v954 = v953;
            }
            else
            {
                v954 = 0;
            }

            const bool v955 = (0 < v954);
            size_t v958;
            std::int64_t v959;
            if (v955)
            {
                const std::int64_t v956 = static_cast<std::int64_t>(v954);
                const std::int64_t v957 = CodegenInteger::FloorMod(v944, v956);
                v958 = v954;
                v959 = v957;
            }
            else
            {
                v958 = v954;
                v959 = v944;
            }

            const std::int64_t v960 = static_cast<std::int64_t>(input.m_arp.m_settings[4].m_rhythm.m_size);
            const std::int64_t v961 = CodegenInteger::FloorMod(v959, v960);
            const size_t v962 = static_cast<size_t>(v961);
            [[maybe_unused]] unsigned char loop_v965;
            loop_v965 = static_cast<unsigned char>(0ULL);
            for (std::size_t v966 = 0; v966 < 8; ++v966)
            {
                const bool v967 = (v966 <= v962);
                bool v968;
                if (v967)
                {
                    v968 = true;
                }
                else
                {
                    v968 = false;
                }

                bool v969;
                if (v968)
                {
                    v969 = ((((input.m_arp.m_settings[4].m_rhythm.m_gate) >> v966) & 1u) != 0);
                }
                else
                {
                    v969 = false;
                }

                const bool v970 = (v969 == true);
                unsigned char v974;
                if (v970)
                {
                    const size_t v971 = static_cast<size_t>(loop_v965);
                    const size_t v972 = (static_cast<size_t>(v971) + static_cast<size_t>(1));
                    const unsigned char v973 = static_cast<unsigned char>((static_cast<unsigned long long>(v972)) & 127ULL);
                    v974 = v973;
                }
                else
                {
                    v974 = loop_v965;
                }

                loop_v965 = v974;
            }

            const bool v978 = (((((input.m_arp.m_settings[4].m_rhythm.m_gate) >> v962) & 1u) != 0) == true);
            size_t v1031;
            if (v978)
            {
                v1031 = v962;
            }
            else
            {
                const size_t v979 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[4].m_rhythm.m_size));
                const bool v980 = (v958 == 0);
                bool v981;
                if (v980)
                {
                    v981 = true;
                }
                else
                {
                    v981 = false;
                }

                const bool v982 = (v981 == true);
                size_t v985;
                if (v982)
                {
                    v985 = input.m_arp.m_settings[4].m_rhythm.m_size;
                }
                else
                {
                    const bool v983 = (v979 <= v958);
                    size_t v984;
                    if (v983)
                    {
                        v984 = v979;
                    }
                    else
                    {
                        v984 = v958;
                    }

                    v985 = v984;
                }

                struct loop_v986_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v986_Type loop_v986;
                loop_v986.m_rhythmSlot = v962;
                loop_v986.m_motivePosition = static_cast<std::int64_t>(0LL);
                loop_v986.m_noteIndex = static_cast<std::int64_t>(0LL);
                for (std::size_t v987 = 0; v987 < 15; ++v987)
                {
                    const size_t v988 = (static_cast<size_t>(15) - static_cast<size_t>(v987));
                    const bool v989 = (v988 < v985);
                    size_t v1028;
                    std::int64_t v1029;
                    std::int64_t v1030;
                    if (v989)
                    {
                        const std::int64_t v990 = static_cast<std::int64_t>(input.m_arp.m_settings[4].m_rhythm.m_size);
                        const std::int64_t v991 = static_cast<std::int64_t>(v988);
                        const std::int64_t v992 = (static_cast<std::int64_t>(v959) - static_cast<std::int64_t>(v991));
                        const bool v993 = (0 < v958);
                        std::int64_t v998;
                        if (v993)
                        {
                            const bool v994 = (v992 < static_cast<std::int64_t>(0LL));
                            std::int64_t v997;
                            if (v994)
                            {
                                const std::int64_t v995 = static_cast<std::int64_t>(v958);
                                const std::int64_t v996 = (static_cast<std::int64_t>(v992) + static_cast<std::int64_t>(v995));
                                v997 = v996;
                            }
                            else
                            {
                                v997 = v992;
                            }

                            v998 = v997;
                        }
                        else
                        {
                            v998 = v992;
                        }

                        const std::int64_t v999 = CodegenInteger::FloorMod(v998, v990);
                        const size_t v1000 = static_cast<size_t>(v999);
                        const std::int64_t v1001 = static_cast<std::int64_t>(input.m_arp.m_settings[4].m_rhythm.m_size);
                        const std::int64_t v1002 = static_cast<std::int64_t>(v988);
                        const std::int64_t v1003 = (static_cast<std::int64_t>(v959) - static_cast<std::int64_t>(v1002));
                        const bool v1004 = (0 < v958);
                        std::int64_t v1009;
                        if (v1004)
                        {
                            const bool v1005 = (v1003 < static_cast<std::int64_t>(0LL));
                            std::int64_t v1008;
                            if (v1005)
                            {
                                const std::int64_t v1006 = static_cast<std::int64_t>(v958);
                                const std::int64_t v1007 = (static_cast<std::int64_t>(v1003) + static_cast<std::int64_t>(v1006));
                                v1008 = v1007;
                            }
                            else
                            {
                                v1008 = v1003;
                            }

                            v1009 = v1008;
                        }
                        else
                        {
                            v1009 = v1003;
                        }

                        const std::int64_t v1010 = CodegenInteger::FloorDiv(v1009, v1001);
                        [[maybe_unused]] unsigned char loop_v1011;
                        loop_v1011 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v1012 = 0; v1012 < 8; ++v1012)
                        {
                            const bool v1013 = (v1012 <= v1000);
                            bool v1014;
                            if (v1013)
                            {
                                v1014 = true;
                            }
                            else
                            {
                                v1014 = false;
                            }

                            bool v1015;
                            if (v1014)
                            {
                                v1015 = ((((input.m_arp.m_settings[4].m_rhythm.m_gate) >> v1012) & 1u) != 0);
                            }
                            else
                            {
                                v1015 = false;
                            }

                            const bool v1016 = (v1015 == true);
                            unsigned char v1020;
                            if (v1016)
                            {
                                const size_t v1017 = static_cast<size_t>(loop_v1011);
                                const size_t v1018 = (static_cast<size_t>(v1017) + static_cast<size_t>(1));
                                const unsigned char v1019 = static_cast<unsigned char>((static_cast<unsigned long long>(v1018)) & 127ULL);
                                v1020 = v1019;
                            }
                            else
                            {
                                v1020 = loop_v1011;
                            }

                            loop_v1011 = v1020;
                        }

                        const size_t v1021 = static_cast<size_t>(loop_v1011);
                        const std::int64_t v1022 = static_cast<std::int64_t>(v1021);
                        const std::int64_t v1023 = (static_cast<std::int64_t>(v1022) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v1024 = (((((input.m_arp.m_settings[4].m_rhythm.m_gate) >> v1000) & 1u) != 0) == true);
                        size_t v1025;
                        std::int64_t v1026;
                        std::int64_t v1027;
                        if (v1024)
                        {
                            v1025 = v1000;
                            v1026 = v1010;
                            v1027 = v1023;
                        }
                        else
                        {
                            v1025 = loop_v986.m_rhythmSlot;
                            v1026 = loop_v986.m_motivePosition;
                            v1027 = loop_v986.m_noteIndex;
                        }

                        v1028 = v1025;
                        v1029 = v1026;
                        v1030 = v1027;
                    }
                    else
                    {
                        v1028 = loop_v986.m_rhythmSlot;
                        v1029 = loop_v986.m_motivePosition;
                        v1030 = loop_v986.m_noteIndex;
                    }

                    loop_v986.m_rhythmSlot = v1028;
                    loop_v986.m_motivePosition = v1029;
                    loop_v986.m_noteIndex = v1030;
                }

                v1031 = loop_v986.m_rhythmSlot;
            }

            v1034 = true;
            v1035 = v1031;
        }
        else
        {
            v1034 = false;
            v1035 = size_t{};
        }

        const size_t v1036 = (static_cast<size_t>(5) / static_cast<size_t>(3));
        bool v1128;
        size_t v1129;
        if (input.m_arp.m_clock[v1036].m_present)
        {
            const std::int64_t v1037 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v1036].m_value]);
            const std::int64_t v1038 = CodegenInteger::FloorDiv(input.m_tick, v1037);
            const size_t v1039 = (static_cast<size_t>(5) / static_cast<size_t>(3));
            bool v1040;
            size_t v1041;
            if (input.m_arp.m_reset[v1039].m_present)
            {
                v1040 = true;
                v1041 = input.m_time.m_period[input.m_arp.m_reset[v1039].m_value];
            }
            else
            {
                v1040 = false;
                v1041 = size_t{};
            }

            size_t v1048;
            if (v1040)
            {
                const size_t v1042 = (static_cast<size_t>(v1041) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v1036].m_value]));
                const bool v1043 = (v1042 == 0);
                bool v1044;
                if (v1043)
                {
                    v1044 = true;
                }
                else
                {
                    v1044 = false;
                }

                const bool v1045 = (v1044 == true);
                size_t v1047;
                if (v1045)
                {
                    const size_t v1046 = (static_cast<size_t>(v1041) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v1036].m_value]));
                    v1047 = v1046;
                }
                else
                {
                    v1047 = 0;
                }

                v1048 = v1047;
            }
            else
            {
                v1048 = 0;
            }

            const bool v1049 = (0 < v1048);
            size_t v1052;
            std::int64_t v1053;
            if (v1049)
            {
                const std::int64_t v1050 = static_cast<std::int64_t>(v1048);
                const std::int64_t v1051 = CodegenInteger::FloorMod(v1038, v1050);
                v1052 = v1048;
                v1053 = v1051;
            }
            else
            {
                v1052 = v1048;
                v1053 = v1038;
            }

            const std::int64_t v1054 = static_cast<std::int64_t>(input.m_arp.m_settings[5].m_rhythm.m_size);
            const std::int64_t v1055 = CodegenInteger::FloorMod(v1053, v1054);
            const size_t v1056 = static_cast<size_t>(v1055);
            [[maybe_unused]] unsigned char loop_v1059;
            loop_v1059 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1060 = 0; v1060 < 8; ++v1060)
            {
                const bool v1061 = (v1060 <= v1056);
                bool v1062;
                if (v1061)
                {
                    v1062 = true;
                }
                else
                {
                    v1062 = false;
                }

                bool v1063;
                if (v1062)
                {
                    v1063 = ((((input.m_arp.m_settings[5].m_rhythm.m_gate) >> v1060) & 1u) != 0);
                }
                else
                {
                    v1063 = false;
                }

                const bool v1064 = (v1063 == true);
                unsigned char v1068;
                if (v1064)
                {
                    const size_t v1065 = static_cast<size_t>(loop_v1059);
                    const size_t v1066 = (static_cast<size_t>(v1065) + static_cast<size_t>(1));
                    const unsigned char v1067 = static_cast<unsigned char>((static_cast<unsigned long long>(v1066)) & 127ULL);
                    v1068 = v1067;
                }
                else
                {
                    v1068 = loop_v1059;
                }

                loop_v1059 = v1068;
            }

            const bool v1072 = (((((input.m_arp.m_settings[5].m_rhythm.m_gate) >> v1056) & 1u) != 0) == true);
            size_t v1125;
            if (v1072)
            {
                v1125 = v1056;
            }
            else
            {
                const size_t v1073 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[5].m_rhythm.m_size));
                const bool v1074 = (v1052 == 0);
                bool v1075;
                if (v1074)
                {
                    v1075 = true;
                }
                else
                {
                    v1075 = false;
                }

                const bool v1076 = (v1075 == true);
                size_t v1079;
                if (v1076)
                {
                    v1079 = input.m_arp.m_settings[5].m_rhythm.m_size;
                }
                else
                {
                    const bool v1077 = (v1073 <= v1052);
                    size_t v1078;
                    if (v1077)
                    {
                        v1078 = v1073;
                    }
                    else
                    {
                        v1078 = v1052;
                    }

                    v1079 = v1078;
                }

                struct loop_v1080_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v1080_Type loop_v1080;
                loop_v1080.m_rhythmSlot = v1056;
                loop_v1080.m_motivePosition = static_cast<std::int64_t>(0LL);
                loop_v1080.m_noteIndex = static_cast<std::int64_t>(0LL);
                for (std::size_t v1081 = 0; v1081 < 15; ++v1081)
                {
                    const size_t v1082 = (static_cast<size_t>(15) - static_cast<size_t>(v1081));
                    const bool v1083 = (v1082 < v1079);
                    size_t v1122;
                    std::int64_t v1123;
                    std::int64_t v1124;
                    if (v1083)
                    {
                        const std::int64_t v1084 = static_cast<std::int64_t>(input.m_arp.m_settings[5].m_rhythm.m_size);
                        const std::int64_t v1085 = static_cast<std::int64_t>(v1082);
                        const std::int64_t v1086 = (static_cast<std::int64_t>(v1053) - static_cast<std::int64_t>(v1085));
                        const bool v1087 = (0 < v1052);
                        std::int64_t v1092;
                        if (v1087)
                        {
                            const bool v1088 = (v1086 < static_cast<std::int64_t>(0LL));
                            std::int64_t v1091;
                            if (v1088)
                            {
                                const std::int64_t v1089 = static_cast<std::int64_t>(v1052);
                                const std::int64_t v1090 = (static_cast<std::int64_t>(v1086) + static_cast<std::int64_t>(v1089));
                                v1091 = v1090;
                            }
                            else
                            {
                                v1091 = v1086;
                            }

                            v1092 = v1091;
                        }
                        else
                        {
                            v1092 = v1086;
                        }

                        const std::int64_t v1093 = CodegenInteger::FloorMod(v1092, v1084);
                        const size_t v1094 = static_cast<size_t>(v1093);
                        const std::int64_t v1095 = static_cast<std::int64_t>(input.m_arp.m_settings[5].m_rhythm.m_size);
                        const std::int64_t v1096 = static_cast<std::int64_t>(v1082);
                        const std::int64_t v1097 = (static_cast<std::int64_t>(v1053) - static_cast<std::int64_t>(v1096));
                        const bool v1098 = (0 < v1052);
                        std::int64_t v1103;
                        if (v1098)
                        {
                            const bool v1099 = (v1097 < static_cast<std::int64_t>(0LL));
                            std::int64_t v1102;
                            if (v1099)
                            {
                                const std::int64_t v1100 = static_cast<std::int64_t>(v1052);
                                const std::int64_t v1101 = (static_cast<std::int64_t>(v1097) + static_cast<std::int64_t>(v1100));
                                v1102 = v1101;
                            }
                            else
                            {
                                v1102 = v1097;
                            }

                            v1103 = v1102;
                        }
                        else
                        {
                            v1103 = v1097;
                        }

                        const std::int64_t v1104 = CodegenInteger::FloorDiv(v1103, v1095);
                        [[maybe_unused]] unsigned char loop_v1105;
                        loop_v1105 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v1106 = 0; v1106 < 8; ++v1106)
                        {
                            const bool v1107 = (v1106 <= v1094);
                            bool v1108;
                            if (v1107)
                            {
                                v1108 = true;
                            }
                            else
                            {
                                v1108 = false;
                            }

                            bool v1109;
                            if (v1108)
                            {
                                v1109 = ((((input.m_arp.m_settings[5].m_rhythm.m_gate) >> v1106) & 1u) != 0);
                            }
                            else
                            {
                                v1109 = false;
                            }

                            const bool v1110 = (v1109 == true);
                            unsigned char v1114;
                            if (v1110)
                            {
                                const size_t v1111 = static_cast<size_t>(loop_v1105);
                                const size_t v1112 = (static_cast<size_t>(v1111) + static_cast<size_t>(1));
                                const unsigned char v1113 = static_cast<unsigned char>((static_cast<unsigned long long>(v1112)) & 127ULL);
                                v1114 = v1113;
                            }
                            else
                            {
                                v1114 = loop_v1105;
                            }

                            loop_v1105 = v1114;
                        }

                        const size_t v1115 = static_cast<size_t>(loop_v1105);
                        const std::int64_t v1116 = static_cast<std::int64_t>(v1115);
                        const std::int64_t v1117 = (static_cast<std::int64_t>(v1116) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v1118 = (((((input.m_arp.m_settings[5].m_rhythm.m_gate) >> v1094) & 1u) != 0) == true);
                        size_t v1119;
                        std::int64_t v1120;
                        std::int64_t v1121;
                        if (v1118)
                        {
                            v1119 = v1094;
                            v1120 = v1104;
                            v1121 = v1117;
                        }
                        else
                        {
                            v1119 = loop_v1080.m_rhythmSlot;
                            v1120 = loop_v1080.m_motivePosition;
                            v1121 = loop_v1080.m_noteIndex;
                        }

                        v1122 = v1119;
                        v1123 = v1120;
                        v1124 = v1121;
                    }
                    else
                    {
                        v1122 = loop_v1080.m_rhythmSlot;
                        v1123 = loop_v1080.m_motivePosition;
                        v1124 = loop_v1080.m_noteIndex;
                    }

                    loop_v1080.m_rhythmSlot = v1122;
                    loop_v1080.m_motivePosition = v1123;
                    loop_v1080.m_noteIndex = v1124;
                }

                v1125 = loop_v1080.m_rhythmSlot;
            }

            v1128 = true;
            v1129 = v1125;
        }
        else
        {
            v1128 = false;
            v1129 = size_t{};
        }

        const size_t v1130 = (static_cast<size_t>(6) / static_cast<size_t>(3));
        bool v1222;
        size_t v1223;
        if (input.m_arp.m_clock[v1130].m_present)
        {
            const std::int64_t v1131 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v1130].m_value]);
            const std::int64_t v1132 = CodegenInteger::FloorDiv(input.m_tick, v1131);
            const size_t v1133 = (static_cast<size_t>(6) / static_cast<size_t>(3));
            bool v1134;
            size_t v1135;
            if (input.m_arp.m_reset[v1133].m_present)
            {
                v1134 = true;
                v1135 = input.m_time.m_period[input.m_arp.m_reset[v1133].m_value];
            }
            else
            {
                v1134 = false;
                v1135 = size_t{};
            }

            size_t v1142;
            if (v1134)
            {
                const size_t v1136 = (static_cast<size_t>(v1135) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v1130].m_value]));
                const bool v1137 = (v1136 == 0);
                bool v1138;
                if (v1137)
                {
                    v1138 = true;
                }
                else
                {
                    v1138 = false;
                }

                const bool v1139 = (v1138 == true);
                size_t v1141;
                if (v1139)
                {
                    const size_t v1140 = (static_cast<size_t>(v1135) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v1130].m_value]));
                    v1141 = v1140;
                }
                else
                {
                    v1141 = 0;
                }

                v1142 = v1141;
            }
            else
            {
                v1142 = 0;
            }

            const bool v1143 = (0 < v1142);
            size_t v1146;
            std::int64_t v1147;
            if (v1143)
            {
                const std::int64_t v1144 = static_cast<std::int64_t>(v1142);
                const std::int64_t v1145 = CodegenInteger::FloorMod(v1132, v1144);
                v1146 = v1142;
                v1147 = v1145;
            }
            else
            {
                v1146 = v1142;
                v1147 = v1132;
            }

            const std::int64_t v1148 = static_cast<std::int64_t>(input.m_arp.m_settings[6].m_rhythm.m_size);
            const std::int64_t v1149 = CodegenInteger::FloorMod(v1147, v1148);
            const size_t v1150 = static_cast<size_t>(v1149);
            [[maybe_unused]] unsigned char loop_v1153;
            loop_v1153 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1154 = 0; v1154 < 8; ++v1154)
            {
                const bool v1155 = (v1154 <= v1150);
                bool v1156;
                if (v1155)
                {
                    v1156 = true;
                }
                else
                {
                    v1156 = false;
                }

                bool v1157;
                if (v1156)
                {
                    v1157 = ((((input.m_arp.m_settings[6].m_rhythm.m_gate) >> v1154) & 1u) != 0);
                }
                else
                {
                    v1157 = false;
                }

                const bool v1158 = (v1157 == true);
                unsigned char v1162;
                if (v1158)
                {
                    const size_t v1159 = static_cast<size_t>(loop_v1153);
                    const size_t v1160 = (static_cast<size_t>(v1159) + static_cast<size_t>(1));
                    const unsigned char v1161 = static_cast<unsigned char>((static_cast<unsigned long long>(v1160)) & 127ULL);
                    v1162 = v1161;
                }
                else
                {
                    v1162 = loop_v1153;
                }

                loop_v1153 = v1162;
            }

            const bool v1166 = (((((input.m_arp.m_settings[6].m_rhythm.m_gate) >> v1150) & 1u) != 0) == true);
            size_t v1219;
            if (v1166)
            {
                v1219 = v1150;
            }
            else
            {
                const size_t v1167 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[6].m_rhythm.m_size));
                const bool v1168 = (v1146 == 0);
                bool v1169;
                if (v1168)
                {
                    v1169 = true;
                }
                else
                {
                    v1169 = false;
                }

                const bool v1170 = (v1169 == true);
                size_t v1173;
                if (v1170)
                {
                    v1173 = input.m_arp.m_settings[6].m_rhythm.m_size;
                }
                else
                {
                    const bool v1171 = (v1167 <= v1146);
                    size_t v1172;
                    if (v1171)
                    {
                        v1172 = v1167;
                    }
                    else
                    {
                        v1172 = v1146;
                    }

                    v1173 = v1172;
                }

                struct loop_v1174_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v1174_Type loop_v1174;
                loop_v1174.m_rhythmSlot = v1150;
                loop_v1174.m_motivePosition = static_cast<std::int64_t>(0LL);
                loop_v1174.m_noteIndex = static_cast<std::int64_t>(0LL);
                for (std::size_t v1175 = 0; v1175 < 15; ++v1175)
                {
                    const size_t v1176 = (static_cast<size_t>(15) - static_cast<size_t>(v1175));
                    const bool v1177 = (v1176 < v1173);
                    size_t v1216;
                    std::int64_t v1217;
                    std::int64_t v1218;
                    if (v1177)
                    {
                        const std::int64_t v1178 = static_cast<std::int64_t>(input.m_arp.m_settings[6].m_rhythm.m_size);
                        const std::int64_t v1179 = static_cast<std::int64_t>(v1176);
                        const std::int64_t v1180 = (static_cast<std::int64_t>(v1147) - static_cast<std::int64_t>(v1179));
                        const bool v1181 = (0 < v1146);
                        std::int64_t v1186;
                        if (v1181)
                        {
                            const bool v1182 = (v1180 < static_cast<std::int64_t>(0LL));
                            std::int64_t v1185;
                            if (v1182)
                            {
                                const std::int64_t v1183 = static_cast<std::int64_t>(v1146);
                                const std::int64_t v1184 = (static_cast<std::int64_t>(v1180) + static_cast<std::int64_t>(v1183));
                                v1185 = v1184;
                            }
                            else
                            {
                                v1185 = v1180;
                            }

                            v1186 = v1185;
                        }
                        else
                        {
                            v1186 = v1180;
                        }

                        const std::int64_t v1187 = CodegenInteger::FloorMod(v1186, v1178);
                        const size_t v1188 = static_cast<size_t>(v1187);
                        const std::int64_t v1189 = static_cast<std::int64_t>(input.m_arp.m_settings[6].m_rhythm.m_size);
                        const std::int64_t v1190 = static_cast<std::int64_t>(v1176);
                        const std::int64_t v1191 = (static_cast<std::int64_t>(v1147) - static_cast<std::int64_t>(v1190));
                        const bool v1192 = (0 < v1146);
                        std::int64_t v1197;
                        if (v1192)
                        {
                            const bool v1193 = (v1191 < static_cast<std::int64_t>(0LL));
                            std::int64_t v1196;
                            if (v1193)
                            {
                                const std::int64_t v1194 = static_cast<std::int64_t>(v1146);
                                const std::int64_t v1195 = (static_cast<std::int64_t>(v1191) + static_cast<std::int64_t>(v1194));
                                v1196 = v1195;
                            }
                            else
                            {
                                v1196 = v1191;
                            }

                            v1197 = v1196;
                        }
                        else
                        {
                            v1197 = v1191;
                        }

                        const std::int64_t v1198 = CodegenInteger::FloorDiv(v1197, v1189);
                        [[maybe_unused]] unsigned char loop_v1199;
                        loop_v1199 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v1200 = 0; v1200 < 8; ++v1200)
                        {
                            const bool v1201 = (v1200 <= v1188);
                            bool v1202;
                            if (v1201)
                            {
                                v1202 = true;
                            }
                            else
                            {
                                v1202 = false;
                            }

                            bool v1203;
                            if (v1202)
                            {
                                v1203 = ((((input.m_arp.m_settings[6].m_rhythm.m_gate) >> v1200) & 1u) != 0);
                            }
                            else
                            {
                                v1203 = false;
                            }

                            const bool v1204 = (v1203 == true);
                            unsigned char v1208;
                            if (v1204)
                            {
                                const size_t v1205 = static_cast<size_t>(loop_v1199);
                                const size_t v1206 = (static_cast<size_t>(v1205) + static_cast<size_t>(1));
                                const unsigned char v1207 = static_cast<unsigned char>((static_cast<unsigned long long>(v1206)) & 127ULL);
                                v1208 = v1207;
                            }
                            else
                            {
                                v1208 = loop_v1199;
                            }

                            loop_v1199 = v1208;
                        }

                        const size_t v1209 = static_cast<size_t>(loop_v1199);
                        const std::int64_t v1210 = static_cast<std::int64_t>(v1209);
                        const std::int64_t v1211 = (static_cast<std::int64_t>(v1210) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v1212 = (((((input.m_arp.m_settings[6].m_rhythm.m_gate) >> v1188) & 1u) != 0) == true);
                        size_t v1213;
                        std::int64_t v1214;
                        std::int64_t v1215;
                        if (v1212)
                        {
                            v1213 = v1188;
                            v1214 = v1198;
                            v1215 = v1211;
                        }
                        else
                        {
                            v1213 = loop_v1174.m_rhythmSlot;
                            v1214 = loop_v1174.m_motivePosition;
                            v1215 = loop_v1174.m_noteIndex;
                        }

                        v1216 = v1213;
                        v1217 = v1214;
                        v1218 = v1215;
                    }
                    else
                    {
                        v1216 = loop_v1174.m_rhythmSlot;
                        v1217 = loop_v1174.m_motivePosition;
                        v1218 = loop_v1174.m_noteIndex;
                    }

                    loop_v1174.m_rhythmSlot = v1216;
                    loop_v1174.m_motivePosition = v1217;
                    loop_v1174.m_noteIndex = v1218;
                }

                v1219 = loop_v1174.m_rhythmSlot;
            }

            v1222 = true;
            v1223 = v1219;
        }
        else
        {
            v1222 = false;
            v1223 = size_t{};
        }

        const size_t v1224 = (static_cast<size_t>(7) / static_cast<size_t>(3));
        bool v1316;
        size_t v1317;
        if (input.m_arp.m_clock[v1224].m_present)
        {
            const std::int64_t v1225 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v1224].m_value]);
            const std::int64_t v1226 = CodegenInteger::FloorDiv(input.m_tick, v1225);
            const size_t v1227 = (static_cast<size_t>(7) / static_cast<size_t>(3));
            bool v1228;
            size_t v1229;
            if (input.m_arp.m_reset[v1227].m_present)
            {
                v1228 = true;
                v1229 = input.m_time.m_period[input.m_arp.m_reset[v1227].m_value];
            }
            else
            {
                v1228 = false;
                v1229 = size_t{};
            }

            size_t v1236;
            if (v1228)
            {
                const size_t v1230 = (static_cast<size_t>(v1229) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v1224].m_value]));
                const bool v1231 = (v1230 == 0);
                bool v1232;
                if (v1231)
                {
                    v1232 = true;
                }
                else
                {
                    v1232 = false;
                }

                const bool v1233 = (v1232 == true);
                size_t v1235;
                if (v1233)
                {
                    const size_t v1234 = (static_cast<size_t>(v1229) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v1224].m_value]));
                    v1235 = v1234;
                }
                else
                {
                    v1235 = 0;
                }

                v1236 = v1235;
            }
            else
            {
                v1236 = 0;
            }

            const bool v1237 = (0 < v1236);
            size_t v1240;
            std::int64_t v1241;
            if (v1237)
            {
                const std::int64_t v1238 = static_cast<std::int64_t>(v1236);
                const std::int64_t v1239 = CodegenInteger::FloorMod(v1226, v1238);
                v1240 = v1236;
                v1241 = v1239;
            }
            else
            {
                v1240 = v1236;
                v1241 = v1226;
            }

            const std::int64_t v1242 = static_cast<std::int64_t>(input.m_arp.m_settings[7].m_rhythm.m_size);
            const std::int64_t v1243 = CodegenInteger::FloorMod(v1241, v1242);
            const size_t v1244 = static_cast<size_t>(v1243);
            [[maybe_unused]] unsigned char loop_v1247;
            loop_v1247 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1248 = 0; v1248 < 8; ++v1248)
            {
                const bool v1249 = (v1248 <= v1244);
                bool v1250;
                if (v1249)
                {
                    v1250 = true;
                }
                else
                {
                    v1250 = false;
                }

                bool v1251;
                if (v1250)
                {
                    v1251 = ((((input.m_arp.m_settings[7].m_rhythm.m_gate) >> v1248) & 1u) != 0);
                }
                else
                {
                    v1251 = false;
                }

                const bool v1252 = (v1251 == true);
                unsigned char v1256;
                if (v1252)
                {
                    const size_t v1253 = static_cast<size_t>(loop_v1247);
                    const size_t v1254 = (static_cast<size_t>(v1253) + static_cast<size_t>(1));
                    const unsigned char v1255 = static_cast<unsigned char>((static_cast<unsigned long long>(v1254)) & 127ULL);
                    v1256 = v1255;
                }
                else
                {
                    v1256 = loop_v1247;
                }

                loop_v1247 = v1256;
            }

            const bool v1260 = (((((input.m_arp.m_settings[7].m_rhythm.m_gate) >> v1244) & 1u) != 0) == true);
            size_t v1313;
            if (v1260)
            {
                v1313 = v1244;
            }
            else
            {
                const size_t v1261 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[7].m_rhythm.m_size));
                const bool v1262 = (v1240 == 0);
                bool v1263;
                if (v1262)
                {
                    v1263 = true;
                }
                else
                {
                    v1263 = false;
                }

                const bool v1264 = (v1263 == true);
                size_t v1267;
                if (v1264)
                {
                    v1267 = input.m_arp.m_settings[7].m_rhythm.m_size;
                }
                else
                {
                    const bool v1265 = (v1261 <= v1240);
                    size_t v1266;
                    if (v1265)
                    {
                        v1266 = v1261;
                    }
                    else
                    {
                        v1266 = v1240;
                    }

                    v1267 = v1266;
                }

                struct loop_v1268_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v1268_Type loop_v1268;
                loop_v1268.m_rhythmSlot = v1244;
                loop_v1268.m_motivePosition = static_cast<std::int64_t>(0LL);
                loop_v1268.m_noteIndex = static_cast<std::int64_t>(0LL);
                for (std::size_t v1269 = 0; v1269 < 15; ++v1269)
                {
                    const size_t v1270 = (static_cast<size_t>(15) - static_cast<size_t>(v1269));
                    const bool v1271 = (v1270 < v1267);
                    size_t v1310;
                    std::int64_t v1311;
                    std::int64_t v1312;
                    if (v1271)
                    {
                        const std::int64_t v1272 = static_cast<std::int64_t>(input.m_arp.m_settings[7].m_rhythm.m_size);
                        const std::int64_t v1273 = static_cast<std::int64_t>(v1270);
                        const std::int64_t v1274 = (static_cast<std::int64_t>(v1241) - static_cast<std::int64_t>(v1273));
                        const bool v1275 = (0 < v1240);
                        std::int64_t v1280;
                        if (v1275)
                        {
                            const bool v1276 = (v1274 < static_cast<std::int64_t>(0LL));
                            std::int64_t v1279;
                            if (v1276)
                            {
                                const std::int64_t v1277 = static_cast<std::int64_t>(v1240);
                                const std::int64_t v1278 = (static_cast<std::int64_t>(v1274) + static_cast<std::int64_t>(v1277));
                                v1279 = v1278;
                            }
                            else
                            {
                                v1279 = v1274;
                            }

                            v1280 = v1279;
                        }
                        else
                        {
                            v1280 = v1274;
                        }

                        const std::int64_t v1281 = CodegenInteger::FloorMod(v1280, v1272);
                        const size_t v1282 = static_cast<size_t>(v1281);
                        const std::int64_t v1283 = static_cast<std::int64_t>(input.m_arp.m_settings[7].m_rhythm.m_size);
                        const std::int64_t v1284 = static_cast<std::int64_t>(v1270);
                        const std::int64_t v1285 = (static_cast<std::int64_t>(v1241) - static_cast<std::int64_t>(v1284));
                        const bool v1286 = (0 < v1240);
                        std::int64_t v1291;
                        if (v1286)
                        {
                            const bool v1287 = (v1285 < static_cast<std::int64_t>(0LL));
                            std::int64_t v1290;
                            if (v1287)
                            {
                                const std::int64_t v1288 = static_cast<std::int64_t>(v1240);
                                const std::int64_t v1289 = (static_cast<std::int64_t>(v1285) + static_cast<std::int64_t>(v1288));
                                v1290 = v1289;
                            }
                            else
                            {
                                v1290 = v1285;
                            }

                            v1291 = v1290;
                        }
                        else
                        {
                            v1291 = v1285;
                        }

                        const std::int64_t v1292 = CodegenInteger::FloorDiv(v1291, v1283);
                        [[maybe_unused]] unsigned char loop_v1293;
                        loop_v1293 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v1294 = 0; v1294 < 8; ++v1294)
                        {
                            const bool v1295 = (v1294 <= v1282);
                            bool v1296;
                            if (v1295)
                            {
                                v1296 = true;
                            }
                            else
                            {
                                v1296 = false;
                            }

                            bool v1297;
                            if (v1296)
                            {
                                v1297 = ((((input.m_arp.m_settings[7].m_rhythm.m_gate) >> v1294) & 1u) != 0);
                            }
                            else
                            {
                                v1297 = false;
                            }

                            const bool v1298 = (v1297 == true);
                            unsigned char v1302;
                            if (v1298)
                            {
                                const size_t v1299 = static_cast<size_t>(loop_v1293);
                                const size_t v1300 = (static_cast<size_t>(v1299) + static_cast<size_t>(1));
                                const unsigned char v1301 = static_cast<unsigned char>((static_cast<unsigned long long>(v1300)) & 127ULL);
                                v1302 = v1301;
                            }
                            else
                            {
                                v1302 = loop_v1293;
                            }

                            loop_v1293 = v1302;
                        }

                        const size_t v1303 = static_cast<size_t>(loop_v1293);
                        const std::int64_t v1304 = static_cast<std::int64_t>(v1303);
                        const std::int64_t v1305 = (static_cast<std::int64_t>(v1304) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v1306 = (((((input.m_arp.m_settings[7].m_rhythm.m_gate) >> v1282) & 1u) != 0) == true);
                        size_t v1307;
                        std::int64_t v1308;
                        std::int64_t v1309;
                        if (v1306)
                        {
                            v1307 = v1282;
                            v1308 = v1292;
                            v1309 = v1305;
                        }
                        else
                        {
                            v1307 = loop_v1268.m_rhythmSlot;
                            v1308 = loop_v1268.m_motivePosition;
                            v1309 = loop_v1268.m_noteIndex;
                        }

                        v1310 = v1307;
                        v1311 = v1308;
                        v1312 = v1309;
                    }
                    else
                    {
                        v1310 = loop_v1268.m_rhythmSlot;
                        v1311 = loop_v1268.m_motivePosition;
                        v1312 = loop_v1268.m_noteIndex;
                    }

                    loop_v1268.m_rhythmSlot = v1310;
                    loop_v1268.m_motivePosition = v1311;
                    loop_v1268.m_noteIndex = v1312;
                }

                v1313 = loop_v1268.m_rhythmSlot;
            }

            v1316 = true;
            v1317 = v1313;
        }
        else
        {
            v1316 = false;
            v1317 = size_t{};
        }

        const size_t v1318 = (static_cast<size_t>(8) / static_cast<size_t>(3));
        bool v1410;
        size_t v1411;
        if (input.m_arp.m_clock[v1318].m_present)
        {
            const std::int64_t v1319 = static_cast<std::int64_t>(input.m_time.m_period[input.m_arp.m_clock[v1318].m_value]);
            const std::int64_t v1320 = CodegenInteger::FloorDiv(input.m_tick, v1319);
            const size_t v1321 = (static_cast<size_t>(8) / static_cast<size_t>(3));
            bool v1322;
            size_t v1323;
            if (input.m_arp.m_reset[v1321].m_present)
            {
                v1322 = true;
                v1323 = input.m_time.m_period[input.m_arp.m_reset[v1321].m_value];
            }
            else
            {
                v1322 = false;
                v1323 = size_t{};
            }

            size_t v1330;
            if (v1322)
            {
                const size_t v1324 = (static_cast<size_t>(v1323) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v1318].m_value]));
                const bool v1325 = (v1324 == 0);
                bool v1326;
                if (v1325)
                {
                    v1326 = true;
                }
                else
                {
                    v1326 = false;
                }

                const bool v1327 = (v1326 == true);
                size_t v1329;
                if (v1327)
                {
                    const size_t v1328 = (static_cast<size_t>(v1323) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v1318].m_value]));
                    v1329 = v1328;
                }
                else
                {
                    v1329 = 0;
                }

                v1330 = v1329;
            }
            else
            {
                v1330 = 0;
            }

            const bool v1331 = (0 < v1330);
            size_t v1334;
            std::int64_t v1335;
            if (v1331)
            {
                const std::int64_t v1332 = static_cast<std::int64_t>(v1330);
                const std::int64_t v1333 = CodegenInteger::FloorMod(v1320, v1332);
                v1334 = v1330;
                v1335 = v1333;
            }
            else
            {
                v1334 = v1330;
                v1335 = v1320;
            }

            const std::int64_t v1336 = static_cast<std::int64_t>(input.m_arp.m_settings[8].m_rhythm.m_size);
            const std::int64_t v1337 = CodegenInteger::FloorMod(v1335, v1336);
            const size_t v1338 = static_cast<size_t>(v1337);
            [[maybe_unused]] unsigned char loop_v1341;
            loop_v1341 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1342 = 0; v1342 < 8; ++v1342)
            {
                const bool v1343 = (v1342 <= v1338);
                bool v1344;
                if (v1343)
                {
                    v1344 = true;
                }
                else
                {
                    v1344 = false;
                }

                bool v1345;
                if (v1344)
                {
                    v1345 = ((((input.m_arp.m_settings[8].m_rhythm.m_gate) >> v1342) & 1u) != 0);
                }
                else
                {
                    v1345 = false;
                }

                const bool v1346 = (v1345 == true);
                unsigned char v1350;
                if (v1346)
                {
                    const size_t v1347 = static_cast<size_t>(loop_v1341);
                    const size_t v1348 = (static_cast<size_t>(v1347) + static_cast<size_t>(1));
                    const unsigned char v1349 = static_cast<unsigned char>((static_cast<unsigned long long>(v1348)) & 127ULL);
                    v1350 = v1349;
                }
                else
                {
                    v1350 = loop_v1341;
                }

                loop_v1341 = v1350;
            }

            const bool v1354 = (((((input.m_arp.m_settings[8].m_rhythm.m_gate) >> v1338) & 1u) != 0) == true);
            size_t v1407;
            if (v1354)
            {
                v1407 = v1338;
            }
            else
            {
                const size_t v1355 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_arp.m_settings[8].m_rhythm.m_size));
                const bool v1356 = (v1334 == 0);
                bool v1357;
                if (v1356)
                {
                    v1357 = true;
                }
                else
                {
                    v1357 = false;
                }

                const bool v1358 = (v1357 == true);
                size_t v1361;
                if (v1358)
                {
                    v1361 = input.m_arp.m_settings[8].m_rhythm.m_size;
                }
                else
                {
                    const bool v1359 = (v1355 <= v1334);
                    size_t v1360;
                    if (v1359)
                    {
                        v1360 = v1355;
                    }
                    else
                    {
                        v1360 = v1334;
                    }

                    v1361 = v1360;
                }

                struct loop_v1362_Type
                {
                    size_t m_rhythmSlot;
                    std::int64_t m_motivePosition;
                    std::int64_t m_noteIndex;
                };

                [[maybe_unused]] loop_v1362_Type loop_v1362;
                loop_v1362.m_rhythmSlot = v1338;
                loop_v1362.m_motivePosition = static_cast<std::int64_t>(0LL);
                loop_v1362.m_noteIndex = static_cast<std::int64_t>(0LL);
                for (std::size_t v1363 = 0; v1363 < 15; ++v1363)
                {
                    const size_t v1364 = (static_cast<size_t>(15) - static_cast<size_t>(v1363));
                    const bool v1365 = (v1364 < v1361);
                    size_t v1404;
                    std::int64_t v1405;
                    std::int64_t v1406;
                    if (v1365)
                    {
                        const std::int64_t v1366 = static_cast<std::int64_t>(input.m_arp.m_settings[8].m_rhythm.m_size);
                        const std::int64_t v1367 = static_cast<std::int64_t>(v1364);
                        const std::int64_t v1368 = (static_cast<std::int64_t>(v1335) - static_cast<std::int64_t>(v1367));
                        const bool v1369 = (0 < v1334);
                        std::int64_t v1374;
                        if (v1369)
                        {
                            const bool v1370 = (v1368 < static_cast<std::int64_t>(0LL));
                            std::int64_t v1373;
                            if (v1370)
                            {
                                const std::int64_t v1371 = static_cast<std::int64_t>(v1334);
                                const std::int64_t v1372 = (static_cast<std::int64_t>(v1368) + static_cast<std::int64_t>(v1371));
                                v1373 = v1372;
                            }
                            else
                            {
                                v1373 = v1368;
                            }

                            v1374 = v1373;
                        }
                        else
                        {
                            v1374 = v1368;
                        }

                        const std::int64_t v1375 = CodegenInteger::FloorMod(v1374, v1366);
                        const size_t v1376 = static_cast<size_t>(v1375);
                        const std::int64_t v1377 = static_cast<std::int64_t>(input.m_arp.m_settings[8].m_rhythm.m_size);
                        const std::int64_t v1378 = static_cast<std::int64_t>(v1364);
                        const std::int64_t v1379 = (static_cast<std::int64_t>(v1335) - static_cast<std::int64_t>(v1378));
                        const bool v1380 = (0 < v1334);
                        std::int64_t v1385;
                        if (v1380)
                        {
                            const bool v1381 = (v1379 < static_cast<std::int64_t>(0LL));
                            std::int64_t v1384;
                            if (v1381)
                            {
                                const std::int64_t v1382 = static_cast<std::int64_t>(v1334);
                                const std::int64_t v1383 = (static_cast<std::int64_t>(v1379) + static_cast<std::int64_t>(v1382));
                                v1384 = v1383;
                            }
                            else
                            {
                                v1384 = v1379;
                            }

                            v1385 = v1384;
                        }
                        else
                        {
                            v1385 = v1379;
                        }

                        const std::int64_t v1386 = CodegenInteger::FloorDiv(v1385, v1377);
                        [[maybe_unused]] unsigned char loop_v1387;
                        loop_v1387 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v1388 = 0; v1388 < 8; ++v1388)
                        {
                            const bool v1389 = (v1388 <= v1376);
                            bool v1390;
                            if (v1389)
                            {
                                v1390 = true;
                            }
                            else
                            {
                                v1390 = false;
                            }

                            bool v1391;
                            if (v1390)
                            {
                                v1391 = ((((input.m_arp.m_settings[8].m_rhythm.m_gate) >> v1388) & 1u) != 0);
                            }
                            else
                            {
                                v1391 = false;
                            }

                            const bool v1392 = (v1391 == true);
                            unsigned char v1396;
                            if (v1392)
                            {
                                const size_t v1393 = static_cast<size_t>(loop_v1387);
                                const size_t v1394 = (static_cast<size_t>(v1393) + static_cast<size_t>(1));
                                const unsigned char v1395 = static_cast<unsigned char>((static_cast<unsigned long long>(v1394)) & 127ULL);
                                v1396 = v1395;
                            }
                            else
                            {
                                v1396 = loop_v1387;
                            }

                            loop_v1387 = v1396;
                        }

                        const size_t v1397 = static_cast<size_t>(loop_v1387);
                        const std::int64_t v1398 = static_cast<std::int64_t>(v1397);
                        const std::int64_t v1399 = (static_cast<std::int64_t>(v1398) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const bool v1400 = (((((input.m_arp.m_settings[8].m_rhythm.m_gate) >> v1376) & 1u) != 0) == true);
                        size_t v1401;
                        std::int64_t v1402;
                        std::int64_t v1403;
                        if (v1400)
                        {
                            v1401 = v1376;
                            v1402 = v1386;
                            v1403 = v1399;
                        }
                        else
                        {
                            v1401 = loop_v1362.m_rhythmSlot;
                            v1402 = loop_v1362.m_motivePosition;
                            v1403 = loop_v1362.m_noteIndex;
                        }

                        v1404 = v1401;
                        v1405 = v1402;
                        v1406 = v1403;
                    }
                    else
                    {
                        v1404 = loop_v1362.m_rhythmSlot;
                        v1405 = loop_v1362.m_motivePosition;
                        v1406 = loop_v1362.m_noteIndex;
                    }

                    loop_v1362.m_rhythmSlot = v1404;
                    loop_v1362.m_motivePosition = v1405;
                    loop_v1362.m_noteIndex = v1406;
                }

                v1407 = loop_v1362.m_rhythmSlot;
            }

            v1410 = true;
            v1411 = v1407;
        }
        else
        {
            v1410 = false;
            v1411 = size_t{};
        }

        unsigned char v1412{};
        for (std::size_t v1413 = 0; v1413 < 7; ++v1413)
        {
            [[maybe_unused]] unsigned char loop_v1414;
            loop_v1414 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1415 = 0; v1415 < 6; ++v1415)
            {
                const bool v1416 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1415) & 1u) != 0);
                bool v1422;
                if (v1416)
                {
                    bool v1421;
                    if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1415] == 0u)
                    {
                        const bool v1417 = (((static_cast<unsigned long long>(loop_v0) >> v1415) & 1u) != 0);
                        const bool v1418 = !v1417;
                        v1421 = v1418;
                    }
                    else
                    {
                        bool v1420;
                        if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1415] == 1u)
                        {
                            v1420 = false;
                        }
                        else
                        {
                            const bool v1419 = (((static_cast<unsigned long long>(loop_v0) >> v1415) & 1u) != 0);
                            v1420 = v1419;
                        }

                        v1421 = v1420;
                    }

                    v1422 = v1421;
                }
                else
                {
                    v1422 = false;
                }

                const bool v1423 = (v1422 == true);
                unsigned char v1427;
                if (v1423)
                {
                    const size_t v1424 = static_cast<size_t>(loop_v1414);
                    const size_t v1425 = (static_cast<size_t>(v1424) + static_cast<size_t>(1));
                    const unsigned char v1426 = static_cast<unsigned char>((static_cast<unsigned long long>(v1425)) & 127ULL);
                    v1427 = v1426;
                }
                else
                {
                    v1427 = loop_v1414;
                }

                loop_v1414 = v1427;
            }

            const size_t v1428 = static_cast<size_t>(loop_v1414);
            [[maybe_unused]] unsigned char loop_v1429;
            loop_v1429 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1430 = 0; v1430 < 6; ++v1430)
            {
                const bool v1431 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1430) & 1u) != 0);
                const bool v1432 = !v1431;
                bool v1436;
                if (v1432)
                {
                    const bool v1433 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1430] == 1u);
                    bool v1434;
                    if (v1433)
                    {
                        v1434 = true;
                    }
                    else
                    {
                        v1434 = false;
                    }

                    const bool v1435 = !v1434;
                    v1436 = v1435;
                }
                else
                {
                    v1436 = false;
                }

                const bool v1437 = (v1436 == true);
                unsigned char v1441;
                if (v1437)
                {
                    const size_t v1438 = static_cast<size_t>(loop_v1429);
                    const size_t v1439 = (static_cast<size_t>(v1438) + static_cast<size_t>(1));
                    const unsigned char v1440 = static_cast<unsigned char>((static_cast<unsigned long long>(v1439)) & 127ULL);
                    v1441 = v1440;
                }
                else
                {
                    v1441 = loop_v1429;
                }

                loop_v1429 = v1441;
            }

            const size_t v1442 = static_cast<size_t>(loop_v1429);
            const size_t v1443 = (static_cast<size_t>(v1428) + static_cast<size_t>(v1442));
            const bool v1444 = (v1428 <= v1413);
            bool v1447;
            if (v1444)
            {
                const bool v1445 = (v1413 <= v1443);
                bool v1446;
                if (v1445)
                {
                    v1446 = true;
                }
                else
                {
                    v1446 = false;
                }

                v1447 = v1446;
            }
            else
            {
                v1447 = false;
            }

            v1412 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1447) << v1413);
        }

        unsigned char v1448{};
        for (std::size_t v1449 = 0; v1449 < 7; ++v1449)
        {
            [[maybe_unused]] unsigned char loop_v1450;
            loop_v1450 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1451 = 0; v1451 < 6; ++v1451)
            {
                const bool v1452 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1451) & 1u) != 0);
                bool v1458;
                if (v1452)
                {
                    bool v1457;
                    if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1451] == 0u)
                    {
                        const bool v1453 = (((static_cast<unsigned long long>(loop_v0) >> v1451) & 1u) != 0);
                        const bool v1454 = !v1453;
                        v1457 = v1454;
                    }
                    else
                    {
                        bool v1456;
                        if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1451] == 1u)
                        {
                            v1456 = false;
                        }
                        else
                        {
                            const bool v1455 = (((static_cast<unsigned long long>(loop_v0) >> v1451) & 1u) != 0);
                            v1456 = v1455;
                        }

                        v1457 = v1456;
                    }

                    v1458 = v1457;
                }
                else
                {
                    v1458 = false;
                }

                const bool v1459 = (v1458 == true);
                unsigned char v1463;
                if (v1459)
                {
                    const size_t v1460 = static_cast<size_t>(loop_v1450);
                    const size_t v1461 = (static_cast<size_t>(v1460) + static_cast<size_t>(1));
                    const unsigned char v1462 = static_cast<unsigned char>((static_cast<unsigned long long>(v1461)) & 127ULL);
                    v1463 = v1462;
                }
                else
                {
                    v1463 = loop_v1450;
                }

                loop_v1450 = v1463;
            }

            const size_t v1464 = static_cast<size_t>(loop_v1450);
            [[maybe_unused]] unsigned char loop_v1465;
            loop_v1465 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1466 = 0; v1466 < 6; ++v1466)
            {
                const bool v1467 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1466) & 1u) != 0);
                const bool v1468 = !v1467;
                bool v1472;
                if (v1468)
                {
                    const bool v1469 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1466] == 1u);
                    bool v1470;
                    if (v1469)
                    {
                        v1470 = true;
                    }
                    else
                    {
                        v1470 = false;
                    }

                    const bool v1471 = !v1470;
                    v1472 = v1471;
                }
                else
                {
                    v1472 = false;
                }

                const bool v1473 = (v1472 == true);
                unsigned char v1477;
                if (v1473)
                {
                    const size_t v1474 = static_cast<size_t>(loop_v1465);
                    const size_t v1475 = (static_cast<size_t>(v1474) + static_cast<size_t>(1));
                    const unsigned char v1476 = static_cast<unsigned char>((static_cast<unsigned long long>(v1475)) & 127ULL);
                    v1477 = v1476;
                }
                else
                {
                    v1477 = loop_v1465;
                }

                loop_v1465 = v1477;
            }

            const size_t v1478 = static_cast<size_t>(loop_v1465);
            const size_t v1479 = (static_cast<size_t>(v1464) + static_cast<size_t>(v1478));
            const bool v1480 = (v1464 <= v1449);
            bool v1483;
            if (v1480)
            {
                const bool v1481 = (v1449 <= v1479);
                bool v1482;
                if (v1481)
                {
                    v1482 = true;
                }
                else
                {
                    v1482 = false;
                }

                v1483 = v1482;
            }
            else
            {
                v1483 = false;
            }

            v1448 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1483) << v1449);
        }

        unsigned char v1484{};
        for (std::size_t v1485 = 0; v1485 < 7; ++v1485)
        {
            [[maybe_unused]] unsigned char loop_v1486;
            loop_v1486 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1487 = 0; v1487 < 6; ++v1487)
            {
                const bool v1488 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1487) & 1u) != 0);
                bool v1494;
                if (v1488)
                {
                    bool v1493;
                    if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1487] == 0u)
                    {
                        const bool v1489 = (((static_cast<unsigned long long>(loop_v0) >> v1487) & 1u) != 0);
                        const bool v1490 = !v1489;
                        v1493 = v1490;
                    }
                    else
                    {
                        bool v1492;
                        if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1487] == 1u)
                        {
                            v1492 = false;
                        }
                        else
                        {
                            const bool v1491 = (((static_cast<unsigned long long>(loop_v0) >> v1487) & 1u) != 0);
                            v1492 = v1491;
                        }

                        v1493 = v1492;
                    }

                    v1494 = v1493;
                }
                else
                {
                    v1494 = false;
                }

                const bool v1495 = (v1494 == true);
                unsigned char v1499;
                if (v1495)
                {
                    const size_t v1496 = static_cast<size_t>(loop_v1486);
                    const size_t v1497 = (static_cast<size_t>(v1496) + static_cast<size_t>(1));
                    const unsigned char v1498 = static_cast<unsigned char>((static_cast<unsigned long long>(v1497)) & 127ULL);
                    v1499 = v1498;
                }
                else
                {
                    v1499 = loop_v1486;
                }

                loop_v1486 = v1499;
            }

            const size_t v1500 = static_cast<size_t>(loop_v1486);
            [[maybe_unused]] unsigned char loop_v1501;
            loop_v1501 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1502 = 0; v1502 < 6; ++v1502)
            {
                const bool v1503 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1502) & 1u) != 0);
                const bool v1504 = !v1503;
                bool v1508;
                if (v1504)
                {
                    const bool v1505 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1502] == 1u);
                    bool v1506;
                    if (v1505)
                    {
                        v1506 = true;
                    }
                    else
                    {
                        v1506 = false;
                    }

                    const bool v1507 = !v1506;
                    v1508 = v1507;
                }
                else
                {
                    v1508 = false;
                }

                const bool v1509 = (v1508 == true);
                unsigned char v1513;
                if (v1509)
                {
                    const size_t v1510 = static_cast<size_t>(loop_v1501);
                    const size_t v1511 = (static_cast<size_t>(v1510) + static_cast<size_t>(1));
                    const unsigned char v1512 = static_cast<unsigned char>((static_cast<unsigned long long>(v1511)) & 127ULL);
                    v1513 = v1512;
                }
                else
                {
                    v1513 = loop_v1501;
                }

                loop_v1501 = v1513;
            }

            const size_t v1514 = static_cast<size_t>(loop_v1501);
            const size_t v1515 = (static_cast<size_t>(v1500) + static_cast<size_t>(v1514));
            const bool v1516 = (v1500 <= v1485);
            bool v1519;
            if (v1516)
            {
                const bool v1517 = (v1485 <= v1515);
                bool v1518;
                if (v1517)
                {
                    v1518 = true;
                }
                else
                {
                    v1518 = false;
                }

                v1519 = v1518;
            }
            else
            {
                v1519 = false;
            }

            v1484 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1519) << v1485);
        }

        unsigned char v1520{};
        for (std::size_t v1521 = 0; v1521 < 7; ++v1521)
        {
            [[maybe_unused]] unsigned char loop_v1522;
            loop_v1522 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1523 = 0; v1523 < 6; ++v1523)
            {
                const bool v1524 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1523) & 1u) != 0);
                bool v1530;
                if (v1524)
                {
                    bool v1529;
                    if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1523] == 0u)
                    {
                        const bool v1525 = (((static_cast<unsigned long long>(loop_v0) >> v1523) & 1u) != 0);
                        const bool v1526 = !v1525;
                        v1529 = v1526;
                    }
                    else
                    {
                        bool v1528;
                        if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1523] == 1u)
                        {
                            v1528 = false;
                        }
                        else
                        {
                            const bool v1527 = (((static_cast<unsigned long long>(loop_v0) >> v1523) & 1u) != 0);
                            v1528 = v1527;
                        }

                        v1529 = v1528;
                    }

                    v1530 = v1529;
                }
                else
                {
                    v1530 = false;
                }

                const bool v1531 = (v1530 == true);
                unsigned char v1535;
                if (v1531)
                {
                    const size_t v1532 = static_cast<size_t>(loop_v1522);
                    const size_t v1533 = (static_cast<size_t>(v1532) + static_cast<size_t>(1));
                    const unsigned char v1534 = static_cast<unsigned char>((static_cast<unsigned long long>(v1533)) & 127ULL);
                    v1535 = v1534;
                }
                else
                {
                    v1535 = loop_v1522;
                }

                loop_v1522 = v1535;
            }

            const size_t v1536 = static_cast<size_t>(loop_v1522);
            [[maybe_unused]] unsigned char loop_v1537;
            loop_v1537 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1538 = 0; v1538 < 6; ++v1538)
            {
                const bool v1539 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1538) & 1u) != 0);
                const bool v1540 = !v1539;
                bool v1544;
                if (v1540)
                {
                    const bool v1541 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1538] == 1u);
                    bool v1542;
                    if (v1541)
                    {
                        v1542 = true;
                    }
                    else
                    {
                        v1542 = false;
                    }

                    const bool v1543 = !v1542;
                    v1544 = v1543;
                }
                else
                {
                    v1544 = false;
                }

                const bool v1545 = (v1544 == true);
                unsigned char v1549;
                if (v1545)
                {
                    const size_t v1546 = static_cast<size_t>(loop_v1537);
                    const size_t v1547 = (static_cast<size_t>(v1546) + static_cast<size_t>(1));
                    const unsigned char v1548 = static_cast<unsigned char>((static_cast<unsigned long long>(v1547)) & 127ULL);
                    v1549 = v1548;
                }
                else
                {
                    v1549 = loop_v1537;
                }

                loop_v1537 = v1549;
            }

            const size_t v1550 = static_cast<size_t>(loop_v1537);
            const size_t v1551 = (static_cast<size_t>(v1536) + static_cast<size_t>(v1550));
            const bool v1552 = (v1536 <= v1521);
            bool v1555;
            if (v1552)
            {
                const bool v1553 = (v1521 <= v1551);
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

            v1520 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1555) << v1521);
        }

        unsigned char v1556{};
        for (std::size_t v1557 = 0; v1557 < 7; ++v1557)
        {
            [[maybe_unused]] unsigned char loop_v1558;
            loop_v1558 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1559 = 0; v1559 < 6; ++v1559)
            {
                const bool v1560 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1559) & 1u) != 0);
                bool v1566;
                if (v1560)
                {
                    bool v1565;
                    if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1559] == 0u)
                    {
                        const bool v1561 = (((static_cast<unsigned long long>(loop_v0) >> v1559) & 1u) != 0);
                        const bool v1562 = !v1561;
                        v1565 = v1562;
                    }
                    else
                    {
                        bool v1564;
                        if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1559] == 1u)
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
                unsigned char v1571;
                if (v1567)
                {
                    const size_t v1568 = static_cast<size_t>(loop_v1558);
                    const size_t v1569 = (static_cast<size_t>(v1568) + static_cast<size_t>(1));
                    const unsigned char v1570 = static_cast<unsigned char>((static_cast<unsigned long long>(v1569)) & 127ULL);
                    v1571 = v1570;
                }
                else
                {
                    v1571 = loop_v1558;
                }

                loop_v1558 = v1571;
            }

            const size_t v1572 = static_cast<size_t>(loop_v1558);
            [[maybe_unused]] unsigned char loop_v1573;
            loop_v1573 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1574 = 0; v1574 < 6; ++v1574)
            {
                const bool v1575 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1574) & 1u) != 0);
                const bool v1576 = !v1575;
                bool v1580;
                if (v1576)
                {
                    const bool v1577 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1574] == 1u);
                    bool v1578;
                    if (v1577)
                    {
                        v1578 = true;
                    }
                    else
                    {
                        v1578 = false;
                    }

                    const bool v1579 = !v1578;
                    v1580 = v1579;
                }
                else
                {
                    v1580 = false;
                }

                const bool v1581 = (v1580 == true);
                unsigned char v1585;
                if (v1581)
                {
                    const size_t v1582 = static_cast<size_t>(loop_v1573);
                    const size_t v1583 = (static_cast<size_t>(v1582) + static_cast<size_t>(1));
                    const unsigned char v1584 = static_cast<unsigned char>((static_cast<unsigned long long>(v1583)) & 127ULL);
                    v1585 = v1584;
                }
                else
                {
                    v1585 = loop_v1573;
                }

                loop_v1573 = v1585;
            }

            const size_t v1586 = static_cast<size_t>(loop_v1573);
            const size_t v1587 = (static_cast<size_t>(v1572) + static_cast<size_t>(v1586));
            const bool v1588 = (v1572 <= v1557);
            bool v1591;
            if (v1588)
            {
                const bool v1589 = (v1557 <= v1587);
                bool v1590;
                if (v1589)
                {
                    v1590 = true;
                }
                else
                {
                    v1590 = false;
                }

                v1591 = v1590;
            }
            else
            {
                v1591 = false;
            }

            v1556 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1591) << v1557);
        }

        unsigned char v1592{};
        for (std::size_t v1593 = 0; v1593 < 7; ++v1593)
        {
            [[maybe_unused]] unsigned char loop_v1594;
            loop_v1594 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1595 = 0; v1595 < 6; ++v1595)
            {
                const bool v1596 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1595) & 1u) != 0);
                bool v1602;
                if (v1596)
                {
                    bool v1601;
                    if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1595] == 0u)
                    {
                        const bool v1597 = (((static_cast<unsigned long long>(loop_v0) >> v1595) & 1u) != 0);
                        const bool v1598 = !v1597;
                        v1601 = v1598;
                    }
                    else
                    {
                        bool v1600;
                        if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1595] == 1u)
                        {
                            v1600 = false;
                        }
                        else
                        {
                            const bool v1599 = (((static_cast<unsigned long long>(loop_v0) >> v1595) & 1u) != 0);
                            v1600 = v1599;
                        }

                        v1601 = v1600;
                    }

                    v1602 = v1601;
                }
                else
                {
                    v1602 = false;
                }

                const bool v1603 = (v1602 == true);
                unsigned char v1607;
                if (v1603)
                {
                    const size_t v1604 = static_cast<size_t>(loop_v1594);
                    const size_t v1605 = (static_cast<size_t>(v1604) + static_cast<size_t>(1));
                    const unsigned char v1606 = static_cast<unsigned char>((static_cast<unsigned long long>(v1605)) & 127ULL);
                    v1607 = v1606;
                }
                else
                {
                    v1607 = loop_v1594;
                }

                loop_v1594 = v1607;
            }

            const size_t v1608 = static_cast<size_t>(loop_v1594);
            [[maybe_unused]] unsigned char loop_v1609;
            loop_v1609 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1610 = 0; v1610 < 6; ++v1610)
            {
                const bool v1611 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[0].m_lens) >> v1610) & 1u) != 0);
                const bool v1612 = !v1611;
                bool v1616;
                if (v1612)
                {
                    const bool v1613 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1610] == 1u);
                    bool v1614;
                    if (v1613)
                    {
                        v1614 = true;
                    }
                    else
                    {
                        v1614 = false;
                    }

                    const bool v1615 = !v1614;
                    v1616 = v1615;
                }
                else
                {
                    v1616 = false;
                }

                const bool v1617 = (v1616 == true);
                unsigned char v1621;
                if (v1617)
                {
                    const size_t v1618 = static_cast<size_t>(loop_v1609);
                    const size_t v1619 = (static_cast<size_t>(v1618) + static_cast<size_t>(1));
                    const unsigned char v1620 = static_cast<unsigned char>((static_cast<unsigned long long>(v1619)) & 127ULL);
                    v1621 = v1620;
                }
                else
                {
                    v1621 = loop_v1609;
                }

                loop_v1609 = v1621;
            }

            const size_t v1622 = static_cast<size_t>(loop_v1609);
            const size_t v1623 = (static_cast<size_t>(v1608) + static_cast<size_t>(v1622));
            const bool v1624 = (v1608 <= v1593);
            bool v1627;
            if (v1624)
            {
                const bool v1625 = (v1593 <= v1623);
                bool v1626;
                if (v1625)
                {
                    v1626 = true;
                }
                else
                {
                    v1626 = false;
                }

                v1627 = v1626;
            }
            else
            {
                v1627 = false;
            }

            v1592 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1627) << v1593);
        }

        unsigned char v1628{};
        for (std::size_t v1629 = 0; v1629 < 7; ++v1629)
        {
            [[maybe_unused]] unsigned char loop_v1630;
            loop_v1630 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1631 = 0; v1631 < 6; ++v1631)
            {
                const bool v1632 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1631) & 1u) != 0);
                bool v1638;
                if (v1632)
                {
                    bool v1637;
                    if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1631] == 0u)
                    {
                        const bool v1633 = (((static_cast<unsigned long long>(loop_v0) >> v1631) & 1u) != 0);
                        const bool v1634 = !v1633;
                        v1637 = v1634;
                    }
                    else
                    {
                        bool v1636;
                        if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1631] == 1u)
                        {
                            v1636 = false;
                        }
                        else
                        {
                            const bool v1635 = (((static_cast<unsigned long long>(loop_v0) >> v1631) & 1u) != 0);
                            v1636 = v1635;
                        }

                        v1637 = v1636;
                    }

                    v1638 = v1637;
                }
                else
                {
                    v1638 = false;
                }

                const bool v1639 = (v1638 == true);
                unsigned char v1643;
                if (v1639)
                {
                    const size_t v1640 = static_cast<size_t>(loop_v1630);
                    const size_t v1641 = (static_cast<size_t>(v1640) + static_cast<size_t>(1));
                    const unsigned char v1642 = static_cast<unsigned char>((static_cast<unsigned long long>(v1641)) & 127ULL);
                    v1643 = v1642;
                }
                else
                {
                    v1643 = loop_v1630;
                }

                loop_v1630 = v1643;
            }

            const size_t v1644 = static_cast<size_t>(loop_v1630);
            [[maybe_unused]] unsigned char loop_v1645;
            loop_v1645 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1646 = 0; v1646 < 6; ++v1646)
            {
                const bool v1647 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1646) & 1u) != 0);
                const bool v1648 = !v1647;
                bool v1652;
                if (v1648)
                {
                    const bool v1649 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1646] == 1u);
                    bool v1650;
                    if (v1649)
                    {
                        v1650 = true;
                    }
                    else
                    {
                        v1650 = false;
                    }

                    const bool v1651 = !v1650;
                    v1652 = v1651;
                }
                else
                {
                    v1652 = false;
                }

                const bool v1653 = (v1652 == true);
                unsigned char v1657;
                if (v1653)
                {
                    const size_t v1654 = static_cast<size_t>(loop_v1645);
                    const size_t v1655 = (static_cast<size_t>(v1654) + static_cast<size_t>(1));
                    const unsigned char v1656 = static_cast<unsigned char>((static_cast<unsigned long long>(v1655)) & 127ULL);
                    v1657 = v1656;
                }
                else
                {
                    v1657 = loop_v1645;
                }

                loop_v1645 = v1657;
            }

            const size_t v1658 = static_cast<size_t>(loop_v1645);
            const size_t v1659 = (static_cast<size_t>(v1644) + static_cast<size_t>(v1658));
            const bool v1660 = (v1644 <= v1629);
            bool v1663;
            if (v1660)
            {
                const bool v1661 = (v1629 <= v1659);
                bool v1662;
                if (v1661)
                {
                    v1662 = true;
                }
                else
                {
                    v1662 = false;
                }

                v1663 = v1662;
            }
            else
            {
                v1663 = false;
            }

            v1628 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1663) << v1629);
        }

        unsigned char v1664{};
        for (std::size_t v1665 = 0; v1665 < 7; ++v1665)
        {
            [[maybe_unused]] unsigned char loop_v1666;
            loop_v1666 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1667 = 0; v1667 < 6; ++v1667)
            {
                const bool v1668 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1667) & 1u) != 0);
                bool v1674;
                if (v1668)
                {
                    bool v1673;
                    if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1667] == 0u)
                    {
                        const bool v1669 = (((static_cast<unsigned long long>(loop_v0) >> v1667) & 1u) != 0);
                        const bool v1670 = !v1669;
                        v1673 = v1670;
                    }
                    else
                    {
                        bool v1672;
                        if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1667] == 1u)
                        {
                            v1672 = false;
                        }
                        else
                        {
                            const bool v1671 = (((static_cast<unsigned long long>(loop_v0) >> v1667) & 1u) != 0);
                            v1672 = v1671;
                        }

                        v1673 = v1672;
                    }

                    v1674 = v1673;
                }
                else
                {
                    v1674 = false;
                }

                const bool v1675 = (v1674 == true);
                unsigned char v1679;
                if (v1675)
                {
                    const size_t v1676 = static_cast<size_t>(loop_v1666);
                    const size_t v1677 = (static_cast<size_t>(v1676) + static_cast<size_t>(1));
                    const unsigned char v1678 = static_cast<unsigned char>((static_cast<unsigned long long>(v1677)) & 127ULL);
                    v1679 = v1678;
                }
                else
                {
                    v1679 = loop_v1666;
                }

                loop_v1666 = v1679;
            }

            const size_t v1680 = static_cast<size_t>(loop_v1666);
            [[maybe_unused]] unsigned char loop_v1681;
            loop_v1681 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1682 = 0; v1682 < 6; ++v1682)
            {
                const bool v1683 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1682) & 1u) != 0);
                const bool v1684 = !v1683;
                bool v1688;
                if (v1684)
                {
                    const bool v1685 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1682] == 1u);
                    bool v1686;
                    if (v1685)
                    {
                        v1686 = true;
                    }
                    else
                    {
                        v1686 = false;
                    }

                    const bool v1687 = !v1686;
                    v1688 = v1687;
                }
                else
                {
                    v1688 = false;
                }

                const bool v1689 = (v1688 == true);
                unsigned char v1693;
                if (v1689)
                {
                    const size_t v1690 = static_cast<size_t>(loop_v1681);
                    const size_t v1691 = (static_cast<size_t>(v1690) + static_cast<size_t>(1));
                    const unsigned char v1692 = static_cast<unsigned char>((static_cast<unsigned long long>(v1691)) & 127ULL);
                    v1693 = v1692;
                }
                else
                {
                    v1693 = loop_v1681;
                }

                loop_v1681 = v1693;
            }

            const size_t v1694 = static_cast<size_t>(loop_v1681);
            const size_t v1695 = (static_cast<size_t>(v1680) + static_cast<size_t>(v1694));
            const bool v1696 = (v1680 <= v1665);
            bool v1699;
            if (v1696)
            {
                const bool v1697 = (v1665 <= v1695);
                bool v1698;
                if (v1697)
                {
                    v1698 = true;
                }
                else
                {
                    v1698 = false;
                }

                v1699 = v1698;
            }
            else
            {
                v1699 = false;
            }

            v1664 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1699) << v1665);
        }

        unsigned char v1700{};
        for (std::size_t v1701 = 0; v1701 < 7; ++v1701)
        {
            [[maybe_unused]] unsigned char loop_v1702;
            loop_v1702 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1703 = 0; v1703 < 6; ++v1703)
            {
                const bool v1704 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1703) & 1u) != 0);
                bool v1710;
                if (v1704)
                {
                    bool v1709;
                    if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1703] == 0u)
                    {
                        const bool v1705 = (((static_cast<unsigned long long>(loop_v0) >> v1703) & 1u) != 0);
                        const bool v1706 = !v1705;
                        v1709 = v1706;
                    }
                    else
                    {
                        bool v1708;
                        if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1703] == 1u)
                        {
                            v1708 = false;
                        }
                        else
                        {
                            const bool v1707 = (((static_cast<unsigned long long>(loop_v0) >> v1703) & 1u) != 0);
                            v1708 = v1707;
                        }

                        v1709 = v1708;
                    }

                    v1710 = v1709;
                }
                else
                {
                    v1710 = false;
                }

                const bool v1711 = (v1710 == true);
                unsigned char v1715;
                if (v1711)
                {
                    const size_t v1712 = static_cast<size_t>(loop_v1702);
                    const size_t v1713 = (static_cast<size_t>(v1712) + static_cast<size_t>(1));
                    const unsigned char v1714 = static_cast<unsigned char>((static_cast<unsigned long long>(v1713)) & 127ULL);
                    v1715 = v1714;
                }
                else
                {
                    v1715 = loop_v1702;
                }

                loop_v1702 = v1715;
            }

            const size_t v1716 = static_cast<size_t>(loop_v1702);
            [[maybe_unused]] unsigned char loop_v1717;
            loop_v1717 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1718 = 0; v1718 < 6; ++v1718)
            {
                const bool v1719 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1718) & 1u) != 0);
                const bool v1720 = !v1719;
                bool v1724;
                if (v1720)
                {
                    const bool v1721 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1718] == 1u);
                    bool v1722;
                    if (v1721)
                    {
                        v1722 = true;
                    }
                    else
                    {
                        v1722 = false;
                    }

                    const bool v1723 = !v1722;
                    v1724 = v1723;
                }
                else
                {
                    v1724 = false;
                }

                const bool v1725 = (v1724 == true);
                unsigned char v1729;
                if (v1725)
                {
                    const size_t v1726 = static_cast<size_t>(loop_v1717);
                    const size_t v1727 = (static_cast<size_t>(v1726) + static_cast<size_t>(1));
                    const unsigned char v1728 = static_cast<unsigned char>((static_cast<unsigned long long>(v1727)) & 127ULL);
                    v1729 = v1728;
                }
                else
                {
                    v1729 = loop_v1717;
                }

                loop_v1717 = v1729;
            }

            const size_t v1730 = static_cast<size_t>(loop_v1717);
            const size_t v1731 = (static_cast<size_t>(v1716) + static_cast<size_t>(v1730));
            const bool v1732 = (v1716 <= v1701);
            bool v1735;
            if (v1732)
            {
                const bool v1733 = (v1701 <= v1731);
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

            v1700 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1735) << v1701);
        }

        unsigned char v1736{};
        for (std::size_t v1737 = 0; v1737 < 7; ++v1737)
        {
            [[maybe_unused]] unsigned char loop_v1738;
            loop_v1738 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1739 = 0; v1739 < 6; ++v1739)
            {
                const bool v1740 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1739) & 1u) != 0);
                bool v1746;
                if (v1740)
                {
                    bool v1745;
                    if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1739] == 0u)
                    {
                        const bool v1741 = (((static_cast<unsigned long long>(loop_v0) >> v1739) & 1u) != 0);
                        const bool v1742 = !v1741;
                        v1745 = v1742;
                    }
                    else
                    {
                        bool v1744;
                        if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1739] == 1u)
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
                unsigned char v1751;
                if (v1747)
                {
                    const size_t v1748 = static_cast<size_t>(loop_v1738);
                    const size_t v1749 = (static_cast<size_t>(v1748) + static_cast<size_t>(1));
                    const unsigned char v1750 = static_cast<unsigned char>((static_cast<unsigned long long>(v1749)) & 127ULL);
                    v1751 = v1750;
                }
                else
                {
                    v1751 = loop_v1738;
                }

                loop_v1738 = v1751;
            }

            const size_t v1752 = static_cast<size_t>(loop_v1738);
            [[maybe_unused]] unsigned char loop_v1753;
            loop_v1753 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1754 = 0; v1754 < 6; ++v1754)
            {
                const bool v1755 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1754) & 1u) != 0);
                const bool v1756 = !v1755;
                bool v1760;
                if (v1756)
                {
                    const bool v1757 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1754] == 1u);
                    bool v1758;
                    if (v1757)
                    {
                        v1758 = true;
                    }
                    else
                    {
                        v1758 = false;
                    }

                    const bool v1759 = !v1758;
                    v1760 = v1759;
                }
                else
                {
                    v1760 = false;
                }

                const bool v1761 = (v1760 == true);
                unsigned char v1765;
                if (v1761)
                {
                    const size_t v1762 = static_cast<size_t>(loop_v1753);
                    const size_t v1763 = (static_cast<size_t>(v1762) + static_cast<size_t>(1));
                    const unsigned char v1764 = static_cast<unsigned char>((static_cast<unsigned long long>(v1763)) & 127ULL);
                    v1765 = v1764;
                }
                else
                {
                    v1765 = loop_v1753;
                }

                loop_v1753 = v1765;
            }

            const size_t v1766 = static_cast<size_t>(loop_v1753);
            const size_t v1767 = (static_cast<size_t>(v1752) + static_cast<size_t>(v1766));
            const bool v1768 = (v1752 <= v1737);
            bool v1771;
            if (v1768)
            {
                const bool v1769 = (v1737 <= v1767);
                bool v1770;
                if (v1769)
                {
                    v1770 = true;
                }
                else
                {
                    v1770 = false;
                }

                v1771 = v1770;
            }
            else
            {
                v1771 = false;
            }

            v1736 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1771) << v1737);
        }

        unsigned char v1772{};
        for (std::size_t v1773 = 0; v1773 < 7; ++v1773)
        {
            [[maybe_unused]] unsigned char loop_v1774;
            loop_v1774 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1775 = 0; v1775 < 6; ++v1775)
            {
                const bool v1776 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1775) & 1u) != 0);
                bool v1782;
                if (v1776)
                {
                    bool v1781;
                    if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1775] == 0u)
                    {
                        const bool v1777 = (((static_cast<unsigned long long>(loop_v0) >> v1775) & 1u) != 0);
                        const bool v1778 = !v1777;
                        v1781 = v1778;
                    }
                    else
                    {
                        bool v1780;
                        if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1775] == 1u)
                        {
                            v1780 = false;
                        }
                        else
                        {
                            const bool v1779 = (((static_cast<unsigned long long>(loop_v0) >> v1775) & 1u) != 0);
                            v1780 = v1779;
                        }

                        v1781 = v1780;
                    }

                    v1782 = v1781;
                }
                else
                {
                    v1782 = false;
                }

                const bool v1783 = (v1782 == true);
                unsigned char v1787;
                if (v1783)
                {
                    const size_t v1784 = static_cast<size_t>(loop_v1774);
                    const size_t v1785 = (static_cast<size_t>(v1784) + static_cast<size_t>(1));
                    const unsigned char v1786 = static_cast<unsigned char>((static_cast<unsigned long long>(v1785)) & 127ULL);
                    v1787 = v1786;
                }
                else
                {
                    v1787 = loop_v1774;
                }

                loop_v1774 = v1787;
            }

            const size_t v1788 = static_cast<size_t>(loop_v1774);
            [[maybe_unused]] unsigned char loop_v1789;
            loop_v1789 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1790 = 0; v1790 < 6; ++v1790)
            {
                const bool v1791 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1790) & 1u) != 0);
                const bool v1792 = !v1791;
                bool v1796;
                if (v1792)
                {
                    const bool v1793 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1790] == 1u);
                    bool v1794;
                    if (v1793)
                    {
                        v1794 = true;
                    }
                    else
                    {
                        v1794 = false;
                    }

                    const bool v1795 = !v1794;
                    v1796 = v1795;
                }
                else
                {
                    v1796 = false;
                }

                const bool v1797 = (v1796 == true);
                unsigned char v1801;
                if (v1797)
                {
                    const size_t v1798 = static_cast<size_t>(loop_v1789);
                    const size_t v1799 = (static_cast<size_t>(v1798) + static_cast<size_t>(1));
                    const unsigned char v1800 = static_cast<unsigned char>((static_cast<unsigned long long>(v1799)) & 127ULL);
                    v1801 = v1800;
                }
                else
                {
                    v1801 = loop_v1789;
                }

                loop_v1789 = v1801;
            }

            const size_t v1802 = static_cast<size_t>(loop_v1789);
            const size_t v1803 = (static_cast<size_t>(v1788) + static_cast<size_t>(v1802));
            const bool v1804 = (v1788 <= v1773);
            bool v1807;
            if (v1804)
            {
                const bool v1805 = (v1773 <= v1803);
                bool v1806;
                if (v1805)
                {
                    v1806 = true;
                }
                else
                {
                    v1806 = false;
                }

                v1807 = v1806;
            }
            else
            {
                v1807 = false;
            }

            v1772 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1807) << v1773);
        }

        unsigned char v1808{};
        for (std::size_t v1809 = 0; v1809 < 7; ++v1809)
        {
            [[maybe_unused]] unsigned char loop_v1810;
            loop_v1810 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1811 = 0; v1811 < 6; ++v1811)
            {
                const bool v1812 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1811) & 1u) != 0);
                bool v1818;
                if (v1812)
                {
                    bool v1817;
                    if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1811] == 0u)
                    {
                        const bool v1813 = (((static_cast<unsigned long long>(loop_v0) >> v1811) & 1u) != 0);
                        const bool v1814 = !v1813;
                        v1817 = v1814;
                    }
                    else
                    {
                        bool v1816;
                        if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1811] == 1u)
                        {
                            v1816 = false;
                        }
                        else
                        {
                            const bool v1815 = (((static_cast<unsigned long long>(loop_v0) >> v1811) & 1u) != 0);
                            v1816 = v1815;
                        }

                        v1817 = v1816;
                    }

                    v1818 = v1817;
                }
                else
                {
                    v1818 = false;
                }

                const bool v1819 = (v1818 == true);
                unsigned char v1823;
                if (v1819)
                {
                    const size_t v1820 = static_cast<size_t>(loop_v1810);
                    const size_t v1821 = (static_cast<size_t>(v1820) + static_cast<size_t>(1));
                    const unsigned char v1822 = static_cast<unsigned char>((static_cast<unsigned long long>(v1821)) & 127ULL);
                    v1823 = v1822;
                }
                else
                {
                    v1823 = loop_v1810;
                }

                loop_v1810 = v1823;
            }

            const size_t v1824 = static_cast<size_t>(loop_v1810);
            [[maybe_unused]] unsigned char loop_v1825;
            loop_v1825 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1826 = 0; v1826 < 6; ++v1826)
            {
                const bool v1827 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[1].m_lens) >> v1826) & 1u) != 0);
                const bool v1828 = !v1827;
                bool v1832;
                if (v1828)
                {
                    const bool v1829 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v1826] == 1u);
                    bool v1830;
                    if (v1829)
                    {
                        v1830 = true;
                    }
                    else
                    {
                        v1830 = false;
                    }

                    const bool v1831 = !v1830;
                    v1832 = v1831;
                }
                else
                {
                    v1832 = false;
                }

                const bool v1833 = (v1832 == true);
                unsigned char v1837;
                if (v1833)
                {
                    const size_t v1834 = static_cast<size_t>(loop_v1825);
                    const size_t v1835 = (static_cast<size_t>(v1834) + static_cast<size_t>(1));
                    const unsigned char v1836 = static_cast<unsigned char>((static_cast<unsigned long long>(v1835)) & 127ULL);
                    v1837 = v1836;
                }
                else
                {
                    v1837 = loop_v1825;
                }

                loop_v1825 = v1837;
            }

            const size_t v1838 = static_cast<size_t>(loop_v1825);
            const size_t v1839 = (static_cast<size_t>(v1824) + static_cast<size_t>(v1838));
            const bool v1840 = (v1824 <= v1809);
            bool v1843;
            if (v1840)
            {
                const bool v1841 = (v1809 <= v1839);
                bool v1842;
                if (v1841)
                {
                    v1842 = true;
                }
                else
                {
                    v1842 = false;
                }

                v1843 = v1842;
            }
            else
            {
                v1843 = false;
            }

            v1808 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1843) << v1809);
        }

        unsigned char v1844{};
        for (std::size_t v1845 = 0; v1845 < 7; ++v1845)
        {
            [[maybe_unused]] unsigned char loop_v1846;
            loop_v1846 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1847 = 0; v1847 < 6; ++v1847)
            {
                const bool v1848 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1847) & 1u) != 0);
                bool v1854;
                if (v1848)
                {
                    bool v1853;
                    if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1847] == 0u)
                    {
                        const bool v1849 = (((static_cast<unsigned long long>(loop_v0) >> v1847) & 1u) != 0);
                        const bool v1850 = !v1849;
                        v1853 = v1850;
                    }
                    else
                    {
                        bool v1852;
                        if (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1847] == 1u)
                        {
                            v1852 = false;
                        }
                        else
                        {
                            const bool v1851 = (((static_cast<unsigned long long>(loop_v0) >> v1847) & 1u) != 0);
                            v1852 = v1851;
                        }

                        v1853 = v1852;
                    }

                    v1854 = v1853;
                }
                else
                {
                    v1854 = false;
                }

                const bool v1855 = (v1854 == true);
                unsigned char v1859;
                if (v1855)
                {
                    const size_t v1856 = static_cast<size_t>(loop_v1846);
                    const size_t v1857 = (static_cast<size_t>(v1856) + static_cast<size_t>(1));
                    const unsigned char v1858 = static_cast<unsigned char>((static_cast<unsigned long long>(v1857)) & 127ULL);
                    v1859 = v1858;
                }
                else
                {
                    v1859 = loop_v1846;
                }

                loop_v1846 = v1859;
            }

            const size_t v1860 = static_cast<size_t>(loop_v1846);
            [[maybe_unused]] unsigned char loop_v1861;
            loop_v1861 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1862 = 0; v1862 < 6; ++v1862)
            {
                const bool v1863 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1862) & 1u) != 0);
                const bool v1864 = !v1863;
                bool v1868;
                if (v1864)
                {
                    const bool v1865 = (input.m_state.m_logic.m_fst.m_operations[0].m_inputs[v1862] == 1u);
                    bool v1866;
                    if (v1865)
                    {
                        v1866 = true;
                    }
                    else
                    {
                        v1866 = false;
                    }

                    const bool v1867 = !v1866;
                    v1868 = v1867;
                }
                else
                {
                    v1868 = false;
                }

                const bool v1869 = (v1868 == true);
                unsigned char v1873;
                if (v1869)
                {
                    const size_t v1870 = static_cast<size_t>(loop_v1861);
                    const size_t v1871 = (static_cast<size_t>(v1870) + static_cast<size_t>(1));
                    const unsigned char v1872 = static_cast<unsigned char>((static_cast<unsigned long long>(v1871)) & 127ULL);
                    v1873 = v1872;
                }
                else
                {
                    v1873 = loop_v1861;
                }

                loop_v1861 = v1873;
            }

            const size_t v1874 = static_cast<size_t>(loop_v1861);
            const size_t v1875 = (static_cast<size_t>(v1860) + static_cast<size_t>(v1874));
            const bool v1876 = (v1860 <= v1845);
            bool v1879;
            if (v1876)
            {
                const bool v1877 = (v1845 <= v1875);
                bool v1878;
                if (v1877)
                {
                    v1878 = true;
                }
                else
                {
                    v1878 = false;
                }

                v1879 = v1878;
            }
            else
            {
                v1879 = false;
            }

            v1844 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1879) << v1845);
        }

        unsigned char v1880{};
        for (std::size_t v1881 = 0; v1881 < 7; ++v1881)
        {
            [[maybe_unused]] unsigned char loop_v1882;
            loop_v1882 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1883 = 0; v1883 < 6; ++v1883)
            {
                const bool v1884 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1883) & 1u) != 0);
                bool v1890;
                if (v1884)
                {
                    bool v1889;
                    if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1883] == 0u)
                    {
                        const bool v1885 = (((static_cast<unsigned long long>(loop_v0) >> v1883) & 1u) != 0);
                        const bool v1886 = !v1885;
                        v1889 = v1886;
                    }
                    else
                    {
                        bool v1888;
                        if (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1883] == 1u)
                        {
                            v1888 = false;
                        }
                        else
                        {
                            const bool v1887 = (((static_cast<unsigned long long>(loop_v0) >> v1883) & 1u) != 0);
                            v1888 = v1887;
                        }

                        v1889 = v1888;
                    }

                    v1890 = v1889;
                }
                else
                {
                    v1890 = false;
                }

                const bool v1891 = (v1890 == true);
                unsigned char v1895;
                if (v1891)
                {
                    const size_t v1892 = static_cast<size_t>(loop_v1882);
                    const size_t v1893 = (static_cast<size_t>(v1892) + static_cast<size_t>(1));
                    const unsigned char v1894 = static_cast<unsigned char>((static_cast<unsigned long long>(v1893)) & 127ULL);
                    v1895 = v1894;
                }
                else
                {
                    v1895 = loop_v1882;
                }

                loop_v1882 = v1895;
            }

            const size_t v1896 = static_cast<size_t>(loop_v1882);
            [[maybe_unused]] unsigned char loop_v1897;
            loop_v1897 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1898 = 0; v1898 < 6; ++v1898)
            {
                const bool v1899 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1898) & 1u) != 0);
                const bool v1900 = !v1899;
                bool v1904;
                if (v1900)
                {
                    const bool v1901 = (input.m_state.m_logic.m_fst.m_operations[1].m_inputs[v1898] == 1u);
                    bool v1902;
                    if (v1901)
                    {
                        v1902 = true;
                    }
                    else
                    {
                        v1902 = false;
                    }

                    const bool v1903 = !v1902;
                    v1904 = v1903;
                }
                else
                {
                    v1904 = false;
                }

                const bool v1905 = (v1904 == true);
                unsigned char v1909;
                if (v1905)
                {
                    const size_t v1906 = static_cast<size_t>(loop_v1897);
                    const size_t v1907 = (static_cast<size_t>(v1906) + static_cast<size_t>(1));
                    const unsigned char v1908 = static_cast<unsigned char>((static_cast<unsigned long long>(v1907)) & 127ULL);
                    v1909 = v1908;
                }
                else
                {
                    v1909 = loop_v1897;
                }

                loop_v1897 = v1909;
            }

            const size_t v1910 = static_cast<size_t>(loop_v1897);
            const size_t v1911 = (static_cast<size_t>(v1896) + static_cast<size_t>(v1910));
            const bool v1912 = (v1896 <= v1881);
            bool v1915;
            if (v1912)
            {
                const bool v1913 = (v1881 <= v1911);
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
            else
            {
                v1915 = false;
            }

            v1880 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1915) << v1881);
        }

        unsigned char v1916{};
        for (std::size_t v1917 = 0; v1917 < 7; ++v1917)
        {
            [[maybe_unused]] unsigned char loop_v1918;
            loop_v1918 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1919 = 0; v1919 < 6; ++v1919)
            {
                const bool v1920 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1919) & 1u) != 0);
                bool v1926;
                if (v1920)
                {
                    bool v1925;
                    if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1919] == 0u)
                    {
                        const bool v1921 = (((static_cast<unsigned long long>(loop_v0) >> v1919) & 1u) != 0);
                        const bool v1922 = !v1921;
                        v1925 = v1922;
                    }
                    else
                    {
                        bool v1924;
                        if (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1919] == 1u)
                        {
                            v1924 = false;
                        }
                        else
                        {
                            const bool v1923 = (((static_cast<unsigned long long>(loop_v0) >> v1919) & 1u) != 0);
                            v1924 = v1923;
                        }

                        v1925 = v1924;
                    }

                    v1926 = v1925;
                }
                else
                {
                    v1926 = false;
                }

                const bool v1927 = (v1926 == true);
                unsigned char v1931;
                if (v1927)
                {
                    const size_t v1928 = static_cast<size_t>(loop_v1918);
                    const size_t v1929 = (static_cast<size_t>(v1928) + static_cast<size_t>(1));
                    const unsigned char v1930 = static_cast<unsigned char>((static_cast<unsigned long long>(v1929)) & 127ULL);
                    v1931 = v1930;
                }
                else
                {
                    v1931 = loop_v1918;
                }

                loop_v1918 = v1931;
            }

            const size_t v1932 = static_cast<size_t>(loop_v1918);
            [[maybe_unused]] unsigned char loop_v1933;
            loop_v1933 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1934 = 0; v1934 < 6; ++v1934)
            {
                const bool v1935 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1934) & 1u) != 0);
                const bool v1936 = !v1935;
                bool v1940;
                if (v1936)
                {
                    const bool v1937 = (input.m_state.m_logic.m_fst.m_operations[2].m_inputs[v1934] == 1u);
                    bool v1938;
                    if (v1937)
                    {
                        v1938 = true;
                    }
                    else
                    {
                        v1938 = false;
                    }

                    const bool v1939 = !v1938;
                    v1940 = v1939;
                }
                else
                {
                    v1940 = false;
                }

                const bool v1941 = (v1940 == true);
                unsigned char v1945;
                if (v1941)
                {
                    const size_t v1942 = static_cast<size_t>(loop_v1933);
                    const size_t v1943 = (static_cast<size_t>(v1942) + static_cast<size_t>(1));
                    const unsigned char v1944 = static_cast<unsigned char>((static_cast<unsigned long long>(v1943)) & 127ULL);
                    v1945 = v1944;
                }
                else
                {
                    v1945 = loop_v1933;
                }

                loop_v1933 = v1945;
            }

            const size_t v1946 = static_cast<size_t>(loop_v1933);
            const size_t v1947 = (static_cast<size_t>(v1932) + static_cast<size_t>(v1946));
            const bool v1948 = (v1932 <= v1917);
            bool v1951;
            if (v1948)
            {
                const bool v1949 = (v1917 <= v1947);
                bool v1950;
                if (v1949)
                {
                    v1950 = true;
                }
                else
                {
                    v1950 = false;
                }

                v1951 = v1950;
            }
            else
            {
                v1951 = false;
            }

            v1916 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1951) << v1917);
        }

        unsigned char v1952{};
        for (std::size_t v1953 = 0; v1953 < 7; ++v1953)
        {
            [[maybe_unused]] unsigned char loop_v1954;
            loop_v1954 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1955 = 0; v1955 < 6; ++v1955)
            {
                const bool v1956 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1955) & 1u) != 0);
                bool v1962;
                if (v1956)
                {
                    bool v1961;
                    if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1955] == 0u)
                    {
                        const bool v1957 = (((static_cast<unsigned long long>(loop_v0) >> v1955) & 1u) != 0);
                        const bool v1958 = !v1957;
                        v1961 = v1958;
                    }
                    else
                    {
                        bool v1960;
                        if (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1955] == 1u)
                        {
                            v1960 = false;
                        }
                        else
                        {
                            const bool v1959 = (((static_cast<unsigned long long>(loop_v0) >> v1955) & 1u) != 0);
                            v1960 = v1959;
                        }

                        v1961 = v1960;
                    }

                    v1962 = v1961;
                }
                else
                {
                    v1962 = false;
                }

                const bool v1963 = (v1962 == true);
                unsigned char v1967;
                if (v1963)
                {
                    const size_t v1964 = static_cast<size_t>(loop_v1954);
                    const size_t v1965 = (static_cast<size_t>(v1964) + static_cast<size_t>(1));
                    const unsigned char v1966 = static_cast<unsigned char>((static_cast<unsigned long long>(v1965)) & 127ULL);
                    v1967 = v1966;
                }
                else
                {
                    v1967 = loop_v1954;
                }

                loop_v1954 = v1967;
            }

            const size_t v1968 = static_cast<size_t>(loop_v1954);
            [[maybe_unused]] unsigned char loop_v1969;
            loop_v1969 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1970 = 0; v1970 < 6; ++v1970)
            {
                const bool v1971 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1970) & 1u) != 0);
                const bool v1972 = !v1971;
                bool v1976;
                if (v1972)
                {
                    const bool v1973 = (input.m_state.m_logic.m_fst.m_operations[3].m_inputs[v1970] == 1u);
                    bool v1974;
                    if (v1973)
                    {
                        v1974 = true;
                    }
                    else
                    {
                        v1974 = false;
                    }

                    const bool v1975 = !v1974;
                    v1976 = v1975;
                }
                else
                {
                    v1976 = false;
                }

                const bool v1977 = (v1976 == true);
                unsigned char v1981;
                if (v1977)
                {
                    const size_t v1978 = static_cast<size_t>(loop_v1969);
                    const size_t v1979 = (static_cast<size_t>(v1978) + static_cast<size_t>(1));
                    const unsigned char v1980 = static_cast<unsigned char>((static_cast<unsigned long long>(v1979)) & 127ULL);
                    v1981 = v1980;
                }
                else
                {
                    v1981 = loop_v1969;
                }

                loop_v1969 = v1981;
            }

            const size_t v1982 = static_cast<size_t>(loop_v1969);
            const size_t v1983 = (static_cast<size_t>(v1968) + static_cast<size_t>(v1982));
            const bool v1984 = (v1968 <= v1953);
            bool v1987;
            if (v1984)
            {
                const bool v1985 = (v1953 <= v1983);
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
            else
            {
                v1987 = false;
            }

            v1952 |= static_cast<unsigned char>(static_cast<unsigned long long>(v1987) << v1953);
        }

        unsigned char v1988{};
        for (std::size_t v1989 = 0; v1989 < 7; ++v1989)
        {
            [[maybe_unused]] unsigned char loop_v1990;
            loop_v1990 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1991 = 0; v1991 < 6; ++v1991)
            {
                const bool v1992 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v1991) & 1u) != 0);
                bool v1998;
                if (v1992)
                {
                    bool v1997;
                    if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1991] == 0u)
                    {
                        const bool v1993 = (((static_cast<unsigned long long>(loop_v0) >> v1991) & 1u) != 0);
                        const bool v1994 = !v1993;
                        v1997 = v1994;
                    }
                    else
                    {
                        bool v1996;
                        if (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v1991] == 1u)
                        {
                            v1996 = false;
                        }
                        else
                        {
                            const bool v1995 = (((static_cast<unsigned long long>(loop_v0) >> v1991) & 1u) != 0);
                            v1996 = v1995;
                        }

                        v1997 = v1996;
                    }

                    v1998 = v1997;
                }
                else
                {
                    v1998 = false;
                }

                const bool v1999 = (v1998 == true);
                unsigned char v2003;
                if (v1999)
                {
                    const size_t v2000 = static_cast<size_t>(loop_v1990);
                    const size_t v2001 = (static_cast<size_t>(v2000) + static_cast<size_t>(1));
                    const unsigned char v2002 = static_cast<unsigned char>((static_cast<unsigned long long>(v2001)) & 127ULL);
                    v2003 = v2002;
                }
                else
                {
                    v2003 = loop_v1990;
                }

                loop_v1990 = v2003;
            }

            const size_t v2004 = static_cast<size_t>(loop_v1990);
            [[maybe_unused]] unsigned char loop_v2005;
            loop_v2005 = static_cast<unsigned char>(0ULL);
            for (std::size_t v2006 = 0; v2006 < 6; ++v2006)
            {
                const bool v2007 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v2006) & 1u) != 0);
                const bool v2008 = !v2007;
                bool v2012;
                if (v2008)
                {
                    const bool v2009 = (input.m_state.m_logic.m_fst.m_operations[4].m_inputs[v2006] == 1u);
                    bool v2010;
                    if (v2009)
                    {
                        v2010 = true;
                    }
                    else
                    {
                        v2010 = false;
                    }

                    const bool v2011 = !v2010;
                    v2012 = v2011;
                }
                else
                {
                    v2012 = false;
                }

                const bool v2013 = (v2012 == true);
                unsigned char v2017;
                if (v2013)
                {
                    const size_t v2014 = static_cast<size_t>(loop_v2005);
                    const size_t v2015 = (static_cast<size_t>(v2014) + static_cast<size_t>(1));
                    const unsigned char v2016 = static_cast<unsigned char>((static_cast<unsigned long long>(v2015)) & 127ULL);
                    v2017 = v2016;
                }
                else
                {
                    v2017 = loop_v2005;
                }

                loop_v2005 = v2017;
            }

            const size_t v2018 = static_cast<size_t>(loop_v2005);
            const size_t v2019 = (static_cast<size_t>(v2004) + static_cast<size_t>(v2018));
            const bool v2020 = (v2004 <= v1989);
            bool v2023;
            if (v2020)
            {
                const bool v2021 = (v1989 <= v2019);
                bool v2022;
                if (v2021)
                {
                    v2022 = true;
                }
                else
                {
                    v2022 = false;
                }

                v2023 = v2022;
            }
            else
            {
                v2023 = false;
            }

            v1988 |= static_cast<unsigned char>(static_cast<unsigned long long>(v2023) << v1989);
        }

        unsigned char v2024{};
        for (std::size_t v2025 = 0; v2025 < 7; ++v2025)
        {
            [[maybe_unused]] unsigned char loop_v2026;
            loop_v2026 = static_cast<unsigned char>(0ULL);
            for (std::size_t v2027 = 0; v2027 < 6; ++v2027)
            {
                const bool v2028 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v2027) & 1u) != 0);
                bool v2034;
                if (v2028)
                {
                    bool v2033;
                    if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v2027] == 0u)
                    {
                        const bool v2029 = (((static_cast<unsigned long long>(loop_v0) >> v2027) & 1u) != 0);
                        const bool v2030 = !v2029;
                        v2033 = v2030;
                    }
                    else
                    {
                        bool v2032;
                        if (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v2027] == 1u)
                        {
                            v2032 = false;
                        }
                        else
                        {
                            const bool v2031 = (((static_cast<unsigned long long>(loop_v0) >> v2027) & 1u) != 0);
                            v2032 = v2031;
                        }

                        v2033 = v2032;
                    }

                    v2034 = v2033;
                }
                else
                {
                    v2034 = false;
                }

                const bool v2035 = (v2034 == true);
                unsigned char v2039;
                if (v2035)
                {
                    const size_t v2036 = static_cast<size_t>(loop_v2026);
                    const size_t v2037 = (static_cast<size_t>(v2036) + static_cast<size_t>(1));
                    const unsigned char v2038 = static_cast<unsigned char>((static_cast<unsigned long long>(v2037)) & 127ULL);
                    v2039 = v2038;
                }
                else
                {
                    v2039 = loop_v2026;
                }

                loop_v2026 = v2039;
            }

            const size_t v2040 = static_cast<size_t>(loop_v2026);
            [[maybe_unused]] unsigned char loop_v2041;
            loop_v2041 = static_cast<unsigned char>(0ULL);
            for (std::size_t v2042 = 0; v2042 < 6; ++v2042)
            {
                const bool v2043 = (((static_cast<unsigned long long>(input.m_state.m_logic.m_fst.m_laneChooser[2].m_lens) >> v2042) & 1u) != 0);
                const bool v2044 = !v2043;
                bool v2048;
                if (v2044)
                {
                    const bool v2045 = (input.m_state.m_logic.m_fst.m_operations[5].m_inputs[v2042] == 1u);
                    bool v2046;
                    if (v2045)
                    {
                        v2046 = true;
                    }
                    else
                    {
                        v2046 = false;
                    }

                    const bool v2047 = !v2046;
                    v2048 = v2047;
                }
                else
                {
                    v2048 = false;
                }

                const bool v2049 = (v2048 == true);
                unsigned char v2053;
                if (v2049)
                {
                    const size_t v2050 = static_cast<size_t>(loop_v2041);
                    const size_t v2051 = (static_cast<size_t>(v2050) + static_cast<size_t>(1));
                    const unsigned char v2052 = static_cast<unsigned char>((static_cast<unsigned long long>(v2051)) & 127ULL);
                    v2053 = v2052;
                }
                else
                {
                    v2053 = loop_v2041;
                }

                loop_v2041 = v2053;
            }

            const size_t v2054 = static_cast<size_t>(loop_v2041);
            const size_t v2055 = (static_cast<size_t>(v2040) + static_cast<size_t>(v2054));
            const bool v2056 = (v2040 <= v2025);
            bool v2059;
            if (v2056)
            {
                const bool v2057 = (v2025 <= v2055);
                bool v2058;
                if (v2057)
                {
                    v2058 = true;
                }
                else
                {
                    v2058 = false;
                }

                v2059 = v2058;
            }
            else
            {
                v2059 = false;
            }

            v2024 |= static_cast<unsigned char>(static_cast<unsigned long long>(v2059) << v2025);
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
        output.m_arpSlots[0].m_present = v658;
        output.m_arpSlots[0].m_value = v659;
        output.m_arpSlots[1].m_present = v752;
        output.m_arpSlots[1].m_value = v753;
        output.m_arpSlots[2].m_present = v846;
        output.m_arpSlots[2].m_value = v847;
        output.m_arpSlots[3].m_present = v940;
        output.m_arpSlots[3].m_value = v941;
        output.m_arpSlots[4].m_present = v1034;
        output.m_arpSlots[4].m_value = v1035;
        output.m_arpSlots[5].m_present = v1128;
        output.m_arpSlots[5].m_value = v1129;
        output.m_arpSlots[6].m_present = v1222;
        output.m_arpSlots[6].m_value = v1223;
        output.m_arpSlots[7].m_present = v1316;
        output.m_arpSlots[7].m_value = v1317;
        output.m_arpSlots[8].m_present = v1410;
        output.m_arpSlots[8].m_value = v1411;
        output.m_reachable[0][0] = v1412;
        output.m_reachable[0][1] = v1448;
        output.m_reachable[0][2] = v1484;
        output.m_reachable[0][3] = v1520;
        output.m_reachable[0][4] = v1556;
        output.m_reachable[0][5] = v1592;
        output.m_reachable[1][0] = v1628;
        output.m_reachable[1][1] = v1664;
        output.m_reachable[1][2] = v1700;
        output.m_reachable[1][3] = v1736;
        output.m_reachable[1][4] = v1772;
        output.m_reachable[1][5] = v1808;
        output.m_reachable[2][0] = v1844;
        output.m_reachable[2][1] = v1880;
        output.m_reachable[2][2] = v1916;
        output.m_reachable[2][3] = v1952;
        output.m_reachable[2][4] = v1988;
        output.m_reachable[2][5] = v2024;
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
