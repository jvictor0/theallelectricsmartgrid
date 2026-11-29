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
                bool v44;
                size_t v45;
                bool v46;
                if (v28)
                {
                    [[maybe_unused]] unsigned char loop_v29;
                    loop_v29 = static_cast<unsigned char>(0ULL);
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
                        unsigned char v42;
                        if (v38)
                        {
                            const size_t v39 = static_cast<size_t>(loop_v29);
                            const size_t v40 = (static_cast<size_t>(v39) + static_cast<size_t>(1));
                            const unsigned char v41 = static_cast<unsigned char>((static_cast<unsigned long long>(v40)) & 127ULL);
                            v42 = v41;
                        }
                        else
                        {
                            v42 = loop_v29;
                        }

                        loop_v29 = v42;
                    }

                    const size_t v43 = static_cast<size_t>(loop_v29);
                    v44 = true;
                    v45 = input.m_matrix.m_operations[v3].m_target;
                    v46 = ((((input.m_matrix.m_operations[v3].m_rhs) >> v43) & 1u) != 0);
                }
                else
                {
                    v44 = false;
                    v45 = size_t{};
                    v46 = bool{};
                }

                std::get<0>(v2[v3]) = v44;
                std::get<0>(std::get<1>(v2[v3])) = v45;
                std::get<1>(std::get<1>(v2[v3])) = v46;
            }

            std::array<std::uint8_t, 3> v47;
            for (std::size_t v48 = 0; v48 < 3; ++v48)
            {
                [[maybe_unused]] unsigned char loop_v49;
                loop_v49 = static_cast<unsigned char>(0ULL);
                for (std::size_t v50 = 0; v50 < 6; ++v50)
                {
                    bool v54;
                    if (std::get<0>(v2[v50]))
                    {
                        const bool v51 = (std::get<0>(std::get<1>(v2[v50])) == v48);
                        bool v52;
                        if (v51)
                        {
                            v52 = true;
                        }
                        else
                        {
                            v52 = false;
                        }

                        bool v53;
                        if (v52)
                        {
                            v53 = std::get<1>(std::get<1>(v2[v50]));
                        }
                        else
                        {
                            v53 = false;
                        }

                        v54 = v53;
                    }
                    else
                    {
                        v54 = false;
                    }

                    const bool v55 = (v54 == true);
                    unsigned char v59;
                    if (v55)
                    {
                        const size_t v56 = static_cast<size_t>(loop_v49);
                        const size_t v57 = (static_cast<size_t>(v56) + static_cast<size_t>(1));
                        const unsigned char v58 = static_cast<unsigned char>((static_cast<unsigned long long>(v57)) & 127ULL);
                        v59 = v58;
                    }
                    else
                    {
                        v59 = loop_v49;
                    }

                    loop_v49 = v59;
                }

                const size_t v60 = static_cast<size_t>(loop_v49);
                const std::uint8_t v61 = static_cast<std::uint8_t>(v60);
                v47[v48] = v61;
            }

            std::array<std::uint8_t, 3> v62;
            for (std::size_t v63 = 0; v63 < 3; ++v63)
            {
                [[maybe_unused]] unsigned char loop_v64;
                loop_v64 = static_cast<unsigned char>(0ULL);
                for (std::size_t v65 = 0; v65 < 6; ++v65)
                {
                    bool v68;
                    if (std::get<0>(v2[v65]))
                    {
                        const bool v66 = (std::get<0>(std::get<1>(v2[v65])) == v63);
                        bool v67;
                        if (v66)
                        {
                            v67 = true;
                        }
                        else
                        {
                            v67 = false;
                        }

                        v68 = v67;
                    }
                    else
                    {
                        v68 = false;
                    }

                    const bool v69 = (v68 == true);
                    unsigned char v73;
                    if (v69)
                    {
                        const size_t v70 = static_cast<size_t>(loop_v64);
                        const size_t v71 = (static_cast<size_t>(v70) + static_cast<size_t>(1));
                        const unsigned char v72 = static_cast<unsigned char>((static_cast<unsigned long long>(v71)) & 127ULL);
                        v73 = v72;
                    }
                    else
                    {
                        v73 = loop_v64;
                    }

                    loop_v64 = v73;
                }

                const size_t v74 = static_cast<size_t>(loop_v64);
                const std::uint8_t v75 = static_cast<std::uint8_t>(v74);
                v62[v63] = v75;
            }

            unsigned v78;
            if (std::get<0>(v2[0]))
            {
                const bool v76 = (std::get<1>(std::get<1>(v2[0])) == true);
                unsigned v77;
                if (v76)
                {
                    v77 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[0]))];
                }
                else
                {
                    v77 = 0u;
                }

                v78 = v77;
            }
            else
            {
                v78 = 0u;
            }

            size_t v119;
            size_t v120;
            if (v78 == 0u)
            {
                v119 = 1;
                v120 = 1;
            }
            else
            {
                size_t v115;
                size_t v116;
                if (v78 == 1u)
                {
                    v115 = 1;
                    v116 = 1;
                }
                else
                {
                    size_t v111;
                    size_t v112;
                    if (v78 == 2u)
                    {
                        v111 = 3;
                        v112 = 2;
                    }
                    else
                    {
                        size_t v107;
                        size_t v108;
                        if (v78 == 3u)
                        {
                            v107 = 5;
                            v108 = 4;
                        }
                        else
                        {
                            size_t v103;
                            size_t v104;
                            if (v78 == 4u)
                            {
                                v103 = 4;
                                v104 = 3;
                            }
                            else
                            {
                                size_t v99;
                                size_t v100;
                                if (v78 == 5u)
                                {
                                    v99 = 6;
                                    v100 = 5;
                                }
                                else
                                {
                                    size_t v95;
                                    size_t v96;
                                    if (v78 == 6u)
                                    {
                                        v95 = 9;
                                        v96 = 8;
                                    }
                                    else
                                    {
                                        size_t v91;
                                        size_t v92;
                                        if (v78 == 7u)
                                        {
                                            v91 = 16;
                                            v92 = 15;
                                        }
                                        else
                                        {
                                            size_t v87;
                                            size_t v88;
                                            if (v78 == 8u)
                                            {
                                                v87 = 7;
                                                v88 = 4;
                                            }
                                            else
                                            {
                                                size_t v83;
                                                size_t v84;
                                                if (v78 == 9u)
                                                {
                                                    v83 = 11;
                                                    v84 = 8;
                                                }
                                                else
                                                {
                                                    size_t v79;
                                                    size_t v80;
                                                    if (v78 == 10u)
                                                    {
                                                        v79 = 13;
                                                        v80 = 8;
                                                    }
                                                    else
                                                    {
                                                        v79 = 31;
                                                        v80 = 16;
                                                    }

                                                    v83 = v79;
                                                    v84 = v80;
                                                }

                                                v87 = v83;
                                                v88 = v84;
                                            }

                                            v91 = v87;
                                            v92 = v88;
                                        }

                                        v95 = v91;
                                        v96 = v92;
                                    }

                                    v99 = v95;
                                    v100 = v96;
                                }

                                v103 = v99;
                                v104 = v100;
                            }

                            v107 = v103;
                            v108 = v104;
                        }

                        v111 = v107;
                        v112 = v108;
                    }

                    v115 = v111;
                    v116 = v112;
                }

                v119 = v115;
                v120 = v116;
            }

            unsigned v125;
            if (std::get<0>(v2[1]))
            {
                const bool v123 = (std::get<1>(std::get<1>(v2[1])) == true);
                unsigned v124;
                if (v123)
                {
                    v124 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[1]))];
                }
                else
                {
                    v124 = 0u;
                }

                v125 = v124;
            }
            else
            {
                v125 = 0u;
            }

            size_t v166;
            size_t v167;
            if (v125 == 0u)
            {
                v166 = 1;
                v167 = 1;
            }
            else
            {
                size_t v162;
                size_t v163;
                if (v125 == 1u)
                {
                    v162 = 1;
                    v163 = 1;
                }
                else
                {
                    size_t v158;
                    size_t v159;
                    if (v125 == 2u)
                    {
                        v158 = 3;
                        v159 = 2;
                    }
                    else
                    {
                        size_t v154;
                        size_t v155;
                        if (v125 == 3u)
                        {
                            v154 = 5;
                            v155 = 4;
                        }
                        else
                        {
                            size_t v150;
                            size_t v151;
                            if (v125 == 4u)
                            {
                                v150 = 4;
                                v151 = 3;
                            }
                            else
                            {
                                size_t v146;
                                size_t v147;
                                if (v125 == 5u)
                                {
                                    v146 = 6;
                                    v147 = 5;
                                }
                                else
                                {
                                    size_t v142;
                                    size_t v143;
                                    if (v125 == 6u)
                                    {
                                        v142 = 9;
                                        v143 = 8;
                                    }
                                    else
                                    {
                                        size_t v138;
                                        size_t v139;
                                        if (v125 == 7u)
                                        {
                                            v138 = 16;
                                            v139 = 15;
                                        }
                                        else
                                        {
                                            size_t v134;
                                            size_t v135;
                                            if (v125 == 8u)
                                            {
                                                v134 = 7;
                                                v135 = 4;
                                            }
                                            else
                                            {
                                                size_t v130;
                                                size_t v131;
                                                if (v125 == 9u)
                                                {
                                                    v130 = 11;
                                                    v131 = 8;
                                                }
                                                else
                                                {
                                                    size_t v126;
                                                    size_t v127;
                                                    if (v125 == 10u)
                                                    {
                                                        v126 = 13;
                                                        v127 = 8;
                                                    }
                                                    else
                                                    {
                                                        v126 = 31;
                                                        v127 = 16;
                                                    }

                                                    v130 = v126;
                                                    v131 = v127;
                                                }

                                                v134 = v130;
                                                v135 = v131;
                                            }

                                            v138 = v134;
                                            v139 = v135;
                                        }

                                        v142 = v138;
                                        v143 = v139;
                                    }

                                    v146 = v142;
                                    v147 = v143;
                                }

                                v150 = v146;
                                v151 = v147;
                            }

                            v154 = v150;
                            v155 = v151;
                        }

                        v158 = v154;
                        v159 = v155;
                    }

                    v162 = v158;
                    v163 = v159;
                }

                v166 = v162;
                v167 = v163;
            }

            const size_t v170 = (static_cast<size_t>(v119) * static_cast<size_t>(v166));
            const size_t v171 = (static_cast<size_t>(v120) * static_cast<size_t>(v167));
            const size_t v172 = (static_cast<size_t>(v171) + static_cast<size_t>(v171));
            unsigned v175;
            if (std::get<0>(v2[0]))
            {
                const bool v173 = (std::get<1>(std::get<1>(v2[0])) == true);
                unsigned v174;
                if (v173)
                {
                    v174 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[0]))];
                }
                else
                {
                    v174 = 0u;
                }

                v175 = v174;
            }
            else
            {
                v175 = 0u;
            }

            size_t v218;
            if (v175 == 0u)
            {
                v218 = 0;
            }
            else
            {
                size_t v214;
                if (v175 == 1u)
                {
                    v214 = 1;
                }
                else
                {
                    size_t v210;
                    if (v175 == 2u)
                    {
                        v210 = 0;
                    }
                    else
                    {
                        size_t v206;
                        if (v175 == 3u)
                        {
                            v206 = 0;
                        }
                        else
                        {
                            size_t v202;
                            if (v175 == 4u)
                            {
                                v202 = 0;
                            }
                            else
                            {
                                size_t v198;
                                if (v175 == 5u)
                                {
                                    v198 = 0;
                                }
                                else
                                {
                                    size_t v194;
                                    if (v175 == 6u)
                                    {
                                        v194 = 0;
                                    }
                                    else
                                    {
                                        size_t v190;
                                        if (v175 == 7u)
                                        {
                                            v190 = 0;
                                        }
                                        else
                                        {
                                            size_t v186;
                                            if (v175 == 8u)
                                            {
                                                v186 = 0;
                                            }
                                            else
                                            {
                                                size_t v182;
                                                if (v175 == 9u)
                                                {
                                                    v182 = 0;
                                                }
                                                else
                                                {
                                                    size_t v178;
                                                    if (v175 == 10u)
                                                    {
                                                        v178 = 0;
                                                    }
                                                    else
                                                    {
                                                        v178 = 0;
                                                    }

                                                    v182 = v178;
                                                }

                                                v186 = v182;
                                            }

                                            v190 = v186;
                                        }

                                        v194 = v190;
                                    }

                                    v198 = v194;
                                }

                                v202 = v198;
                            }

                            v206 = v202;
                        }

                        v210 = v206;
                    }

                    v214 = v210;
                }

                v218 = v214;
            }

            unsigned v222;
            if (std::get<0>(v2[1]))
            {
                const bool v220 = (std::get<1>(std::get<1>(v2[1])) == true);
                unsigned v221;
                if (v220)
                {
                    v221 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[1]))];
                }
                else
                {
                    v221 = 0u;
                }

                v222 = v221;
            }
            else
            {
                v222 = 0u;
            }

            size_t v265;
            if (v222 == 0u)
            {
                v265 = 0;
            }
            else
            {
                size_t v261;
                if (v222 == 1u)
                {
                    v261 = 1;
                }
                else
                {
                    size_t v257;
                    if (v222 == 2u)
                    {
                        v257 = 0;
                    }
                    else
                    {
                        size_t v253;
                        if (v222 == 3u)
                        {
                            v253 = 0;
                        }
                        else
                        {
                            size_t v249;
                            if (v222 == 4u)
                            {
                                v249 = 0;
                            }
                            else
                            {
                                size_t v245;
                                if (v222 == 5u)
                                {
                                    v245 = 0;
                                }
                                else
                                {
                                    size_t v241;
                                    if (v222 == 6u)
                                    {
                                        v241 = 0;
                                    }
                                    else
                                    {
                                        size_t v237;
                                        if (v222 == 7u)
                                        {
                                            v237 = 0;
                                        }
                                        else
                                        {
                                            size_t v233;
                                            if (v222 == 8u)
                                            {
                                                v233 = 0;
                                            }
                                            else
                                            {
                                                size_t v229;
                                                if (v222 == 9u)
                                                {
                                                    v229 = 0;
                                                }
                                                else
                                                {
                                                    size_t v225;
                                                    if (v222 == 10u)
                                                    {
                                                        v225 = 0;
                                                    }
                                                    else
                                                    {
                                                        v225 = 0;
                                                    }

                                                    v229 = v225;
                                                }

                                                v233 = v229;
                                            }

                                            v237 = v233;
                                        }

                                        v241 = v237;
                                    }

                                    v245 = v241;
                                }

                                v249 = v245;
                            }

                            v253 = v249;
                        }

                        v257 = v253;
                    }

                    v261 = v257;
                }

                v265 = v261;
            }

            const size_t v267 = (static_cast<size_t>(v218) + static_cast<size_t>(v265));
            unsigned v270;
            if (std::get<0>(v2[0]))
            {
                const bool v268 = (std::get<1>(std::get<1>(v2[0])) == true);
                unsigned v269;
                if (v268)
                {
                    v269 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[0]))];
                }
                else
                {
                    v269 = 0u;
                }

                v270 = v269;
            }
            else
            {
                v270 = 0u;
            }

            double v314;
            if (v270 == 0u)
            {
                v314 = 0.0;
            }
            else
            {
                double v310;
                if (v270 == 1u)
                {
                    v310 = 0.0;
                }
                else
                {
                    double v306;
                    if (v270 == 2u)
                    {
                        v306 = 0x12b803473f7ad1p-53;
                    }
                    else
                    {
                        double v302;
                        if (v270 == 3u)
                        {
                            v302 = 0x149a784bcd1b8bp-54;
                        }
                        else
                        {
                            double v298;
                            if (v270 == 4u)
                            {
                                v298 = 0x1a8ff971810a5ep-54;
                            }
                            else
                            {
                                double v294;
                                if (v270 == 5u)
                                {
                                    v294 = 0x10d58e42b1da17p-54;
                                }
                                else
                                {
                                    double v290;
                                    if (v270 == 6u)
                                    {
                                        v290 = 0x15c01a39fbd688p-55;
                                    }
                                    else
                                    {
                                        double v286;
                                        if (v270 == 7u)
                                        {
                                            v286 = 0x17d60496cfbb4cp-56;
                                        }
                                        else
                                        {
                                            double v282;
                                            if (v270 == 8u)
                                            {
                                                v282 = 0x19d5d9fd5010b3p-53;
                                            }
                                            else
                                            {
                                                double v278;
                                                if (v270 == 9u)
                                                {
                                                    v278 = 0x1d6753e032ea0fp-54;
                                                }
                                                else
                                                {
                                                    double v274;
                                                    if (v270 == 10u)
                                                    {
                                                        v274 = 0x166a008e4788ccp-53;
                                                    }
                                                    else
                                                    {
                                                        v274 = 0x1e88c6b3626a73p-53;
                                                    }

                                                    v278 = v274;
                                                }

                                                v282 = v278;
                                            }

                                            v286 = v282;
                                        }

                                        v290 = v286;
                                    }

                                    v294 = v290;
                                }

                                v298 = v294;
                            }

                            v302 = v298;
                        }

                        v306 = v302;
                    }

                    v310 = v306;
                }

                v314 = v310;
            }

            unsigned v317;
            if (std::get<0>(v2[1]))
            {
                const bool v315 = (std::get<1>(std::get<1>(v2[1])) == true);
                unsigned v316;
                if (v315)
                {
                    v316 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[1]))];
                }
                else
                {
                    v316 = 0u;
                }

                v317 = v316;
            }
            else
            {
                v317 = 0u;
            }

            double v361;
            if (v317 == 0u)
            {
                v361 = 0.0;
            }
            else
            {
                double v357;
                if (v317 == 1u)
                {
                    v357 = 0.0;
                }
                else
                {
                    double v353;
                    if (v317 == 2u)
                    {
                        v353 = 0x12b803473f7ad1p-53;
                    }
                    else
                    {
                        double v349;
                        if (v317 == 3u)
                        {
                            v349 = 0x149a784bcd1b8bp-54;
                        }
                        else
                        {
                            double v345;
                            if (v317 == 4u)
                            {
                                v345 = 0x1a8ff971810a5ep-54;
                            }
                            else
                            {
                                double v341;
                                if (v317 == 5u)
                                {
                                    v341 = 0x10d58e42b1da17p-54;
                                }
                                else
                                {
                                    double v337;
                                    if (v317 == 6u)
                                    {
                                        v337 = 0x15c01a39fbd688p-55;
                                    }
                                    else
                                    {
                                        double v333;
                                        if (v317 == 7u)
                                        {
                                            v333 = 0x17d60496cfbb4cp-56;
                                        }
                                        else
                                        {
                                            double v329;
                                            if (v317 == 8u)
                                            {
                                                v329 = 0x19d5d9fd5010b3p-53;
                                            }
                                            else
                                            {
                                                double v325;
                                                if (v317 == 9u)
                                                {
                                                    v325 = 0x1d6753e032ea0fp-54;
                                                }
                                                else
                                                {
                                                    double v321;
                                                    if (v317 == 10u)
                                                    {
                                                        v321 = 0x166a008e4788ccp-53;
                                                    }
                                                    else
                                                    {
                                                        v321 = 0x1e88c6b3626a73p-53;
                                                    }

                                                    v325 = v321;
                                                }

                                                v329 = v325;
                                            }

                                            v333 = v329;
                                        }

                                        v337 = v333;
                                    }

                                    v341 = v337;
                                }

                                v345 = v341;
                            }

                            v349 = v345;
                        }

                        v353 = v349;
                    }

                    v357 = v353;
                }

                v361 = v357;
            }

            const double v362 = (v314 + v361);
            const bool v363 = (v172 <= v170);
            size_t v370;
            size_t v371;
            size_t v372;
            double v373;
            if (v363)
            {
                const size_t v364 = (static_cast<size_t>(v267) + static_cast<size_t>(1));
                const bool v365 = (v170 == v172);
                bool v366;
                if (v365)
                {
                    v366 = true;
                }
                else
                {
                    v366 = false;
                }

                const bool v367 = (v366 == true);
                double v369;
                if (v367)
                {
                    v369 = 0.0;
                }
                else
                {
                    const double v368 = (v362 - 1.0);
                    v369 = v368;
                }

                v370 = v170;
                v371 = v172;
                v372 = v364;
                v373 = v369;
            }
            else
            {
                v370 = v170;
                v371 = v171;
                v372 = v267;
                v373 = v362;
            }

            unsigned v376;
            if (std::get<0>(v2[2]))
            {
                const bool v374 = (std::get<1>(std::get<1>(v2[2])) == true);
                unsigned v375;
                if (v374)
                {
                    v375 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[2]))];
                }
                else
                {
                    v375 = 0u;
                }

                v376 = v375;
            }
            else
            {
                v376 = 0u;
            }

            size_t v417;
            size_t v418;
            if (v376 == 0u)
            {
                v417 = 1;
                v418 = 1;
            }
            else
            {
                size_t v413;
                size_t v414;
                if (v376 == 1u)
                {
                    v413 = 1;
                    v414 = 1;
                }
                else
                {
                    size_t v409;
                    size_t v410;
                    if (v376 == 2u)
                    {
                        v409 = 3;
                        v410 = 2;
                    }
                    else
                    {
                        size_t v405;
                        size_t v406;
                        if (v376 == 3u)
                        {
                            v405 = 5;
                            v406 = 4;
                        }
                        else
                        {
                            size_t v401;
                            size_t v402;
                            if (v376 == 4u)
                            {
                                v401 = 4;
                                v402 = 3;
                            }
                            else
                            {
                                size_t v397;
                                size_t v398;
                                if (v376 == 5u)
                                {
                                    v397 = 6;
                                    v398 = 5;
                                }
                                else
                                {
                                    size_t v393;
                                    size_t v394;
                                    if (v376 == 6u)
                                    {
                                        v393 = 9;
                                        v394 = 8;
                                    }
                                    else
                                    {
                                        size_t v389;
                                        size_t v390;
                                        if (v376 == 7u)
                                        {
                                            v389 = 16;
                                            v390 = 15;
                                        }
                                        else
                                        {
                                            size_t v385;
                                            size_t v386;
                                            if (v376 == 8u)
                                            {
                                                v385 = 7;
                                                v386 = 4;
                                            }
                                            else
                                            {
                                                size_t v381;
                                                size_t v382;
                                                if (v376 == 9u)
                                                {
                                                    v381 = 11;
                                                    v382 = 8;
                                                }
                                                else
                                                {
                                                    size_t v377;
                                                    size_t v378;
                                                    if (v376 == 10u)
                                                    {
                                                        v377 = 13;
                                                        v378 = 8;
                                                    }
                                                    else
                                                    {
                                                        v377 = 31;
                                                        v378 = 16;
                                                    }

                                                    v381 = v377;
                                                    v382 = v378;
                                                }

                                                v385 = v381;
                                                v386 = v382;
                                            }

                                            v389 = v385;
                                            v390 = v386;
                                        }

                                        v393 = v389;
                                        v394 = v390;
                                    }

                                    v397 = v393;
                                    v398 = v394;
                                }

                                v401 = v397;
                                v402 = v398;
                            }

                            v405 = v401;
                            v406 = v402;
                        }

                        v409 = v405;
                        v410 = v406;
                    }

                    v413 = v409;
                    v414 = v410;
                }

                v417 = v413;
                v418 = v414;
            }

            unsigned v423;
            if (std::get<0>(v2[3]))
            {
                const bool v421 = (std::get<1>(std::get<1>(v2[3])) == true);
                unsigned v422;
                if (v421)
                {
                    v422 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[3]))];
                }
                else
                {
                    v422 = 0u;
                }

                v423 = v422;
            }
            else
            {
                v423 = 0u;
            }

            size_t v464;
            size_t v465;
            if (v423 == 0u)
            {
                v464 = 1;
                v465 = 1;
            }
            else
            {
                size_t v460;
                size_t v461;
                if (v423 == 1u)
                {
                    v460 = 1;
                    v461 = 1;
                }
                else
                {
                    size_t v456;
                    size_t v457;
                    if (v423 == 2u)
                    {
                        v456 = 3;
                        v457 = 2;
                    }
                    else
                    {
                        size_t v452;
                        size_t v453;
                        if (v423 == 3u)
                        {
                            v452 = 5;
                            v453 = 4;
                        }
                        else
                        {
                            size_t v448;
                            size_t v449;
                            if (v423 == 4u)
                            {
                                v448 = 4;
                                v449 = 3;
                            }
                            else
                            {
                                size_t v444;
                                size_t v445;
                                if (v423 == 5u)
                                {
                                    v444 = 6;
                                    v445 = 5;
                                }
                                else
                                {
                                    size_t v440;
                                    size_t v441;
                                    if (v423 == 6u)
                                    {
                                        v440 = 9;
                                        v441 = 8;
                                    }
                                    else
                                    {
                                        size_t v436;
                                        size_t v437;
                                        if (v423 == 7u)
                                        {
                                            v436 = 16;
                                            v437 = 15;
                                        }
                                        else
                                        {
                                            size_t v432;
                                            size_t v433;
                                            if (v423 == 8u)
                                            {
                                                v432 = 7;
                                                v433 = 4;
                                            }
                                            else
                                            {
                                                size_t v428;
                                                size_t v429;
                                                if (v423 == 9u)
                                                {
                                                    v428 = 11;
                                                    v429 = 8;
                                                }
                                                else
                                                {
                                                    size_t v424;
                                                    size_t v425;
                                                    if (v423 == 10u)
                                                    {
                                                        v424 = 13;
                                                        v425 = 8;
                                                    }
                                                    else
                                                    {
                                                        v424 = 31;
                                                        v425 = 16;
                                                    }

                                                    v428 = v424;
                                                    v429 = v425;
                                                }

                                                v432 = v428;
                                                v433 = v429;
                                            }

                                            v436 = v432;
                                            v437 = v433;
                                        }

                                        v440 = v436;
                                        v441 = v437;
                                    }

                                    v444 = v440;
                                    v445 = v441;
                                }

                                v448 = v444;
                                v449 = v445;
                            }

                            v452 = v448;
                            v453 = v449;
                        }

                        v456 = v452;
                        v457 = v453;
                    }

                    v460 = v456;
                    v461 = v457;
                }

                v464 = v460;
                v465 = v461;
            }

            const size_t v468 = (static_cast<size_t>(v417) * static_cast<size_t>(v464));
            const size_t v469 = (static_cast<size_t>(v418) * static_cast<size_t>(v465));
            const size_t v470 = (static_cast<size_t>(v469) + static_cast<size_t>(v469));
            unsigned v473;
            if (std::get<0>(v2[2]))
            {
                const bool v471 = (std::get<1>(std::get<1>(v2[2])) == true);
                unsigned v472;
                if (v471)
                {
                    v472 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[2]))];
                }
                else
                {
                    v472 = 0u;
                }

                v473 = v472;
            }
            else
            {
                v473 = 0u;
            }

            size_t v516;
            if (v473 == 0u)
            {
                v516 = 0;
            }
            else
            {
                size_t v512;
                if (v473 == 1u)
                {
                    v512 = 1;
                }
                else
                {
                    size_t v508;
                    if (v473 == 2u)
                    {
                        v508 = 0;
                    }
                    else
                    {
                        size_t v504;
                        if (v473 == 3u)
                        {
                            v504 = 0;
                        }
                        else
                        {
                            size_t v500;
                            if (v473 == 4u)
                            {
                                v500 = 0;
                            }
                            else
                            {
                                size_t v496;
                                if (v473 == 5u)
                                {
                                    v496 = 0;
                                }
                                else
                                {
                                    size_t v492;
                                    if (v473 == 6u)
                                    {
                                        v492 = 0;
                                    }
                                    else
                                    {
                                        size_t v488;
                                        if (v473 == 7u)
                                        {
                                            v488 = 0;
                                        }
                                        else
                                        {
                                            size_t v484;
                                            if (v473 == 8u)
                                            {
                                                v484 = 0;
                                            }
                                            else
                                            {
                                                size_t v480;
                                                if (v473 == 9u)
                                                {
                                                    v480 = 0;
                                                }
                                                else
                                                {
                                                    size_t v476;
                                                    if (v473 == 10u)
                                                    {
                                                        v476 = 0;
                                                    }
                                                    else
                                                    {
                                                        v476 = 0;
                                                    }

                                                    v480 = v476;
                                                }

                                                v484 = v480;
                                            }

                                            v488 = v484;
                                        }

                                        v492 = v488;
                                    }

                                    v496 = v492;
                                }

                                v500 = v496;
                            }

                            v504 = v500;
                        }

                        v508 = v504;
                    }

                    v512 = v508;
                }

                v516 = v512;
            }

            unsigned v520;
            if (std::get<0>(v2[3]))
            {
                const bool v518 = (std::get<1>(std::get<1>(v2[3])) == true);
                unsigned v519;
                if (v518)
                {
                    v519 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[3]))];
                }
                else
                {
                    v519 = 0u;
                }

                v520 = v519;
            }
            else
            {
                v520 = 0u;
            }

            size_t v563;
            if (v520 == 0u)
            {
                v563 = 0;
            }
            else
            {
                size_t v559;
                if (v520 == 1u)
                {
                    v559 = 1;
                }
                else
                {
                    size_t v555;
                    if (v520 == 2u)
                    {
                        v555 = 0;
                    }
                    else
                    {
                        size_t v551;
                        if (v520 == 3u)
                        {
                            v551 = 0;
                        }
                        else
                        {
                            size_t v547;
                            if (v520 == 4u)
                            {
                                v547 = 0;
                            }
                            else
                            {
                                size_t v543;
                                if (v520 == 5u)
                                {
                                    v543 = 0;
                                }
                                else
                                {
                                    size_t v539;
                                    if (v520 == 6u)
                                    {
                                        v539 = 0;
                                    }
                                    else
                                    {
                                        size_t v535;
                                        if (v520 == 7u)
                                        {
                                            v535 = 0;
                                        }
                                        else
                                        {
                                            size_t v531;
                                            if (v520 == 8u)
                                            {
                                                v531 = 0;
                                            }
                                            else
                                            {
                                                size_t v527;
                                                if (v520 == 9u)
                                                {
                                                    v527 = 0;
                                                }
                                                else
                                                {
                                                    size_t v523;
                                                    if (v520 == 10u)
                                                    {
                                                        v523 = 0;
                                                    }
                                                    else
                                                    {
                                                        v523 = 0;
                                                    }

                                                    v527 = v523;
                                                }

                                                v531 = v527;
                                            }

                                            v535 = v531;
                                        }

                                        v539 = v535;
                                    }

                                    v543 = v539;
                                }

                                v547 = v543;
                            }

                            v551 = v547;
                        }

                        v555 = v551;
                    }

                    v559 = v555;
                }

                v563 = v559;
            }

            const size_t v565 = (static_cast<size_t>(v516) + static_cast<size_t>(v563));
            unsigned v568;
            if (std::get<0>(v2[2]))
            {
                const bool v566 = (std::get<1>(std::get<1>(v2[2])) == true);
                unsigned v567;
                if (v566)
                {
                    v567 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[2]))];
                }
                else
                {
                    v567 = 0u;
                }

                v568 = v567;
            }
            else
            {
                v568 = 0u;
            }

            double v612;
            if (v568 == 0u)
            {
                v612 = 0.0;
            }
            else
            {
                double v608;
                if (v568 == 1u)
                {
                    v608 = 0.0;
                }
                else
                {
                    double v604;
                    if (v568 == 2u)
                    {
                        v604 = 0x12b803473f7ad1p-53;
                    }
                    else
                    {
                        double v600;
                        if (v568 == 3u)
                        {
                            v600 = 0x149a784bcd1b8bp-54;
                        }
                        else
                        {
                            double v596;
                            if (v568 == 4u)
                            {
                                v596 = 0x1a8ff971810a5ep-54;
                            }
                            else
                            {
                                double v592;
                                if (v568 == 5u)
                                {
                                    v592 = 0x10d58e42b1da17p-54;
                                }
                                else
                                {
                                    double v588;
                                    if (v568 == 6u)
                                    {
                                        v588 = 0x15c01a39fbd688p-55;
                                    }
                                    else
                                    {
                                        double v584;
                                        if (v568 == 7u)
                                        {
                                            v584 = 0x17d60496cfbb4cp-56;
                                        }
                                        else
                                        {
                                            double v580;
                                            if (v568 == 8u)
                                            {
                                                v580 = 0x19d5d9fd5010b3p-53;
                                            }
                                            else
                                            {
                                                double v576;
                                                if (v568 == 9u)
                                                {
                                                    v576 = 0x1d6753e032ea0fp-54;
                                                }
                                                else
                                                {
                                                    double v572;
                                                    if (v568 == 10u)
                                                    {
                                                        v572 = 0x166a008e4788ccp-53;
                                                    }
                                                    else
                                                    {
                                                        v572 = 0x1e88c6b3626a73p-53;
                                                    }

                                                    v576 = v572;
                                                }

                                                v580 = v576;
                                            }

                                            v584 = v580;
                                        }

                                        v588 = v584;
                                    }

                                    v592 = v588;
                                }

                                v596 = v592;
                            }

                            v600 = v596;
                        }

                        v604 = v600;
                    }

                    v608 = v604;
                }

                v612 = v608;
            }

            unsigned v615;
            if (std::get<0>(v2[3]))
            {
                const bool v613 = (std::get<1>(std::get<1>(v2[3])) == true);
                unsigned v614;
                if (v613)
                {
                    v614 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[3]))];
                }
                else
                {
                    v614 = 0u;
                }

                v615 = v614;
            }
            else
            {
                v615 = 0u;
            }

            double v659;
            if (v615 == 0u)
            {
                v659 = 0.0;
            }
            else
            {
                double v655;
                if (v615 == 1u)
                {
                    v655 = 0.0;
                }
                else
                {
                    double v651;
                    if (v615 == 2u)
                    {
                        v651 = 0x12b803473f7ad1p-53;
                    }
                    else
                    {
                        double v647;
                        if (v615 == 3u)
                        {
                            v647 = 0x149a784bcd1b8bp-54;
                        }
                        else
                        {
                            double v643;
                            if (v615 == 4u)
                            {
                                v643 = 0x1a8ff971810a5ep-54;
                            }
                            else
                            {
                                double v639;
                                if (v615 == 5u)
                                {
                                    v639 = 0x10d58e42b1da17p-54;
                                }
                                else
                                {
                                    double v635;
                                    if (v615 == 6u)
                                    {
                                        v635 = 0x15c01a39fbd688p-55;
                                    }
                                    else
                                    {
                                        double v631;
                                        if (v615 == 7u)
                                        {
                                            v631 = 0x17d60496cfbb4cp-56;
                                        }
                                        else
                                        {
                                            double v627;
                                            if (v615 == 8u)
                                            {
                                                v627 = 0x19d5d9fd5010b3p-53;
                                            }
                                            else
                                            {
                                                double v623;
                                                if (v615 == 9u)
                                                {
                                                    v623 = 0x1d6753e032ea0fp-54;
                                                }
                                                else
                                                {
                                                    double v619;
                                                    if (v615 == 10u)
                                                    {
                                                        v619 = 0x166a008e4788ccp-53;
                                                    }
                                                    else
                                                    {
                                                        v619 = 0x1e88c6b3626a73p-53;
                                                    }

                                                    v623 = v619;
                                                }

                                                v627 = v623;
                                            }

                                            v631 = v627;
                                        }

                                        v635 = v631;
                                    }

                                    v639 = v635;
                                }

                                v643 = v639;
                            }

                            v647 = v643;
                        }

                        v651 = v647;
                    }

                    v655 = v651;
                }

                v659 = v655;
            }

            const double v660 = (v612 + v659);
            const bool v661 = (v470 <= v468);
            size_t v668;
            size_t v669;
            size_t v670;
            double v671;
            if (v661)
            {
                const size_t v662 = (static_cast<size_t>(v565) + static_cast<size_t>(1));
                const bool v663 = (v468 == v470);
                bool v664;
                if (v663)
                {
                    v664 = true;
                }
                else
                {
                    v664 = false;
                }

                const bool v665 = (v664 == true);
                double v667;
                if (v665)
                {
                    v667 = 0.0;
                }
                else
                {
                    const double v666 = (v660 - 1.0);
                    v667 = v666;
                }

                v668 = v468;
                v669 = v470;
                v670 = v662;
                v671 = v667;
            }
            else
            {
                v668 = v468;
                v669 = v469;
                v670 = v565;
                v671 = v660;
            }

            unsigned v674;
            if (std::get<0>(v2[4]))
            {
                const bool v672 = (std::get<1>(std::get<1>(v2[4])) == true);
                unsigned v673;
                if (v672)
                {
                    v673 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[4]))];
                }
                else
                {
                    v673 = 0u;
                }

                v674 = v673;
            }
            else
            {
                v674 = 0u;
            }

            size_t v715;
            size_t v716;
            if (v674 == 0u)
            {
                v715 = 1;
                v716 = 1;
            }
            else
            {
                size_t v711;
                size_t v712;
                if (v674 == 1u)
                {
                    v711 = 1;
                    v712 = 1;
                }
                else
                {
                    size_t v707;
                    size_t v708;
                    if (v674 == 2u)
                    {
                        v707 = 3;
                        v708 = 2;
                    }
                    else
                    {
                        size_t v703;
                        size_t v704;
                        if (v674 == 3u)
                        {
                            v703 = 5;
                            v704 = 4;
                        }
                        else
                        {
                            size_t v699;
                            size_t v700;
                            if (v674 == 4u)
                            {
                                v699 = 4;
                                v700 = 3;
                            }
                            else
                            {
                                size_t v695;
                                size_t v696;
                                if (v674 == 5u)
                                {
                                    v695 = 6;
                                    v696 = 5;
                                }
                                else
                                {
                                    size_t v691;
                                    size_t v692;
                                    if (v674 == 6u)
                                    {
                                        v691 = 9;
                                        v692 = 8;
                                    }
                                    else
                                    {
                                        size_t v687;
                                        size_t v688;
                                        if (v674 == 7u)
                                        {
                                            v687 = 16;
                                            v688 = 15;
                                        }
                                        else
                                        {
                                            size_t v683;
                                            size_t v684;
                                            if (v674 == 8u)
                                            {
                                                v683 = 7;
                                                v684 = 4;
                                            }
                                            else
                                            {
                                                size_t v679;
                                                size_t v680;
                                                if (v674 == 9u)
                                                {
                                                    v679 = 11;
                                                    v680 = 8;
                                                }
                                                else
                                                {
                                                    size_t v675;
                                                    size_t v676;
                                                    if (v674 == 10u)
                                                    {
                                                        v675 = 13;
                                                        v676 = 8;
                                                    }
                                                    else
                                                    {
                                                        v675 = 31;
                                                        v676 = 16;
                                                    }

                                                    v679 = v675;
                                                    v680 = v676;
                                                }

                                                v683 = v679;
                                                v684 = v680;
                                            }

                                            v687 = v683;
                                            v688 = v684;
                                        }

                                        v691 = v687;
                                        v692 = v688;
                                    }

                                    v695 = v691;
                                    v696 = v692;
                                }

                                v699 = v695;
                                v700 = v696;
                            }

                            v703 = v699;
                            v704 = v700;
                        }

                        v707 = v703;
                        v708 = v704;
                    }

                    v711 = v707;
                    v712 = v708;
                }

                v715 = v711;
                v716 = v712;
            }

            unsigned v721;
            if (std::get<0>(v2[5]))
            {
                const bool v719 = (std::get<1>(std::get<1>(v2[5])) == true);
                unsigned v720;
                if (v719)
                {
                    v720 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[5]))];
                }
                else
                {
                    v720 = 0u;
                }

                v721 = v720;
            }
            else
            {
                v721 = 0u;
            }

            size_t v762;
            size_t v763;
            if (v721 == 0u)
            {
                v762 = 1;
                v763 = 1;
            }
            else
            {
                size_t v758;
                size_t v759;
                if (v721 == 1u)
                {
                    v758 = 1;
                    v759 = 1;
                }
                else
                {
                    size_t v754;
                    size_t v755;
                    if (v721 == 2u)
                    {
                        v754 = 3;
                        v755 = 2;
                    }
                    else
                    {
                        size_t v750;
                        size_t v751;
                        if (v721 == 3u)
                        {
                            v750 = 5;
                            v751 = 4;
                        }
                        else
                        {
                            size_t v746;
                            size_t v747;
                            if (v721 == 4u)
                            {
                                v746 = 4;
                                v747 = 3;
                            }
                            else
                            {
                                size_t v742;
                                size_t v743;
                                if (v721 == 5u)
                                {
                                    v742 = 6;
                                    v743 = 5;
                                }
                                else
                                {
                                    size_t v738;
                                    size_t v739;
                                    if (v721 == 6u)
                                    {
                                        v738 = 9;
                                        v739 = 8;
                                    }
                                    else
                                    {
                                        size_t v734;
                                        size_t v735;
                                        if (v721 == 7u)
                                        {
                                            v734 = 16;
                                            v735 = 15;
                                        }
                                        else
                                        {
                                            size_t v730;
                                            size_t v731;
                                            if (v721 == 8u)
                                            {
                                                v730 = 7;
                                                v731 = 4;
                                            }
                                            else
                                            {
                                                size_t v726;
                                                size_t v727;
                                                if (v721 == 9u)
                                                {
                                                    v726 = 11;
                                                    v727 = 8;
                                                }
                                                else
                                                {
                                                    size_t v722;
                                                    size_t v723;
                                                    if (v721 == 10u)
                                                    {
                                                        v722 = 13;
                                                        v723 = 8;
                                                    }
                                                    else
                                                    {
                                                        v722 = 31;
                                                        v723 = 16;
                                                    }

                                                    v726 = v722;
                                                    v727 = v723;
                                                }

                                                v730 = v726;
                                                v731 = v727;
                                            }

                                            v734 = v730;
                                            v735 = v731;
                                        }

                                        v738 = v734;
                                        v739 = v735;
                                    }

                                    v742 = v738;
                                    v743 = v739;
                                }

                                v746 = v742;
                                v747 = v743;
                            }

                            v750 = v746;
                            v751 = v747;
                        }

                        v754 = v750;
                        v755 = v751;
                    }

                    v758 = v754;
                    v759 = v755;
                }

                v762 = v758;
                v763 = v759;
            }

            const size_t v766 = (static_cast<size_t>(v715) * static_cast<size_t>(v762));
            const size_t v767 = (static_cast<size_t>(v716) * static_cast<size_t>(v763));
            const size_t v768 = (static_cast<size_t>(v767) + static_cast<size_t>(v767));
            unsigned v771;
            if (std::get<0>(v2[4]))
            {
                const bool v769 = (std::get<1>(std::get<1>(v2[4])) == true);
                unsigned v770;
                if (v769)
                {
                    v770 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[4]))];
                }
                else
                {
                    v770 = 0u;
                }

                v771 = v770;
            }
            else
            {
                v771 = 0u;
            }

            size_t v814;
            if (v771 == 0u)
            {
                v814 = 0;
            }
            else
            {
                size_t v810;
                if (v771 == 1u)
                {
                    v810 = 1;
                }
                else
                {
                    size_t v806;
                    if (v771 == 2u)
                    {
                        v806 = 0;
                    }
                    else
                    {
                        size_t v802;
                        if (v771 == 3u)
                        {
                            v802 = 0;
                        }
                        else
                        {
                            size_t v798;
                            if (v771 == 4u)
                            {
                                v798 = 0;
                            }
                            else
                            {
                                size_t v794;
                                if (v771 == 5u)
                                {
                                    v794 = 0;
                                }
                                else
                                {
                                    size_t v790;
                                    if (v771 == 6u)
                                    {
                                        v790 = 0;
                                    }
                                    else
                                    {
                                        size_t v786;
                                        if (v771 == 7u)
                                        {
                                            v786 = 0;
                                        }
                                        else
                                        {
                                            size_t v782;
                                            if (v771 == 8u)
                                            {
                                                v782 = 0;
                                            }
                                            else
                                            {
                                                size_t v778;
                                                if (v771 == 9u)
                                                {
                                                    v778 = 0;
                                                }
                                                else
                                                {
                                                    size_t v774;
                                                    if (v771 == 10u)
                                                    {
                                                        v774 = 0;
                                                    }
                                                    else
                                                    {
                                                        v774 = 0;
                                                    }

                                                    v778 = v774;
                                                }

                                                v782 = v778;
                                            }

                                            v786 = v782;
                                        }

                                        v790 = v786;
                                    }

                                    v794 = v790;
                                }

                                v798 = v794;
                            }

                            v802 = v798;
                        }

                        v806 = v802;
                    }

                    v810 = v806;
                }

                v814 = v810;
            }

            unsigned v818;
            if (std::get<0>(v2[5]))
            {
                const bool v816 = (std::get<1>(std::get<1>(v2[5])) == true);
                unsigned v817;
                if (v816)
                {
                    v817 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[5]))];
                }
                else
                {
                    v817 = 0u;
                }

                v818 = v817;
            }
            else
            {
                v818 = 0u;
            }

            size_t v861;
            if (v818 == 0u)
            {
                v861 = 0;
            }
            else
            {
                size_t v857;
                if (v818 == 1u)
                {
                    v857 = 1;
                }
                else
                {
                    size_t v853;
                    if (v818 == 2u)
                    {
                        v853 = 0;
                    }
                    else
                    {
                        size_t v849;
                        if (v818 == 3u)
                        {
                            v849 = 0;
                        }
                        else
                        {
                            size_t v845;
                            if (v818 == 4u)
                            {
                                v845 = 0;
                            }
                            else
                            {
                                size_t v841;
                                if (v818 == 5u)
                                {
                                    v841 = 0;
                                }
                                else
                                {
                                    size_t v837;
                                    if (v818 == 6u)
                                    {
                                        v837 = 0;
                                    }
                                    else
                                    {
                                        size_t v833;
                                        if (v818 == 7u)
                                        {
                                            v833 = 0;
                                        }
                                        else
                                        {
                                            size_t v829;
                                            if (v818 == 8u)
                                            {
                                                v829 = 0;
                                            }
                                            else
                                            {
                                                size_t v825;
                                                if (v818 == 9u)
                                                {
                                                    v825 = 0;
                                                }
                                                else
                                                {
                                                    size_t v821;
                                                    if (v818 == 10u)
                                                    {
                                                        v821 = 0;
                                                    }
                                                    else
                                                    {
                                                        v821 = 0;
                                                    }

                                                    v825 = v821;
                                                }

                                                v829 = v825;
                                            }

                                            v833 = v829;
                                        }

                                        v837 = v833;
                                    }

                                    v841 = v837;
                                }

                                v845 = v841;
                            }

                            v849 = v845;
                        }

                        v853 = v849;
                    }

                    v857 = v853;
                }

                v861 = v857;
            }

            const size_t v863 = (static_cast<size_t>(v814) + static_cast<size_t>(v861));
            unsigned v866;
            if (std::get<0>(v2[4]))
            {
                const bool v864 = (std::get<1>(std::get<1>(v2[4])) == true);
                unsigned v865;
                if (v864)
                {
                    v865 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[4]))];
                }
                else
                {
                    v865 = 0u;
                }

                v866 = v865;
            }
            else
            {
                v866 = 0u;
            }

            double v910;
            if (v866 == 0u)
            {
                v910 = 0.0;
            }
            else
            {
                double v906;
                if (v866 == 1u)
                {
                    v906 = 0.0;
                }
                else
                {
                    double v902;
                    if (v866 == 2u)
                    {
                        v902 = 0x12b803473f7ad1p-53;
                    }
                    else
                    {
                        double v898;
                        if (v866 == 3u)
                        {
                            v898 = 0x149a784bcd1b8bp-54;
                        }
                        else
                        {
                            double v894;
                            if (v866 == 4u)
                            {
                                v894 = 0x1a8ff971810a5ep-54;
                            }
                            else
                            {
                                double v890;
                                if (v866 == 5u)
                                {
                                    v890 = 0x10d58e42b1da17p-54;
                                }
                                else
                                {
                                    double v886;
                                    if (v866 == 6u)
                                    {
                                        v886 = 0x15c01a39fbd688p-55;
                                    }
                                    else
                                    {
                                        double v882;
                                        if (v866 == 7u)
                                        {
                                            v882 = 0x17d60496cfbb4cp-56;
                                        }
                                        else
                                        {
                                            double v878;
                                            if (v866 == 8u)
                                            {
                                                v878 = 0x19d5d9fd5010b3p-53;
                                            }
                                            else
                                            {
                                                double v874;
                                                if (v866 == 9u)
                                                {
                                                    v874 = 0x1d6753e032ea0fp-54;
                                                }
                                                else
                                                {
                                                    double v870;
                                                    if (v866 == 10u)
                                                    {
                                                        v870 = 0x166a008e4788ccp-53;
                                                    }
                                                    else
                                                    {
                                                        v870 = 0x1e88c6b3626a73p-53;
                                                    }

                                                    v874 = v870;
                                                }

                                                v878 = v874;
                                            }

                                            v882 = v878;
                                        }

                                        v886 = v882;
                                    }

                                    v890 = v886;
                                }

                                v894 = v890;
                            }

                            v898 = v894;
                        }

                        v902 = v898;
                    }

                    v906 = v902;
                }

                v910 = v906;
            }

            unsigned v913;
            if (std::get<0>(v2[5]))
            {
                const bool v911 = (std::get<1>(std::get<1>(v2[5])) == true);
                unsigned v912;
                if (v911)
                {
                    v912 = input.m_matrix.m_intervals[std::get<0>(std::get<1>(v2[5]))];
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

            double v957;
            if (v913 == 0u)
            {
                v957 = 0.0;
            }
            else
            {
                double v953;
                if (v913 == 1u)
                {
                    v953 = 0.0;
                }
                else
                {
                    double v949;
                    if (v913 == 2u)
                    {
                        v949 = 0x12b803473f7ad1p-53;
                    }
                    else
                    {
                        double v945;
                        if (v913 == 3u)
                        {
                            v945 = 0x149a784bcd1b8bp-54;
                        }
                        else
                        {
                            double v941;
                            if (v913 == 4u)
                            {
                                v941 = 0x1a8ff971810a5ep-54;
                            }
                            else
                            {
                                double v937;
                                if (v913 == 5u)
                                {
                                    v937 = 0x10d58e42b1da17p-54;
                                }
                                else
                                {
                                    double v933;
                                    if (v913 == 6u)
                                    {
                                        v933 = 0x15c01a39fbd688p-55;
                                    }
                                    else
                                    {
                                        double v929;
                                        if (v913 == 7u)
                                        {
                                            v929 = 0x17d60496cfbb4cp-56;
                                        }
                                        else
                                        {
                                            double v925;
                                            if (v913 == 8u)
                                            {
                                                v925 = 0x19d5d9fd5010b3p-53;
                                            }
                                            else
                                            {
                                                double v921;
                                                if (v913 == 9u)
                                                {
                                                    v921 = 0x1d6753e032ea0fp-54;
                                                }
                                                else
                                                {
                                                    double v917;
                                                    if (v913 == 10u)
                                                    {
                                                        v917 = 0x166a008e4788ccp-53;
                                                    }
                                                    else
                                                    {
                                                        v917 = 0x1e88c6b3626a73p-53;
                                                    }

                                                    v921 = v917;
                                                }

                                                v925 = v921;
                                            }

                                            v929 = v925;
                                        }

                                        v933 = v929;
                                    }

                                    v937 = v933;
                                }

                                v941 = v937;
                            }

                            v945 = v941;
                        }

                        v949 = v945;
                    }

                    v953 = v949;
                }

                v957 = v953;
            }

            const double v958 = (v910 + v957);
            const bool v959 = (v768 <= v766);
            size_t v966;
            size_t v967;
            size_t v968;
            double v969;
            if (v959)
            {
                const size_t v960 = (static_cast<size_t>(v863) + static_cast<size_t>(1));
                const bool v961 = (v766 == v768);
                bool v962;
                if (v961)
                {
                    v962 = true;
                }
                else
                {
                    v962 = false;
                }

                const bool v963 = (v962 == true);
                double v965;
                if (v963)
                {
                    v965 = 0.0;
                }
                else
                {
                    const double v964 = (v958 - 1.0);
                    v965 = v964;
                }

                v966 = v766;
                v967 = v768;
                v968 = v960;
                v969 = v965;
            }
            else
            {
                v966 = v766;
                v967 = v767;
                v968 = v863;
                v969 = v958;
            }

            const size_t v970 = (static_cast<size_t>(v370) * static_cast<size_t>(v668));
            const size_t v971 = (static_cast<size_t>(v371) * static_cast<size_t>(v669));
            const size_t v972 = (static_cast<size_t>(v971) + static_cast<size_t>(v971));
            const bool v975 = (v972 <= v970);
            size_t v982;
            size_t v983;
            if (v975)
            {
                const bool v977 = (v970 == v972);
                bool v978;
                if (v977)
                {
                    v978 = true;
                }
                else
                {
                    v978 = false;
                }

                const bool v979 = (v978 == true);
                if (v979)
                {
                }
                else
                {
                }

                v982 = v970;
                v983 = v972;
            }
            else
            {
                v982 = v970;
                v983 = v971;
            }

            const size_t v986 = (static_cast<size_t>(v982) * static_cast<size_t>(v966));
            const size_t v987 = (static_cast<size_t>(v983) * static_cast<size_t>(v967));
            const size_t v988 = (static_cast<size_t>(v987) + static_cast<size_t>(v987));
            const size_t v989 = (static_cast<size_t>(v370) * static_cast<size_t>(v668));
            const size_t v990 = (static_cast<size_t>(v371) * static_cast<size_t>(v669));
            const size_t v991 = (static_cast<size_t>(v990) + static_cast<size_t>(v990));
            const size_t v992 = (static_cast<size_t>(v372) + static_cast<size_t>(v670));
            const bool v994 = (v991 <= v989);
            size_t v1003;
            if (v994)
            {
                const size_t v995 = (static_cast<size_t>(v992) + static_cast<size_t>(1));
                const bool v996 = (v989 == v991);
                bool v997;
                if (v996)
                {
                    v997 = true;
                }
                else
                {
                    v997 = false;
                }

                const bool v998 = (v997 == true);
                if (v998)
                {
                }
                else
                {
                }

                v1003 = v995;
            }
            else
            {
                v1003 = v992;
            }

            const size_t v1005 = (static_cast<size_t>(v1003) + static_cast<size_t>(v968));
            const size_t v1006 = (static_cast<size_t>(v370) * static_cast<size_t>(v668));
            const size_t v1007 = (static_cast<size_t>(v371) * static_cast<size_t>(v669));
            const size_t v1008 = (static_cast<size_t>(v1007) + static_cast<size_t>(v1007));
            const double v1010 = (v373 + v671);
            const bool v1011 = (v1008 <= v1006);
            double v1021;
            if (v1011)
            {
                const bool v1013 = (v1006 == v1008);
                bool v1014;
                if (v1013)
                {
                    v1014 = true;
                }
                else
                {
                    v1014 = false;
                }

                const bool v1015 = (v1014 == true);
                double v1017;
                if (v1015)
                {
                    v1017 = 0.0;
                }
                else
                {
                    const double v1016 = (v1010 - 1.0);
                    v1017 = v1016;
                }

                v1021 = v1017;
            }
            else
            {
                v1021 = v1010;
            }

            const double v1022 = (v1021 + v969);
            const bool v1023 = (v988 <= v986);
            size_t v1030;
            size_t v1031;
            size_t v1032;
            double v1033;
            if (v1023)
            {
                const size_t v1024 = (static_cast<size_t>(v1005) + static_cast<size_t>(1));
                const bool v1025 = (v986 == v988);
                bool v1026;
                if (v1025)
                {
                    v1026 = true;
                }
                else
                {
                    v1026 = false;
                }

                const bool v1027 = (v1026 == true);
                double v1029;
                if (v1027)
                {
                    v1029 = 0.0;
                }
                else
                {
                    const double v1028 = (v1022 - 1.0);
                    v1029 = v1028;
                }

                v1030 = v986;
                v1031 = v988;
                v1032 = v1024;
                v1033 = v1029;
            }
            else
            {
                v1030 = v986;
                v1031 = v987;
                v1032 = v1005;
                v1033 = v1022;
            }

            std::get<0>(std::get<0>(v0[v1]))[0] = v47[0];
            std::get<0>(std::get<0>(v0[v1]))[1] = v47[1];
            std::get<0>(std::get<0>(v0[v1]))[2] = v47[2];
            std::get<1>(std::get<0>(v0[v1]))[0] = v62[0];
            std::get<1>(std::get<0>(v0[v1]))[1] = v62[1];
            std::get<1>(std::get<0>(v0[v1]))[2] = v62[2];
            std::get<0>(std::get<0>(std::get<1>(v0[v1]))) = v1030;
            std::get<1>(std::get<0>(std::get<1>(v0[v1]))) = v1031;
            std::get<1>(std::get<1>(v0[v1])) = v1032;
            std::get<2>(std::get<1>(v0[v1])) = v1033;
        }

        const size_t v1034 = (static_cast<size_t>(0) / static_cast<size_t>(3));
        const size_t v1035 = (static_cast<size_t>(1) / static_cast<size_t>(3));
        const size_t v1036 = (static_cast<size_t>(2) / static_cast<size_t>(3));
        const size_t v1037 = (static_cast<size_t>(3) / static_cast<size_t>(3));
        const size_t v1038 = (static_cast<size_t>(4) / static_cast<size_t>(3));
        const size_t v1039 = (static_cast<size_t>(5) / static_cast<size_t>(3));
        const size_t v1040 = (static_cast<size_t>(6) / static_cast<size_t>(3));
        const size_t v1041 = (static_cast<size_t>(7) / static_cast<size_t>(3));
        const size_t v1042 = (static_cast<size_t>(8) / static_cast<size_t>(3));
        std::array<size_t, 64> v1043;
        for (std::size_t v1044 = 0; v1044 < 64; ++v1044)
        {
            v1043[v1044] = v1044;
        }

        [[maybe_unused]] std::array<size_t, 64> loop_v1045;
        loop_v1045 = v1043;
        for (std::size_t v1046 = 0; v1046 < 64; ++v1046)
        {
            [[maybe_unused]] unsigned char loop_v1047;
            loop_v1047 = static_cast<unsigned char>(0ULL);
            for (std::size_t v1048 = 0; v1048 < 64; ++v1048)
            {
                const bool v1049 = (v1048 < v1046);
                bool v1077;
                if (v1049)
                {
                    const std::int64_t v1050 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1046])));
                    const std::int64_t v1051 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1048])));
                    const bool v1052 = (v1050 == v1051);
                    bool v1053;
                    if (v1052)
                    {
                        v1053 = true;
                    }
                    else
                    {
                        v1053 = false;
                    }

                    bool v1062;
                    if (v1053)
                    {
                        const size_t v1054 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(v0[v1046])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(v0[v1048])))));
                        const size_t v1055 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(v0[v1048])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(v0[v1046])))));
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

                        v1062 = v1057;
                    }
                    else
                    {
                        const std::int64_t v1058 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1046])));
                        const std::int64_t v1059 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1048])));
                        const bool v1060 = (v1058 < v1059);
                        bool v1061;
                        if (v1060)
                        {
                            v1061 = true;
                        }
                        else
                        {
                            v1061 = false;
                        }

                        v1062 = v1061;
                    }

                    const bool v1063 = !v1062;
                    v1077 = v1063;
                }
                else
                {
                    const std::int64_t v1064 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1048])));
                    const std::int64_t v1065 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1046])));
                    const bool v1066 = (v1064 == v1065);
                    bool v1067;
                    if (v1066)
                    {
                        v1067 = true;
                    }
                    else
                    {
                        v1067 = false;
                    }

                    bool v1076;
                    if (v1067)
                    {
                        const size_t v1068 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(v0[v1048])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(v0[v1046])))));
                        const size_t v1069 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(v0[v1046])))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(v0[v1048])))));
                        const bool v1070 = (v1068 < v1069);
                        bool v1071;
                        if (v1070)
                        {
                            v1071 = true;
                        }
                        else
                        {
                            v1071 = false;
                        }

                        v1076 = v1071;
                    }
                    else
                    {
                        const std::int64_t v1072 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1048])));
                        const std::int64_t v1073 = static_cast<std::int64_t>(std::get<1>(std::get<1>(v0[v1046])));
                        const bool v1074 = (v1072 < v1073);
                        bool v1075;
                        if (v1074)
                        {
                            v1075 = true;
                        }
                        else
                        {
                            v1075 = false;
                        }

                        v1076 = v1075;
                    }

                    v1077 = v1076;
                }

                const bool v1078 = (v1077 == true);
                unsigned char v1082;
                if (v1078)
                {
                    const size_t v1079 = static_cast<size_t>(loop_v1047);
                    const size_t v1080 = (static_cast<size_t>(v1079) + static_cast<size_t>(1));
                    const unsigned char v1081 = static_cast<unsigned char>((static_cast<unsigned long long>(v1080)) & 127ULL);
                    v1082 = v1081;
                }
                else
                {
                    v1082 = loop_v1047;
                }

                loop_v1047 = v1082;
            }

            const size_t v1083 = static_cast<size_t>(loop_v1047);
            loop_v1045[v1083] = v1046;
        }

        const std::uint8_t v1084 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1085 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1086 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1087 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1088 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1089 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1090 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1091 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1092 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1093 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1094 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1095 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1096 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1097 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1098 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1099 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1100 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1101 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1102 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1103 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1104 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1105 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1106 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1107 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1108 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1109 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1110 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1111 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1112 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1113 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1114 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1115 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1116 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1117 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1118 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1119 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1120 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1121 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1122 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1123 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1124 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1125 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1126 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1127 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1128 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1129 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1130 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1131 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1132 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1133 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1134 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1135 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1136 = static_cast<std::uint8_t>(0);
        const std::uint8_t v1137 = static_cast<std::uint8_t>(0);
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
        output.m_logic.m_snd.m_chooser[0].m_lens = input.m_matrix.m_laneChooser[v1034].m_lens;
        output.m_logic.m_snd.m_chooser[0].m_baseStrategy = input.m_matrix.m_laneChooser[v1034].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[0].m_strategy = input.m_matrix.m_laneChooser[v1034].m_strategy;
        output.m_logic.m_snd.m_chooser[1].m_lens = input.m_matrix.m_laneChooser[v1035].m_lens;
        output.m_logic.m_snd.m_chooser[1].m_baseStrategy = input.m_matrix.m_laneChooser[v1035].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[1].m_strategy = input.m_matrix.m_laneChooser[v1035].m_strategy;
        output.m_logic.m_snd.m_chooser[2].m_lens = input.m_matrix.m_laneChooser[v1036].m_lens;
        output.m_logic.m_snd.m_chooser[2].m_baseStrategy = input.m_matrix.m_laneChooser[v1036].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[2].m_strategy = input.m_matrix.m_laneChooser[v1036].m_strategy;
        output.m_logic.m_snd.m_chooser[3].m_lens = input.m_matrix.m_laneChooser[v1037].m_lens;
        output.m_logic.m_snd.m_chooser[3].m_baseStrategy = input.m_matrix.m_laneChooser[v1037].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[3].m_strategy = input.m_matrix.m_laneChooser[v1037].m_strategy;
        output.m_logic.m_snd.m_chooser[4].m_lens = input.m_matrix.m_laneChooser[v1038].m_lens;
        output.m_logic.m_snd.m_chooser[4].m_baseStrategy = input.m_matrix.m_laneChooser[v1038].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[4].m_strategy = input.m_matrix.m_laneChooser[v1038].m_strategy;
        output.m_logic.m_snd.m_chooser[5].m_lens = input.m_matrix.m_laneChooser[v1039].m_lens;
        output.m_logic.m_snd.m_chooser[5].m_baseStrategy = input.m_matrix.m_laneChooser[v1039].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[5].m_strategy = input.m_matrix.m_laneChooser[v1039].m_strategy;
        output.m_logic.m_snd.m_chooser[6].m_lens = input.m_matrix.m_laneChooser[v1040].m_lens;
        output.m_logic.m_snd.m_chooser[6].m_baseStrategy = input.m_matrix.m_laneChooser[v1040].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[6].m_strategy = input.m_matrix.m_laneChooser[v1040].m_strategy;
        output.m_logic.m_snd.m_chooser[7].m_lens = input.m_matrix.m_laneChooser[v1041].m_lens;
        output.m_logic.m_snd.m_chooser[7].m_baseStrategy = input.m_matrix.m_laneChooser[v1041].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[7].m_strategy = input.m_matrix.m_laneChooser[v1041].m_strategy;
        output.m_logic.m_snd.m_chooser[8].m_lens = input.m_matrix.m_laneChooser[v1042].m_lens;
        output.m_logic.m_snd.m_chooser[8].m_baseStrategy = input.m_matrix.m_laneChooser[v1042].m_baseStrategy;
        output.m_logic.m_snd.m_chooser[8].m_strategy = input.m_matrix.m_laneChooser[v1042].m_strategy;
        output.m_logic.m_snd.m_pitchOrder = loop_v1045;
        output.m_heldNote[0].m_pitch.m_selectedSection.m_high[0] = v1084;
        output.m_heldNote[0].m_pitch.m_selectedSection.m_high[1] = v1085;
        output.m_heldNote[0].m_pitch.m_selectedSection.m_high[2] = v1086;
        output.m_heldNote[0].m_pitch.m_selectedSection.m_total[0] = v1087;
        output.m_heldNote[0].m_pitch.m_selectedSection.m_total[1] = v1088;
        output.m_heldNote[0].m_pitch.m_selectedSection.m_total[2] = v1089;
        output.m_heldNote[0].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[0].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[0].m_pitch.m_value.m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[0].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[0].m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[1].m_pitch.m_selectedSection.m_high[0] = v1090;
        output.m_heldNote[1].m_pitch.m_selectedSection.m_high[1] = v1091;
        output.m_heldNote[1].m_pitch.m_selectedSection.m_high[2] = v1092;
        output.m_heldNote[1].m_pitch.m_selectedSection.m_total[0] = v1093;
        output.m_heldNote[1].m_pitch.m_selectedSection.m_total[1] = v1094;
        output.m_heldNote[1].m_pitch.m_selectedSection.m_total[2] = v1095;
        output.m_heldNote[1].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[1].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[1].m_pitch.m_value.m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[1].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[1].m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[2].m_pitch.m_selectedSection.m_high[0] = v1096;
        output.m_heldNote[2].m_pitch.m_selectedSection.m_high[1] = v1097;
        output.m_heldNote[2].m_pitch.m_selectedSection.m_high[2] = v1098;
        output.m_heldNote[2].m_pitch.m_selectedSection.m_total[0] = v1099;
        output.m_heldNote[2].m_pitch.m_selectedSection.m_total[1] = v1100;
        output.m_heldNote[2].m_pitch.m_selectedSection.m_total[2] = v1101;
        output.m_heldNote[2].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[2].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[2].m_pitch.m_value.m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[2].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[2].m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[3].m_pitch.m_selectedSection.m_high[0] = v1102;
        output.m_heldNote[3].m_pitch.m_selectedSection.m_high[1] = v1103;
        output.m_heldNote[3].m_pitch.m_selectedSection.m_high[2] = v1104;
        output.m_heldNote[3].m_pitch.m_selectedSection.m_total[0] = v1105;
        output.m_heldNote[3].m_pitch.m_selectedSection.m_total[1] = v1106;
        output.m_heldNote[3].m_pitch.m_selectedSection.m_total[2] = v1107;
        output.m_heldNote[3].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[3].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[3].m_pitch.m_value.m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[3].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[3].m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[4].m_pitch.m_selectedSection.m_high[0] = v1108;
        output.m_heldNote[4].m_pitch.m_selectedSection.m_high[1] = v1109;
        output.m_heldNote[4].m_pitch.m_selectedSection.m_high[2] = v1110;
        output.m_heldNote[4].m_pitch.m_selectedSection.m_total[0] = v1111;
        output.m_heldNote[4].m_pitch.m_selectedSection.m_total[1] = v1112;
        output.m_heldNote[4].m_pitch.m_selectedSection.m_total[2] = v1113;
        output.m_heldNote[4].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[4].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[4].m_pitch.m_value.m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[4].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[4].m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[5].m_pitch.m_selectedSection.m_high[0] = v1114;
        output.m_heldNote[5].m_pitch.m_selectedSection.m_high[1] = v1115;
        output.m_heldNote[5].m_pitch.m_selectedSection.m_high[2] = v1116;
        output.m_heldNote[5].m_pitch.m_selectedSection.m_total[0] = v1117;
        output.m_heldNote[5].m_pitch.m_selectedSection.m_total[1] = v1118;
        output.m_heldNote[5].m_pitch.m_selectedSection.m_total[2] = v1119;
        output.m_heldNote[5].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[5].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[5].m_pitch.m_value.m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[5].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[5].m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[6].m_pitch.m_selectedSection.m_high[0] = v1120;
        output.m_heldNote[6].m_pitch.m_selectedSection.m_high[1] = v1121;
        output.m_heldNote[6].m_pitch.m_selectedSection.m_high[2] = v1122;
        output.m_heldNote[6].m_pitch.m_selectedSection.m_total[0] = v1123;
        output.m_heldNote[6].m_pitch.m_selectedSection.m_total[1] = v1124;
        output.m_heldNote[6].m_pitch.m_selectedSection.m_total[2] = v1125;
        output.m_heldNote[6].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[6].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[6].m_pitch.m_value.m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[6].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[6].m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[7].m_pitch.m_selectedSection.m_high[0] = v1126;
        output.m_heldNote[7].m_pitch.m_selectedSection.m_high[1] = v1127;
        output.m_heldNote[7].m_pitch.m_selectedSection.m_high[2] = v1128;
        output.m_heldNote[7].m_pitch.m_selectedSection.m_total[0] = v1129;
        output.m_heldNote[7].m_pitch.m_selectedSection.m_total[1] = v1130;
        output.m_heldNote[7].m_pitch.m_selectedSection.m_total[2] = v1131;
        output.m_heldNote[7].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[7].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[7].m_pitch.m_value.m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[7].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[7].m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[8].m_pitch.m_selectedSection.m_high[0] = v1132;
        output.m_heldNote[8].m_pitch.m_selectedSection.m_high[1] = v1133;
        output.m_heldNote[8].m_pitch.m_selectedSection.m_high[2] = v1134;
        output.m_heldNote[8].m_pitch.m_selectedSection.m_total[0] = v1135;
        output.m_heldNote[8].m_pitch.m_selectedSection.m_total[1] = v1136;
        output.m_heldNote[8].m_pitch.m_selectedSection.m_total[2] = v1137;
        output.m_heldNote[8].m_pitch.m_value.m_fraction.m_numerator = 1;
        output.m_heldNote[8].m_pitch.m_value.m_fraction.m_denominator = 1;
        output.m_heldNote[8].m_pitch.m_value.m_octave = static_cast<std::int64_t>(0LL);
        output.m_heldNote[8].m_pitch.m_value.m_fractionOctaves = 0.0;
        output.m_heldNote[8].m_octave = static_cast<std::int64_t>(0LL);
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
        output.m_preGateBounds[0].m_present = false;
        output.m_preGateBounds[0].m_value.m_start = double{};
        output.m_preGateBounds[0].m_value.m_endExclusive = double{};
        output.m_preGateBounds[1].m_present = false;
        output.m_preGateBounds[1].m_value.m_start = double{};
        output.m_preGateBounds[1].m_value.m_endExclusive = double{};
        output.m_preGateBounds[2].m_present = false;
        output.m_preGateBounds[2].m_value.m_start = double{};
        output.m_preGateBounds[2].m_value.m_endExclusive = double{};
        output.m_preGateBounds[3].m_present = false;
        output.m_preGateBounds[3].m_value.m_start = double{};
        output.m_preGateBounds[3].m_value.m_endExclusive = double{};
        output.m_preGateBounds[4].m_present = false;
        output.m_preGateBounds[4].m_value.m_start = double{};
        output.m_preGateBounds[4].m_value.m_endExclusive = double{};
        output.m_preGateBounds[5].m_present = false;
        output.m_preGateBounds[5].m_value.m_start = double{};
        output.m_preGateBounds[5].m_value.m_endExclusive = double{};
        output.m_preGateBounds[6].m_present = false;
        output.m_preGateBounds[6].m_value.m_start = double{};
        output.m_preGateBounds[6].m_value.m_endExclusive = double{};
        output.m_preGateBounds[7].m_present = false;
        output.m_preGateBounds[7].m_value.m_start = double{};
        output.m_preGateBounds[7].m_value.m_endExclusive = double{};
        output.m_preGateBounds[8].m_present = false;
        output.m_preGateBounds[8].m_value.m_start = double{};
        output.m_preGateBounds[8].m_value.m_endExclusive = double{};
        return output;
    }

};
