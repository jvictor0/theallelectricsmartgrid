#pragma once

// Generated from Nonagon.Runtime.init. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct NonagonInit
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Output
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
    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        std::array<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, size_t, double>>, 64> v0;
        for (std::size_t v1 = 0; v1 < 64; ++v1)
        {
            std::array<std::tuple<bool, std::tuple<size_t, bool>>, 6> v2;
            for (std::size_t v3 = 0; v3 < 6; ++v3)
            {
                const bool v4 = (input.m_matrix.m_operations[v3].m_inputs[0] == 1u);
                bool v5;
                if (v4)
                {
                    v5 = true;
                }
                else
                {
                    v5 = false;
                }

                const bool v6 = !v5;
                bool v27;
                if (v6)
                {
                    v27 = true;
                }
                else
                {
                    const bool v7 = (input.m_matrix.m_operations[v3].m_inputs[1] == 1u);
                    bool v8;
                    if (v7)
                    {
                        v8 = true;
                    }
                    else
                    {
                        v8 = false;
                    }

                    const bool v9 = !v8;
                    bool v26;
                    if (v9)
                    {
                        v26 = true;
                    }
                    else
                    {
                        const bool v10 = (input.m_matrix.m_operations[v3].m_inputs[2] == 1u);
                        bool v11;
                        if (v10)
                        {
                            v11 = true;
                        }
                        else
                        {
                            v11 = false;
                        }

                        const bool v12 = !v11;
                        bool v25;
                        if (v12)
                        {
                            v25 = true;
                        }
                        else
                        {
                            const bool v13 = (input.m_matrix.m_operations[v3].m_inputs[3] == 1u);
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
                            bool v24;
                            if (v15)
                            {
                                v24 = true;
                            }
                            else
                            {
                                const bool v16 = (input.m_matrix.m_operations[v3].m_inputs[4] == 1u);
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
                                bool v23;
                                if (v18)
                                {
                                    v23 = true;
                                }
                                else
                                {
                                    const bool v19 = (input.m_matrix.m_operations[v3].m_inputs[5] == 1u);
                                    bool v20;
                                    if (v19)
                                    {
                                        v20 = true;
                                    }
                                    else
                                    {
                                        v20 = false;
                                    }

                                    const bool v21 = !v20;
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

                                v24 = v23;
                            }

                            v25 = v24;
                        }

                        v26 = v25;
                    }

                    v27 = v26;
                }

                const bool v28 = (v27 == true);
                bool v41;
                size_t v42;
                bool v43;
                if (v28)
                {
                    [[maybe_unused]] size_t loop_v29;
                    loop_v29 = 0;
                    for (std::size_t v30 = 0; v30 < 6; ++v30)
                    {
                        bool v37;
                        if (input.m_matrix.m_operations[v3].m_inputs[v30] == 0u)
                        {
                            const unsigned char v31 = static_cast<unsigned char>(v1);
                            const bool v32 = (((static_cast<unsigned long long>(v31) >> v30) & 1u) != 0);
                            const bool v33 = !v32;
                            v37 = v33;
                        }
                        else
                        {
                            bool v36;
                            if (input.m_matrix.m_operations[v3].m_inputs[v30] == 1u)
                            {
                                v36 = false;
                            }
                            else
                            {
                                const unsigned char v34 = static_cast<unsigned char>(v1);
                                const bool v35 = (((static_cast<unsigned long long>(v34) >> v30) & 1u) != 0);
                                v36 = v35;
                            }

                            v37 = v36;
                        }

                        const bool v38 = (v37 == true);
                        size_t v40;
                        if (v38)
                        {
                            const size_t v39 = CodegenInteger::Add<size_t>(loop_v29, 1);
                            v40 = v39;
                        }
                        else
                        {
                            v40 = loop_v29;
                        }

                        loop_v29 = v40;
                    }

                    v41 = true;
                    v42 = input.m_matrix.m_operations[v3].m_target;
                    v43 = ((((input.m_matrix.m_operations[v3].m_rhs) >> loop_v29) & 1u) != 0);
                }
                else
                {
                    v41 = false;
                    v42 = size_t{};
                    v43 = bool{};
                }

                std::get<0>(v2[v3]) = v41;
                std::get<0>(std::get<1>(v2[v3])) = v42;
                std::get<1>(std::get<1>(v2[v3])) = v43;
            }

            std::array<std::uint8_t, 3> v44;
            for (std::size_t v45 = 0; v45 < 3; ++v45)
            {
                [[maybe_unused]] size_t loop_v46;
                loop_v46 = 0;
                for (std::size_t v47 = 0; v47 < 6; ++v47)
                {
                    bool v51;
                    if (std::get<0>(v2[v47]))
                    {
                        const bool v48 = (std::get<0>(std::get<1>(v2[v47])) == v45);
                        bool v49;
                        if (v48)
                        {
                            v49 = true;
                        }
                        else
                        {
                            v49 = false;
                        }

                        bool v50;
                        if (v49)
                        {
                            v50 = std::get<1>(std::get<1>(v2[v47]));
                        }
                        else
                        {
                            v50 = false;
                        }

                        v51 = v50;
                    }
                    else
                    {
                        v51 = false;
                    }

                    const bool v52 = (v51 == true);
                    size_t v54;
                    if (v52)
                    {
                        const size_t v53 = CodegenInteger::Add<size_t>(loop_v46, 1);
                        v54 = v53;
                    }
                    else
                    {
                        v54 = loop_v46;
                    }

                    loop_v46 = v54;
                }

                const std::uint8_t v55 = static_cast<std::uint8_t>(loop_v46);
                v44[v45] = v55;
            }

            std::array<std::uint8_t, 3> v56;
            for (std::size_t v57 = 0; v57 < 3; ++v57)
            {
                [[maybe_unused]] size_t loop_v58;
                loop_v58 = 0;
                for (std::size_t v59 = 0; v59 < 6; ++v59)
                {
                    bool v62;
                    if (std::get<0>(v2[v59]))
                    {
                        const bool v60 = (std::get<0>(std::get<1>(v2[v59])) == v57);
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
                    else
                    {
                        v62 = false;
                    }

                    const bool v63 = (v62 == true);
                    size_t v65;
                    if (v63)
                    {
                        const size_t v64 = CodegenInteger::Add<size_t>(loop_v58, 1);
                        v65 = v64;
                    }
                    else
                    {
                        v65 = loop_v58;
                    }

                    loop_v58 = v65;
                }

                const std::uint8_t v66 = static_cast<std::uint8_t>(loop_v58);
                v56[v57] = v66;
            }

            unsigned v69;
            if (std::get<0>(v2[0]))
            {
                const bool v67 = (std::get<1>(std::get<1>(v2[0])) == true);
                unsigned v68;
                if (v67)
                {
                    v68 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[0]))];
                }
                else
                {
                    v68 = 0u;
                }

                v69 = v68;
            }
            else
            {
                v69 = 0u;
            }

            size_t v110;
            size_t v111;
            if (v69 == 0u)
            {
                v110 = 1;
                v111 = 1;
            }
            else
            {
                size_t v106;
                size_t v107;
                if (v69 == 1u)
                {
                    v106 = 1;
                    v107 = 1;
                }
                else
                {
                    size_t v102;
                    size_t v103;
                    if (v69 == 2u)
                    {
                        v102 = 3;
                        v103 = 2;
                    }
                    else
                    {
                        size_t v98;
                        size_t v99;
                        if (v69 == 3u)
                        {
                            v98 = 5;
                            v99 = 4;
                        }
                        else
                        {
                            size_t v94;
                            size_t v95;
                            if (v69 == 4u)
                            {
                                v94 = 4;
                                v95 = 3;
                            }
                            else
                            {
                                size_t v90;
                                size_t v91;
                                if (v69 == 5u)
                                {
                                    v90 = 6;
                                    v91 = 5;
                                }
                                else
                                {
                                    size_t v86;
                                    size_t v87;
                                    if (v69 == 6u)
                                    {
                                        v86 = 9;
                                        v87 = 8;
                                    }
                                    else
                                    {
                                        size_t v82;
                                        size_t v83;
                                        if (v69 == 7u)
                                        {
                                            v82 = 16;
                                            v83 = 15;
                                        }
                                        else
                                        {
                                            size_t v78;
                                            size_t v79;
                                            if (v69 == 8u)
                                            {
                                                v78 = 7;
                                                v79 = 4;
                                            }
                                            else
                                            {
                                                size_t v74;
                                                size_t v75;
                                                if (v69 == 9u)
                                                {
                                                    v74 = 11;
                                                    v75 = 8;
                                                }
                                                else
                                                {
                                                    size_t v70;
                                                    size_t v71;
                                                    if (v69 == 10u)
                                                    {
                                                        v70 = 13;
                                                        v71 = 8;
                                                    }
                                                    else
                                                    {
                                                        v70 = 31;
                                                        v71 = 16;
                                                    }

                                                    v74 = v70;
                                                    v75 = v71;
                                                }

                                                v78 = v74;
                                                v79 = v75;
                                            }

                                            v82 = v78;
                                            v83 = v79;
                                        }

                                        v86 = v82;
                                        v87 = v83;
                                    }

                                    v90 = v86;
                                    v91 = v87;
                                }

                                v94 = v90;
                                v95 = v91;
                            }

                            v98 = v94;
                            v99 = v95;
                        }

                        v102 = v98;
                        v103 = v99;
                    }

                    v106 = v102;
                    v107 = v103;
                }

                v110 = v106;
                v111 = v107;
            }

            unsigned v116;
            if (std::get<0>(v2[1]))
            {
                const bool v114 = (std::get<1>(std::get<1>(v2[1])) == true);
                unsigned v115;
                if (v114)
                {
                    v115 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[1]))];
                }
                else
                {
                    v115 = 0u;
                }

                v116 = v115;
            }
            else
            {
                v116 = 0u;
            }

            size_t v157;
            size_t v158;
            if (v116 == 0u)
            {
                v157 = 1;
                v158 = 1;
            }
            else
            {
                size_t v153;
                size_t v154;
                if (v116 == 1u)
                {
                    v153 = 1;
                    v154 = 1;
                }
                else
                {
                    size_t v149;
                    size_t v150;
                    if (v116 == 2u)
                    {
                        v149 = 3;
                        v150 = 2;
                    }
                    else
                    {
                        size_t v145;
                        size_t v146;
                        if (v116 == 3u)
                        {
                            v145 = 5;
                            v146 = 4;
                        }
                        else
                        {
                            size_t v141;
                            size_t v142;
                            if (v116 == 4u)
                            {
                                v141 = 4;
                                v142 = 3;
                            }
                            else
                            {
                                size_t v137;
                                size_t v138;
                                if (v116 == 5u)
                                {
                                    v137 = 6;
                                    v138 = 5;
                                }
                                else
                                {
                                    size_t v133;
                                    size_t v134;
                                    if (v116 == 6u)
                                    {
                                        v133 = 9;
                                        v134 = 8;
                                    }
                                    else
                                    {
                                        size_t v129;
                                        size_t v130;
                                        if (v116 == 7u)
                                        {
                                            v129 = 16;
                                            v130 = 15;
                                        }
                                        else
                                        {
                                            size_t v125;
                                            size_t v126;
                                            if (v116 == 8u)
                                            {
                                                v125 = 7;
                                                v126 = 4;
                                            }
                                            else
                                            {
                                                size_t v121;
                                                size_t v122;
                                                if (v116 == 9u)
                                                {
                                                    v121 = 11;
                                                    v122 = 8;
                                                }
                                                else
                                                {
                                                    size_t v117;
                                                    size_t v118;
                                                    if (v116 == 10u)
                                                    {
                                                        v117 = 13;
                                                        v118 = 8;
                                                    }
                                                    else
                                                    {
                                                        v117 = 31;
                                                        v118 = 16;
                                                    }

                                                    v121 = v117;
                                                    v122 = v118;
                                                }

                                                v125 = v121;
                                                v126 = v122;
                                            }

                                            v129 = v125;
                                            v130 = v126;
                                        }

                                        v133 = v129;
                                        v134 = v130;
                                    }

                                    v137 = v133;
                                    v138 = v134;
                                }

                                v141 = v137;
                                v142 = v138;
                            }

                            v145 = v141;
                            v146 = v142;
                        }

                        v149 = v145;
                        v150 = v146;
                    }

                    v153 = v149;
                    v154 = v150;
                }

                v157 = v153;
                v158 = v154;
            }

            const size_t v161 = (static_cast<size_t>(v110) * static_cast<size_t>(v157));
            const size_t v162 = (static_cast<size_t>(v111) * static_cast<size_t>(v158));
            const size_t v163 = (v162 + v162);
            unsigned v166;
            if (std::get<0>(v2[0]))
            {
                const bool v164 = (std::get<1>(std::get<1>(v2[0])) == true);
                unsigned v165;
                if (v164)
                {
                    v165 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[0]))];
                }
                else
                {
                    v165 = 0u;
                }

                v166 = v165;
            }
            else
            {
                v166 = 0u;
            }

            size_t v209;
            if (v166 == 0u)
            {
                v209 = 0;
            }
            else
            {
                size_t v205;
                if (v166 == 1u)
                {
                    v205 = 1;
                }
                else
                {
                    size_t v201;
                    if (v166 == 2u)
                    {
                        v201 = 0;
                    }
                    else
                    {
                        size_t v197;
                        if (v166 == 3u)
                        {
                            v197 = 0;
                        }
                        else
                        {
                            size_t v193;
                            if (v166 == 4u)
                            {
                                v193 = 0;
                            }
                            else
                            {
                                size_t v189;
                                if (v166 == 5u)
                                {
                                    v189 = 0;
                                }
                                else
                                {
                                    size_t v185;
                                    if (v166 == 6u)
                                    {
                                        v185 = 0;
                                    }
                                    else
                                    {
                                        size_t v181;
                                        if (v166 == 7u)
                                        {
                                            v181 = 0;
                                        }
                                        else
                                        {
                                            size_t v177;
                                            if (v166 == 8u)
                                            {
                                                v177 = 0;
                                            }
                                            else
                                            {
                                                size_t v173;
                                                if (v166 == 9u)
                                                {
                                                    v173 = 0;
                                                }
                                                else
                                                {
                                                    size_t v169;
                                                    if (v166 == 10u)
                                                    {
                                                        v169 = 0;
                                                    }
                                                    else
                                                    {
                                                        v169 = 0;
                                                    }

                                                    v173 = v169;
                                                }

                                                v177 = v173;
                                            }

                                            v181 = v177;
                                        }

                                        v185 = v181;
                                    }

                                    v189 = v185;
                                }

                                v193 = v189;
                            }

                            v197 = v193;
                        }

                        v201 = v197;
                    }

                    v205 = v201;
                }

                v209 = v205;
            }

            unsigned v213;
            if (std::get<0>(v2[1]))
            {
                const bool v211 = (std::get<1>(std::get<1>(v2[1])) == true);
                unsigned v212;
                if (v211)
                {
                    v212 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[1]))];
                }
                else
                {
                    v212 = 0u;
                }

                v213 = v212;
            }
            else
            {
                v213 = 0u;
            }

            size_t v256;
            if (v213 == 0u)
            {
                v256 = 0;
            }
            else
            {
                size_t v252;
                if (v213 == 1u)
                {
                    v252 = 1;
                }
                else
                {
                    size_t v248;
                    if (v213 == 2u)
                    {
                        v248 = 0;
                    }
                    else
                    {
                        size_t v244;
                        if (v213 == 3u)
                        {
                            v244 = 0;
                        }
                        else
                        {
                            size_t v240;
                            if (v213 == 4u)
                            {
                                v240 = 0;
                            }
                            else
                            {
                                size_t v236;
                                if (v213 == 5u)
                                {
                                    v236 = 0;
                                }
                                else
                                {
                                    size_t v232;
                                    if (v213 == 6u)
                                    {
                                        v232 = 0;
                                    }
                                    else
                                    {
                                        size_t v228;
                                        if (v213 == 7u)
                                        {
                                            v228 = 0;
                                        }
                                        else
                                        {
                                            size_t v224;
                                            if (v213 == 8u)
                                            {
                                                v224 = 0;
                                            }
                                            else
                                            {
                                                size_t v220;
                                                if (v213 == 9u)
                                                {
                                                    v220 = 0;
                                                }
                                                else
                                                {
                                                    size_t v216;
                                                    if (v213 == 10u)
                                                    {
                                                        v216 = 0;
                                                    }
                                                    else
                                                    {
                                                        v216 = 0;
                                                    }

                                                    v220 = v216;
                                                }

                                                v224 = v220;
                                            }

                                            v228 = v224;
                                        }

                                        v232 = v228;
                                    }

                                    v236 = v232;
                                }

                                v240 = v236;
                            }

                            v244 = v240;
                        }

                        v248 = v244;
                    }

                    v252 = v248;
                }

                v256 = v252;
            }

            const size_t v258 = (v209 + v256);
            unsigned v261;
            if (std::get<0>(v2[0]))
            {
                const bool v259 = (std::get<1>(std::get<1>(v2[0])) == true);
                unsigned v260;
                if (v259)
                {
                    v260 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[0]))];
                }
                else
                {
                    v260 = 0u;
                }

                v261 = v260;
            }
            else
            {
                v261 = 0u;
            }

            double v305;
            if (v261 == 0u)
            {
                v305 = 0.0;
            }
            else
            {
                double v301;
                if (v261 == 1u)
                {
                    v301 = 0.0;
                }
                else
                {
                    double v297;
                    if (v261 == 2u)
                    {
                        v297 = 0x12b803473f7ad1p-53;
                    }
                    else
                    {
                        double v293;
                        if (v261 == 3u)
                        {
                            v293 = 0x149a784bcd1b8bp-54;
                        }
                        else
                        {
                            double v289;
                            if (v261 == 4u)
                            {
                                v289 = 0x1a8ff971810a5ep-54;
                            }
                            else
                            {
                                double v285;
                                if (v261 == 5u)
                                {
                                    v285 = 0x10d58e42b1da17p-54;
                                }
                                else
                                {
                                    double v281;
                                    if (v261 == 6u)
                                    {
                                        v281 = 0x15c01a39fbd688p-55;
                                    }
                                    else
                                    {
                                        double v277;
                                        if (v261 == 7u)
                                        {
                                            v277 = 0x17d60496cfbb4cp-56;
                                        }
                                        else
                                        {
                                            double v273;
                                            if (v261 == 8u)
                                            {
                                                v273 = 0x19d5d9fd5010b3p-53;
                                            }
                                            else
                                            {
                                                double v269;
                                                if (v261 == 9u)
                                                {
                                                    v269 = 0x1d6753e032ea0fp-54;
                                                }
                                                else
                                                {
                                                    double v265;
                                                    if (v261 == 10u)
                                                    {
                                                        v265 = 0x166a008e4788ccp-53;
                                                    }
                                                    else
                                                    {
                                                        v265 = 0x1e88c6b3626a73p-53;
                                                    }

                                                    v269 = v265;
                                                }

                                                v273 = v269;
                                            }

                                            v277 = v273;
                                        }

                                        v281 = v277;
                                    }

                                    v285 = v281;
                                }

                                v289 = v285;
                            }

                            v293 = v289;
                        }

                        v297 = v293;
                    }

                    v301 = v297;
                }

                v305 = v301;
            }

            unsigned v308;
            if (std::get<0>(v2[1]))
            {
                const bool v306 = (std::get<1>(std::get<1>(v2[1])) == true);
                unsigned v307;
                if (v306)
                {
                    v307 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[1]))];
                }
                else
                {
                    v307 = 0u;
                }

                v308 = v307;
            }
            else
            {
                v308 = 0u;
            }

            double v352;
            if (v308 == 0u)
            {
                v352 = 0.0;
            }
            else
            {
                double v348;
                if (v308 == 1u)
                {
                    v348 = 0.0;
                }
                else
                {
                    double v344;
                    if (v308 == 2u)
                    {
                        v344 = 0x12b803473f7ad1p-53;
                    }
                    else
                    {
                        double v340;
                        if (v308 == 3u)
                        {
                            v340 = 0x149a784bcd1b8bp-54;
                        }
                        else
                        {
                            double v336;
                            if (v308 == 4u)
                            {
                                v336 = 0x1a8ff971810a5ep-54;
                            }
                            else
                            {
                                double v332;
                                if (v308 == 5u)
                                {
                                    v332 = 0x10d58e42b1da17p-54;
                                }
                                else
                                {
                                    double v328;
                                    if (v308 == 6u)
                                    {
                                        v328 = 0x15c01a39fbd688p-55;
                                    }
                                    else
                                    {
                                        double v324;
                                        if (v308 == 7u)
                                        {
                                            v324 = 0x17d60496cfbb4cp-56;
                                        }
                                        else
                                        {
                                            double v320;
                                            if (v308 == 8u)
                                            {
                                                v320 = 0x19d5d9fd5010b3p-53;
                                            }
                                            else
                                            {
                                                double v316;
                                                if (v308 == 9u)
                                                {
                                                    v316 = 0x1d6753e032ea0fp-54;
                                                }
                                                else
                                                {
                                                    double v312;
                                                    if (v308 == 10u)
                                                    {
                                                        v312 = 0x166a008e4788ccp-53;
                                                    }
                                                    else
                                                    {
                                                        v312 = 0x1e88c6b3626a73p-53;
                                                    }

                                                    v316 = v312;
                                                }

                                                v320 = v316;
                                            }

                                            v324 = v320;
                                        }

                                        v328 = v324;
                                    }

                                    v332 = v328;
                                }

                                v336 = v332;
                            }

                            v340 = v336;
                        }

                        v344 = v340;
                    }

                    v348 = v344;
                }

                v352 = v348;
            }

            const double v353 = (v305 + v352);
            const bool v354 = (v163 <= v161);
            size_t v361;
            size_t v362;
            size_t v363;
            double v364;
            if (v354)
            {
                const size_t v355 = (v258 + 1);
                const bool v356 = (v161 == v163);
                bool v357;
                if (v356)
                {
                    v357 = true;
                }
                else
                {
                    v357 = false;
                }

                const bool v358 = (v357 == true);
                double v360;
                if (v358)
                {
                    v360 = 0.0;
                }
                else
                {
                    const double v359 = (v353 - 1.0);
                    v360 = v359;
                }

                v361 = v161;
                v362 = v163;
                v363 = v355;
                v364 = v360;
            }
            else
            {
                v361 = v161;
                v362 = v162;
                v363 = v258;
                v364 = v353;
            }

            unsigned v367;
            if (std::get<0>(v2[2]))
            {
                const bool v365 = (std::get<1>(std::get<1>(v2[2])) == true);
                unsigned v366;
                if (v365)
                {
                    v366 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[2]))];
                }
                else
                {
                    v366 = 0u;
                }

                v367 = v366;
            }
            else
            {
                v367 = 0u;
            }

            size_t v408;
            size_t v409;
            if (v367 == 0u)
            {
                v408 = 1;
                v409 = 1;
            }
            else
            {
                size_t v404;
                size_t v405;
                if (v367 == 1u)
                {
                    v404 = 1;
                    v405 = 1;
                }
                else
                {
                    size_t v400;
                    size_t v401;
                    if (v367 == 2u)
                    {
                        v400 = 3;
                        v401 = 2;
                    }
                    else
                    {
                        size_t v396;
                        size_t v397;
                        if (v367 == 3u)
                        {
                            v396 = 5;
                            v397 = 4;
                        }
                        else
                        {
                            size_t v392;
                            size_t v393;
                            if (v367 == 4u)
                            {
                                v392 = 4;
                                v393 = 3;
                            }
                            else
                            {
                                size_t v388;
                                size_t v389;
                                if (v367 == 5u)
                                {
                                    v388 = 6;
                                    v389 = 5;
                                }
                                else
                                {
                                    size_t v384;
                                    size_t v385;
                                    if (v367 == 6u)
                                    {
                                        v384 = 9;
                                        v385 = 8;
                                    }
                                    else
                                    {
                                        size_t v380;
                                        size_t v381;
                                        if (v367 == 7u)
                                        {
                                            v380 = 16;
                                            v381 = 15;
                                        }
                                        else
                                        {
                                            size_t v376;
                                            size_t v377;
                                            if (v367 == 8u)
                                            {
                                                v376 = 7;
                                                v377 = 4;
                                            }
                                            else
                                            {
                                                size_t v372;
                                                size_t v373;
                                                if (v367 == 9u)
                                                {
                                                    v372 = 11;
                                                    v373 = 8;
                                                }
                                                else
                                                {
                                                    size_t v368;
                                                    size_t v369;
                                                    if (v367 == 10u)
                                                    {
                                                        v368 = 13;
                                                        v369 = 8;
                                                    }
                                                    else
                                                    {
                                                        v368 = 31;
                                                        v369 = 16;
                                                    }

                                                    v372 = v368;
                                                    v373 = v369;
                                                }

                                                v376 = v372;
                                                v377 = v373;
                                            }

                                            v380 = v376;
                                            v381 = v377;
                                        }

                                        v384 = v380;
                                        v385 = v381;
                                    }

                                    v388 = v384;
                                    v389 = v385;
                                }

                                v392 = v388;
                                v393 = v389;
                            }

                            v396 = v392;
                            v397 = v393;
                        }

                        v400 = v396;
                        v401 = v397;
                    }

                    v404 = v400;
                    v405 = v401;
                }

                v408 = v404;
                v409 = v405;
            }

            unsigned v414;
            if (std::get<0>(v2[3]))
            {
                const bool v412 = (std::get<1>(std::get<1>(v2[3])) == true);
                unsigned v413;
                if (v412)
                {
                    v413 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[3]))];
                }
                else
                {
                    v413 = 0u;
                }

                v414 = v413;
            }
            else
            {
                v414 = 0u;
            }

            size_t v455;
            size_t v456;
            if (v414 == 0u)
            {
                v455 = 1;
                v456 = 1;
            }
            else
            {
                size_t v451;
                size_t v452;
                if (v414 == 1u)
                {
                    v451 = 1;
                    v452 = 1;
                }
                else
                {
                    size_t v447;
                    size_t v448;
                    if (v414 == 2u)
                    {
                        v447 = 3;
                        v448 = 2;
                    }
                    else
                    {
                        size_t v443;
                        size_t v444;
                        if (v414 == 3u)
                        {
                            v443 = 5;
                            v444 = 4;
                        }
                        else
                        {
                            size_t v439;
                            size_t v440;
                            if (v414 == 4u)
                            {
                                v439 = 4;
                                v440 = 3;
                            }
                            else
                            {
                                size_t v435;
                                size_t v436;
                                if (v414 == 5u)
                                {
                                    v435 = 6;
                                    v436 = 5;
                                }
                                else
                                {
                                    size_t v431;
                                    size_t v432;
                                    if (v414 == 6u)
                                    {
                                        v431 = 9;
                                        v432 = 8;
                                    }
                                    else
                                    {
                                        size_t v427;
                                        size_t v428;
                                        if (v414 == 7u)
                                        {
                                            v427 = 16;
                                            v428 = 15;
                                        }
                                        else
                                        {
                                            size_t v423;
                                            size_t v424;
                                            if (v414 == 8u)
                                            {
                                                v423 = 7;
                                                v424 = 4;
                                            }
                                            else
                                            {
                                                size_t v419;
                                                size_t v420;
                                                if (v414 == 9u)
                                                {
                                                    v419 = 11;
                                                    v420 = 8;
                                                }
                                                else
                                                {
                                                    size_t v415;
                                                    size_t v416;
                                                    if (v414 == 10u)
                                                    {
                                                        v415 = 13;
                                                        v416 = 8;
                                                    }
                                                    else
                                                    {
                                                        v415 = 31;
                                                        v416 = 16;
                                                    }

                                                    v419 = v415;
                                                    v420 = v416;
                                                }

                                                v423 = v419;
                                                v424 = v420;
                                            }

                                            v427 = v423;
                                            v428 = v424;
                                        }

                                        v431 = v427;
                                        v432 = v428;
                                    }

                                    v435 = v431;
                                    v436 = v432;
                                }

                                v439 = v435;
                                v440 = v436;
                            }

                            v443 = v439;
                            v444 = v440;
                        }

                        v447 = v443;
                        v448 = v444;
                    }

                    v451 = v447;
                    v452 = v448;
                }

                v455 = v451;
                v456 = v452;
            }

            const size_t v459 = (static_cast<size_t>(v408) * static_cast<size_t>(v455));
            const size_t v460 = (static_cast<size_t>(v409) * static_cast<size_t>(v456));
            const size_t v461 = (v460 + v460);
            unsigned v464;
            if (std::get<0>(v2[2]))
            {
                const bool v462 = (std::get<1>(std::get<1>(v2[2])) == true);
                unsigned v463;
                if (v462)
                {
                    v463 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[2]))];
                }
                else
                {
                    v463 = 0u;
                }

                v464 = v463;
            }
            else
            {
                v464 = 0u;
            }

            size_t v507;
            if (v464 == 0u)
            {
                v507 = 0;
            }
            else
            {
                size_t v503;
                if (v464 == 1u)
                {
                    v503 = 1;
                }
                else
                {
                    size_t v499;
                    if (v464 == 2u)
                    {
                        v499 = 0;
                    }
                    else
                    {
                        size_t v495;
                        if (v464 == 3u)
                        {
                            v495 = 0;
                        }
                        else
                        {
                            size_t v491;
                            if (v464 == 4u)
                            {
                                v491 = 0;
                            }
                            else
                            {
                                size_t v487;
                                if (v464 == 5u)
                                {
                                    v487 = 0;
                                }
                                else
                                {
                                    size_t v483;
                                    if (v464 == 6u)
                                    {
                                        v483 = 0;
                                    }
                                    else
                                    {
                                        size_t v479;
                                        if (v464 == 7u)
                                        {
                                            v479 = 0;
                                        }
                                        else
                                        {
                                            size_t v475;
                                            if (v464 == 8u)
                                            {
                                                v475 = 0;
                                            }
                                            else
                                            {
                                                size_t v471;
                                                if (v464 == 9u)
                                                {
                                                    v471 = 0;
                                                }
                                                else
                                                {
                                                    size_t v467;
                                                    if (v464 == 10u)
                                                    {
                                                        v467 = 0;
                                                    }
                                                    else
                                                    {
                                                        v467 = 0;
                                                    }

                                                    v471 = v467;
                                                }

                                                v475 = v471;
                                            }

                                            v479 = v475;
                                        }

                                        v483 = v479;
                                    }

                                    v487 = v483;
                                }

                                v491 = v487;
                            }

                            v495 = v491;
                        }

                        v499 = v495;
                    }

                    v503 = v499;
                }

                v507 = v503;
            }

            unsigned v511;
            if (std::get<0>(v2[3]))
            {
                const bool v509 = (std::get<1>(std::get<1>(v2[3])) == true);
                unsigned v510;
                if (v509)
                {
                    v510 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[3]))];
                }
                else
                {
                    v510 = 0u;
                }

                v511 = v510;
            }
            else
            {
                v511 = 0u;
            }

            size_t v554;
            if (v511 == 0u)
            {
                v554 = 0;
            }
            else
            {
                size_t v550;
                if (v511 == 1u)
                {
                    v550 = 1;
                }
                else
                {
                    size_t v546;
                    if (v511 == 2u)
                    {
                        v546 = 0;
                    }
                    else
                    {
                        size_t v542;
                        if (v511 == 3u)
                        {
                            v542 = 0;
                        }
                        else
                        {
                            size_t v538;
                            if (v511 == 4u)
                            {
                                v538 = 0;
                            }
                            else
                            {
                                size_t v534;
                                if (v511 == 5u)
                                {
                                    v534 = 0;
                                }
                                else
                                {
                                    size_t v530;
                                    if (v511 == 6u)
                                    {
                                        v530 = 0;
                                    }
                                    else
                                    {
                                        size_t v526;
                                        if (v511 == 7u)
                                        {
                                            v526 = 0;
                                        }
                                        else
                                        {
                                            size_t v522;
                                            if (v511 == 8u)
                                            {
                                                v522 = 0;
                                            }
                                            else
                                            {
                                                size_t v518;
                                                if (v511 == 9u)
                                                {
                                                    v518 = 0;
                                                }
                                                else
                                                {
                                                    size_t v514;
                                                    if (v511 == 10u)
                                                    {
                                                        v514 = 0;
                                                    }
                                                    else
                                                    {
                                                        v514 = 0;
                                                    }

                                                    v518 = v514;
                                                }

                                                v522 = v518;
                                            }

                                            v526 = v522;
                                        }

                                        v530 = v526;
                                    }

                                    v534 = v530;
                                }

                                v538 = v534;
                            }

                            v542 = v538;
                        }

                        v546 = v542;
                    }

                    v550 = v546;
                }

                v554 = v550;
            }

            const size_t v556 = (v507 + v554);
            unsigned v559;
            if (std::get<0>(v2[2]))
            {
                const bool v557 = (std::get<1>(std::get<1>(v2[2])) == true);
                unsigned v558;
                if (v557)
                {
                    v558 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[2]))];
                }
                else
                {
                    v558 = 0u;
                }

                v559 = v558;
            }
            else
            {
                v559 = 0u;
            }

            double v603;
            if (v559 == 0u)
            {
                v603 = 0.0;
            }
            else
            {
                double v599;
                if (v559 == 1u)
                {
                    v599 = 0.0;
                }
                else
                {
                    double v595;
                    if (v559 == 2u)
                    {
                        v595 = 0x12b803473f7ad1p-53;
                    }
                    else
                    {
                        double v591;
                        if (v559 == 3u)
                        {
                            v591 = 0x149a784bcd1b8bp-54;
                        }
                        else
                        {
                            double v587;
                            if (v559 == 4u)
                            {
                                v587 = 0x1a8ff971810a5ep-54;
                            }
                            else
                            {
                                double v583;
                                if (v559 == 5u)
                                {
                                    v583 = 0x10d58e42b1da17p-54;
                                }
                                else
                                {
                                    double v579;
                                    if (v559 == 6u)
                                    {
                                        v579 = 0x15c01a39fbd688p-55;
                                    }
                                    else
                                    {
                                        double v575;
                                        if (v559 == 7u)
                                        {
                                            v575 = 0x17d60496cfbb4cp-56;
                                        }
                                        else
                                        {
                                            double v571;
                                            if (v559 == 8u)
                                            {
                                                v571 = 0x19d5d9fd5010b3p-53;
                                            }
                                            else
                                            {
                                                double v567;
                                                if (v559 == 9u)
                                                {
                                                    v567 = 0x1d6753e032ea0fp-54;
                                                }
                                                else
                                                {
                                                    double v563;
                                                    if (v559 == 10u)
                                                    {
                                                        v563 = 0x166a008e4788ccp-53;
                                                    }
                                                    else
                                                    {
                                                        v563 = 0x1e88c6b3626a73p-53;
                                                    }

                                                    v567 = v563;
                                                }

                                                v571 = v567;
                                            }

                                            v575 = v571;
                                        }

                                        v579 = v575;
                                    }

                                    v583 = v579;
                                }

                                v587 = v583;
                            }

                            v591 = v587;
                        }

                        v595 = v591;
                    }

                    v599 = v595;
                }

                v603 = v599;
            }

            unsigned v606;
            if (std::get<0>(v2[3]))
            {
                const bool v604 = (std::get<1>(std::get<1>(v2[3])) == true);
                unsigned v605;
                if (v604)
                {
                    v605 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[3]))];
                }
                else
                {
                    v605 = 0u;
                }

                v606 = v605;
            }
            else
            {
                v606 = 0u;
            }

            double v650;
            if (v606 == 0u)
            {
                v650 = 0.0;
            }
            else
            {
                double v646;
                if (v606 == 1u)
                {
                    v646 = 0.0;
                }
                else
                {
                    double v642;
                    if (v606 == 2u)
                    {
                        v642 = 0x12b803473f7ad1p-53;
                    }
                    else
                    {
                        double v638;
                        if (v606 == 3u)
                        {
                            v638 = 0x149a784bcd1b8bp-54;
                        }
                        else
                        {
                            double v634;
                            if (v606 == 4u)
                            {
                                v634 = 0x1a8ff971810a5ep-54;
                            }
                            else
                            {
                                double v630;
                                if (v606 == 5u)
                                {
                                    v630 = 0x10d58e42b1da17p-54;
                                }
                                else
                                {
                                    double v626;
                                    if (v606 == 6u)
                                    {
                                        v626 = 0x15c01a39fbd688p-55;
                                    }
                                    else
                                    {
                                        double v622;
                                        if (v606 == 7u)
                                        {
                                            v622 = 0x17d60496cfbb4cp-56;
                                        }
                                        else
                                        {
                                            double v618;
                                            if (v606 == 8u)
                                            {
                                                v618 = 0x19d5d9fd5010b3p-53;
                                            }
                                            else
                                            {
                                                double v614;
                                                if (v606 == 9u)
                                                {
                                                    v614 = 0x1d6753e032ea0fp-54;
                                                }
                                                else
                                                {
                                                    double v610;
                                                    if (v606 == 10u)
                                                    {
                                                        v610 = 0x166a008e4788ccp-53;
                                                    }
                                                    else
                                                    {
                                                        v610 = 0x1e88c6b3626a73p-53;
                                                    }

                                                    v614 = v610;
                                                }

                                                v618 = v614;
                                            }

                                            v622 = v618;
                                        }

                                        v626 = v622;
                                    }

                                    v630 = v626;
                                }

                                v634 = v630;
                            }

                            v638 = v634;
                        }

                        v642 = v638;
                    }

                    v646 = v642;
                }

                v650 = v646;
            }

            const double v651 = (v603 + v650);
            const bool v652 = (v461 <= v459);
            size_t v659;
            size_t v660;
            size_t v661;
            double v662;
            if (v652)
            {
                const size_t v653 = (v556 + 1);
                const bool v654 = (v459 == v461);
                bool v655;
                if (v654)
                {
                    v655 = true;
                }
                else
                {
                    v655 = false;
                }

                const bool v656 = (v655 == true);
                double v658;
                if (v656)
                {
                    v658 = 0.0;
                }
                else
                {
                    const double v657 = (v651 - 1.0);
                    v658 = v657;
                }

                v659 = v459;
                v660 = v461;
                v661 = v653;
                v662 = v658;
            }
            else
            {
                v659 = v459;
                v660 = v460;
                v661 = v556;
                v662 = v651;
            }

            unsigned v665;
            if (std::get<0>(v2[4]))
            {
                const bool v663 = (std::get<1>(std::get<1>(v2[4])) == true);
                unsigned v664;
                if (v663)
                {
                    v664 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[4]))];
                }
                else
                {
                    v664 = 0u;
                }

                v665 = v664;
            }
            else
            {
                v665 = 0u;
            }

            size_t v706;
            size_t v707;
            if (v665 == 0u)
            {
                v706 = 1;
                v707 = 1;
            }
            else
            {
                size_t v702;
                size_t v703;
                if (v665 == 1u)
                {
                    v702 = 1;
                    v703 = 1;
                }
                else
                {
                    size_t v698;
                    size_t v699;
                    if (v665 == 2u)
                    {
                        v698 = 3;
                        v699 = 2;
                    }
                    else
                    {
                        size_t v694;
                        size_t v695;
                        if (v665 == 3u)
                        {
                            v694 = 5;
                            v695 = 4;
                        }
                        else
                        {
                            size_t v690;
                            size_t v691;
                            if (v665 == 4u)
                            {
                                v690 = 4;
                                v691 = 3;
                            }
                            else
                            {
                                size_t v686;
                                size_t v687;
                                if (v665 == 5u)
                                {
                                    v686 = 6;
                                    v687 = 5;
                                }
                                else
                                {
                                    size_t v682;
                                    size_t v683;
                                    if (v665 == 6u)
                                    {
                                        v682 = 9;
                                        v683 = 8;
                                    }
                                    else
                                    {
                                        size_t v678;
                                        size_t v679;
                                        if (v665 == 7u)
                                        {
                                            v678 = 16;
                                            v679 = 15;
                                        }
                                        else
                                        {
                                            size_t v674;
                                            size_t v675;
                                            if (v665 == 8u)
                                            {
                                                v674 = 7;
                                                v675 = 4;
                                            }
                                            else
                                            {
                                                size_t v670;
                                                size_t v671;
                                                if (v665 == 9u)
                                                {
                                                    v670 = 11;
                                                    v671 = 8;
                                                }
                                                else
                                                {
                                                    size_t v666;
                                                    size_t v667;
                                                    if (v665 == 10u)
                                                    {
                                                        v666 = 13;
                                                        v667 = 8;
                                                    }
                                                    else
                                                    {
                                                        v666 = 31;
                                                        v667 = 16;
                                                    }

                                                    v670 = v666;
                                                    v671 = v667;
                                                }

                                                v674 = v670;
                                                v675 = v671;
                                            }

                                            v678 = v674;
                                            v679 = v675;
                                        }

                                        v682 = v678;
                                        v683 = v679;
                                    }

                                    v686 = v682;
                                    v687 = v683;
                                }

                                v690 = v686;
                                v691 = v687;
                            }

                            v694 = v690;
                            v695 = v691;
                        }

                        v698 = v694;
                        v699 = v695;
                    }

                    v702 = v698;
                    v703 = v699;
                }

                v706 = v702;
                v707 = v703;
            }

            unsigned v712;
            if (std::get<0>(v2[5]))
            {
                const bool v710 = (std::get<1>(std::get<1>(v2[5])) == true);
                unsigned v711;
                if (v710)
                {
                    v711 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[5]))];
                }
                else
                {
                    v711 = 0u;
                }

                v712 = v711;
            }
            else
            {
                v712 = 0u;
            }

            size_t v753;
            size_t v754;
            if (v712 == 0u)
            {
                v753 = 1;
                v754 = 1;
            }
            else
            {
                size_t v749;
                size_t v750;
                if (v712 == 1u)
                {
                    v749 = 1;
                    v750 = 1;
                }
                else
                {
                    size_t v745;
                    size_t v746;
                    if (v712 == 2u)
                    {
                        v745 = 3;
                        v746 = 2;
                    }
                    else
                    {
                        size_t v741;
                        size_t v742;
                        if (v712 == 3u)
                        {
                            v741 = 5;
                            v742 = 4;
                        }
                        else
                        {
                            size_t v737;
                            size_t v738;
                            if (v712 == 4u)
                            {
                                v737 = 4;
                                v738 = 3;
                            }
                            else
                            {
                                size_t v733;
                                size_t v734;
                                if (v712 == 5u)
                                {
                                    v733 = 6;
                                    v734 = 5;
                                }
                                else
                                {
                                    size_t v729;
                                    size_t v730;
                                    if (v712 == 6u)
                                    {
                                        v729 = 9;
                                        v730 = 8;
                                    }
                                    else
                                    {
                                        size_t v725;
                                        size_t v726;
                                        if (v712 == 7u)
                                        {
                                            v725 = 16;
                                            v726 = 15;
                                        }
                                        else
                                        {
                                            size_t v721;
                                            size_t v722;
                                            if (v712 == 8u)
                                            {
                                                v721 = 7;
                                                v722 = 4;
                                            }
                                            else
                                            {
                                                size_t v717;
                                                size_t v718;
                                                if (v712 == 9u)
                                                {
                                                    v717 = 11;
                                                    v718 = 8;
                                                }
                                                else
                                                {
                                                    size_t v713;
                                                    size_t v714;
                                                    if (v712 == 10u)
                                                    {
                                                        v713 = 13;
                                                        v714 = 8;
                                                    }
                                                    else
                                                    {
                                                        v713 = 31;
                                                        v714 = 16;
                                                    }

                                                    v717 = v713;
                                                    v718 = v714;
                                                }

                                                v721 = v717;
                                                v722 = v718;
                                            }

                                            v725 = v721;
                                            v726 = v722;
                                        }

                                        v729 = v725;
                                        v730 = v726;
                                    }

                                    v733 = v729;
                                    v734 = v730;
                                }

                                v737 = v733;
                                v738 = v734;
                            }

                            v741 = v737;
                            v742 = v738;
                        }

                        v745 = v741;
                        v746 = v742;
                    }

                    v749 = v745;
                    v750 = v746;
                }

                v753 = v749;
                v754 = v750;
            }

            const size_t v757 = (static_cast<size_t>(v706) * static_cast<size_t>(v753));
            const size_t v758 = (static_cast<size_t>(v707) * static_cast<size_t>(v754));
            const size_t v759 = (v758 + v758);
            unsigned v762;
            if (std::get<0>(v2[4]))
            {
                const bool v760 = (std::get<1>(std::get<1>(v2[4])) == true);
                unsigned v761;
                if (v760)
                {
                    v761 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[4]))];
                }
                else
                {
                    v761 = 0u;
                }

                v762 = v761;
            }
            else
            {
                v762 = 0u;
            }

            size_t v805;
            if (v762 == 0u)
            {
                v805 = 0;
            }
            else
            {
                size_t v801;
                if (v762 == 1u)
                {
                    v801 = 1;
                }
                else
                {
                    size_t v797;
                    if (v762 == 2u)
                    {
                        v797 = 0;
                    }
                    else
                    {
                        size_t v793;
                        if (v762 == 3u)
                        {
                            v793 = 0;
                        }
                        else
                        {
                            size_t v789;
                            if (v762 == 4u)
                            {
                                v789 = 0;
                            }
                            else
                            {
                                size_t v785;
                                if (v762 == 5u)
                                {
                                    v785 = 0;
                                }
                                else
                                {
                                    size_t v781;
                                    if (v762 == 6u)
                                    {
                                        v781 = 0;
                                    }
                                    else
                                    {
                                        size_t v777;
                                        if (v762 == 7u)
                                        {
                                            v777 = 0;
                                        }
                                        else
                                        {
                                            size_t v773;
                                            if (v762 == 8u)
                                            {
                                                v773 = 0;
                                            }
                                            else
                                            {
                                                size_t v769;
                                                if (v762 == 9u)
                                                {
                                                    v769 = 0;
                                                }
                                                else
                                                {
                                                    size_t v765;
                                                    if (v762 == 10u)
                                                    {
                                                        v765 = 0;
                                                    }
                                                    else
                                                    {
                                                        v765 = 0;
                                                    }

                                                    v769 = v765;
                                                }

                                                v773 = v769;
                                            }

                                            v777 = v773;
                                        }

                                        v781 = v777;
                                    }

                                    v785 = v781;
                                }

                                v789 = v785;
                            }

                            v793 = v789;
                        }

                        v797 = v793;
                    }

                    v801 = v797;
                }

                v805 = v801;
            }

            unsigned v809;
            if (std::get<0>(v2[5]))
            {
                const bool v807 = (std::get<1>(std::get<1>(v2[5])) == true);
                unsigned v808;
                if (v807)
                {
                    v808 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[5]))];
                }
                else
                {
                    v808 = 0u;
                }

                v809 = v808;
            }
            else
            {
                v809 = 0u;
            }

            size_t v852;
            if (v809 == 0u)
            {
                v852 = 0;
            }
            else
            {
                size_t v848;
                if (v809 == 1u)
                {
                    v848 = 1;
                }
                else
                {
                    size_t v844;
                    if (v809 == 2u)
                    {
                        v844 = 0;
                    }
                    else
                    {
                        size_t v840;
                        if (v809 == 3u)
                        {
                            v840 = 0;
                        }
                        else
                        {
                            size_t v836;
                            if (v809 == 4u)
                            {
                                v836 = 0;
                            }
                            else
                            {
                                size_t v832;
                                if (v809 == 5u)
                                {
                                    v832 = 0;
                                }
                                else
                                {
                                    size_t v828;
                                    if (v809 == 6u)
                                    {
                                        v828 = 0;
                                    }
                                    else
                                    {
                                        size_t v824;
                                        if (v809 == 7u)
                                        {
                                            v824 = 0;
                                        }
                                        else
                                        {
                                            size_t v820;
                                            if (v809 == 8u)
                                            {
                                                v820 = 0;
                                            }
                                            else
                                            {
                                                size_t v816;
                                                if (v809 == 9u)
                                                {
                                                    v816 = 0;
                                                }
                                                else
                                                {
                                                    size_t v812;
                                                    if (v809 == 10u)
                                                    {
                                                        v812 = 0;
                                                    }
                                                    else
                                                    {
                                                        v812 = 0;
                                                    }

                                                    v816 = v812;
                                                }

                                                v820 = v816;
                                            }

                                            v824 = v820;
                                        }

                                        v828 = v824;
                                    }

                                    v832 = v828;
                                }

                                v836 = v832;
                            }

                            v840 = v836;
                        }

                        v844 = v840;
                    }

                    v848 = v844;
                }

                v852 = v848;
            }

            const size_t v854 = (v805 + v852);
            unsigned v857;
            if (std::get<0>(v2[4]))
            {
                const bool v855 = (std::get<1>(std::get<1>(v2[4])) == true);
                unsigned v856;
                if (v855)
                {
                    v856 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[4]))];
                }
                else
                {
                    v856 = 0u;
                }

                v857 = v856;
            }
            else
            {
                v857 = 0u;
            }

            double v901;
            if (v857 == 0u)
            {
                v901 = 0.0;
            }
            else
            {
                double v897;
                if (v857 == 1u)
                {
                    v897 = 0.0;
                }
                else
                {
                    double v893;
                    if (v857 == 2u)
                    {
                        v893 = 0x12b803473f7ad1p-53;
                    }
                    else
                    {
                        double v889;
                        if (v857 == 3u)
                        {
                            v889 = 0x149a784bcd1b8bp-54;
                        }
                        else
                        {
                            double v885;
                            if (v857 == 4u)
                            {
                                v885 = 0x1a8ff971810a5ep-54;
                            }
                            else
                            {
                                double v881;
                                if (v857 == 5u)
                                {
                                    v881 = 0x10d58e42b1da17p-54;
                                }
                                else
                                {
                                    double v877;
                                    if (v857 == 6u)
                                    {
                                        v877 = 0x15c01a39fbd688p-55;
                                    }
                                    else
                                    {
                                        double v873;
                                        if (v857 == 7u)
                                        {
                                            v873 = 0x17d60496cfbb4cp-56;
                                        }
                                        else
                                        {
                                            double v869;
                                            if (v857 == 8u)
                                            {
                                                v869 = 0x19d5d9fd5010b3p-53;
                                            }
                                            else
                                            {
                                                double v865;
                                                if (v857 == 9u)
                                                {
                                                    v865 = 0x1d6753e032ea0fp-54;
                                                }
                                                else
                                                {
                                                    double v861;
                                                    if (v857 == 10u)
                                                    {
                                                        v861 = 0x166a008e4788ccp-53;
                                                    }
                                                    else
                                                    {
                                                        v861 = 0x1e88c6b3626a73p-53;
                                                    }

                                                    v865 = v861;
                                                }

                                                v869 = v865;
                                            }

                                            v873 = v869;
                                        }

                                        v877 = v873;
                                    }

                                    v881 = v877;
                                }

                                v885 = v881;
                            }

                            v889 = v885;
                        }

                        v893 = v889;
                    }

                    v897 = v893;
                }

                v901 = v897;
            }

            unsigned v904;
            if (std::get<0>(v2[5]))
            {
                const bool v902 = (std::get<1>(std::get<1>(v2[5])) == true);
                unsigned v903;
                if (v902)
                {
                    v903 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[5]))];
                }
                else
                {
                    v903 = 0u;
                }

                v904 = v903;
            }
            else
            {
                v904 = 0u;
            }

            double v948;
            if (v904 == 0u)
            {
                v948 = 0.0;
            }
            else
            {
                double v944;
                if (v904 == 1u)
                {
                    v944 = 0.0;
                }
                else
                {
                    double v940;
                    if (v904 == 2u)
                    {
                        v940 = 0x12b803473f7ad1p-53;
                    }
                    else
                    {
                        double v936;
                        if (v904 == 3u)
                        {
                            v936 = 0x149a784bcd1b8bp-54;
                        }
                        else
                        {
                            double v932;
                            if (v904 == 4u)
                            {
                                v932 = 0x1a8ff971810a5ep-54;
                            }
                            else
                            {
                                double v928;
                                if (v904 == 5u)
                                {
                                    v928 = 0x10d58e42b1da17p-54;
                                }
                                else
                                {
                                    double v924;
                                    if (v904 == 6u)
                                    {
                                        v924 = 0x15c01a39fbd688p-55;
                                    }
                                    else
                                    {
                                        double v920;
                                        if (v904 == 7u)
                                        {
                                            v920 = 0x17d60496cfbb4cp-56;
                                        }
                                        else
                                        {
                                            double v916;
                                            if (v904 == 8u)
                                            {
                                                v916 = 0x19d5d9fd5010b3p-53;
                                            }
                                            else
                                            {
                                                double v912;
                                                if (v904 == 9u)
                                                {
                                                    v912 = 0x1d6753e032ea0fp-54;
                                                }
                                                else
                                                {
                                                    double v908;
                                                    if (v904 == 10u)
                                                    {
                                                        v908 = 0x166a008e4788ccp-53;
                                                    }
                                                    else
                                                    {
                                                        v908 = 0x1e88c6b3626a73p-53;
                                                    }

                                                    v912 = v908;
                                                }

                                                v916 = v912;
                                            }

                                            v920 = v916;
                                        }

                                        v924 = v920;
                                    }

                                    v928 = v924;
                                }

                                v932 = v928;
                            }

                            v936 = v932;
                        }

                        v940 = v936;
                    }

                    v944 = v940;
                }

                v948 = v944;
            }

            const double v949 = (v901 + v948);
            const bool v950 = (v759 <= v757);
            size_t v957;
            size_t v958;
            size_t v959;
            double v960;
            if (v950)
            {
                const size_t v951 = (v854 + 1);
                const bool v952 = (v757 == v759);
                bool v953;
                if (v952)
                {
                    v953 = true;
                }
                else
                {
                    v953 = false;
                }

                const bool v954 = (v953 == true);
                double v956;
                if (v954)
                {
                    v956 = 0.0;
                }
                else
                {
                    const double v955 = (v949 - 1.0);
                    v956 = v955;
                }

                v957 = v757;
                v958 = v759;
                v959 = v951;
                v960 = v956;
            }
            else
            {
                v957 = v757;
                v958 = v758;
                v959 = v854;
                v960 = v949;
            }

            const size_t v961 = (static_cast<size_t>(v361) * static_cast<size_t>(v659));
            const size_t v962 = (static_cast<size_t>(v362) * static_cast<size_t>(v660));
            const size_t v963 = (v962 + v962);
            const bool v966 = (v963 <= v961);
            size_t v973;
            size_t v974;
            if (v966)
            {
                const bool v968 = (v961 == v963);
                bool v969;
                if (v968)
                {
                    v969 = true;
                }
                else
                {
                    v969 = false;
                }

                const bool v970 = (v969 == true);
                if (v970)
                {
                }
                else
                {
                }

                v973 = v961;
                v974 = v963;
            }
            else
            {
                v973 = v961;
                v974 = v962;
            }

            const size_t v977 = (static_cast<size_t>(v973) * static_cast<size_t>(v957));
            const size_t v978 = (static_cast<size_t>(v974) * static_cast<size_t>(v958));
            const size_t v979 = (v978 + v978);
            const size_t v980 = (static_cast<size_t>(v361) * static_cast<size_t>(v659));
            const size_t v981 = (static_cast<size_t>(v362) * static_cast<size_t>(v660));
            const size_t v982 = (v981 + v981);
            const size_t v983 = (v363 + v661);
            const bool v985 = (v982 <= v980);
            size_t v994;
            if (v985)
            {
                const size_t v986 = (v983 + 1);
                const bool v987 = (v980 == v982);
                bool v988;
                if (v987)
                {
                    v988 = true;
                }
                else
                {
                    v988 = false;
                }

                const bool v989 = (v988 == true);
                if (v989)
                {
                }
                else
                {
                }

                v994 = v986;
            }
            else
            {
                v994 = v983;
            }

            const size_t v996 = (v994 + v959);
            const size_t v997 = (static_cast<size_t>(v361) * static_cast<size_t>(v659));
            const size_t v998 = (static_cast<size_t>(v362) * static_cast<size_t>(v660));
            const size_t v999 = (v998 + v998);
            const double v1001 = (v364 + v662);
            const bool v1002 = (v999 <= v997);
            double v1012;
            if (v1002)
            {
                const bool v1004 = (v997 == v999);
                bool v1005;
                if (v1004)
                {
                    v1005 = true;
                }
                else
                {
                    v1005 = false;
                }

                const bool v1006 = (v1005 == true);
                double v1008;
                if (v1006)
                {
                    v1008 = 0.0;
                }
                else
                {
                    const double v1007 = (v1001 - 1.0);
                    v1008 = v1007;
                }

                v1012 = v1008;
            }
            else
            {
                v1012 = v1001;
            }

            const double v1013 = (v1012 + v960);
            const bool v1014 = (v979 <= v977);
            size_t v1021;
            size_t v1022;
            size_t v1023;
            double v1024;
            if (v1014)
            {
                const size_t v1015 = (v996 + 1);
                const bool v1016 = (v977 == v979);
                bool v1017;
                if (v1016)
                {
                    v1017 = true;
                }
                else
                {
                    v1017 = false;
                }

                const bool v1018 = (v1017 == true);
                double v1020;
                if (v1018)
                {
                    v1020 = 0.0;
                }
                else
                {
                    const double v1019 = (v1013 - 1.0);
                    v1020 = v1019;
                }

                v1021 = v977;
                v1022 = v979;
                v1023 = v1015;
                v1024 = v1020;
            }
            else
            {
                v1021 = v977;
                v1022 = v978;
                v1023 = v996;
                v1024 = v1013;
            }

            std::get<0>(std::get<0>(v0[v1]))[0] = v44[0];
            std::get<0>(std::get<0>(v0[v1]))[1] = v44[1];
            std::get<0>(std::get<0>(v0[v1]))[2] = v44[2];
            std::get<1>(std::get<0>(v0[v1]))[0] = v56[0];
            std::get<1>(std::get<0>(v0[v1]))[1] = v56[1];
            std::get<1>(std::get<0>(v0[v1]))[2] = v56[2];
            std::get<0>(std::get<0>(std::get<1>(v0[v1]))) = v1021;
            std::get<1>(std::get<0>(std::get<1>(v0[v1]))) = v1022;
            std::get<1>(std::get<1>(v0[v1])) = v1023;
            std::get<2>(std::get<1>(v0[v1])) = v1024;
        }

        std::array<size_t, 64> v1025;
        for (std::size_t v1026 = 0; v1026 < 64; ++v1026)
        {
            v1025[v1026] = v1026;
        }

        [[maybe_unused]] std::array<size_t, 64> loop_v1027;
        loop_v1027 = v1025;
        for (std::size_t v1028 = 0; v1028 < 64; ++v1028)
        {
            [[maybe_unused]] unsigned char loop_v1029;
            loop_v1029 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1030 = 0; v1030 < 64; ++v1030)
            {
                const bool v1031 = (v1030 < v1028);
                bool v1059;
                if (v1031)
                {
                    const std::int64_t v1032 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1028])));
                    const std::int64_t v1033 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1030])));
                    const bool v1034 = (v1032 == v1033);
                    bool v1035;
                    if (v1034)
                    {
                        v1035 = true;
                    }
                    else
                    {
                        v1035 = false;
                    }

                    bool v1044;
                    if (v1035)
                    {
                        const size_t v1036 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(v0[v1028])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(v0[v1030])))));
                        const size_t v1037 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(v0[v1030])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(v0[v1028])))));
                        const bool v1038 = (v1036 < v1037);
                        bool v1039;
                        if (v1038)
                        {
                            v1039 = true;
                        }
                        else
                        {
                            v1039 = false;
                        }

                        v1044 = v1039;
                    }
                    else
                    {
                        const std::int64_t v1040 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1028])));
                        const std::int64_t v1041 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1030])));
                        const bool v1042 = (v1040 < v1041);
                        bool v1043;
                        if (v1042)
                        {
                            v1043 = true;
                        }
                        else
                        {
                            v1043 = false;
                        }

                        v1044 = v1043;
                    }

                    const bool v1045 = !v1044;
                    v1059 = v1045;
                }
                else
                {
                    const std::int64_t v1046 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1030])));
                    const std::int64_t v1047 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1028])));
                    const bool v1048 = (v1046 == v1047);
                    bool v1049;
                    if (v1048)
                    {
                        v1049 = true;
                    }
                    else
                    {
                        v1049 = false;
                    }

                    bool v1058;
                    if (v1049)
                    {
                        const size_t v1050 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(v0[v1030])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(v0[v1028])))));
                        const size_t v1051 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(v0[v1028])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(v0[v1030])))));
                        const bool v1052 = (v1050 < v1051);
                        bool v1053;
                        if (v1052)
                        {
                            v1053 = true;
                        }
                        else
                        {
                            v1053 = false;
                        }

                        v1058 = v1053;
                    }
                    else
                    {
                        const std::int64_t v1054 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1030])));
                        const std::int64_t v1055 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1028])));
                        const bool v1056 = (v1054 < v1055);
                        bool v1057;
                        if (v1056)
                        {
                            v1057 = true;
                        }
                        else
                        {
                            v1057 = false;
                        }

                        v1058 = v1057;
                    }

                    v1059 = v1058;
                }

                const bool v1060 = (v1059 == true);
                unsigned char v1064;
                if (v1060)
                {
                    const size_t v1061 = static_cast<size_t>(loop_v1029);
                    const size_t v1062 = (v1061 + 1);
                    const unsigned char v1063 = static_cast<unsigned char>((static_cast<unsigned long long>(v1062)) & 127ULL);
                    v1064 = v1063;
                }
                else
                {
                    v1064 = loop_v1029;
                }

                loop_v1029 = v1064;
            }

            const size_t v1065 = static_cast<size_t>(loop_v1029);
            loop_v1027[v1065] = v1028;
        }

        const std::uint8_t v1066 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1067 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1068 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1069 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1070 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1071 = static_cast<std::uint8_t>(0);
        const std::int64_t v1072 = CodegenInteger::FromIndex(0);
        const std::int64_t v1073 = CodegenInteger::FromIndex(0);
        const std::uint8_t v1074 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1075 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1076 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1077 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1078 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1079 = static_cast<std::uint8_t>(0);
        const std::int64_t v1080 = CodegenInteger::FromIndex(0);
        const std::int64_t v1081 = CodegenInteger::FromIndex(0);
        const std::uint8_t v1082 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1083 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1084 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1085 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1086 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1087 = static_cast<std::uint8_t>(0);
        const std::int64_t v1088 = CodegenInteger::FromIndex(0);
        const std::int64_t v1089 = CodegenInteger::FromIndex(0);
        const std::uint8_t v1090 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1091 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1092 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1093 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1094 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1095 = static_cast<std::uint8_t>(0);
        const std::int64_t v1096 = CodegenInteger::FromIndex(0);
        const std::int64_t v1097 = CodegenInteger::FromIndex(0);
        const std::uint8_t v1098 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1099 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1100 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1101 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1102 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1103 = static_cast<std::uint8_t>(0);
        const std::int64_t v1104 = CodegenInteger::FromIndex(0);
        const std::int64_t v1105 = CodegenInteger::FromIndex(0);
        const std::uint8_t v1106 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1107 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1108 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1109 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1110 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1111 = static_cast<std::uint8_t>(0);
        const std::int64_t v1112 = CodegenInteger::FromIndex(0);
        const std::int64_t v1113 = CodegenInteger::FromIndex(0);
        const std::uint8_t v1114 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1115 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1116 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1117 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1118 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1119 = static_cast<std::uint8_t>(0);
        const std::int64_t v1120 = CodegenInteger::FromIndex(0);
        const std::int64_t v1121 = CodegenInteger::FromIndex(0);
        const std::uint8_t v1122 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1123 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1124 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1125 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1126 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1127 = static_cast<std::uint8_t>(0);
        const std::int64_t v1128 = CodegenInteger::FromIndex(0);
        const std::int64_t v1129 = CodegenInteger::FromIndex(0);
        const std::uint8_t v1130 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1131 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1132 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1133 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1134 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1135 = static_cast<std::uint8_t>(0);
        const std::int64_t v1136 = CodegenInteger::FromIndex(0);
        const std::int64_t v1137 = CodegenInteger::FromIndex(0);
        Output output;
        output.m_logic.m_fst.m_operations[0].m_inputs[0] = input.m_matrix.m_operations[0].m_inputs[0];
        output.m_logic.m_fst.m_operations[0].m_inputs[1] = input.m_matrix.m_operations[0].m_inputs[1];
        output.m_logic.m_fst.m_operations[0].m_inputs[2] = input.m_matrix.m_operations[0].m_inputs[2];
        output.m_logic.m_fst.m_operations[0].m_inputs[3] = input.m_matrix.m_operations[0].m_inputs[3];
        output.m_logic.m_fst.m_operations[0].m_inputs[4] = input.m_matrix.m_operations[0].m_inputs[4];
        output.m_logic.m_fst.m_operations[0].m_inputs[5] = input.m_matrix.m_operations[0].m_inputs[5];
        output.m_logic.m_fst.m_operations[0].m_rhs = input.m_matrix.m_operations[0].m_rhs;
        output.m_logic.m_fst.m_operations[0].m_target = input.m_matrix.m_operations[0].m_target;
        output.m_logic.m_fst.m_operations[1].m_inputs[0] = input.m_matrix.m_operations[1].m_inputs[0];
        output.m_logic.m_fst.m_operations[1].m_inputs[1] = input.m_matrix.m_operations[1].m_inputs[1];
        output.m_logic.m_fst.m_operations[1].m_inputs[2] = input.m_matrix.m_operations[1].m_inputs[2];
        output.m_logic.m_fst.m_operations[1].m_inputs[3] = input.m_matrix.m_operations[1].m_inputs[3];
        output.m_logic.m_fst.m_operations[1].m_inputs[4] = input.m_matrix.m_operations[1].m_inputs[4];
        output.m_logic.m_fst.m_operations[1].m_inputs[5] = input.m_matrix.m_operations[1].m_inputs[5];
        output.m_logic.m_fst.m_operations[1].m_rhs = input.m_matrix.m_operations[1].m_rhs;
        output.m_logic.m_fst.m_operations[1].m_target = input.m_matrix.m_operations[1].m_target;
        output.m_logic.m_fst.m_operations[2].m_inputs[0] = input.m_matrix.m_operations[2].m_inputs[0];
        output.m_logic.m_fst.m_operations[2].m_inputs[1] = input.m_matrix.m_operations[2].m_inputs[1];
        output.m_logic.m_fst.m_operations[2].m_inputs[2] = input.m_matrix.m_operations[2].m_inputs[2];
        output.m_logic.m_fst.m_operations[2].m_inputs[3] = input.m_matrix.m_operations[2].m_inputs[3];
        output.m_logic.m_fst.m_operations[2].m_inputs[4] = input.m_matrix.m_operations[2].m_inputs[4];
        output.m_logic.m_fst.m_operations[2].m_inputs[5] = input.m_matrix.m_operations[2].m_inputs[5];
        output.m_logic.m_fst.m_operations[2].m_rhs = input.m_matrix.m_operations[2].m_rhs;
        output.m_logic.m_fst.m_operations[2].m_target = input.m_matrix.m_operations[2].m_target;
        output.m_logic.m_fst.m_operations[3].m_inputs[0] = input.m_matrix.m_operations[3].m_inputs[0];
        output.m_logic.m_fst.m_operations[3].m_inputs[1] = input.m_matrix.m_operations[3].m_inputs[1];
        output.m_logic.m_fst.m_operations[3].m_inputs[2] = input.m_matrix.m_operations[3].m_inputs[2];
        output.m_logic.m_fst.m_operations[3].m_inputs[3] = input.m_matrix.m_operations[3].m_inputs[3];
        output.m_logic.m_fst.m_operations[3].m_inputs[4] = input.m_matrix.m_operations[3].m_inputs[4];
        output.m_logic.m_fst.m_operations[3].m_inputs[5] = input.m_matrix.m_operations[3].m_inputs[5];
        output.m_logic.m_fst.m_operations[3].m_rhs = input.m_matrix.m_operations[3].m_rhs;
        output.m_logic.m_fst.m_operations[3].m_target = input.m_matrix.m_operations[3].m_target;
        output.m_logic.m_fst.m_operations[4].m_inputs[0] = input.m_matrix.m_operations[4].m_inputs[0];
        output.m_logic.m_fst.m_operations[4].m_inputs[1] = input.m_matrix.m_operations[4].m_inputs[1];
        output.m_logic.m_fst.m_operations[4].m_inputs[2] = input.m_matrix.m_operations[4].m_inputs[2];
        output.m_logic.m_fst.m_operations[4].m_inputs[3] = input.m_matrix.m_operations[4].m_inputs[3];
        output.m_logic.m_fst.m_operations[4].m_inputs[4] = input.m_matrix.m_operations[4].m_inputs[4];
        output.m_logic.m_fst.m_operations[4].m_inputs[5] = input.m_matrix.m_operations[4].m_inputs[5];
        output.m_logic.m_fst.m_operations[4].m_rhs = input.m_matrix.m_operations[4].m_rhs;
        output.m_logic.m_fst.m_operations[4].m_target = input.m_matrix.m_operations[4].m_target;
        output.m_logic.m_fst.m_operations[5].m_inputs[0] = input.m_matrix.m_operations[5].m_inputs[0];
        output.m_logic.m_fst.m_operations[5].m_inputs[1] = input.m_matrix.m_operations[5].m_inputs[1];
        output.m_logic.m_fst.m_operations[5].m_inputs[2] = input.m_matrix.m_operations[5].m_inputs[2];
        output.m_logic.m_fst.m_operations[5].m_inputs[3] = input.m_matrix.m_operations[5].m_inputs[3];
        output.m_logic.m_fst.m_operations[5].m_inputs[4] = input.m_matrix.m_operations[5].m_inputs[4];
        output.m_logic.m_fst.m_operations[5].m_inputs[5] = input.m_matrix.m_operations[5].m_inputs[5];
        output.m_logic.m_fst.m_operations[5].m_rhs = input.m_matrix.m_operations[5].m_rhs;
        output.m_logic.m_fst.m_operations[5].m_target = input.m_matrix.m_operations[5].m_target;
        output.m_logic.m_fst.m_intervals[0] = input.m_matrix.m_intervals[0];
        output.m_logic.m_fst.m_intervals[1] = input.m_matrix.m_intervals[1];
        output.m_logic.m_fst.m_intervals[2] = input.m_matrix.m_intervals[2];
        output.m_logic.m_fst.m_laneChooser[0].m_lens = input.m_matrix.m_laneChooser[0].m_lens;
        output.m_logic.m_fst.m_laneChooser[0].m_baseStrategy = input.m_matrix.m_laneChooser[0].m_baseStrategy;
        output.m_logic.m_fst.m_laneChooser[0].m_strategy = input.m_matrix.m_laneChooser[0].m_strategy;
        output.m_logic.m_fst.m_laneChooser[1].m_lens = input.m_matrix.m_laneChooser[1].m_lens;
        output.m_logic.m_fst.m_laneChooser[1].m_baseStrategy = input.m_matrix.m_laneChooser[1].m_baseStrategy;
        output.m_logic.m_fst.m_laneChooser[1].m_strategy = input.m_matrix.m_laneChooser[1].m_strategy;
        output.m_logic.m_fst.m_laneChooser[2].m_lens = input.m_matrix.m_laneChooser[2].m_lens;
        output.m_logic.m_fst.m_laneChooser[2].m_baseStrategy = input.m_matrix.m_laneChooser[2].m_baseStrategy;
        output.m_logic.m_fst.m_laneChooser[2].m_strategy = input.m_matrix.m_laneChooser[2].m_strategy;
        output.m_logic.m_snd.m_entries = v0;
        output.m_logic.m_snd.m_chooser[0].m_lens = input.m_matrix.m_laneChooser[0].m_lens;
        output.m_logic.m_snd.m_chooser[0].m_baseStrategy = input.m_matrix.m_laneChooser[0].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[0].m_strategy = input.m_matrix.m_laneChooser[0].m_strategy;
        output.m_logic.m_snd.m_chooser[1].m_lens = input.m_matrix.m_laneChooser[0].m_lens;
        output.m_logic.m_snd.m_chooser[1].m_baseStrategy = input.m_matrix.m_laneChooser[0].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[1].m_strategy = input.m_matrix.m_laneChooser[0].m_strategy;
        output.m_logic.m_snd.m_chooser[2].m_lens = input.m_matrix.m_laneChooser[0].m_lens;
        output.m_logic.m_snd.m_chooser[2].m_baseStrategy = input.m_matrix.m_laneChooser[0].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[2].m_strategy = input.m_matrix.m_laneChooser[0].m_strategy;
        output.m_logic.m_snd.m_chooser[3].m_lens = input.m_matrix.m_laneChooser[1].m_lens;
        output.m_logic.m_snd.m_chooser[3].m_baseStrategy = input.m_matrix.m_laneChooser[1].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[3].m_strategy = input.m_matrix.m_laneChooser[1].m_strategy;
        output.m_logic.m_snd.m_chooser[4].m_lens = input.m_matrix.m_laneChooser[1].m_lens;
        output.m_logic.m_snd.m_chooser[4].m_baseStrategy = input.m_matrix.m_laneChooser[1].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[4].m_strategy = input.m_matrix.m_laneChooser[1].m_strategy;
        output.m_logic.m_snd.m_chooser[5].m_lens = input.m_matrix.m_laneChooser[1].m_lens;
        output.m_logic.m_snd.m_chooser[5].m_baseStrategy = input.m_matrix.m_laneChooser[1].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[5].m_strategy = input.m_matrix.m_laneChooser[1].m_strategy;
        output.m_logic.m_snd.m_chooser[6].m_lens = input.m_matrix.m_laneChooser[2].m_lens;
        output.m_logic.m_snd.m_chooser[6].m_baseStrategy = input.m_matrix.m_laneChooser[2].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[6].m_strategy = input.m_matrix.m_laneChooser[2].m_strategy;
        output.m_logic.m_snd.m_chooser[7].m_lens = input.m_matrix.m_laneChooser[2].m_lens;
        output.m_logic.m_snd.m_chooser[7].m_baseStrategy = input.m_matrix.m_laneChooser[2].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[7].m_strategy = input.m_matrix.m_laneChooser[2].m_strategy;
        output.m_logic.m_snd.m_chooser[8].m_lens = input.m_matrix.m_laneChooser[2].m_lens;
        output.m_logic.m_snd.m_chooser[8].m_baseStrategy = input.m_matrix.m_laneChooser[2].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[8].m_strategy = input.m_matrix.m_laneChooser[2].m_strategy;
        output.m_logic.m_snd.m_pitchOrder = loop_v1027;
        output.m_heldNote[0].m_pitch.m_selectedSection.m_high[0] = v1066;
        output.m_heldNote[0].m_pitch.m_selectedSection.m_high[1] = v1067;
        output.m_heldNote[0].m_pitch.m_selectedSection.m_high[2] = v1068;
        output.m_heldNote[0].m_pitch.m_selectedSection.m_total[0] = v1069;
        output.m_heldNote[0].m_pitch.m_selectedSection.m_total[1] = v1070;
        output.m_heldNote[0].m_pitch.m_selectedSection.m_total[2] = v1071;
        output.m_heldNote[0].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[0].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[0].m_pitch.m_value.m_octave = v1072;
        output.m_heldNote[0].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[0].m_octave = v1073;
        output.m_heldNote[0].m_sourceVoice = 0;
        output.m_heldNote[1].m_pitch.m_selectedSection.m_high[0] = v1074;
        output.m_heldNote[1].m_pitch.m_selectedSection.m_high[1] = v1075;
        output.m_heldNote[1].m_pitch.m_selectedSection.m_high[2] = v1076;
        output.m_heldNote[1].m_pitch.m_selectedSection.m_total[0] = v1077;
        output.m_heldNote[1].m_pitch.m_selectedSection.m_total[1] = v1078;
        output.m_heldNote[1].m_pitch.m_selectedSection.m_total[2] = v1079;
        output.m_heldNote[1].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[1].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[1].m_pitch.m_value.m_octave = v1080;
        output.m_heldNote[1].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[1].m_octave = v1081;
        output.m_heldNote[1].m_sourceVoice = 1;
        output.m_heldNote[2].m_pitch.m_selectedSection.m_high[0] = v1082;
        output.m_heldNote[2].m_pitch.m_selectedSection.m_high[1] = v1083;
        output.m_heldNote[2].m_pitch.m_selectedSection.m_high[2] = v1084;
        output.m_heldNote[2].m_pitch.m_selectedSection.m_total[0] = v1085;
        output.m_heldNote[2].m_pitch.m_selectedSection.m_total[1] = v1086;
        output.m_heldNote[2].m_pitch.m_selectedSection.m_total[2] = v1087;
        output.m_heldNote[2].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[2].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[2].m_pitch.m_value.m_octave = v1088;
        output.m_heldNote[2].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[2].m_octave = v1089;
        output.m_heldNote[2].m_sourceVoice = 2;
        output.m_heldNote[3].m_pitch.m_selectedSection.m_high[0] = v1090;
        output.m_heldNote[3].m_pitch.m_selectedSection.m_high[1] = v1091;
        output.m_heldNote[3].m_pitch.m_selectedSection.m_high[2] = v1092;
        output.m_heldNote[3].m_pitch.m_selectedSection.m_total[0] = v1093;
        output.m_heldNote[3].m_pitch.m_selectedSection.m_total[1] = v1094;
        output.m_heldNote[3].m_pitch.m_selectedSection.m_total[2] = v1095;
        output.m_heldNote[3].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[3].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[3].m_pitch.m_value.m_octave = v1096;
        output.m_heldNote[3].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[3].m_octave = v1097;
        output.m_heldNote[3].m_sourceVoice = 3;
        output.m_heldNote[4].m_pitch.m_selectedSection.m_high[0] = v1098;
        output.m_heldNote[4].m_pitch.m_selectedSection.m_high[1] = v1099;
        output.m_heldNote[4].m_pitch.m_selectedSection.m_high[2] = v1100;
        output.m_heldNote[4].m_pitch.m_selectedSection.m_total[0] = v1101;
        output.m_heldNote[4].m_pitch.m_selectedSection.m_total[1] = v1102;
        output.m_heldNote[4].m_pitch.m_selectedSection.m_total[2] = v1103;
        output.m_heldNote[4].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[4].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[4].m_pitch.m_value.m_octave = v1104;
        output.m_heldNote[4].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[4].m_octave = v1105;
        output.m_heldNote[4].m_sourceVoice = 4;
        output.m_heldNote[5].m_pitch.m_selectedSection.m_high[0] = v1106;
        output.m_heldNote[5].m_pitch.m_selectedSection.m_high[1] = v1107;
        output.m_heldNote[5].m_pitch.m_selectedSection.m_high[2] = v1108;
        output.m_heldNote[5].m_pitch.m_selectedSection.m_total[0] = v1109;
        output.m_heldNote[5].m_pitch.m_selectedSection.m_total[1] = v1110;
        output.m_heldNote[5].m_pitch.m_selectedSection.m_total[2] = v1111;
        output.m_heldNote[5].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[5].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[5].m_pitch.m_value.m_octave = v1112;
        output.m_heldNote[5].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[5].m_octave = v1113;
        output.m_heldNote[5].m_sourceVoice = 5;
        output.m_heldNote[6].m_pitch.m_selectedSection.m_high[0] = v1114;
        output.m_heldNote[6].m_pitch.m_selectedSection.m_high[1] = v1115;
        output.m_heldNote[6].m_pitch.m_selectedSection.m_high[2] = v1116;
        output.m_heldNote[6].m_pitch.m_selectedSection.m_total[0] = v1117;
        output.m_heldNote[6].m_pitch.m_selectedSection.m_total[1] = v1118;
        output.m_heldNote[6].m_pitch.m_selectedSection.m_total[2] = v1119;
        output.m_heldNote[6].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[6].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[6].m_pitch.m_value.m_octave = v1120;
        output.m_heldNote[6].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[6].m_octave = v1121;
        output.m_heldNote[6].m_sourceVoice = 6;
        output.m_heldNote[7].m_pitch.m_selectedSection.m_high[0] = v1122;
        output.m_heldNote[7].m_pitch.m_selectedSection.m_high[1] = v1123;
        output.m_heldNote[7].m_pitch.m_selectedSection.m_high[2] = v1124;
        output.m_heldNote[7].m_pitch.m_selectedSection.m_total[0] = v1125;
        output.m_heldNote[7].m_pitch.m_selectedSection.m_total[1] = v1126;
        output.m_heldNote[7].m_pitch.m_selectedSection.m_total[2] = v1127;
        output.m_heldNote[7].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[7].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[7].m_pitch.m_value.m_octave = v1128;
        output.m_heldNote[7].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[7].m_octave = v1129;
        output.m_heldNote[7].m_sourceVoice = 7;
        output.m_heldNote[8].m_pitch.m_selectedSection.m_high[0] = v1130;
        output.m_heldNote[8].m_pitch.m_selectedSection.m_high[1] = v1131;
        output.m_heldNote[8].m_pitch.m_selectedSection.m_high[2] = v1132;
        output.m_heldNote[8].m_pitch.m_selectedSection.m_total[0] = v1133;
        output.m_heldNote[8].m_pitch.m_selectedSection.m_total[1] = v1134;
        output.m_heldNote[8].m_pitch.m_selectedSection.m_total[2] = v1135;
        output.m_heldNote[8].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[8].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[8].m_pitch.m_value.m_octave = v1136;
        output.m_heldNote[8].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[8].m_octave = v1137;
        output.m_heldNote[8].m_sourceVoice = 8;
        output.m_gateBounds[0].m_present = false;
        output.m_gateBounds[0].m_value.m_start = double{};
        output.m_gateBounds[0].m_value.m_endExclusive = double{};
        output.m_gateBounds[1].m_present = false;
        output.m_gateBounds[1].m_value.m_start = double{};
        output.m_gateBounds[1].m_value.m_endExclusive = double{};
        output.m_gateBounds[2].m_present = false;
        output.m_gateBounds[2].m_value.m_start = double{};
        output.m_gateBounds[2].m_value.m_endExclusive = double{};
        output.m_gateBounds[3].m_present = false;
        output.m_gateBounds[3].m_value.m_start = double{};
        output.m_gateBounds[3].m_value.m_endExclusive = double{};
        output.m_gateBounds[4].m_present = false;
        output.m_gateBounds[4].m_value.m_start = double{};
        output.m_gateBounds[4].m_value.m_endExclusive = double{};
        output.m_gateBounds[5].m_present = false;
        output.m_gateBounds[5].m_value.m_start = double{};
        output.m_gateBounds[5].m_value.m_endExclusive = double{};
        output.m_gateBounds[6].m_present = false;
        output.m_gateBounds[6].m_value.m_start = double{};
        output.m_gateBounds[6].m_value.m_endExclusive = double{};
        output.m_gateBounds[7].m_present = false;
        output.m_gateBounds[7].m_value.m_start = double{};
        output.m_gateBounds[7].m_value.m_endExclusive = double{};
        output.m_gateBounds[8].m_present = false;
        output.m_gateBounds[8].m_value.m_start = double{};
        output.m_gateBounds[8].m_value.m_endExclusive = double{};
        return output;
    }

};
