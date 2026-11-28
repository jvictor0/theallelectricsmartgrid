#pragma once

// Generated from Nonagon.Runtime.recover. Do not edit.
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
struct NonagonRecovery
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
            std::int64_t m_tick;
            unsigned m_direction;
        } m_crossing;

        size_t m_voice;
        bool m_forward;
        double m_duration;
        struct
        {
            bool m_present;
            bool m_value;
        } m_enteredCellTrigger{};

    };

    struct Output
    {
        bool m_present;
        double m_value;
    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        [[maybe_unused]] size_t loop_v0;
        loop_v0 = input.m_config.m_time.m_period[5];
        for (std::size_t v1 = 0; v1 < 6; ++v1)
        {
            const size_t v2 = CodegenInteger::NatDiv(input.m_voice, 3);
            const size_t v3 = (static_cast<size_t>(3) * static_cast<size_t>(v2));
            const size_t v4 = (v3 + 0);
            const bool v5 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v4].m_lens) >> v1) & 1u) != 0);
            bool v16;
            if (v5)
            {
                v16 = true;
            }
            else
            {
                const size_t v6 = CodegenInteger::NatDiv(input.m_voice, 3);
                const size_t v7 = (static_cast<size_t>(3) * static_cast<size_t>(v6));
                const size_t v8 = (v7 + 1);
                const bool v9 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v8].m_lens) >> v1) & 1u) != 0);
                bool v15;
                if (v9)
                {
                    v15 = true;
                }
                else
                {
                    const size_t v10 = CodegenInteger::NatDiv(input.m_voice, 3);
                    const size_t v11 = (static_cast<size_t>(3) * static_cast<size_t>(v10));
                    const size_t v12 = (v11 + 2);
                    const bool v13 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v12].m_lens) >> v1) & 1u) != 0);
                    bool v14;
                    if (v13)
                    {
                        v14 = true;
                    }
                    else
                    {
                        v14 = false;
                    }

                    v15 = v14;
                }

                v16 = v15;
            }

            const size_t v17 = CodegenInteger::NatDiv(input.m_voice, 3);
            bool v20;
            if (input.m_config.m_arp.m_clock[v17].m_present)
            {
                const bool v18 = (input.m_config.m_arp.m_clock[v17].m_value == v1);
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

            bool v21;
            if (v20)
            {
                v21 = true;
            }
            else
            {
                v21 = v16;
            }

            const bool v22 = (v21 == true);
            size_t v24;
            if (v22)
            {
                const size_t v23 = std::gcd<size_t, size_t>(loop_v0, input.m_config.m_time.m_period[v1]);
                v24 = v23;
            }
            else
            {
                v24 = loop_v0;
            }

            loop_v0 = v24;
        }

        const std::int64_t v25 = static_cast<std::int64_t>(loop_v0);
        const double v26 = static_cast<double>(v25);
        const double v27 = static_cast<double>(input.m_config.m_time.m_period[5]);
        const double v28 = (v26 / v27);
        const bool v29 = (input.m_crossing.m_direction == 0u);
        bool v30;
        if (v29)
        {
            v30 = true;
        }
        else
        {
            v30 = false;
        }

        const bool v31 = (v30 == true);
        double v33;
        if (v31)
        {
            v33 = 0.0;
        }
        else
        {
            const double v32 = (-1.0);
            v33 = v32;
        }

        const bool v34 = (input.m_forward == true);
        bool v59;
        std::int64_t v60;
        if (v34)
        {
            const double v35 = (input.m_duration / v28);
            const double v36 = (v33 - v35);
            const double v37 = (-v36);
            const double v38 = std::floor(v37);
            const std::int64_t v39 = CodegenInteger::FromFloat(v38);
            const std::int64_t v40 = CodegenInteger::FromIndex(0);
            const std::int64_t v41 = static_cast<std::int64_t>(9223372036854775807);
            const std::int64_t v42 = (v40 - v41);
            const bool v43 = (v42 <= v39);
            bool v44;
            if (v43)
            {
                v44 = true;
            }
            else
            {
                v44 = false;
            }

            bool v52;
            std::int64_t v53;
            if (v44)
            {
                const std::int64_t v45 = static_cast<std::int64_t>(9223372036854775807);
                const bool v46 = (v39 <= v45);
                bool v47;
                if (v46)
                {
                    v47 = true;
                }
                else
                {
                    v47 = false;
                }

                bool v50;
                std::int64_t v51;
                if (v47)
                {
                    const std::int64_t v48 = CodegenInteger::FromIndex(0);
                    const std::int64_t v49 = (v48 - v39);
                    v50 = true;
                    v51 = v49;
                }
                else
                {
                    v50 = false;
                    v51 = std::int64_t{};
                }

                v52 = v50;
                v53 = v51;
            }
            else
            {
                v52 = false;
                v53 = std::int64_t{};
            }

            v59 = v52;
            v60 = v53;
        }
        else
        {
            const double v54 = (v33 + 1.0);
            const double v55 = (input.m_duration / v28);
            const double v56 = (v54 - v55);
            const double v57 = std::floor(v56);
            const std::int64_t v58 = CodegenInteger::FromFloat(v57);
            v59 = true;
            v60 = v58;
        }

        bool v1715;
        double v1716;
        if (v59)
        {
            const bool v61 = (input.m_crossing.m_direction == 1u);
            bool v62;
            if (v61)
            {
                v62 = true;
            }
            else
            {
                v62 = false;
            }

            bool v67;
            if (v62)
            {
                const std::int64_t v63 = CodegenInteger::FromIndex(1);
                const std::int64_t v64 = CodegenInteger::Negate(v63);
                const bool v65 = (v60 == v64);
                bool v66;
                if (v65)
                {
                    v66 = true;
                }
                else
                {
                    v66 = false;
                }

                v67 = v66;
            }
            else
            {
                v67 = false;
            }

            const bool v68 = (v67 == true);
            bool v69;
            bool v70;
            if (v68)
            {
                v69 = input.m_enteredCellTrigger.m_present;
                v70 = input.m_enteredCellTrigger.m_value;
            }
            else
            {
                v69 = false;
                v70 = bool{};
            }

            bool v1713;
            double v1714;
            if (v69)
            {
                const bool v71 = (v70 == true);
                bool v75;
                double v76;
                if (v71)
                {
                    const double v72 = static_cast<double>(v60);
                    const double v73 = (v72 * v28);
                    const double v74 = (v73 + input.m_duration);
                    v75 = true;
                    v76 = v74;
                }
                else
                {
                    v75 = false;
                    v76 = double{};
                }

                v1713 = v75;
                v1714 = v76;
            }
            else
            {
                const std::int64_t v77 = static_cast<std::int64_t>(loop_v0);
                const std::int64_t v78 = CodegenInteger::FromIndex(0);
                const std::int64_t v79 = static_cast<std::int64_t>(9223372036854775807);
                const std::int64_t v80 = (v78 - v79);
                const std::int64_t v81 = CodegenInteger::FromIndex(15);
                const std::int64_t v82 = (v80 + v81);
                const std::int64_t v83 = static_cast<std::int64_t>(9223372036854775807);
                const std::int64_t v84 = CodegenInteger::FloorDiv(v83, v77);
                const std::int64_t v85 = CodegenInteger::FromIndex(0);
                const std::int64_t v86 = (v85 - v84);
                const bool v87 = (v86 <= v60);
                bool v104;
                std::int64_t v105;
                if (v87)
                {
                    const std::int64_t v88 = CodegenInteger::FromIndex(0);
                    const bool v89 = (v60 <= v88);
                    bool v102;
                    std::int64_t v103;
                    if (v89)
                    {
                        const std::int64_t v90 = (v60 * v77);
                        const std::int64_t v91 = CodegenInteger::FromIndex(15);
                        const bool v92 = (input.m_crossing.m_tick <= v91);
                        std::int64_t v97;
                        if (v92)
                        {
                            const std::int64_t v93 = (v82 - input.m_crossing.m_tick);
                            v97 = v93;
                        }
                        else
                        {
                            const std::int64_t v94 = CodegenInteger::FromIndex(0);
                            const std::int64_t v95 = static_cast<std::int64_t>(9223372036854775807);
                            const std::int64_t v96 = (v94 - v95);
                            v97 = v96;
                        }

                        const bool v98 = (v97 <= v90);
                        bool v100;
                        std::int64_t v101;
                        if (v98)
                        {
                            const std::int64_t v99 = (input.m_crossing.m_tick + v90);
                            v100 = true;
                            v101 = v99;
                        }
                        else
                        {
                            v100 = false;
                            v101 = std::int64_t{};
                        }

                        v102 = v100;
                        v103 = v101;
                    }
                    else
                    {
                        v102 = false;
                        v103 = std::int64_t{};
                    }

                    v104 = v102;
                    v105 = v103;
                }
                else
                {
                    v104 = false;
                    v105 = std::int64_t{};
                }

                bool v1711;
                double v1712;
                if (v104)
                {
                    std::array<bool, 9> v106;
                    for (std::size_t v107 = 0; v107 < 9; ++v107)
                    {
                        v106[v107] = false;
                    }

                    [[maybe_unused]] std::array<bool, 9> loop_v108;
                    loop_v108 = v106;
                    for (std::size_t v109 = 0; v109 < 9; ++v109)
                    {
                        const size_t v110 = CodegenInteger::NatDiv(v109, 3);
                        const bool v111 = (0 < v109);
                        bool v112;
                        if (v111)
                        {
                            v112 = true;
                        }
                        else
                        {
                            v112 = false;
                        }

                        bool v118;
                        if (v112)
                        {
                            const bool v113 = (0 == v110);
                            bool v114;
                            if (v113)
                            {
                                v114 = true;
                            }
                            else
                            {
                                v114 = false;
                            }

                            const bool v115 = !v114;
                            bool v117;
                            if (v115)
                            {
                                v117 = true;
                            }
                            else
                            {
                                const bool v116 = !input.m_routing.m_unisonMaster[v110].m_present;
                                v117 = v116;
                            }

                            v118 = v117;
                        }
                        else
                        {
                            v118 = false;
                        }

                        bool v119;
                        if (v118)
                        {
                            v119 = ((((input.m_routing.m_interrupts[v110]) >> 0) & 1u) != 0);
                        }
                        else
                        {
                            v119 = false;
                        }

                        bool v120;
                        if (v119)
                        {
                            v120 = loop_v108[0];
                        }
                        else
                        {
                            v120 = false;
                        }

                        bool v122;
                        if (v120)
                        {
                            const bool v121 = !((((input.m_routing.m_muted) >> 0) & 1u) != 0);
                            v122 = v121;
                        }
                        else
                        {
                            v122 = false;
                        }

                        bool v227;
                        if (v122)
                        {
                            v227 = true;
                        }
                        else
                        {
                            const bool v123 = (1 < v109);
                            bool v124;
                            if (v123)
                            {
                                v124 = true;
                            }
                            else
                            {
                                v124 = false;
                            }

                            bool v130;
                            if (v124)
                            {
                                const bool v125 = (0 == v110);
                                bool v126;
                                if (v125)
                                {
                                    v126 = true;
                                }
                                else
                                {
                                    v126 = false;
                                }

                                const bool v127 = !v126;
                                bool v129;
                                if (v127)
                                {
                                    v129 = true;
                                }
                                else
                                {
                                    const bool v128 = !input.m_routing.m_unisonMaster[v110].m_present;
                                    v129 = v128;
                                }

                                v130 = v129;
                            }
                            else
                            {
                                v130 = false;
                            }

                            bool v131;
                            if (v130)
                            {
                                v131 = ((((input.m_routing.m_interrupts[v110]) >> 0) & 1u) != 0);
                            }
                            else
                            {
                                v131 = false;
                            }

                            bool v132;
                            if (v131)
                            {
                                v132 = loop_v108[1];
                            }
                            else
                            {
                                v132 = false;
                            }

                            bool v134;
                            if (v132)
                            {
                                const bool v133 = !((((input.m_routing.m_muted) >> 1) & 1u) != 0);
                                v134 = v133;
                            }
                            else
                            {
                                v134 = false;
                            }

                            bool v226;
                            if (v134)
                            {
                                v226 = true;
                            }
                            else
                            {
                                const bool v135 = (2 < v109);
                                bool v136;
                                if (v135)
                                {
                                    v136 = true;
                                }
                                else
                                {
                                    v136 = false;
                                }

                                bool v142;
                                if (v136)
                                {
                                    const bool v137 = (0 == v110);
                                    bool v138;
                                    if (v137)
                                    {
                                        v138 = true;
                                    }
                                    else
                                    {
                                        v138 = false;
                                    }

                                    const bool v139 = !v138;
                                    bool v141;
                                    if (v139)
                                    {
                                        v141 = true;
                                    }
                                    else
                                    {
                                        const bool v140 = !input.m_routing.m_unisonMaster[v110].m_present;
                                        v141 = v140;
                                    }

                                    v142 = v141;
                                }
                                else
                                {
                                    v142 = false;
                                }

                                bool v143;
                                if (v142)
                                {
                                    v143 = ((((input.m_routing.m_interrupts[v110]) >> 0) & 1u) != 0);
                                }
                                else
                                {
                                    v143 = false;
                                }

                                bool v144;
                                if (v143)
                                {
                                    v144 = loop_v108[2];
                                }
                                else
                                {
                                    v144 = false;
                                }

                                bool v146;
                                if (v144)
                                {
                                    const bool v145 = !((((input.m_routing.m_muted) >> 2) & 1u) != 0);
                                    v146 = v145;
                                }
                                else
                                {
                                    v146 = false;
                                }

                                bool v225;
                                if (v146)
                                {
                                    v225 = true;
                                }
                                else
                                {
                                    const bool v147 = (3 < v109);
                                    bool v148;
                                    if (v147)
                                    {
                                        v148 = true;
                                    }
                                    else
                                    {
                                        v148 = false;
                                    }

                                    bool v154;
                                    if (v148)
                                    {
                                        const bool v149 = (1 == v110);
                                        bool v150;
                                        if (v149)
                                        {
                                            v150 = true;
                                        }
                                        else
                                        {
                                            v150 = false;
                                        }

                                        const bool v151 = !v150;
                                        bool v153;
                                        if (v151)
                                        {
                                            v153 = true;
                                        }
                                        else
                                        {
                                            const bool v152 = !input.m_routing.m_unisonMaster[v110].m_present;
                                            v153 = v152;
                                        }

                                        v154 = v153;
                                    }
                                    else
                                    {
                                        v154 = false;
                                    }

                                    bool v155;
                                    if (v154)
                                    {
                                        v155 = ((((input.m_routing.m_interrupts[v110]) >> 1) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v155 = false;
                                    }

                                    bool v156;
                                    if (v155)
                                    {
                                        v156 = loop_v108[3];
                                    }
                                    else
                                    {
                                        v156 = false;
                                    }

                                    bool v158;
                                    if (v156)
                                    {
                                        const bool v157 = !((((input.m_routing.m_muted) >> 3) & 1u) != 0);
                                        v158 = v157;
                                    }
                                    else
                                    {
                                        v158 = false;
                                    }

                                    bool v224;
                                    if (v158)
                                    {
                                        v224 = true;
                                    }
                                    else
                                    {
                                        const bool v159 = (4 < v109);
                                        bool v160;
                                        if (v159)
                                        {
                                            v160 = true;
                                        }
                                        else
                                        {
                                            v160 = false;
                                        }

                                        bool v166;
                                        if (v160)
                                        {
                                            const bool v161 = (1 == v110);
                                            bool v162;
                                            if (v161)
                                            {
                                                v162 = true;
                                            }
                                            else
                                            {
                                                v162 = false;
                                            }

                                            const bool v163 = !v162;
                                            bool v165;
                                            if (v163)
                                            {
                                                v165 = true;
                                            }
                                            else
                                            {
                                                const bool v164 = !input.m_routing.m_unisonMaster[v110].m_present;
                                                v165 = v164;
                                            }

                                            v166 = v165;
                                        }
                                        else
                                        {
                                            v166 = false;
                                        }

                                        bool v167;
                                        if (v166)
                                        {
                                            v167 = ((((input.m_routing.m_interrupts[v110]) >> 1) & 1u) != 0);
                                        }
                                        else
                                        {
                                            v167 = false;
                                        }

                                        bool v168;
                                        if (v167)
                                        {
                                            v168 = loop_v108[4];
                                        }
                                        else
                                        {
                                            v168 = false;
                                        }

                                        bool v170;
                                        if (v168)
                                        {
                                            const bool v169 = !((((input.m_routing.m_muted) >> 4) & 1u) != 0);
                                            v170 = v169;
                                        }
                                        else
                                        {
                                            v170 = false;
                                        }

                                        bool v223;
                                        if (v170)
                                        {
                                            v223 = true;
                                        }
                                        else
                                        {
                                            const bool v171 = (5 < v109);
                                            bool v172;
                                            if (v171)
                                            {
                                                v172 = true;
                                            }
                                            else
                                            {
                                                v172 = false;
                                            }

                                            bool v178;
                                            if (v172)
                                            {
                                                const bool v173 = (1 == v110);
                                                bool v174;
                                                if (v173)
                                                {
                                                    v174 = true;
                                                }
                                                else
                                                {
                                                    v174 = false;
                                                }

                                                const bool v175 = !v174;
                                                bool v177;
                                                if (v175)
                                                {
                                                    v177 = true;
                                                }
                                                else
                                                {
                                                    const bool v176 = !input.m_routing.m_unisonMaster[v110].m_present;
                                                    v177 = v176;
                                                }

                                                v178 = v177;
                                            }
                                            else
                                            {
                                                v178 = false;
                                            }

                                            bool v179;
                                            if (v178)
                                            {
                                                v179 = ((((input.m_routing.m_interrupts[v110]) >> 1) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v179 = false;
                                            }

                                            bool v180;
                                            if (v179)
                                            {
                                                v180 = loop_v108[5];
                                            }
                                            else
                                            {
                                                v180 = false;
                                            }

                                            bool v182;
                                            if (v180)
                                            {
                                                const bool v181 = !((((input.m_routing.m_muted) >> 5) & 1u) != 0);
                                                v182 = v181;
                                            }
                                            else
                                            {
                                                v182 = false;
                                            }

                                            bool v222;
                                            if (v182)
                                            {
                                                v222 = true;
                                            }
                                            else
                                            {
                                                const bool v183 = (6 < v109);
                                                bool v184;
                                                if (v183)
                                                {
                                                    v184 = true;
                                                }
                                                else
                                                {
                                                    v184 = false;
                                                }

                                                bool v190;
                                                if (v184)
                                                {
                                                    const bool v185 = (2 == v110);
                                                    bool v186;
                                                    if (v185)
                                                    {
                                                        v186 = true;
                                                    }
                                                    else
                                                    {
                                                        v186 = false;
                                                    }

                                                    const bool v187 = !v186;
                                                    bool v189;
                                                    if (v187)
                                                    {
                                                        v189 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v188 = !input.m_routing.m_unisonMaster[v110].m_present;
                                                        v189 = v188;
                                                    }

                                                    v190 = v189;
                                                }
                                                else
                                                {
                                                    v190 = false;
                                                }

                                                bool v191;
                                                if (v190)
                                                {
                                                    v191 = ((((input.m_routing.m_interrupts[v110]) >> 2) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v191 = false;
                                                }

                                                bool v192;
                                                if (v191)
                                                {
                                                    v192 = loop_v108[6];
                                                }
                                                else
                                                {
                                                    v192 = false;
                                                }

                                                bool v194;
                                                if (v192)
                                                {
                                                    const bool v193 = !((((input.m_routing.m_muted) >> 6) & 1u) != 0);
                                                    v194 = v193;
                                                }
                                                else
                                                {
                                                    v194 = false;
                                                }

                                                bool v221;
                                                if (v194)
                                                {
                                                    v221 = true;
                                                }
                                                else
                                                {
                                                    const bool v195 = (7 < v109);
                                                    bool v196;
                                                    if (v195)
                                                    {
                                                        v196 = true;
                                                    }
                                                    else
                                                    {
                                                        v196 = false;
                                                    }

                                                    bool v202;
                                                    if (v196)
                                                    {
                                                        const bool v197 = (2 == v110);
                                                        bool v198;
                                                        if (v197)
                                                        {
                                                            v198 = true;
                                                        }
                                                        else
                                                        {
                                                            v198 = false;
                                                        }

                                                        const bool v199 = !v198;
                                                        bool v201;
                                                        if (v199)
                                                        {
                                                            v201 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v200 = !input.m_routing.m_unisonMaster[v110].m_present;
                                                            v201 = v200;
                                                        }

                                                        v202 = v201;
                                                    }
                                                    else
                                                    {
                                                        v202 = false;
                                                    }

                                                    bool v203;
                                                    if (v202)
                                                    {
                                                        v203 = ((((input.m_routing.m_interrupts[v110]) >> 2) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v203 = false;
                                                    }

                                                    bool v204;
                                                    if (v203)
                                                    {
                                                        v204 = loop_v108[7];
                                                    }
                                                    else
                                                    {
                                                        v204 = false;
                                                    }

                                                    bool v206;
                                                    if (v204)
                                                    {
                                                        const bool v205 = !((((input.m_routing.m_muted) >> 7) & 1u) != 0);
                                                        v206 = v205;
                                                    }
                                                    else
                                                    {
                                                        v206 = false;
                                                    }

                                                    bool v220;
                                                    if (v206)
                                                    {
                                                        v220 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v207 = (8 < v109);
                                                        bool v208;
                                                        if (v207)
                                                        {
                                                            v208 = true;
                                                        }
                                                        else
                                                        {
                                                            v208 = false;
                                                        }

                                                        bool v214;
                                                        if (v208)
                                                        {
                                                            const bool v209 = (2 == v110);
                                                            bool v210;
                                                            if (v209)
                                                            {
                                                                v210 = true;
                                                            }
                                                            else
                                                            {
                                                                v210 = false;
                                                            }

                                                            const bool v211 = !v210;
                                                            bool v213;
                                                            if (v211)
                                                            {
                                                                v213 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v212 = !input.m_routing.m_unisonMaster[v110].m_present;
                                                                v213 = v212;
                                                            }

                                                            v214 = v213;
                                                        }
                                                        else
                                                        {
                                                            v214 = false;
                                                        }

                                                        bool v215;
                                                        if (v214)
                                                        {
                                                            v215 = ((((input.m_routing.m_interrupts[v110]) >> 2) & 1u) != 0);
                                                        }
                                                        else
                                                        {
                                                            v215 = false;
                                                        }

                                                        bool v216;
                                                        if (v215)
                                                        {
                                                            v216 = loop_v108[8];
                                                        }
                                                        else
                                                        {
                                                            v216 = false;
                                                        }

                                                        bool v218;
                                                        if (v216)
                                                        {
                                                            const bool v217 = !((((input.m_routing.m_muted) >> 8) & 1u) != 0);
                                                            v218 = v217;
                                                        }
                                                        else
                                                        {
                                                            v218 = false;
                                                        }

                                                        bool v219;
                                                        if (v218)
                                                        {
                                                            v219 = true;
                                                        }
                                                        else
                                                        {
                                                            v219 = false;
                                                        }

                                                        v220 = v219;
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

                                v226 = v225;
                            }

                            v227 = v226;
                        }

                        const size_t v228 = CodegenInteger::NatDiv(v109, 3);
                        [[maybe_unused]] unsigned char loop_v229;
                        loop_v229 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v230 = 0; v230 < 6; ++v230)
                        {
                            const std::int64_t v231 = static_cast<std::int64_t>(1);
                            const std::int64_t v232 = (v105 - v231);
                            const std::int64_t v233 = static_cast<std::int64_t>(input.m_config.m_time.m_period[v230]);
                            const std::int64_t v234 = CodegenInteger::FloorDiv(v232, v233);
                            bool v235;
                            size_t v236;
                            if (input.m_config.m_time.m_rhythm[v230].m_reset.m_present)
                            {
                                v235 = true;
                                v236 = input.m_config.m_time.m_period[input.m_config.m_time.m_rhythm[v230].m_reset.m_value];
                            }
                            else
                            {
                                v235 = false;
                                v236 = size_t{};
                            }

                            size_t v243;
                            if (v235)
                            {
                                const size_t v237 = CodegenInteger::NatMod(v236, input.m_config.m_time.m_period[v230]);
                                const bool v238 = (v237 == 0);
                                bool v239;
                                if (v238)
                                {
                                    v239 = true;
                                }
                                else
                                {
                                    v239 = false;
                                }

                                const bool v240 = (v239 == true);
                                size_t v242;
                                if (v240)
                                {
                                    const size_t v241 = CodegenInteger::NatDiv(v236, input.m_config.m_time.m_period[v230]);
                                    v242 = v241;
                                }
                                else
                                {
                                    v242 = 0;
                                }

                                v243 = v242;
                            }
                            else
                            {
                                v243 = 0;
                            }

                            const bool v244 = (0 < v243);
                            std::int64_t v248;
                            if (v244)
                            {
                                const std::int64_t v245 = static_cast<std::int64_t>(v243);
                                const std::int64_t v246 = CodegenInteger::EuclideanMod(v234, v245);
                                v248 = v246;
                            }
                            else
                            {
                                v248 = v234;
                            }

                            const std::int64_t v249 = CodegenInteger::FromIndex(input.m_config.m_time.m_rhythm[v230].m_gates.m_size);
                            const std::int64_t v250 = CodegenInteger::EuclideanMod(v248, v249);
                            const size_t v251 = static_cast<size_t>(v250);
                            const bool v252 = (((((input.m_config.m_time.m_rhythm[v230].m_gates.m_gate) >> v251) & 1u) != 0) == true);
                            unsigned char v255;
                            if (v252)
                            {
                                const unsigned char v253 = static_cast<unsigned char>((v230 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v230 : 0ULL) & 63ULL);
                                const unsigned char v254 = (loop_v229 | v253);
                                v255 = v254;
                            }
                            else
                            {
                                v255 = loop_v229;
                            }

                            loop_v229 = v255;
                        }

                        std::array<std::tuple<size_t, size_t>, 3> v256;
                        for (std::size_t v257 = 0; v257 < 3; ++v257)
                        {
                            bool v258;
                            size_t v259;
                            if (input.m_config.m_arp.m_clock[v257].m_present)
                            {
                                v258 = true;
                                v259 = input.m_config.m_arp.m_clock[v257].m_value;
                            }
                            else
                            {
                                v258 = false;
                                v259 = size_t{};
                            }

                            size_t v260;
                            if (v258)
                            {
                                v260 = v259;
                            }
                            else
                            {
                                v260 = 6;
                            }

                            bool v261;
                            size_t v262;
                            if (input.m_config.m_arp.m_reset[v257].m_present)
                            {
                                v261 = true;
                                v262 = input.m_config.m_arp.m_reset[v257].m_value;
                            }
                            else
                            {
                                v261 = false;
                                v262 = size_t{};
                            }

                            size_t v263;
                            if (v261)
                            {
                                v263 = v262;
                            }
                            else
                            {
                                v263 = 6;
                            }

                            std::get<0>(v256[v257]) = v260;
                            std::get<1>(v256[v257]) = v263;
                        }

                        std::array<size_t, 3> v264;
                        for (std::size_t v265 = 0; v265 < 3; ++v265)
                        {
                            [[maybe_unused]] size_t loop_v266;
                            loop_v266 = v265;
                            for (std::size_t v267 = 0; v267 < 3; ++v267)
                            {
                                const bool v268 = (v267 < loop_v266);
                                bool v269;
                                if (v268)
                                {
                                    v269 = true;
                                }
                                else
                                {
                                    v269 = false;
                                }

                                bool v272;
                                if (v269)
                                {
                                    const bool v270 = (std::get<0>(v256[v267]) == std::get<0>(v256[v265]));
                                    bool v271;
                                    if (v270)
                                    {
                                        v271 = true;
                                    }
                                    else
                                    {
                                        v271 = false;
                                    }

                                    v272 = v271;
                                }
                                else
                                {
                                    v272 = false;
                                }

                                bool v275;
                                if (v272)
                                {
                                    const bool v273 = (std::get<1>(v256[v267]) == std::get<1>(v256[v265]));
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
                                else
                                {
                                    v275 = false;
                                }

                                const bool v276 = (v275 == true);
                                size_t v277;
                                if (v276)
                                {
                                    v277 = v267;
                                }
                                else
                                {
                                    v277 = loop_v266;
                                }

                                loop_v266 = v277;
                            }

                            v264[v265] = loop_v266;
                        }

                        std::array<std::tuple<size_t, std::int64_t>, 3> v278;
                        for (std::size_t v279 = 0; v279 < 3; ++v279)
                        {
                            const bool v280 = (v264[v279] == v279);
                            bool v281;
                            if (v280)
                            {
                                v281 = true;
                            }
                            else
                            {
                                v281 = false;
                            }

                            const bool v282 = (v281 == true);
                            size_t v305;
                            std::int64_t v306;
                            if (v282)
                            {
                                size_t v302;
                                std::int64_t v303;
                                if (input.m_config.m_arp.m_clock[v279].m_present)
                                {
                                    const std::int64_t v283 = static_cast<std::int64_t>(1);
                                    const std::int64_t v284 = (v105 - v283);
                                    const std::int64_t v285 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v279].m_value]);
                                    const std::int64_t v286 = CodegenInteger::FloorDiv(v284, v285);
                                    bool v287;
                                    size_t v288;
                                    if (input.m_config.m_arp.m_reset[v279].m_present)
                                    {
                                        v287 = true;
                                        v288 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v279].m_value];
                                    }
                                    else
                                    {
                                        v287 = false;
                                        v288 = size_t{};
                                    }

                                    size_t v295;
                                    if (v287)
                                    {
                                        const size_t v289 = CodegenInteger::NatMod(v288, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v279].m_value]);
                                        const bool v290 = (v289 == 0);
                                        bool v291;
                                        if (v290)
                                        {
                                            v291 = true;
                                        }
                                        else
                                        {
                                            v291 = false;
                                        }

                                        const bool v292 = (v291 == true);
                                        size_t v294;
                                        if (v292)
                                        {
                                            const size_t v293 = CodegenInteger::NatDiv(v288, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v279].m_value]);
                                            v294 = v293;
                                        }
                                        else
                                        {
                                            v294 = 0;
                                        }

                                        v295 = v294;
                                    }
                                    else
                                    {
                                        v295 = 0;
                                    }

                                    const bool v296 = (0 < v295);
                                    size_t v299;
                                    std::int64_t v300;
                                    if (v296)
                                    {
                                        const std::int64_t v297 = static_cast<std::int64_t>(v295);
                                        const std::int64_t v298 = CodegenInteger::EuclideanMod(v286, v297);
                                        v299 = v295;
                                        v300 = v298;
                                    }
                                    else
                                    {
                                        v299 = v295;
                                        v300 = v286;
                                    }

                                    v302 = v299;
                                    v303 = v300;
                                }
                                else
                                {
                                    const std::int64_t v301 = CodegenInteger::FromIndex(0);
                                    v302 = 0;
                                    v303 = v301;
                                }

                                v305 = v302;
                                v306 = v303;
                            }
                            else
                            {
                                const std::int64_t v304 = CodegenInteger::FromIndex(0);
                                v305 = 0;
                                v306 = v304;
                            }

                            std::get<0>(v278[v279]) = v305;
                            std::get<1>(v278[v279]) = v306;
                        }

                        std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v307;
                        for (std::size_t v308 = 0; v308 < 9; ++v308)
                        {
                            const size_t v309 = CodegenInteger::NatDiv(v308, 3);
                            const bool v310 = !input.m_config.m_arp.m_clock[v309].m_present;
                            const bool v311 = (v310 == true);
                            double v563;
                            if (v311)
                            {
                                const bool v312 = (input.m_config.m_arp.m_settings[v308].m_cycle == true);
                                double v394;
                                if (v312)
                                {
                                    [[maybe_unused]] size_t loop_v313;
                                    loop_v313 = 0;
                                    for (std::size_t v314 = 0; v314 < 8; ++v314)
                                    {
                                        const bool v315 = (((((input.m_config.m_arp.m_settings[v308].m_rhythm.m_gate) >> v314) & 1u) != 0) == true);
                                        size_t v317;
                                        if (v315)
                                        {
                                            const size_t v316 = CodegenInteger::Add<size_t>(loop_v313, 1);
                                            v317 = v316;
                                        }
                                        else
                                        {
                                            v317 = loop_v313;
                                        }

                                        loop_v313 = v317;
                                    }

                                    const bool v318 = (input.m_config.m_arp.m_settings[v308].m_retro == true);
                                    std::int64_t v323;
                                    if (v318)
                                    {
                                        const std::int64_t v319 = CodegenInteger::FromIndex(loop_v313);
                                        const std::int64_t v320 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v321 = CodegenInteger::Subtract(v319, v320);
                                        v323 = v321;
                                    }
                                    else
                                    {
                                        const std::int64_t v322 = CodegenInteger::FromIndex(0);
                                        v323 = v322;
                                    }

                                    const double v324 = static_cast<double>(v323);
                                    const double v325 = (v324 * input.m_config.m_arp.m_settings[v308].m_interval);
                                    const double v326 = (input.m_config.m_arp.m_settings[v308].m_offset + v325);
                                    const std::int64_t v327 = CodegenInteger::FromIndex(0);
                                    const double v328 = static_cast<double>(v327);
                                    const double v329 = (v328 * input.m_config.m_arp.m_settings[v308].m_pageInterval);
                                    const double v330 = (v326 + v329);
                                    [[maybe_unused]] size_t loop_v331;
                                    loop_v331 = 0;
                                    for (std::size_t v332 = 0; v332 < 8; ++v332)
                                    {
                                        const bool v333 = (((((input.m_config.m_arp.m_settings[v308].m_rhythm.m_gate) >> v332) & 1u) != 0) == true);
                                        size_t v335;
                                        if (v333)
                                        {
                                            const size_t v334 = CodegenInteger::Add<size_t>(loop_v331, 1);
                                            v335 = v334;
                                        }
                                        else
                                        {
                                            v335 = loop_v331;
                                        }

                                        loop_v331 = v335;
                                    }

                                    const bool v336 = (input.m_config.m_arp.m_settings[v308].m_retro == true);
                                    std::int64_t v341;
                                    if (v336)
                                    {
                                        const std::int64_t v337 = CodegenInteger::FromIndex(loop_v331);
                                        const std::int64_t v338 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v339 = CodegenInteger::Subtract(v337, v338);
                                        v341 = v339;
                                    }
                                    else
                                    {
                                        const std::int64_t v340 = CodegenInteger::FromIndex(0);
                                        v341 = v340;
                                    }

                                    const double v342 = static_cast<double>(v341);
                                    const double v343 = (v342 * input.m_config.m_arp.m_settings[v308].m_interval);
                                    const double v344 = (input.m_config.m_arp.m_settings[v308].m_offset + v343);
                                    const std::int64_t v345 = CodegenInteger::FromIndex(0);
                                    const double v346 = static_cast<double>(v345);
                                    const double v347 = (v346 * input.m_config.m_arp.m_settings[v308].m_pageInterval);
                                    const double v348 = (v344 + v347);
                                    const double v349 = (v348 / 0x10000000000000p-51);
                                    const double v350 = std::floor(v349);
                                    const double v351 = (0x10000000000000p-51 * v350);
                                    const double v352 = (v330 - v351);
                                    const bool v353 = (1.0 < v352);
                                    double v355;
                                    if (v353)
                                    {
                                        const double v354 = (0x10000000000000p-51 - v352);
                                        v355 = v354;
                                    }
                                    else
                                    {
                                        v355 = v352;
                                    }

                                    v394 = v355;
                                }
                                else
                                {
                                    [[maybe_unused]] size_t loop_v356;
                                    loop_v356 = 0;
                                    for (std::size_t v357 = 0; v357 < 8; ++v357)
                                    {
                                        const bool v358 = (((((input.m_config.m_arp.m_settings[v308].m_rhythm.m_gate) >> v357) & 1u) != 0) == true);
                                        size_t v360;
                                        if (v358)
                                        {
                                            const size_t v359 = CodegenInteger::Add<size_t>(loop_v356, 1);
                                            v360 = v359;
                                        }
                                        else
                                        {
                                            v360 = loop_v356;
                                        }

                                        loop_v356 = v360;
                                    }

                                    const bool v361 = (input.m_config.m_arp.m_settings[v308].m_retro == true);
                                    std::int64_t v366;
                                    if (v361)
                                    {
                                        const std::int64_t v362 = CodegenInteger::FromIndex(loop_v356);
                                        const std::int64_t v363 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v364 = CodegenInteger::Subtract(v362, v363);
                                        v366 = v364;
                                    }
                                    else
                                    {
                                        const std::int64_t v365 = CodegenInteger::FromIndex(0);
                                        v366 = v365;
                                    }

                                    const double v367 = static_cast<double>(v366);
                                    const double v368 = (v367 * input.m_config.m_arp.m_settings[v308].m_interval);
                                    const double v369 = (input.m_config.m_arp.m_settings[v308].m_offset + v368);
                                    const std::int64_t v370 = CodegenInteger::FromIndex(0);
                                    const double v371 = static_cast<double>(v370);
                                    const double v372 = (v371 * input.m_config.m_arp.m_settings[v308].m_pageInterval);
                                    const double v373 = (v369 + v372);
                                    [[maybe_unused]] size_t loop_v374;
                                    loop_v374 = 0;
                                    for (std::size_t v375 = 0; v375 < 8; ++v375)
                                    {
                                        const bool v376 = (((((input.m_config.m_arp.m_settings[v308].m_rhythm.m_gate) >> v375) & 1u) != 0) == true);
                                        size_t v378;
                                        if (v376)
                                        {
                                            const size_t v377 = CodegenInteger::Add<size_t>(loop_v374, 1);
                                            v378 = v377;
                                        }
                                        else
                                        {
                                            v378 = loop_v374;
                                        }

                                        loop_v374 = v378;
                                    }

                                    const bool v379 = (input.m_config.m_arp.m_settings[v308].m_retro == true);
                                    std::int64_t v384;
                                    if (v379)
                                    {
                                        const std::int64_t v380 = CodegenInteger::FromIndex(loop_v374);
                                        const std::int64_t v381 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v382 = CodegenInteger::Subtract(v380, v381);
                                        v384 = v382;
                                    }
                                    else
                                    {
                                        const std::int64_t v383 = CodegenInteger::FromIndex(0);
                                        v384 = v383;
                                    }

                                    const double v385 = static_cast<double>(v384);
                                    const double v386 = (v385 * input.m_config.m_arp.m_settings[v308].m_interval);
                                    const double v387 = (input.m_config.m_arp.m_settings[v308].m_offset + v386);
                                    const std::int64_t v388 = CodegenInteger::FromIndex(0);
                                    const double v389 = static_cast<double>(v388);
                                    const double v390 = (v389 * input.m_config.m_arp.m_settings[v308].m_pageInterval);
                                    const double v391 = (v387 + v390);
                                    const double v392 = std::floor(v391);
                                    const double v393 = (v373 - v392);
                                    v394 = v393;
                                }

                                const bool v395 = (input.m_config.m_arp.m_settings[v308].m_invert == true);
                                double v397;
                                if (v395)
                                {
                                    const double v396 = (1.0 - v394);
                                    v397 = v396;
                                }
                                else
                                {
                                    v397 = v394;
                                }

                                const double v398 = (input.m_config.m_arp.m_settings[v308].m_max - input.m_config.m_arp.m_settings[v308].m_min);
                                const double v399 = (v397 * v398);
                                const double v400 = (input.m_config.m_arp.m_settings[v308].m_min + v399);
                                v563 = v400;
                            }
                            else
                            {
                                const size_t v401 = CodegenInteger::NatDiv(v308, 3);
                                const std::int64_t v402 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v308].m_rhythm.m_size);
                                const std::int64_t v403 = CodegenInteger::EuclideanMod(std::get<1>(v278[v264[v401]]), v402);
                                const size_t v404 = static_cast<size_t>(v403);
                                const size_t v405 = CodegenInteger::NatDiv(v308, 3);
                                const std::int64_t v406 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v308].m_rhythm.m_size);
                                const std::int64_t v407 = CodegenInteger::EuclideanDiv(std::get<1>(v278[v264[v405]]), v406);
                                [[maybe_unused]] size_t loop_v408;
                                loop_v408 = 0;
                                for (std::size_t v409 = 0; v409 < 8; ++v409)
                                {
                                    const bool v410 = (v409 <= v404);
                                    bool v411;
                                    if (v410)
                                    {
                                        v411 = true;
                                    }
                                    else
                                    {
                                        v411 = false;
                                    }

                                    bool v412;
                                    if (v411)
                                    {
                                        v412 = ((((input.m_config.m_arp.m_settings[v308].m_rhythm.m_gate) >> v409) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v412 = false;
                                    }

                                    const bool v413 = (v412 == true);
                                    size_t v415;
                                    if (v413)
                                    {
                                        const size_t v414 = CodegenInteger::Add<size_t>(loop_v408, 1);
                                        v415 = v414;
                                    }
                                    else
                                    {
                                        v415 = loop_v408;
                                    }

                                    loop_v408 = v415;
                                }

                                const std::int64_t v416 = CodegenInteger::FromIndex(loop_v408);
                                const std::int64_t v417 = CodegenInteger::FromIndex(1);
                                const std::int64_t v418 = CodegenInteger::Subtract(v416, v417);
                                const bool v419 = (((((input.m_config.m_arp.m_settings[v308].m_rhythm.m_gate) >> v404) & 1u) != 0) == true);
                                std::int64_t v484;
                                std::int64_t v485;
                                if (v419)
                                {
                                    v484 = v407;
                                    v485 = v418;
                                }
                                else
                                {
                                    const size_t v420 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_config.m_arp.m_settings[v308].m_rhythm.m_size));
                                    const size_t v421 = CodegenInteger::NatDiv(v308, 3);
                                    const bool v422 = (std::get<0>(v278[v264[v421]]) == 0);
                                    bool v423;
                                    if (v422)
                                    {
                                        v423 = true;
                                    }
                                    else
                                    {
                                        v423 = false;
                                    }

                                    const bool v424 = (v423 == true);
                                    size_t v429;
                                    if (v424)
                                    {
                                        v429 = input.m_config.m_arp.m_settings[v308].m_rhythm.m_size;
                                    }
                                    else
                                    {
                                        const size_t v425 = CodegenInteger::NatDiv(v308, 3);
                                        const bool v426 = (v420 <= std::get<0>(v278[v264[v425]]));
                                        size_t v428;
                                        if (v426)
                                        {
                                            v428 = v420;
                                        }
                                        else
                                        {
                                            const size_t v427 = CodegenInteger::NatDiv(v308, 3);
                                            v428 = std::get<0>(v278[v264[v427]]);
                                        }

                                        v429 = v428;
                                    }

                                    const std::int64_t v430 = CodegenInteger::FromIndex(0);
                                    const std::int64_t v431 = CodegenInteger::FromIndex(0);
                                    struct loop_v432_Type
                                    {
                                        size_t m_rhythmSlot;
                                        std::int64_t m_motivePosition;
                                        std::int64_t m_noteIndex;
                                    };

                                    [[maybe_unused]] loop_v432_Type loop_v432;
                                    loop_v432.m_rhythmSlot = v404;
                                    loop_v432.m_motivePosition = v430;
                                    loop_v432.m_noteIndex = v431;
                                    for (std::size_t v433 = 0; v433 < 15; ++v433)
                                    {
                                        const size_t v434 = (15 < v433 ? 0 : 15 - v433);
                                        const bool v435 = (v434 < v429);
                                        size_t v480;
                                        std::int64_t v481;
                                        std::int64_t v482;
                                        if (v435)
                                        {
                                            const std::int64_t v436 = static_cast<std::int64_t>(v434);
                                            const size_t v437 = CodegenInteger::NatDiv(v308, 3);
                                            const std::int64_t v438 = (std::get<1>(v278[v264[v437]]) - v436);
                                            const size_t v439 = CodegenInteger::NatDiv(v308, 3);
                                            const bool v440 = (0 < std::get<0>(v278[v264[v439]]));
                                            std::int64_t v447;
                                            if (v440)
                                            {
                                                const std::int64_t v441 = CodegenInteger::FromIndex(0);
                                                const bool v442 = (v438 < v441);
                                                std::int64_t v446;
                                                if (v442)
                                                {
                                                    const size_t v443 = CodegenInteger::NatDiv(v308, 3);
                                                    const std::int64_t v444 = static_cast<std::int64_t>(std::get<0>(v278[v264[v443]]));
                                                    const std::int64_t v445 = (v438 + v444);
                                                    v446 = v445;
                                                }
                                                else
                                                {
                                                    v446 = v438;
                                                }

                                                v447 = v446;
                                            }
                                            else
                                            {
                                                v447 = v438;
                                            }

                                            const std::int64_t v448 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v308].m_rhythm.m_size);
                                            const std::int64_t v449 = CodegenInteger::EuclideanMod(v447, v448);
                                            const size_t v450 = static_cast<size_t>(v449);
                                            const std::int64_t v451 = static_cast<std::int64_t>(v434);
                                            const size_t v452 = CodegenInteger::NatDiv(v308, 3);
                                            const std::int64_t v453 = (std::get<1>(v278[v264[v452]]) - v451);
                                            const size_t v454 = CodegenInteger::NatDiv(v308, 3);
                                            const bool v455 = (0 < std::get<0>(v278[v264[v454]]));
                                            std::int64_t v462;
                                            if (v455)
                                            {
                                                const std::int64_t v456 = CodegenInteger::FromIndex(0);
                                                const bool v457 = (v453 < v456);
                                                std::int64_t v461;
                                                if (v457)
                                                {
                                                    const size_t v458 = CodegenInteger::NatDiv(v308, 3);
                                                    const std::int64_t v459 = static_cast<std::int64_t>(std::get<0>(v278[v264[v458]]));
                                                    const std::int64_t v460 = (v453 + v459);
                                                    v461 = v460;
                                                }
                                                else
                                                {
                                                    v461 = v453;
                                                }

                                                v462 = v461;
                                            }
                                            else
                                            {
                                                v462 = v453;
                                            }

                                            const std::int64_t v463 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v308].m_rhythm.m_size);
                                            const std::int64_t v464 = CodegenInteger::EuclideanDiv(v462, v463);
                                            [[maybe_unused]] size_t loop_v465;
                                            loop_v465 = 0;
                                            for (std::size_t v466 = 0; v466 < 8; ++v466)
                                            {
                                                const bool v467 = (v466 <= v450);
                                                bool v468;
                                                if (v467)
                                                {
                                                    v468 = true;
                                                }
                                                else
                                                {
                                                    v468 = false;
                                                }

                                                bool v469;
                                                if (v468)
                                                {
                                                    v469 = ((((input.m_config.m_arp.m_settings[v308].m_rhythm.m_gate) >> v466) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v469 = false;
                                                }

                                                const bool v470 = (v469 == true);
                                                size_t v472;
                                                if (v470)
                                                {
                                                    const size_t v471 = CodegenInteger::Add<size_t>(loop_v465, 1);
                                                    v472 = v471;
                                                }
                                                else
                                                {
                                                    v472 = loop_v465;
                                                }

                                                loop_v465 = v472;
                                            }

                                            const std::int64_t v473 = CodegenInteger::FromIndex(loop_v465);
                                            const std::int64_t v474 = CodegenInteger::FromIndex(1);
                                            const std::int64_t v475 = CodegenInteger::Subtract(v473, v474);
                                            const bool v476 = (((((input.m_config.m_arp.m_settings[v308].m_rhythm.m_gate) >> v450) & 1u) != 0) == true);
                                            size_t v477;
                                            std::int64_t v478;
                                            std::int64_t v479;
                                            if (v476)
                                            {
                                                v477 = v450;
                                                v478 = v464;
                                                v479 = v475;
                                            }
                                            else
                                            {
                                                v477 = loop_v432.m_rhythmSlot;
                                                v478 = loop_v432.m_motivePosition;
                                                v479 = loop_v432.m_noteIndex;
                                            }

                                            v480 = v477;
                                            v481 = v478;
                                            v482 = v479;
                                        }
                                        else
                                        {
                                            v480 = loop_v432.m_rhythmSlot;
                                            v481 = loop_v432.m_motivePosition;
                                            v482 = loop_v432.m_noteIndex;
                                        }

                                        loop_v432.m_rhythmSlot = v480;
                                        loop_v432.m_motivePosition = v481;
                                        loop_v432.m_noteIndex = v482;
                                    }

                                    v484 = loop_v432.m_motivePosition;
                                    v485 = loop_v432.m_noteIndex;
                                }

                                const bool v486 = (input.m_config.m_arp.m_settings[v308].m_cycle == true);
                                double v556;
                                if (v486)
                                {
                                    [[maybe_unused]] size_t loop_v487;
                                    loop_v487 = 0;
                                    for (std::size_t v488 = 0; v488 < 8; ++v488)
                                    {
                                        const bool v489 = (((((input.m_config.m_arp.m_settings[v308].m_rhythm.m_gate) >> v488) & 1u) != 0) == true);
                                        size_t v491;
                                        if (v489)
                                        {
                                            const size_t v490 = CodegenInteger::Add<size_t>(loop_v487, 1);
                                            v491 = v490;
                                        }
                                        else
                                        {
                                            v491 = loop_v487;
                                        }

                                        loop_v487 = v491;
                                    }

                                    const bool v492 = (input.m_config.m_arp.m_settings[v308].m_retro == true);
                                    std::int64_t v495;
                                    if (v492)
                                    {
                                        const std::int64_t v493 = CodegenInteger::FromIndex(loop_v487);
                                        const std::int64_t v494 = CodegenInteger::Subtract(v493, v485);
                                        v495 = v494;
                                    }
                                    else
                                    {
                                        v495 = v485;
                                    }

                                    const double v496 = static_cast<double>(v495);
                                    const double v497 = (v496 * input.m_config.m_arp.m_settings[v308].m_interval);
                                    const double v498 = (input.m_config.m_arp.m_settings[v308].m_offset + v497);
                                    const double v499 = static_cast<double>(v484);
                                    const double v500 = (v499 * input.m_config.m_arp.m_settings[v308].m_pageInterval);
                                    const double v501 = (v498 + v500);
                                    [[maybe_unused]] size_t loop_v502;
                                    loop_v502 = 0;
                                    for (std::size_t v503 = 0; v503 < 8; ++v503)
                                    {
                                        const bool v504 = (((((input.m_config.m_arp.m_settings[v308].m_rhythm.m_gate) >> v503) & 1u) != 0) == true);
                                        size_t v506;
                                        if (v504)
                                        {
                                            const size_t v505 = CodegenInteger::Add<size_t>(loop_v502, 1);
                                            v506 = v505;
                                        }
                                        else
                                        {
                                            v506 = loop_v502;
                                        }

                                        loop_v502 = v506;
                                    }

                                    const bool v507 = (input.m_config.m_arp.m_settings[v308].m_retro == true);
                                    std::int64_t v510;
                                    if (v507)
                                    {
                                        const std::int64_t v508 = CodegenInteger::FromIndex(loop_v502);
                                        const std::int64_t v509 = CodegenInteger::Subtract(v508, v485);
                                        v510 = v509;
                                    }
                                    else
                                    {
                                        v510 = v485;
                                    }

                                    const double v511 = static_cast<double>(v510);
                                    const double v512 = (v511 * input.m_config.m_arp.m_settings[v308].m_interval);
                                    const double v513 = (input.m_config.m_arp.m_settings[v308].m_offset + v512);
                                    const double v514 = static_cast<double>(v484);
                                    const double v515 = (v514 * input.m_config.m_arp.m_settings[v308].m_pageInterval);
                                    const double v516 = (v513 + v515);
                                    const double v517 = (v516 / 0x10000000000000p-51);
                                    const double v518 = std::floor(v517);
                                    const double v519 = (0x10000000000000p-51 * v518);
                                    const double v520 = (v501 - v519);
                                    const bool v521 = (1.0 < v520);
                                    double v523;
                                    if (v521)
                                    {
                                        const double v522 = (0x10000000000000p-51 - v520);
                                        v523 = v522;
                                    }
                                    else
                                    {
                                        v523 = v520;
                                    }

                                    v556 = v523;
                                }
                                else
                                {
                                    [[maybe_unused]] size_t loop_v524;
                                    loop_v524 = 0;
                                    for (std::size_t v525 = 0; v525 < 8; ++v525)
                                    {
                                        const bool v526 = (((((input.m_config.m_arp.m_settings[v308].m_rhythm.m_gate) >> v525) & 1u) != 0) == true);
                                        size_t v528;
                                        if (v526)
                                        {
                                            const size_t v527 = CodegenInteger::Add<size_t>(loop_v524, 1);
                                            v528 = v527;
                                        }
                                        else
                                        {
                                            v528 = loop_v524;
                                        }

                                        loop_v524 = v528;
                                    }

                                    const bool v529 = (input.m_config.m_arp.m_settings[v308].m_retro == true);
                                    std::int64_t v532;
                                    if (v529)
                                    {
                                        const std::int64_t v530 = CodegenInteger::FromIndex(loop_v524);
                                        const std::int64_t v531 = CodegenInteger::Subtract(v530, v485);
                                        v532 = v531;
                                    }
                                    else
                                    {
                                        v532 = v485;
                                    }

                                    const double v533 = static_cast<double>(v532);
                                    const double v534 = (v533 * input.m_config.m_arp.m_settings[v308].m_interval);
                                    const double v535 = (input.m_config.m_arp.m_settings[v308].m_offset + v534);
                                    const double v536 = static_cast<double>(v484);
                                    const double v537 = (v536 * input.m_config.m_arp.m_settings[v308].m_pageInterval);
                                    const double v538 = (v535 + v537);
                                    [[maybe_unused]] size_t loop_v539;
                                    loop_v539 = 0;
                                    for (std::size_t v540 = 0; v540 < 8; ++v540)
                                    {
                                        const bool v541 = (((((input.m_config.m_arp.m_settings[v308].m_rhythm.m_gate) >> v540) & 1u) != 0) == true);
                                        size_t v543;
                                        if (v541)
                                        {
                                            const size_t v542 = CodegenInteger::Add<size_t>(loop_v539, 1);
                                            v543 = v542;
                                        }
                                        else
                                        {
                                            v543 = loop_v539;
                                        }

                                        loop_v539 = v543;
                                    }

                                    const bool v544 = (input.m_config.m_arp.m_settings[v308].m_retro == true);
                                    std::int64_t v547;
                                    if (v544)
                                    {
                                        const std::int64_t v545 = CodegenInteger::FromIndex(loop_v539);
                                        const std::int64_t v546 = CodegenInteger::Subtract(v545, v485);
                                        v547 = v546;
                                    }
                                    else
                                    {
                                        v547 = v485;
                                    }

                                    const double v548 = static_cast<double>(v547);
                                    const double v549 = (v548 * input.m_config.m_arp.m_settings[v308].m_interval);
                                    const double v550 = (input.m_config.m_arp.m_settings[v308].m_offset + v549);
                                    const double v551 = static_cast<double>(v484);
                                    const double v552 = (v551 * input.m_config.m_arp.m_settings[v308].m_pageInterval);
                                    const double v553 = (v550 + v552);
                                    const double v554 = std::floor(v553);
                                    const double v555 = (v538 - v554);
                                    v556 = v555;
                                }

                                const bool v557 = (input.m_config.m_arp.m_settings[v308].m_invert == true);
                                double v559;
                                if (v557)
                                {
                                    const double v558 = (1.0 - v556);
                                    v559 = v558;
                                }
                                else
                                {
                                    v559 = v556;
                                }

                                const double v560 = (input.m_config.m_arp.m_settings[v308].m_max - input.m_config.m_arp.m_settings[v308].m_min);
                                const double v561 = (v559 * v560);
                                const double v562 = (input.m_config.m_arp.m_settings[v308].m_min + v561);
                                v563 = v562;
                            }

                            const std::int64_t v564 = static_cast<std::int64_t>(1);
                            const std::int64_t v565 = (v105 - v564);
                            const size_t v566 = CodegenInteger::NatDiv(v308, 3);
                            [[maybe_unused]] const auto v567 = SelectNonagonPitch::EvaluateFields(input.m_config.m_harmonic, v308, loop_v229, v563);
                            std::get<0>(std::get<0>(v307[v308])) = v565;
                            std::get<1>(std::get<0>(v307[v308])) = loop_v229;
                            std::get<0>(std::get<2>(std::get<0>(v307[v308]))) = std::get<0>(v278[v264[v566]]);
                            std::get<1>(std::get<2>(std::get<0>(v307[v308]))) = std::get<1>(v278[v264[v566]]);
                            std::get<1>(v307[v308]) = v563;
                            std::get<0>(std::get<0>(std::get<2>(v307[v308])))[0] = v567.m_selectedSection.m_high[0];
                            std::get<0>(std::get<0>(std::get<2>(v307[v308])))[1] = v567.m_selectedSection.m_high[1];
                            std::get<0>(std::get<0>(std::get<2>(v307[v308])))[2] = v567.m_selectedSection.m_high[2];
                            std::get<1>(std::get<0>(std::get<2>(v307[v308])))[0] = v567.m_selectedSection.m_total[0];
                            std::get<1>(std::get<0>(std::get<2>(v307[v308])))[1] = v567.m_selectedSection.m_total[1];
                            std::get<1>(std::get<0>(std::get<2>(v307[v308])))[2] = v567.m_selectedSection.m_total[2];
                            std::get<0>(std::get<0>(std::get<1>(std::get<2>(v307[v308])))) = v567.m_value.m_fraction.m_numerator;
                            std::get<1>(std::get<0>(std::get<1>(std::get<2>(v307[v308])))) = v567.m_value.m_fraction.m_denominator;
                            std::get<1>(std::get<1>(std::get<2>(v307[v308]))) = v567.m_value.m_octave;
                            std::get<2>(std::get<1>(std::get<2>(v307[v308]))) = v567.m_value.m_fractionOctaves;
                        }

                        [[maybe_unused]] unsigned char loop_v568;
                        loop_v568 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v569 = 0; v569 < 6; ++v569)
                        {
                            const std::int64_t v570 = static_cast<std::int64_t>(input.m_config.m_time.m_period[v569]);
                            const std::int64_t v571 = CodegenInteger::FloorDiv(v105, v570);
                            bool v572;
                            size_t v573;
                            if (input.m_config.m_time.m_rhythm[v569].m_reset.m_present)
                            {
                                v572 = true;
                                v573 = input.m_config.m_time.m_period[input.m_config.m_time.m_rhythm[v569].m_reset.m_value];
                            }
                            else
                            {
                                v572 = false;
                                v573 = size_t{};
                            }

                            size_t v580;
                            if (v572)
                            {
                                const size_t v574 = CodegenInteger::NatMod(v573, input.m_config.m_time.m_period[v569]);
                                const bool v575 = (v574 == 0);
                                bool v576;
                                if (v575)
                                {
                                    v576 = true;
                                }
                                else
                                {
                                    v576 = false;
                                }

                                const bool v577 = (v576 == true);
                                size_t v579;
                                if (v577)
                                {
                                    const size_t v578 = CodegenInteger::NatDiv(v573, input.m_config.m_time.m_period[v569]);
                                    v579 = v578;
                                }
                                else
                                {
                                    v579 = 0;
                                }

                                v580 = v579;
                            }
                            else
                            {
                                v580 = 0;
                            }

                            const bool v581 = (0 < v580);
                            std::int64_t v585;
                            if (v581)
                            {
                                const std::int64_t v582 = static_cast<std::int64_t>(v580);
                                const std::int64_t v583 = CodegenInteger::EuclideanMod(v571, v582);
                                v585 = v583;
                            }
                            else
                            {
                                v585 = v571;
                            }

                            const std::int64_t v586 = CodegenInteger::FromIndex(input.m_config.m_time.m_rhythm[v569].m_gates.m_size);
                            const std::int64_t v587 = CodegenInteger::EuclideanMod(v585, v586);
                            const size_t v588 = static_cast<size_t>(v587);
                            const bool v589 = (((((input.m_config.m_time.m_rhythm[v569].m_gates.m_gate) >> v588) & 1u) != 0) == true);
                            unsigned char v592;
                            if (v589)
                            {
                                const unsigned char v590 = static_cast<unsigned char>((v569 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v569 : 0ULL) & 63ULL);
                                const unsigned char v591 = (loop_v568 | v590);
                                v592 = v591;
                            }
                            else
                            {
                                v592 = loop_v568;
                            }

                            loop_v568 = v592;
                        }

                        std::array<std::tuple<size_t, size_t>, 3> v593;
                        for (std::size_t v594 = 0; v594 < 3; ++v594)
                        {
                            bool v595;
                            size_t v596;
                            if (input.m_config.m_arp.m_clock[v594].m_present)
                            {
                                v595 = true;
                                v596 = input.m_config.m_arp.m_clock[v594].m_value;
                            }
                            else
                            {
                                v595 = false;
                                v596 = size_t{};
                            }

                            size_t v597;
                            if (v595)
                            {
                                v597 = v596;
                            }
                            else
                            {
                                v597 = 6;
                            }

                            bool v598;
                            size_t v599;
                            if (input.m_config.m_arp.m_reset[v594].m_present)
                            {
                                v598 = true;
                                v599 = input.m_config.m_arp.m_reset[v594].m_value;
                            }
                            else
                            {
                                v598 = false;
                                v599 = size_t{};
                            }

                            size_t v600;
                            if (v598)
                            {
                                v600 = v599;
                            }
                            else
                            {
                                v600 = 6;
                            }

                            std::get<0>(v593[v594]) = v597;
                            std::get<1>(v593[v594]) = v600;
                        }

                        std::array<size_t, 3> v601;
                        for (std::size_t v602 = 0; v602 < 3; ++v602)
                        {
                            [[maybe_unused]] size_t loop_v603;
                            loop_v603 = v602;
                            for (std::size_t v604 = 0; v604 < 3; ++v604)
                            {
                                const bool v605 = (v604 < loop_v603);
                                bool v606;
                                if (v605)
                                {
                                    v606 = true;
                                }
                                else
                                {
                                    v606 = false;
                                }

                                bool v609;
                                if (v606)
                                {
                                    const bool v607 = (std::get<0>(v593[v604]) == std::get<0>(v593[v602]));
                                    bool v608;
                                    if (v607)
                                    {
                                        v608 = true;
                                    }
                                    else
                                    {
                                        v608 = false;
                                    }

                                    v609 = v608;
                                }
                                else
                                {
                                    v609 = false;
                                }

                                bool v612;
                                if (v609)
                                {
                                    const bool v610 = (std::get<1>(v593[v604]) == std::get<1>(v593[v602]));
                                    bool v611;
                                    if (v610)
                                    {
                                        v611 = true;
                                    }
                                    else
                                    {
                                        v611 = false;
                                    }

                                    v612 = v611;
                                }
                                else
                                {
                                    v612 = false;
                                }

                                const bool v613 = (v612 == true);
                                size_t v614;
                                if (v613)
                                {
                                    v614 = v604;
                                }
                                else
                                {
                                    v614 = loop_v603;
                                }

                                loop_v603 = v614;
                            }

                            v601[v602] = loop_v603;
                        }

                        std::array<std::tuple<size_t, std::int64_t>, 3> v615;
                        for (std::size_t v616 = 0; v616 < 3; ++v616)
                        {
                            const bool v617 = (v601[v616] == v616);
                            bool v618;
                            if (v617)
                            {
                                v618 = true;
                            }
                            else
                            {
                                v618 = false;
                            }

                            const bool v619 = (v618 == true);
                            size_t v640;
                            std::int64_t v641;
                            if (v619)
                            {
                                size_t v637;
                                std::int64_t v638;
                                if (input.m_config.m_arp.m_clock[v616].m_present)
                                {
                                    const std::int64_t v620 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v616].m_value]);
                                    const std::int64_t v621 = CodegenInteger::FloorDiv(v105, v620);
                                    bool v622;
                                    size_t v623;
                                    if (input.m_config.m_arp.m_reset[v616].m_present)
                                    {
                                        v622 = true;
                                        v623 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v616].m_value];
                                    }
                                    else
                                    {
                                        v622 = false;
                                        v623 = size_t{};
                                    }

                                    size_t v630;
                                    if (v622)
                                    {
                                        const size_t v624 = CodegenInteger::NatMod(v623, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v616].m_value]);
                                        const bool v625 = (v624 == 0);
                                        bool v626;
                                        if (v625)
                                        {
                                            v626 = true;
                                        }
                                        else
                                        {
                                            v626 = false;
                                        }

                                        const bool v627 = (v626 == true);
                                        size_t v629;
                                        if (v627)
                                        {
                                            const size_t v628 = CodegenInteger::NatDiv(v623, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v616].m_value]);
                                            v629 = v628;
                                        }
                                        else
                                        {
                                            v629 = 0;
                                        }

                                        v630 = v629;
                                    }
                                    else
                                    {
                                        v630 = 0;
                                    }

                                    const bool v631 = (0 < v630);
                                    size_t v634;
                                    std::int64_t v635;
                                    if (v631)
                                    {
                                        const std::int64_t v632 = static_cast<std::int64_t>(v630);
                                        const std::int64_t v633 = CodegenInteger::EuclideanMod(v621, v632);
                                        v634 = v630;
                                        v635 = v633;
                                    }
                                    else
                                    {
                                        v634 = v630;
                                        v635 = v621;
                                    }

                                    v637 = v634;
                                    v638 = v635;
                                }
                                else
                                {
                                    const std::int64_t v636 = CodegenInteger::FromIndex(0);
                                    v637 = 0;
                                    v638 = v636;
                                }

                                v640 = v637;
                                v641 = v638;
                            }
                            else
                            {
                                const std::int64_t v639 = CodegenInteger::FromIndex(0);
                                v640 = 0;
                                v641 = v639;
                            }

                            std::get<0>(v615[v616]) = v640;
                            std::get<1>(v615[v616]) = v641;
                        }

                        std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v642;
                        for (std::size_t v643 = 0; v643 < 9; ++v643)
                        {
                            const size_t v644 = CodegenInteger::NatDiv(v643, 3);
                            const bool v645 = !input.m_config.m_arp.m_clock[v644].m_present;
                            const bool v646 = (v645 == true);
                            double v898;
                            if (v646)
                            {
                                const bool v647 = (input.m_config.m_arp.m_settings[v643].m_cycle == true);
                                double v729;
                                if (v647)
                                {
                                    [[maybe_unused]] size_t loop_v648;
                                    loop_v648 = 0;
                                    for (std::size_t v649 = 0; v649 < 8; ++v649)
                                    {
                                        const bool v650 = (((((input.m_config.m_arp.m_settings[v643].m_rhythm.m_gate) >> v649) & 1u) != 0) == true);
                                        size_t v652;
                                        if (v650)
                                        {
                                            const size_t v651 = CodegenInteger::Add<size_t>(loop_v648, 1);
                                            v652 = v651;
                                        }
                                        else
                                        {
                                            v652 = loop_v648;
                                        }

                                        loop_v648 = v652;
                                    }

                                    const bool v653 = (input.m_config.m_arp.m_settings[v643].m_retro == true);
                                    std::int64_t v658;
                                    if (v653)
                                    {
                                        const std::int64_t v654 = CodegenInteger::FromIndex(loop_v648);
                                        const std::int64_t v655 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v656 = CodegenInteger::Subtract(v654, v655);
                                        v658 = v656;
                                    }
                                    else
                                    {
                                        const std::int64_t v657 = CodegenInteger::FromIndex(0);
                                        v658 = v657;
                                    }

                                    const double v659 = static_cast<double>(v658);
                                    const double v660 = (v659 * input.m_config.m_arp.m_settings[v643].m_interval);
                                    const double v661 = (input.m_config.m_arp.m_settings[v643].m_offset + v660);
                                    const std::int64_t v662 = CodegenInteger::FromIndex(0);
                                    const double v663 = static_cast<double>(v662);
                                    const double v664 = (v663 * input.m_config.m_arp.m_settings[v643].m_pageInterval);
                                    const double v665 = (v661 + v664);
                                    [[maybe_unused]] size_t loop_v666;
                                    loop_v666 = 0;
                                    for (std::size_t v667 = 0; v667 < 8; ++v667)
                                    {
                                        const bool v668 = (((((input.m_config.m_arp.m_settings[v643].m_rhythm.m_gate) >> v667) & 1u) != 0) == true);
                                        size_t v670;
                                        if (v668)
                                        {
                                            const size_t v669 = CodegenInteger::Add<size_t>(loop_v666, 1);
                                            v670 = v669;
                                        }
                                        else
                                        {
                                            v670 = loop_v666;
                                        }

                                        loop_v666 = v670;
                                    }

                                    const bool v671 = (input.m_config.m_arp.m_settings[v643].m_retro == true);
                                    std::int64_t v676;
                                    if (v671)
                                    {
                                        const std::int64_t v672 = CodegenInteger::FromIndex(loop_v666);
                                        const std::int64_t v673 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v674 = CodegenInteger::Subtract(v672, v673);
                                        v676 = v674;
                                    }
                                    else
                                    {
                                        const std::int64_t v675 = CodegenInteger::FromIndex(0);
                                        v676 = v675;
                                    }

                                    const double v677 = static_cast<double>(v676);
                                    const double v678 = (v677 * input.m_config.m_arp.m_settings[v643].m_interval);
                                    const double v679 = (input.m_config.m_arp.m_settings[v643].m_offset + v678);
                                    const std::int64_t v680 = CodegenInteger::FromIndex(0);
                                    const double v681 = static_cast<double>(v680);
                                    const double v682 = (v681 * input.m_config.m_arp.m_settings[v643].m_pageInterval);
                                    const double v683 = (v679 + v682);
                                    const double v684 = (v683 / 0x10000000000000p-51);
                                    const double v685 = std::floor(v684);
                                    const double v686 = (0x10000000000000p-51 * v685);
                                    const double v687 = (v665 - v686);
                                    const bool v688 = (1.0 < v687);
                                    double v690;
                                    if (v688)
                                    {
                                        const double v689 = (0x10000000000000p-51 - v687);
                                        v690 = v689;
                                    }
                                    else
                                    {
                                        v690 = v687;
                                    }

                                    v729 = v690;
                                }
                                else
                                {
                                    [[maybe_unused]] size_t loop_v691;
                                    loop_v691 = 0;
                                    for (std::size_t v692 = 0; v692 < 8; ++v692)
                                    {
                                        const bool v693 = (((((input.m_config.m_arp.m_settings[v643].m_rhythm.m_gate) >> v692) & 1u) != 0) == true);
                                        size_t v695;
                                        if (v693)
                                        {
                                            const size_t v694 = CodegenInteger::Add<size_t>(loop_v691, 1);
                                            v695 = v694;
                                        }
                                        else
                                        {
                                            v695 = loop_v691;
                                        }

                                        loop_v691 = v695;
                                    }

                                    const bool v696 = (input.m_config.m_arp.m_settings[v643].m_retro == true);
                                    std::int64_t v701;
                                    if (v696)
                                    {
                                        const std::int64_t v697 = CodegenInteger::FromIndex(loop_v691);
                                        const std::int64_t v698 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v699 = CodegenInteger::Subtract(v697, v698);
                                        v701 = v699;
                                    }
                                    else
                                    {
                                        const std::int64_t v700 = CodegenInteger::FromIndex(0);
                                        v701 = v700;
                                    }

                                    const double v702 = static_cast<double>(v701);
                                    const double v703 = (v702 * input.m_config.m_arp.m_settings[v643].m_interval);
                                    const double v704 = (input.m_config.m_arp.m_settings[v643].m_offset + v703);
                                    const std::int64_t v705 = CodegenInteger::FromIndex(0);
                                    const double v706 = static_cast<double>(v705);
                                    const double v707 = (v706 * input.m_config.m_arp.m_settings[v643].m_pageInterval);
                                    const double v708 = (v704 + v707);
                                    [[maybe_unused]] size_t loop_v709;
                                    loop_v709 = 0;
                                    for (std::size_t v710 = 0; v710 < 8; ++v710)
                                    {
                                        const bool v711 = (((((input.m_config.m_arp.m_settings[v643].m_rhythm.m_gate) >> v710) & 1u) != 0) == true);
                                        size_t v713;
                                        if (v711)
                                        {
                                            const size_t v712 = CodegenInteger::Add<size_t>(loop_v709, 1);
                                            v713 = v712;
                                        }
                                        else
                                        {
                                            v713 = loop_v709;
                                        }

                                        loop_v709 = v713;
                                    }

                                    const bool v714 = (input.m_config.m_arp.m_settings[v643].m_retro == true);
                                    std::int64_t v719;
                                    if (v714)
                                    {
                                        const std::int64_t v715 = CodegenInteger::FromIndex(loop_v709);
                                        const std::int64_t v716 = CodegenInteger::FromIndex(0);
                                        const std::int64_t v717 = CodegenInteger::Subtract(v715, v716);
                                        v719 = v717;
                                    }
                                    else
                                    {
                                        const std::int64_t v718 = CodegenInteger::FromIndex(0);
                                        v719 = v718;
                                    }

                                    const double v720 = static_cast<double>(v719);
                                    const double v721 = (v720 * input.m_config.m_arp.m_settings[v643].m_interval);
                                    const double v722 = (input.m_config.m_arp.m_settings[v643].m_offset + v721);
                                    const std::int64_t v723 = CodegenInteger::FromIndex(0);
                                    const double v724 = static_cast<double>(v723);
                                    const double v725 = (v724 * input.m_config.m_arp.m_settings[v643].m_pageInterval);
                                    const double v726 = (v722 + v725);
                                    const double v727 = std::floor(v726);
                                    const double v728 = (v708 - v727);
                                    v729 = v728;
                                }

                                const bool v730 = (input.m_config.m_arp.m_settings[v643].m_invert == true);
                                double v732;
                                if (v730)
                                {
                                    const double v731 = (1.0 - v729);
                                    v732 = v731;
                                }
                                else
                                {
                                    v732 = v729;
                                }

                                const double v733 = (input.m_config.m_arp.m_settings[v643].m_max - input.m_config.m_arp.m_settings[v643].m_min);
                                const double v734 = (v732 * v733);
                                const double v735 = (input.m_config.m_arp.m_settings[v643].m_min + v734);
                                v898 = v735;
                            }
                            else
                            {
                                const size_t v736 = CodegenInteger::NatDiv(v643, 3);
                                const std::int64_t v737 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v643].m_rhythm.m_size);
                                const std::int64_t v738 = CodegenInteger::EuclideanMod(std::get<1>(v615[v601[v736]]), v737);
                                const size_t v739 = static_cast<size_t>(v738);
                                const size_t v740 = CodegenInteger::NatDiv(v643, 3);
                                const std::int64_t v741 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v643].m_rhythm.m_size);
                                const std::int64_t v742 = CodegenInteger::EuclideanDiv(std::get<1>(v615[v601[v740]]), v741);
                                [[maybe_unused]] size_t loop_v743;
                                loop_v743 = 0;
                                for (std::size_t v744 = 0; v744 < 8; ++v744)
                                {
                                    const bool v745 = (v744 <= v739);
                                    bool v746;
                                    if (v745)
                                    {
                                        v746 = true;
                                    }
                                    else
                                    {
                                        v746 = false;
                                    }

                                    bool v747;
                                    if (v746)
                                    {
                                        v747 = ((((input.m_config.m_arp.m_settings[v643].m_rhythm.m_gate) >> v744) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v747 = false;
                                    }

                                    const bool v748 = (v747 == true);
                                    size_t v750;
                                    if (v748)
                                    {
                                        const size_t v749 = CodegenInteger::Add<size_t>(loop_v743, 1);
                                        v750 = v749;
                                    }
                                    else
                                    {
                                        v750 = loop_v743;
                                    }

                                    loop_v743 = v750;
                                }

                                const std::int64_t v751 = CodegenInteger::FromIndex(loop_v743);
                                const std::int64_t v752 = CodegenInteger::FromIndex(1);
                                const std::int64_t v753 = CodegenInteger::Subtract(v751, v752);
                                const bool v754 = (((((input.m_config.m_arp.m_settings[v643].m_rhythm.m_gate) >> v739) & 1u) != 0) == true);
                                std::int64_t v819;
                                std::int64_t v820;
                                if (v754)
                                {
                                    v819 = v742;
                                    v820 = v753;
                                }
                                else
                                {
                                    const size_t v755 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_config.m_arp.m_settings[v643].m_rhythm.m_size));
                                    const size_t v756 = CodegenInteger::NatDiv(v643, 3);
                                    const bool v757 = (std::get<0>(v615[v601[v756]]) == 0);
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
                                    size_t v764;
                                    if (v759)
                                    {
                                        v764 = input.m_config.m_arp.m_settings[v643].m_rhythm.m_size;
                                    }
                                    else
                                    {
                                        const size_t v760 = CodegenInteger::NatDiv(v643, 3);
                                        const bool v761 = (v755 <= std::get<0>(v615[v601[v760]]));
                                        size_t v763;
                                        if (v761)
                                        {
                                            v763 = v755;
                                        }
                                        else
                                        {
                                            const size_t v762 = CodegenInteger::NatDiv(v643, 3);
                                            v763 = std::get<0>(v615[v601[v762]]);
                                        }

                                        v764 = v763;
                                    }

                                    const std::int64_t v765 = CodegenInteger::FromIndex(0);
                                    const std::int64_t v766 = CodegenInteger::FromIndex(0);
                                    struct loop_v767_Type
                                    {
                                        size_t m_rhythmSlot;
                                        std::int64_t m_motivePosition;
                                        std::int64_t m_noteIndex;
                                    };

                                    [[maybe_unused]] loop_v767_Type loop_v767;
                                    loop_v767.m_rhythmSlot = v739;
                                    loop_v767.m_motivePosition = v765;
                                    loop_v767.m_noteIndex = v766;
                                    for (std::size_t v768 = 0; v768 < 15; ++v768)
                                    {
                                        const size_t v769 = (15 < v768 ? 0 : 15 - v768);
                                        const bool v770 = (v769 < v764);
                                        size_t v815;
                                        std::int64_t v816;
                                        std::int64_t v817;
                                        if (v770)
                                        {
                                            const std::int64_t v771 = static_cast<std::int64_t>(v769);
                                            const size_t v772 = CodegenInteger::NatDiv(v643, 3);
                                            const std::int64_t v773 = (std::get<1>(v615[v601[v772]]) - v771);
                                            const size_t v774 = CodegenInteger::NatDiv(v643, 3);
                                            const bool v775 = (0 < std::get<0>(v615[v601[v774]]));
                                            std::int64_t v782;
                                            if (v775)
                                            {
                                                const std::int64_t v776 = CodegenInteger::FromIndex(0);
                                                const bool v777 = (v773 < v776);
                                                std::int64_t v781;
                                                if (v777)
                                                {
                                                    const size_t v778 = CodegenInteger::NatDiv(v643, 3);
                                                    const std::int64_t v779 = static_cast<std::int64_t>(std::get<0>(v615[v601[v778]]));
                                                    const std::int64_t v780 = (v773 + v779);
                                                    v781 = v780;
                                                }
                                                else
                                                {
                                                    v781 = v773;
                                                }

                                                v782 = v781;
                                            }
                                            else
                                            {
                                                v782 = v773;
                                            }

                                            const std::int64_t v783 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v643].m_rhythm.m_size);
                                            const std::int64_t v784 = CodegenInteger::EuclideanMod(v782, v783);
                                            const size_t v785 = static_cast<size_t>(v784);
                                            const std::int64_t v786 = static_cast<std::int64_t>(v769);
                                            const size_t v787 = CodegenInteger::NatDiv(v643, 3);
                                            const std::int64_t v788 = (std::get<1>(v615[v601[v787]]) - v786);
                                            const size_t v789 = CodegenInteger::NatDiv(v643, 3);
                                            const bool v790 = (0 < std::get<0>(v615[v601[v789]]));
                                            std::int64_t v797;
                                            if (v790)
                                            {
                                                const std::int64_t v791 = CodegenInteger::FromIndex(0);
                                                const bool v792 = (v788 < v791);
                                                std::int64_t v796;
                                                if (v792)
                                                {
                                                    const size_t v793 = CodegenInteger::NatDiv(v643, 3);
                                                    const std::int64_t v794 = static_cast<std::int64_t>(std::get<0>(v615[v601[v793]]));
                                                    const std::int64_t v795 = (v788 + v794);
                                                    v796 = v795;
                                                }
                                                else
                                                {
                                                    v796 = v788;
                                                }

                                                v797 = v796;
                                            }
                                            else
                                            {
                                                v797 = v788;
                                            }

                                            const std::int64_t v798 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v643].m_rhythm.m_size);
                                            const std::int64_t v799 = CodegenInteger::EuclideanDiv(v797, v798);
                                            [[maybe_unused]] size_t loop_v800;
                                            loop_v800 = 0;
                                            for (std::size_t v801 = 0; v801 < 8; ++v801)
                                            {
                                                const bool v802 = (v801 <= v785);
                                                bool v803;
                                                if (v802)
                                                {
                                                    v803 = true;
                                                }
                                                else
                                                {
                                                    v803 = false;
                                                }

                                                bool v804;
                                                if (v803)
                                                {
                                                    v804 = ((((input.m_config.m_arp.m_settings[v643].m_rhythm.m_gate) >> v801) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v804 = false;
                                                }

                                                const bool v805 = (v804 == true);
                                                size_t v807;
                                                if (v805)
                                                {
                                                    const size_t v806 = CodegenInteger::Add<size_t>(loop_v800, 1);
                                                    v807 = v806;
                                                }
                                                else
                                                {
                                                    v807 = loop_v800;
                                                }

                                                loop_v800 = v807;
                                            }

                                            const std::int64_t v808 = CodegenInteger::FromIndex(loop_v800);
                                            const std::int64_t v809 = CodegenInteger::FromIndex(1);
                                            const std::int64_t v810 = CodegenInteger::Subtract(v808, v809);
                                            const bool v811 = (((((input.m_config.m_arp.m_settings[v643].m_rhythm.m_gate) >> v785) & 1u) != 0) == true);
                                            size_t v812;
                                            std::int64_t v813;
                                            std::int64_t v814;
                                            if (v811)
                                            {
                                                v812 = v785;
                                                v813 = v799;
                                                v814 = v810;
                                            }
                                            else
                                            {
                                                v812 = loop_v767.m_rhythmSlot;
                                                v813 = loop_v767.m_motivePosition;
                                                v814 = loop_v767.m_noteIndex;
                                            }

                                            v815 = v812;
                                            v816 = v813;
                                            v817 = v814;
                                        }
                                        else
                                        {
                                            v815 = loop_v767.m_rhythmSlot;
                                            v816 = loop_v767.m_motivePosition;
                                            v817 = loop_v767.m_noteIndex;
                                        }

                                        loop_v767.m_rhythmSlot = v815;
                                        loop_v767.m_motivePosition = v816;
                                        loop_v767.m_noteIndex = v817;
                                    }

                                    v819 = loop_v767.m_motivePosition;
                                    v820 = loop_v767.m_noteIndex;
                                }

                                const bool v821 = (input.m_config.m_arp.m_settings[v643].m_cycle == true);
                                double v891;
                                if (v821)
                                {
                                    [[maybe_unused]] size_t loop_v822;
                                    loop_v822 = 0;
                                    for (std::size_t v823 = 0; v823 < 8; ++v823)
                                    {
                                        const bool v824 = (((((input.m_config.m_arp.m_settings[v643].m_rhythm.m_gate) >> v823) & 1u) != 0) == true);
                                        size_t v826;
                                        if (v824)
                                        {
                                            const size_t v825 = CodegenInteger::Add<size_t>(loop_v822, 1);
                                            v826 = v825;
                                        }
                                        else
                                        {
                                            v826 = loop_v822;
                                        }

                                        loop_v822 = v826;
                                    }

                                    const bool v827 = (input.m_config.m_arp.m_settings[v643].m_retro == true);
                                    std::int64_t v830;
                                    if (v827)
                                    {
                                        const std::int64_t v828 = CodegenInteger::FromIndex(loop_v822);
                                        const std::int64_t v829 = CodegenInteger::Subtract(v828, v820);
                                        v830 = v829;
                                    }
                                    else
                                    {
                                        v830 = v820;
                                    }

                                    const double v831 = static_cast<double>(v830);
                                    const double v832 = (v831 * input.m_config.m_arp.m_settings[v643].m_interval);
                                    const double v833 = (input.m_config.m_arp.m_settings[v643].m_offset + v832);
                                    const double v834 = static_cast<double>(v819);
                                    const double v835 = (v834 * input.m_config.m_arp.m_settings[v643].m_pageInterval);
                                    const double v836 = (v833 + v835);
                                    [[maybe_unused]] size_t loop_v837;
                                    loop_v837 = 0;
                                    for (std::size_t v838 = 0; v838 < 8; ++v838)
                                    {
                                        const bool v839 = (((((input.m_config.m_arp.m_settings[v643].m_rhythm.m_gate) >> v838) & 1u) != 0) == true);
                                        size_t v841;
                                        if (v839)
                                        {
                                            const size_t v840 = CodegenInteger::Add<size_t>(loop_v837, 1);
                                            v841 = v840;
                                        }
                                        else
                                        {
                                            v841 = loop_v837;
                                        }

                                        loop_v837 = v841;
                                    }

                                    const bool v842 = (input.m_config.m_arp.m_settings[v643].m_retro == true);
                                    std::int64_t v845;
                                    if (v842)
                                    {
                                        const std::int64_t v843 = CodegenInteger::FromIndex(loop_v837);
                                        const std::int64_t v844 = CodegenInteger::Subtract(v843, v820);
                                        v845 = v844;
                                    }
                                    else
                                    {
                                        v845 = v820;
                                    }

                                    const double v846 = static_cast<double>(v845);
                                    const double v847 = (v846 * input.m_config.m_arp.m_settings[v643].m_interval);
                                    const double v848 = (input.m_config.m_arp.m_settings[v643].m_offset + v847);
                                    const double v849 = static_cast<double>(v819);
                                    const double v850 = (v849 * input.m_config.m_arp.m_settings[v643].m_pageInterval);
                                    const double v851 = (v848 + v850);
                                    const double v852 = (v851 / 0x10000000000000p-51);
                                    const double v853 = std::floor(v852);
                                    const double v854 = (0x10000000000000p-51 * v853);
                                    const double v855 = (v836 - v854);
                                    const bool v856 = (1.0 < v855);
                                    double v858;
                                    if (v856)
                                    {
                                        const double v857 = (0x10000000000000p-51 - v855);
                                        v858 = v857;
                                    }
                                    else
                                    {
                                        v858 = v855;
                                    }

                                    v891 = v858;
                                }
                                else
                                {
                                    [[maybe_unused]] size_t loop_v859;
                                    loop_v859 = 0;
                                    for (std::size_t v860 = 0; v860 < 8; ++v860)
                                    {
                                        const bool v861 = (((((input.m_config.m_arp.m_settings[v643].m_rhythm.m_gate) >> v860) & 1u) != 0) == true);
                                        size_t v863;
                                        if (v861)
                                        {
                                            const size_t v862 = CodegenInteger::Add<size_t>(loop_v859, 1);
                                            v863 = v862;
                                        }
                                        else
                                        {
                                            v863 = loop_v859;
                                        }

                                        loop_v859 = v863;
                                    }

                                    const bool v864 = (input.m_config.m_arp.m_settings[v643].m_retro == true);
                                    std::int64_t v867;
                                    if (v864)
                                    {
                                        const std::int64_t v865 = CodegenInteger::FromIndex(loop_v859);
                                        const std::int64_t v866 = CodegenInteger::Subtract(v865, v820);
                                        v867 = v866;
                                    }
                                    else
                                    {
                                        v867 = v820;
                                    }

                                    const double v868 = static_cast<double>(v867);
                                    const double v869 = (v868 * input.m_config.m_arp.m_settings[v643].m_interval);
                                    const double v870 = (input.m_config.m_arp.m_settings[v643].m_offset + v869);
                                    const double v871 = static_cast<double>(v819);
                                    const double v872 = (v871 * input.m_config.m_arp.m_settings[v643].m_pageInterval);
                                    const double v873 = (v870 + v872);
                                    [[maybe_unused]] size_t loop_v874;
                                    loop_v874 = 0;
                                    for (std::size_t v875 = 0; v875 < 8; ++v875)
                                    {
                                        const bool v876 = (((((input.m_config.m_arp.m_settings[v643].m_rhythm.m_gate) >> v875) & 1u) != 0) == true);
                                        size_t v878;
                                        if (v876)
                                        {
                                            const size_t v877 = CodegenInteger::Add<size_t>(loop_v874, 1);
                                            v878 = v877;
                                        }
                                        else
                                        {
                                            v878 = loop_v874;
                                        }

                                        loop_v874 = v878;
                                    }

                                    const bool v879 = (input.m_config.m_arp.m_settings[v643].m_retro == true);
                                    std::int64_t v882;
                                    if (v879)
                                    {
                                        const std::int64_t v880 = CodegenInteger::FromIndex(loop_v874);
                                        const std::int64_t v881 = CodegenInteger::Subtract(v880, v820);
                                        v882 = v881;
                                    }
                                    else
                                    {
                                        v882 = v820;
                                    }

                                    const double v883 = static_cast<double>(v882);
                                    const double v884 = (v883 * input.m_config.m_arp.m_settings[v643].m_interval);
                                    const double v885 = (input.m_config.m_arp.m_settings[v643].m_offset + v884);
                                    const double v886 = static_cast<double>(v819);
                                    const double v887 = (v886 * input.m_config.m_arp.m_settings[v643].m_pageInterval);
                                    const double v888 = (v885 + v887);
                                    const double v889 = std::floor(v888);
                                    const double v890 = (v873 - v889);
                                    v891 = v890;
                                }

                                const bool v892 = (input.m_config.m_arp.m_settings[v643].m_invert == true);
                                double v894;
                                if (v892)
                                {
                                    const double v893 = (1.0 - v891);
                                    v894 = v893;
                                }
                                else
                                {
                                    v894 = v891;
                                }

                                const double v895 = (input.m_config.m_arp.m_settings[v643].m_max - input.m_config.m_arp.m_settings[v643].m_min);
                                const double v896 = (v894 * v895);
                                const double v897 = (input.m_config.m_arp.m_settings[v643].m_min + v896);
                                v898 = v897;
                            }

                            const size_t v899 = CodegenInteger::NatDiv(v643, 3);
                            [[maybe_unused]] const auto v900 = SelectNonagonPitch::EvaluateFields(input.m_config.m_harmonic, v643, loop_v568, v898);
                            std::get<0>(std::get<0>(v642[v643])) = v105;
                            std::get<1>(std::get<0>(v642[v643])) = loop_v568;
                            std::get<0>(std::get<2>(std::get<0>(v642[v643]))) = std::get<0>(v615[v601[v899]]);
                            std::get<1>(std::get<2>(std::get<0>(v642[v643]))) = std::get<1>(v615[v601[v899]]);
                            std::get<1>(v642[v643]) = v898;
                            std::get<0>(std::get<0>(std::get<2>(v642[v643])))[0] = v900.m_selectedSection.m_high[0];
                            std::get<0>(std::get<0>(std::get<2>(v642[v643])))[1] = v900.m_selectedSection.m_high[1];
                            std::get<0>(std::get<0>(std::get<2>(v642[v643])))[2] = v900.m_selectedSection.m_high[2];
                            std::get<1>(std::get<0>(std::get<2>(v642[v643])))[0] = v900.m_selectedSection.m_total[0];
                            std::get<1>(std::get<0>(std::get<2>(v642[v643])))[1] = v900.m_selectedSection.m_total[1];
                            std::get<1>(std::get<0>(std::get<2>(v642[v643])))[2] = v900.m_selectedSection.m_total[2];
                            std::get<0>(std::get<0>(std::get<1>(std::get<2>(v642[v643])))) = v900.m_value.m_fraction.m_numerator;
                            std::get<1>(std::get<0>(std::get<1>(std::get<2>(v642[v643])))) = v900.m_value.m_fraction.m_denominator;
                            std::get<1>(std::get<1>(std::get<2>(v642[v643]))) = v900.m_value.m_octave;
                            std::get<2>(std::get<1>(std::get<2>(v642[v643]))) = v900.m_value.m_fractionOctaves;
                        }

                        std::array<std::tuple<bool, bool>, 9> v901;
                        for (std::size_t v902 = 0; v902 < 9; ++v902)
                        {
                            const bool v903 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v902].m_lens) >> 0) & 1u) != 0);
                            bool v909;
                            if (v903)
                            {
                                const std::int64_t v904 = static_cast<std::int64_t>(input.m_config.m_time.m_period[0]);
                                const std::int64_t v905 = CodegenInteger::EuclideanMod(v105, v904);
                                const std::int64_t v906 = CodegenInteger::FromIndex(0);
                                const bool v907 = (v905 == v906);
                                bool v908;
                                if (v907)
                                {
                                    v908 = true;
                                }
                                else
                                {
                                    v908 = false;
                                }

                                v909 = v908;
                            }
                            else
                            {
                                v909 = false;
                            }

                            bool v950;
                            if (v909)
                            {
                                v950 = true;
                            }
                            else
                            {
                                const bool v910 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v902].m_lens) >> 1) & 1u) != 0);
                                bool v916;
                                if (v910)
                                {
                                    const std::int64_t v911 = static_cast<std::int64_t>(input.m_config.m_time.m_period[1]);
                                    const std::int64_t v912 = CodegenInteger::EuclideanMod(v105, v911);
                                    const std::int64_t v913 = CodegenInteger::FromIndex(0);
                                    const bool v914 = (v912 == v913);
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

                                bool v949;
                                if (v916)
                                {
                                    v949 = true;
                                }
                                else
                                {
                                    const bool v917 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v902].m_lens) >> 2) & 1u) != 0);
                                    bool v923;
                                    if (v917)
                                    {
                                        const std::int64_t v918 = static_cast<std::int64_t>(input.m_config.m_time.m_period[2]);
                                        const std::int64_t v919 = CodegenInteger::EuclideanMod(v105, v918);
                                        const std::int64_t v920 = CodegenInteger::FromIndex(0);
                                        const bool v921 = (v919 == v920);
                                        bool v922;
                                        if (v921)
                                        {
                                            v922 = true;
                                        }
                                        else
                                        {
                                            v922 = false;
                                        }

                                        v923 = v922;
                                    }
                                    else
                                    {
                                        v923 = false;
                                    }

                                    bool v948;
                                    if (v923)
                                    {
                                        v948 = true;
                                    }
                                    else
                                    {
                                        const bool v924 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v902].m_lens) >> 3) & 1u) != 0);
                                        bool v930;
                                        if (v924)
                                        {
                                            const std::int64_t v925 = static_cast<std::int64_t>(input.m_config.m_time.m_period[3]);
                                            const std::int64_t v926 = CodegenInteger::EuclideanMod(v105, v925);
                                            const std::int64_t v927 = CodegenInteger::FromIndex(0);
                                            const bool v928 = (v926 == v927);
                                            bool v929;
                                            if (v928)
                                            {
                                                v929 = true;
                                            }
                                            else
                                            {
                                                v929 = false;
                                            }

                                            v930 = v929;
                                        }
                                        else
                                        {
                                            v930 = false;
                                        }

                                        bool v947;
                                        if (v930)
                                        {
                                            v947 = true;
                                        }
                                        else
                                        {
                                            const bool v931 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v902].m_lens) >> 4) & 1u) != 0);
                                            bool v937;
                                            if (v931)
                                            {
                                                const std::int64_t v932 = static_cast<std::int64_t>(input.m_config.m_time.m_period[4]);
                                                const std::int64_t v933 = CodegenInteger::EuclideanMod(v105, v932);
                                                const std::int64_t v934 = CodegenInteger::FromIndex(0);
                                                const bool v935 = (v933 == v934);
                                                bool v936;
                                                if (v935)
                                                {
                                                    v936 = true;
                                                }
                                                else
                                                {
                                                    v936 = false;
                                                }

                                                v937 = v936;
                                            }
                                            else
                                            {
                                                v937 = false;
                                            }

                                            bool v946;
                                            if (v937)
                                            {
                                                v946 = true;
                                            }
                                            else
                                            {
                                                const bool v938 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v902].m_lens) >> 5) & 1u) != 0);
                                                bool v944;
                                                if (v938)
                                                {
                                                    const std::int64_t v939 = static_cast<std::int64_t>(input.m_config.m_time.m_period[5]);
                                                    const std::int64_t v940 = CodegenInteger::EuclideanMod(v105, v939);
                                                    const std::int64_t v941 = CodegenInteger::FromIndex(0);
                                                    const bool v942 = (v940 == v941);
                                                    bool v943;
                                                    if (v942)
                                                    {
                                                        v943 = true;
                                                    }
                                                    else
                                                    {
                                                        v943 = false;
                                                    }

                                                    v944 = v943;
                                                }
                                                else
                                                {
                                                    v944 = false;
                                                }

                                                bool v945;
                                                if (v944)
                                                {
                                                    v945 = true;
                                                }
                                                else
                                                {
                                                    v945 = false;
                                                }

                                                v946 = v945;
                                            }

                                            v947 = v946;
                                        }

                                        v948 = v947;
                                    }

                                    v949 = v948;
                                }

                                v950 = v949;
                            }

                            const size_t v951 = CodegenInteger::NatDiv(v902, 3);
                            bool v957;
                            if (input.m_config.m_arp.m_clock[v951].m_present)
                            {
                                const std::int64_t v952 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v951].m_value]);
                                const std::int64_t v953 = CodegenInteger::EuclideanMod(v105, v952);
                                const std::int64_t v954 = CodegenInteger::FromIndex(0);
                                const bool v955 = (v953 == v954);
                                bool v956;
                                if (v955)
                                {
                                    v956 = true;
                                }
                                else
                                {
                                    v956 = false;
                                }

                                v957 = v956;
                            }
                            else
                            {
                                v957 = false;
                            }

                            bool v958;
                            if (v950)
                            {
                                v958 = true;
                            }
                            else
                            {
                                v958 = v957;
                            }

                            bool v967;
                            if (v958)
                            {
                                const bool v959 = (std::get<1>(std::get<1>(std::get<2>(v307[v902]))) == std::get<1>(std::get<1>(std::get<2>(v642[v902]))));
                                bool v960;
                                if (v959)
                                {
                                    v960 = true;
                                }
                                else
                                {
                                    v960 = false;
                                }

                                bool v965;
                                if (v960)
                                {
                                    const size_t v961 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(v307[v902]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(v642[v902]))))));
                                    const size_t v962 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(v642[v902]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(v307[v902]))))));
                                    const bool v963 = (v961 == v962);
                                    bool v964;
                                    if (v963)
                                    {
                                        v964 = true;
                                    }
                                    else
                                    {
                                        v964 = false;
                                    }

                                    v965 = v964;
                                }
                                else
                                {
                                    v965 = false;
                                }

                                const bool v966 = !v965;
                                v967 = v966;
                            }
                            else
                            {
                                v967 = false;
                            }

                            bool v971;
                            if (v957)
                            {
                                const std::int64_t v968 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v902].m_rhythm.m_size);
                                const std::int64_t v969 = CodegenInteger::EuclideanMod(std::get<1>(std::get<2>(std::get<0>(v642[v902]))), v968);
                                const size_t v970 = static_cast<size_t>(v969);
                                v971 = ((((input.m_config.m_arp.m_settings[v902].m_rhythm.m_gate) >> v970) & 1u) != 0);
                            }
                            else
                            {
                                v971 = false;
                            }

                            std::get<0>(v901[v902]) = v967;
                            std::get<1>(v901[v902]) = v971;
                        }

                        const size_t v972 = CodegenInteger::NatDiv(v109, 3);
                        bool v975;
                        size_t v976;
                        if (input.m_routing.m_unisonMaster[v972].m_present)
                        {
                            const size_t v973 = (static_cast<size_t>(3) * static_cast<size_t>(v972));
                            const size_t v974 = (v973 + input.m_routing.m_unisonMaster[v972].m_value);
                            v975 = true;
                            v976 = v974;
                        }
                        else
                        {
                            v975 = false;
                            v976 = size_t{};
                        }

                        size_t v977;
                        if (v975)
                        {
                            v977 = v976;
                        }
                        else
                        {
                            v977 = v109;
                        }

                        bool v978;
                        if (((((input.m_routing.m_onPitchChange) >> v228) & 1u) != 0))
                        {
                            v978 = std::get<0>(v901[v977]);
                        }
                        else
                        {
                            v978 = false;
                        }

                        bool v980;
                        if (v978)
                        {
                            v980 = true;
                        }
                        else
                        {
                            bool v979;
                            if (((((input.m_routing.m_onSubTrigger) >> v228) & 1u) != 0))
                            {
                                v979 = std::get<1>(v901[v977]);
                            }
                            else
                            {
                                v979 = false;
                            }

                            v980 = v979;
                        }

                        bool v982;
                        if (v980)
                        {
                            const bool v981 = !v227;
                            v982 = v981;
                        }
                        else
                        {
                            v982 = false;
                        }

                        loop_v108[v109] = v982;
                    }

                    unsigned short v983{};
                    for (std::size_t v984 = 0; v984 < 9; ++v984)
                    {
                        v983 |= static_cast<unsigned short>(static_cast<unsigned long long>(loop_v108[v984]) << v984);
                    }

                    [[maybe_unused]] unsigned char loop_v985;
                    loop_v985 = static_cast<unsigned char>(0ULL);
                    for (std::size_t v986 = 0; v986 < 6; ++v986)
                    {
                        const std::int64_t v987 = static_cast<std::int64_t>(1);
                        const std::int64_t v988 = (v105 - v987);
                        const std::int64_t v989 = static_cast<std::int64_t>(input.m_config.m_time.m_period[v986]);
                        const std::int64_t v990 = CodegenInteger::FloorDiv(v988, v989);
                        bool v991;
                        size_t v992;
                        if (input.m_config.m_time.m_rhythm[v986].m_reset.m_present)
                        {
                            v991 = true;
                            v992 = input.m_config.m_time.m_period[input.m_config.m_time.m_rhythm[v986].m_reset.m_value];
                        }
                        else
                        {
                            v991 = false;
                            v992 = size_t{};
                        }

                        size_t v999;
                        if (v991)
                        {
                            const size_t v993 = CodegenInteger::NatMod(v992, input.m_config.m_time.m_period[v986]);
                            const bool v994 = (v993 == 0);
                            bool v995;
                            if (v994)
                            {
                                v995 = true;
                            }
                            else
                            {
                                v995 = false;
                            }

                            const bool v996 = (v995 == true);
                            size_t v998;
                            if (v996)
                            {
                                const size_t v997 = CodegenInteger::NatDiv(v992, input.m_config.m_time.m_period[v986]);
                                v998 = v997;
                            }
                            else
                            {
                                v998 = 0;
                            }

                            v999 = v998;
                        }
                        else
                        {
                            v999 = 0;
                        }

                        const bool v1000 = (0 < v999);
                        std::int64_t v1004;
                        if (v1000)
                        {
                            const std::int64_t v1001 = static_cast<std::int64_t>(v999);
                            const std::int64_t v1002 = CodegenInteger::EuclideanMod(v990, v1001);
                            v1004 = v1002;
                        }
                        else
                        {
                            v1004 = v990;
                        }

                        const std::int64_t v1005 = CodegenInteger::FromIndex(input.m_config.m_time.m_rhythm[v986].m_gates.m_size);
                        const std::int64_t v1006 = CodegenInteger::EuclideanMod(v1004, v1005);
                        const size_t v1007 = static_cast<size_t>(v1006);
                        const bool v1008 = (((((input.m_config.m_time.m_rhythm[v986].m_gates.m_gate) >> v1007) & 1u) != 0) == true);
                        unsigned char v1011;
                        if (v1008)
                        {
                            const unsigned char v1009 = static_cast<unsigned char>((v986 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v986 : 0ULL) & 63ULL);
                            const unsigned char v1010 = (loop_v985 | v1009);
                            v1011 = v1010;
                        }
                        else
                        {
                            v1011 = loop_v985;
                        }

                        loop_v985 = v1011;
                    }

                    std::array<std::tuple<size_t, size_t>, 3> v1012;
                    for (std::size_t v1013 = 0; v1013 < 3; ++v1013)
                    {
                        bool v1014;
                        size_t v1015;
                        if (input.m_config.m_arp.m_clock[v1013].m_present)
                        {
                            v1014 = true;
                            v1015 = input.m_config.m_arp.m_clock[v1013].m_value;
                        }
                        else
                        {
                            v1014 = false;
                            v1015 = size_t{};
                        }

                        size_t v1016;
                        if (v1014)
                        {
                            v1016 = v1015;
                        }
                        else
                        {
                            v1016 = 6;
                        }

                        bool v1017;
                        size_t v1018;
                        if (input.m_config.m_arp.m_reset[v1013].m_present)
                        {
                            v1017 = true;
                            v1018 = input.m_config.m_arp.m_reset[v1013].m_value;
                        }
                        else
                        {
                            v1017 = false;
                            v1018 = size_t{};
                        }

                        size_t v1019;
                        if (v1017)
                        {
                            v1019 = v1018;
                        }
                        else
                        {
                            v1019 = 6;
                        }

                        std::get<0>(v1012[v1013]) = v1016;
                        std::get<1>(v1012[v1013]) = v1019;
                    }

                    std::array<size_t, 3> v1020;
                    for (std::size_t v1021 = 0; v1021 < 3; ++v1021)
                    {
                        [[maybe_unused]] size_t loop_v1022;
                        loop_v1022 = v1021;
                        for (std::size_t v1023 = 0; v1023 < 3; ++v1023)
                        {
                            const bool v1024 = (v1023 < loop_v1022);
                            bool v1025;
                            if (v1024)
                            {
                                v1025 = true;
                            }
                            else
                            {
                                v1025 = false;
                            }

                            bool v1028;
                            if (v1025)
                            {
                                const bool v1026 = (std::get<0>(v1012[v1023]) == std::get<0>(v1012[v1021]));
                                bool v1027;
                                if (v1026)
                                {
                                    v1027 = true;
                                }
                                else
                                {
                                    v1027 = false;
                                }

                                v1028 = v1027;
                            }
                            else
                            {
                                v1028 = false;
                            }

                            bool v1031;
                            if (v1028)
                            {
                                const bool v1029 = (std::get<1>(v1012[v1023]) == std::get<1>(v1012[v1021]));
                                bool v1030;
                                if (v1029)
                                {
                                    v1030 = true;
                                }
                                else
                                {
                                    v1030 = false;
                                }

                                v1031 = v1030;
                            }
                            else
                            {
                                v1031 = false;
                            }

                            const bool v1032 = (v1031 == true);
                            size_t v1033;
                            if (v1032)
                            {
                                v1033 = v1023;
                            }
                            else
                            {
                                v1033 = loop_v1022;
                            }

                            loop_v1022 = v1033;
                        }

                        v1020[v1021] = loop_v1022;
                    }

                    std::array<std::tuple<size_t, std::int64_t>, 3> v1034;
                    for (std::size_t v1035 = 0; v1035 < 3; ++v1035)
                    {
                        const bool v1036 = (v1020[v1035] == v1035);
                        bool v1037;
                        if (v1036)
                        {
                            v1037 = true;
                        }
                        else
                        {
                            v1037 = false;
                        }

                        const bool v1038 = (v1037 == true);
                        size_t v1061;
                        std::int64_t v1062;
                        if (v1038)
                        {
                            size_t v1058;
                            std::int64_t v1059;
                            if (input.m_config.m_arp.m_clock[v1035].m_present)
                            {
                                const std::int64_t v1039 = static_cast<std::int64_t>(1);
                                const std::int64_t v1040 = (v105 - v1039);
                                const std::int64_t v1041 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v1035].m_value]);
                                const std::int64_t v1042 = CodegenInteger::FloorDiv(v1040, v1041);
                                bool v1043;
                                size_t v1044;
                                if (input.m_config.m_arp.m_reset[v1035].m_present)
                                {
                                    v1043 = true;
                                    v1044 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v1035].m_value];
                                }
                                else
                                {
                                    v1043 = false;
                                    v1044 = size_t{};
                                }

                                size_t v1051;
                                if (v1043)
                                {
                                    const size_t v1045 = CodegenInteger::NatMod(v1044, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v1035].m_value]);
                                    const bool v1046 = (v1045 == 0);
                                    bool v1047;
                                    if (v1046)
                                    {
                                        v1047 = true;
                                    }
                                    else
                                    {
                                        v1047 = false;
                                    }

                                    const bool v1048 = (v1047 == true);
                                    size_t v1050;
                                    if (v1048)
                                    {
                                        const size_t v1049 = CodegenInteger::NatDiv(v1044, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v1035].m_value]);
                                        v1050 = v1049;
                                    }
                                    else
                                    {
                                        v1050 = 0;
                                    }

                                    v1051 = v1050;
                                }
                                else
                                {
                                    v1051 = 0;
                                }

                                const bool v1052 = (0 < v1051);
                                size_t v1055;
                                std::int64_t v1056;
                                if (v1052)
                                {
                                    const std::int64_t v1053 = static_cast<std::int64_t>(v1051);
                                    const std::int64_t v1054 = CodegenInteger::EuclideanMod(v1042, v1053);
                                    v1055 = v1051;
                                    v1056 = v1054;
                                }
                                else
                                {
                                    v1055 = v1051;
                                    v1056 = v1042;
                                }

                                v1058 = v1055;
                                v1059 = v1056;
                            }
                            else
                            {
                                const std::int64_t v1057 = CodegenInteger::FromIndex(0);
                                v1058 = 0;
                                v1059 = v1057;
                            }

                            v1061 = v1058;
                            v1062 = v1059;
                        }
                        else
                        {
                            const std::int64_t v1060 = CodegenInteger::FromIndex(0);
                            v1061 = 0;
                            v1062 = v1060;
                        }

                        std::get<0>(v1034[v1035]) = v1061;
                        std::get<1>(v1034[v1035]) = v1062;
                    }

                    std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v1063;
                    for (std::size_t v1064 = 0; v1064 < 9; ++v1064)
                    {
                        const size_t v1065 = CodegenInteger::NatDiv(v1064, 3);
                        const bool v1066 = !input.m_config.m_arp.m_clock[v1065].m_present;
                        const bool v1067 = (v1066 == true);
                        double v1319;
                        if (v1067)
                        {
                            const bool v1068 = (input.m_config.m_arp.m_settings[v1064].m_cycle == true);
                            double v1150;
                            if (v1068)
                            {
                                [[maybe_unused]] size_t loop_v1069;
                                loop_v1069 = 0;
                                for (std::size_t v1070 = 0; v1070 < 8; ++v1070)
                                {
                                    const bool v1071 = (((((input.m_config.m_arp.m_settings[v1064].m_rhythm.m_gate) >> v1070) & 1u) != 0) == true);
                                    size_t v1073;
                                    if (v1071)
                                    {
                                        const size_t v1072 = CodegenInteger::Add<size_t>(loop_v1069, 1);
                                        v1073 = v1072;
                                    }
                                    else
                                    {
                                        v1073 = loop_v1069;
                                    }

                                    loop_v1069 = v1073;
                                }

                                const bool v1074 = (input.m_config.m_arp.m_settings[v1064].m_retro == true);
                                std::int64_t v1079;
                                if (v1074)
                                {
                                    const std::int64_t v1075 = CodegenInteger::FromIndex(loop_v1069);
                                    const std::int64_t v1076 = CodegenInteger::FromIndex(0);
                                    const std::int64_t v1077 = CodegenInteger::Subtract(v1075, v1076);
                                    v1079 = v1077;
                                }
                                else
                                {
                                    const std::int64_t v1078 = CodegenInteger::FromIndex(0);
                                    v1079 = v1078;
                                }

                                const double v1080 = static_cast<double>(v1079);
                                const double v1081 = (v1080 * input.m_config.m_arp.m_settings[v1064].m_interval);
                                const double v1082 = (input.m_config.m_arp.m_settings[v1064].m_offset + v1081);
                                const std::int64_t v1083 = CodegenInteger::FromIndex(0);
                                const double v1084 = static_cast<double>(v1083);
                                const double v1085 = (v1084 * input.m_config.m_arp.m_settings[v1064].m_pageInterval);
                                const double v1086 = (v1082 + v1085);
                                [[maybe_unused]] size_t loop_v1087;
                                loop_v1087 = 0;
                                for (std::size_t v1088 = 0; v1088 < 8; ++v1088)
                                {
                                    const bool v1089 = (((((input.m_config.m_arp.m_settings[v1064].m_rhythm.m_gate) >> v1088) & 1u) != 0) == true);
                                    size_t v1091;
                                    if (v1089)
                                    {
                                        const size_t v1090 = CodegenInteger::Add<size_t>(loop_v1087, 1);
                                        v1091 = v1090;
                                    }
                                    else
                                    {
                                        v1091 = loop_v1087;
                                    }

                                    loop_v1087 = v1091;
                                }

                                const bool v1092 = (input.m_config.m_arp.m_settings[v1064].m_retro == true);
                                std::int64_t v1097;
                                if (v1092)
                                {
                                    const std::int64_t v1093 = CodegenInteger::FromIndex(loop_v1087);
                                    const std::int64_t v1094 = CodegenInteger::FromIndex(0);
                                    const std::int64_t v1095 = CodegenInteger::Subtract(v1093, v1094);
                                    v1097 = v1095;
                                }
                                else
                                {
                                    const std::int64_t v1096 = CodegenInteger::FromIndex(0);
                                    v1097 = v1096;
                                }

                                const double v1098 = static_cast<double>(v1097);
                                const double v1099 = (v1098 * input.m_config.m_arp.m_settings[v1064].m_interval);
                                const double v1100 = (input.m_config.m_arp.m_settings[v1064].m_offset + v1099);
                                const std::int64_t v1101 = CodegenInteger::FromIndex(0);
                                const double v1102 = static_cast<double>(v1101);
                                const double v1103 = (v1102 * input.m_config.m_arp.m_settings[v1064].m_pageInterval);
                                const double v1104 = (v1100 + v1103);
                                const double v1105 = (v1104 / 0x10000000000000p-51);
                                const double v1106 = std::floor(v1105);
                                const double v1107 = (0x10000000000000p-51 * v1106);
                                const double v1108 = (v1086 - v1107);
                                const bool v1109 = (1.0 < v1108);
                                double v1111;
                                if (v1109)
                                {
                                    const double v1110 = (0x10000000000000p-51 - v1108);
                                    v1111 = v1110;
                                }
                                else
                                {
                                    v1111 = v1108;
                                }

                                v1150 = v1111;
                            }
                            else
                            {
                                [[maybe_unused]] size_t loop_v1112;
                                loop_v1112 = 0;
                                for (std::size_t v1113 = 0; v1113 < 8; ++v1113)
                                {
                                    const bool v1114 = (((((input.m_config.m_arp.m_settings[v1064].m_rhythm.m_gate) >> v1113) & 1u) != 0) == true);
                                    size_t v1116;
                                    if (v1114)
                                    {
                                        const size_t v1115 = CodegenInteger::Add<size_t>(loop_v1112, 1);
                                        v1116 = v1115;
                                    }
                                    else
                                    {
                                        v1116 = loop_v1112;
                                    }

                                    loop_v1112 = v1116;
                                }

                                const bool v1117 = (input.m_config.m_arp.m_settings[v1064].m_retro == true);
                                std::int64_t v1122;
                                if (v1117)
                                {
                                    const std::int64_t v1118 = CodegenInteger::FromIndex(loop_v1112);
                                    const std::int64_t v1119 = CodegenInteger::FromIndex(0);
                                    const std::int64_t v1120 = CodegenInteger::Subtract(v1118, v1119);
                                    v1122 = v1120;
                                }
                                else
                                {
                                    const std::int64_t v1121 = CodegenInteger::FromIndex(0);
                                    v1122 = v1121;
                                }

                                const double v1123 = static_cast<double>(v1122);
                                const double v1124 = (v1123 * input.m_config.m_arp.m_settings[v1064].m_interval);
                                const double v1125 = (input.m_config.m_arp.m_settings[v1064].m_offset + v1124);
                                const std::int64_t v1126 = CodegenInteger::FromIndex(0);
                                const double v1127 = static_cast<double>(v1126);
                                const double v1128 = (v1127 * input.m_config.m_arp.m_settings[v1064].m_pageInterval);
                                const double v1129 = (v1125 + v1128);
                                [[maybe_unused]] size_t loop_v1130;
                                loop_v1130 = 0;
                                for (std::size_t v1131 = 0; v1131 < 8; ++v1131)
                                {
                                    const bool v1132 = (((((input.m_config.m_arp.m_settings[v1064].m_rhythm.m_gate) >> v1131) & 1u) != 0) == true);
                                    size_t v1134;
                                    if (v1132)
                                    {
                                        const size_t v1133 = CodegenInteger::Add<size_t>(loop_v1130, 1);
                                        v1134 = v1133;
                                    }
                                    else
                                    {
                                        v1134 = loop_v1130;
                                    }

                                    loop_v1130 = v1134;
                                }

                                const bool v1135 = (input.m_config.m_arp.m_settings[v1064].m_retro == true);
                                std::int64_t v1140;
                                if (v1135)
                                {
                                    const std::int64_t v1136 = CodegenInteger::FromIndex(loop_v1130);
                                    const std::int64_t v1137 = CodegenInteger::FromIndex(0);
                                    const std::int64_t v1138 = CodegenInteger::Subtract(v1136, v1137);
                                    v1140 = v1138;
                                }
                                else
                                {
                                    const std::int64_t v1139 = CodegenInteger::FromIndex(0);
                                    v1140 = v1139;
                                }

                                const double v1141 = static_cast<double>(v1140);
                                const double v1142 = (v1141 * input.m_config.m_arp.m_settings[v1064].m_interval);
                                const double v1143 = (input.m_config.m_arp.m_settings[v1064].m_offset + v1142);
                                const std::int64_t v1144 = CodegenInteger::FromIndex(0);
                                const double v1145 = static_cast<double>(v1144);
                                const double v1146 = (v1145 * input.m_config.m_arp.m_settings[v1064].m_pageInterval);
                                const double v1147 = (v1143 + v1146);
                                const double v1148 = std::floor(v1147);
                                const double v1149 = (v1129 - v1148);
                                v1150 = v1149;
                            }

                            const bool v1151 = (input.m_config.m_arp.m_settings[v1064].m_invert == true);
                            double v1153;
                            if (v1151)
                            {
                                const double v1152 = (1.0 - v1150);
                                v1153 = v1152;
                            }
                            else
                            {
                                v1153 = v1150;
                            }

                            const double v1154 = (input.m_config.m_arp.m_settings[v1064].m_max - input.m_config.m_arp.m_settings[v1064].m_min);
                            const double v1155 = (v1153 * v1154);
                            const double v1156 = (input.m_config.m_arp.m_settings[v1064].m_min + v1155);
                            v1319 = v1156;
                        }
                        else
                        {
                            const size_t v1157 = CodegenInteger::NatDiv(v1064, 3);
                            const std::int64_t v1158 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v1064].m_rhythm.m_size);
                            const std::int64_t v1159 = CodegenInteger::EuclideanMod(std::get<1>(v1034[v1020[v1157]]), v1158);
                            const size_t v1160 = static_cast<size_t>(v1159);
                            const size_t v1161 = CodegenInteger::NatDiv(v1064, 3);
                            const std::int64_t v1162 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v1064].m_rhythm.m_size);
                            const std::int64_t v1163 = CodegenInteger::EuclideanDiv(std::get<1>(v1034[v1020[v1161]]), v1162);
                            [[maybe_unused]] size_t loop_v1164;
                            loop_v1164 = 0;
                            for (std::size_t v1165 = 0; v1165 < 8; ++v1165)
                            {
                                const bool v1166 = (v1165 <= v1160);
                                bool v1167;
                                if (v1166)
                                {
                                    v1167 = true;
                                }
                                else
                                {
                                    v1167 = false;
                                }

                                bool v1168;
                                if (v1167)
                                {
                                    v1168 = ((((input.m_config.m_arp.m_settings[v1064].m_rhythm.m_gate) >> v1165) & 1u) != 0);
                                }
                                else
                                {
                                    v1168 = false;
                                }

                                const bool v1169 = (v1168 == true);
                                size_t v1171;
                                if (v1169)
                                {
                                    const size_t v1170 = CodegenInteger::Add<size_t>(loop_v1164, 1);
                                    v1171 = v1170;
                                }
                                else
                                {
                                    v1171 = loop_v1164;
                                }

                                loop_v1164 = v1171;
                            }

                            const std::int64_t v1172 = CodegenInteger::FromIndex(loop_v1164);
                            const std::int64_t v1173 = CodegenInteger::FromIndex(1);
                            const std::int64_t v1174 = CodegenInteger::Subtract(v1172, v1173);
                            const bool v1175 = (((((input.m_config.m_arp.m_settings[v1064].m_rhythm.m_gate) >> v1160) & 1u) != 0) == true);
                            std::int64_t v1240;
                            std::int64_t v1241;
                            if (v1175)
                            {
                                v1240 = v1163;
                                v1241 = v1174;
                            }
                            else
                            {
                                const size_t v1176 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_config.m_arp.m_settings[v1064].m_rhythm.m_size));
                                const size_t v1177 = CodegenInteger::NatDiv(v1064, 3);
                                const bool v1178 = (std::get<0>(v1034[v1020[v1177]]) == 0);
                                bool v1179;
                                if (v1178)
                                {
                                    v1179 = true;
                                }
                                else
                                {
                                    v1179 = false;
                                }

                                const bool v1180 = (v1179 == true);
                                size_t v1185;
                                if (v1180)
                                {
                                    v1185 = input.m_config.m_arp.m_settings[v1064].m_rhythm.m_size;
                                }
                                else
                                {
                                    const size_t v1181 = CodegenInteger::NatDiv(v1064, 3);
                                    const bool v1182 = (v1176 <= std::get<0>(v1034[v1020[v1181]]));
                                    size_t v1184;
                                    if (v1182)
                                    {
                                        v1184 = v1176;
                                    }
                                    else
                                    {
                                        const size_t v1183 = CodegenInteger::NatDiv(v1064, 3);
                                        v1184 = std::get<0>(v1034[v1020[v1183]]);
                                    }

                                    v1185 = v1184;
                                }

                                const std::int64_t v1186 = CodegenInteger::FromIndex(0);
                                const std::int64_t v1187 = CodegenInteger::FromIndex(0);
                                struct loop_v1188_Type
                                {
                                    size_t m_rhythmSlot;
                                    std::int64_t m_motivePosition;
                                    std::int64_t m_noteIndex;
                                };

                                [[maybe_unused]] loop_v1188_Type loop_v1188;
                                loop_v1188.m_rhythmSlot = v1160;
                                loop_v1188.m_motivePosition = v1186;
                                loop_v1188.m_noteIndex = v1187;
                                for (std::size_t v1189 = 0; v1189 < 15; ++v1189)
                                {
                                    const size_t v1190 = (15 < v1189 ? 0 : 15 - v1189);
                                    const bool v1191 = (v1190 < v1185);
                                    size_t v1236;
                                    std::int64_t v1237;
                                    std::int64_t v1238;
                                    if (v1191)
                                    {
                                        const std::int64_t v1192 = static_cast<std::int64_t>(v1190);
                                        const size_t v1193 = CodegenInteger::NatDiv(v1064, 3);
                                        const std::int64_t v1194 = (std::get<1>(v1034[v1020[v1193]]) - v1192);
                                        const size_t v1195 = CodegenInteger::NatDiv(v1064, 3);
                                        const bool v1196 = (0 < std::get<0>(v1034[v1020[v1195]]));
                                        std::int64_t v1203;
                                        if (v1196)
                                        {
                                            const std::int64_t v1197 = CodegenInteger::FromIndex(0);
                                            const bool v1198 = (v1194 < v1197);
                                            std::int64_t v1202;
                                            if (v1198)
                                            {
                                                const size_t v1199 = CodegenInteger::NatDiv(v1064, 3);
                                                const std::int64_t v1200 = static_cast<std::int64_t>(std::get<0>(v1034[v1020[v1199]]));
                                                const std::int64_t v1201 = (v1194 + v1200);
                                                v1202 = v1201;
                                            }
                                            else
                                            {
                                                v1202 = v1194;
                                            }

                                            v1203 = v1202;
                                        }
                                        else
                                        {
                                            v1203 = v1194;
                                        }

                                        const std::int64_t v1204 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v1064].m_rhythm.m_size);
                                        const std::int64_t v1205 = CodegenInteger::EuclideanMod(v1203, v1204);
                                        const size_t v1206 = static_cast<size_t>(v1205);
                                        const std::int64_t v1207 = static_cast<std::int64_t>(v1190);
                                        const size_t v1208 = CodegenInteger::NatDiv(v1064, 3);
                                        const std::int64_t v1209 = (std::get<1>(v1034[v1020[v1208]]) - v1207);
                                        const size_t v1210 = CodegenInteger::NatDiv(v1064, 3);
                                        const bool v1211 = (0 < std::get<0>(v1034[v1020[v1210]]));
                                        std::int64_t v1218;
                                        if (v1211)
                                        {
                                            const std::int64_t v1212 = CodegenInteger::FromIndex(0);
                                            const bool v1213 = (v1209 < v1212);
                                            std::int64_t v1217;
                                            if (v1213)
                                            {
                                                const size_t v1214 = CodegenInteger::NatDiv(v1064, 3);
                                                const std::int64_t v1215 = static_cast<std::int64_t>(std::get<0>(v1034[v1020[v1214]]));
                                                const std::int64_t v1216 = (v1209 + v1215);
                                                v1217 = v1216;
                                            }
                                            else
                                            {
                                                v1217 = v1209;
                                            }

                                            v1218 = v1217;
                                        }
                                        else
                                        {
                                            v1218 = v1209;
                                        }

                                        const std::int64_t v1219 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v1064].m_rhythm.m_size);
                                        const std::int64_t v1220 = CodegenInteger::EuclideanDiv(v1218, v1219);
                                        [[maybe_unused]] size_t loop_v1221;
                                        loop_v1221 = 0;
                                        for (std::size_t v1222 = 0; v1222 < 8; ++v1222)
                                        {
                                            const bool v1223 = (v1222 <= v1206);
                                            bool v1224;
                                            if (v1223)
                                            {
                                                v1224 = true;
                                            }
                                            else
                                            {
                                                v1224 = false;
                                            }

                                            bool v1225;
                                            if (v1224)
                                            {
                                                v1225 = ((((input.m_config.m_arp.m_settings[v1064].m_rhythm.m_gate) >> v1222) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v1225 = false;
                                            }

                                            const bool v1226 = (v1225 == true);
                                            size_t v1228;
                                            if (v1226)
                                            {
                                                const size_t v1227 = CodegenInteger::Add<size_t>(loop_v1221, 1);
                                                v1228 = v1227;
                                            }
                                            else
                                            {
                                                v1228 = loop_v1221;
                                            }

                                            loop_v1221 = v1228;
                                        }

                                        const std::int64_t v1229 = CodegenInteger::FromIndex(loop_v1221);
                                        const std::int64_t v1230 = CodegenInteger::FromIndex(1);
                                        const std::int64_t v1231 = CodegenInteger::Subtract(v1229, v1230);
                                        const bool v1232 = (((((input.m_config.m_arp.m_settings[v1064].m_rhythm.m_gate) >> v1206) & 1u) != 0) == true);
                                        size_t v1233;
                                        std::int64_t v1234;
                                        std::int64_t v1235;
                                        if (v1232)
                                        {
                                            v1233 = v1206;
                                            v1234 = v1220;
                                            v1235 = v1231;
                                        }
                                        else
                                        {
                                            v1233 = loop_v1188.m_rhythmSlot;
                                            v1234 = loop_v1188.m_motivePosition;
                                            v1235 = loop_v1188.m_noteIndex;
                                        }

                                        v1236 = v1233;
                                        v1237 = v1234;
                                        v1238 = v1235;
                                    }
                                    else
                                    {
                                        v1236 = loop_v1188.m_rhythmSlot;
                                        v1237 = loop_v1188.m_motivePosition;
                                        v1238 = loop_v1188.m_noteIndex;
                                    }

                                    loop_v1188.m_rhythmSlot = v1236;
                                    loop_v1188.m_motivePosition = v1237;
                                    loop_v1188.m_noteIndex = v1238;
                                }

                                v1240 = loop_v1188.m_motivePosition;
                                v1241 = loop_v1188.m_noteIndex;
                            }

                            const bool v1242 = (input.m_config.m_arp.m_settings[v1064].m_cycle == true);
                            double v1312;
                            if (v1242)
                            {
                                [[maybe_unused]] size_t loop_v1243;
                                loop_v1243 = 0;
                                for (std::size_t v1244 = 0; v1244 < 8; ++v1244)
                                {
                                    const bool v1245 = (((((input.m_config.m_arp.m_settings[v1064].m_rhythm.m_gate) >> v1244) & 1u) != 0) == true);
                                    size_t v1247;
                                    if (v1245)
                                    {
                                        const size_t v1246 = CodegenInteger::Add<size_t>(loop_v1243, 1);
                                        v1247 = v1246;
                                    }
                                    else
                                    {
                                        v1247 = loop_v1243;
                                    }

                                    loop_v1243 = v1247;
                                }

                                const bool v1248 = (input.m_config.m_arp.m_settings[v1064].m_retro == true);
                                std::int64_t v1251;
                                if (v1248)
                                {
                                    const std::int64_t v1249 = CodegenInteger::FromIndex(loop_v1243);
                                    const std::int64_t v1250 = CodegenInteger::Subtract(v1249, v1241);
                                    v1251 = v1250;
                                }
                                else
                                {
                                    v1251 = v1241;
                                }

                                const double v1252 = static_cast<double>(v1251);
                                const double v1253 = (v1252 * input.m_config.m_arp.m_settings[v1064].m_interval);
                                const double v1254 = (input.m_config.m_arp.m_settings[v1064].m_offset + v1253);
                                const double v1255 = static_cast<double>(v1240);
                                const double v1256 = (v1255 * input.m_config.m_arp.m_settings[v1064].m_pageInterval);
                                const double v1257 = (v1254 + v1256);
                                [[maybe_unused]] size_t loop_v1258;
                                loop_v1258 = 0;
                                for (std::size_t v1259 = 0; v1259 < 8; ++v1259)
                                {
                                    const bool v1260 = (((((input.m_config.m_arp.m_settings[v1064].m_rhythm.m_gate) >> v1259) & 1u) != 0) == true);
                                    size_t v1262;
                                    if (v1260)
                                    {
                                        const size_t v1261 = CodegenInteger::Add<size_t>(loop_v1258, 1);
                                        v1262 = v1261;
                                    }
                                    else
                                    {
                                        v1262 = loop_v1258;
                                    }

                                    loop_v1258 = v1262;
                                }

                                const bool v1263 = (input.m_config.m_arp.m_settings[v1064].m_retro == true);
                                std::int64_t v1266;
                                if (v1263)
                                {
                                    const std::int64_t v1264 = CodegenInteger::FromIndex(loop_v1258);
                                    const std::int64_t v1265 = CodegenInteger::Subtract(v1264, v1241);
                                    v1266 = v1265;
                                }
                                else
                                {
                                    v1266 = v1241;
                                }

                                const double v1267 = static_cast<double>(v1266);
                                const double v1268 = (v1267 * input.m_config.m_arp.m_settings[v1064].m_interval);
                                const double v1269 = (input.m_config.m_arp.m_settings[v1064].m_offset + v1268);
                                const double v1270 = static_cast<double>(v1240);
                                const double v1271 = (v1270 * input.m_config.m_arp.m_settings[v1064].m_pageInterval);
                                const double v1272 = (v1269 + v1271);
                                const double v1273 = (v1272 / 0x10000000000000p-51);
                                const double v1274 = std::floor(v1273);
                                const double v1275 = (0x10000000000000p-51 * v1274);
                                const double v1276 = (v1257 - v1275);
                                const bool v1277 = (1.0 < v1276);
                                double v1279;
                                if (v1277)
                                {
                                    const double v1278 = (0x10000000000000p-51 - v1276);
                                    v1279 = v1278;
                                }
                                else
                                {
                                    v1279 = v1276;
                                }

                                v1312 = v1279;
                            }
                            else
                            {
                                [[maybe_unused]] size_t loop_v1280;
                                loop_v1280 = 0;
                                for (std::size_t v1281 = 0; v1281 < 8; ++v1281)
                                {
                                    const bool v1282 = (((((input.m_config.m_arp.m_settings[v1064].m_rhythm.m_gate) >> v1281) & 1u) != 0) == true);
                                    size_t v1284;
                                    if (v1282)
                                    {
                                        const size_t v1283 = CodegenInteger::Add<size_t>(loop_v1280, 1);
                                        v1284 = v1283;
                                    }
                                    else
                                    {
                                        v1284 = loop_v1280;
                                    }

                                    loop_v1280 = v1284;
                                }

                                const bool v1285 = (input.m_config.m_arp.m_settings[v1064].m_retro == true);
                                std::int64_t v1288;
                                if (v1285)
                                {
                                    const std::int64_t v1286 = CodegenInteger::FromIndex(loop_v1280);
                                    const std::int64_t v1287 = CodegenInteger::Subtract(v1286, v1241);
                                    v1288 = v1287;
                                }
                                else
                                {
                                    v1288 = v1241;
                                }

                                const double v1289 = static_cast<double>(v1288);
                                const double v1290 = (v1289 * input.m_config.m_arp.m_settings[v1064].m_interval);
                                const double v1291 = (input.m_config.m_arp.m_settings[v1064].m_offset + v1290);
                                const double v1292 = static_cast<double>(v1240);
                                const double v1293 = (v1292 * input.m_config.m_arp.m_settings[v1064].m_pageInterval);
                                const double v1294 = (v1291 + v1293);
                                [[maybe_unused]] size_t loop_v1295;
                                loop_v1295 = 0;
                                for (std::size_t v1296 = 0; v1296 < 8; ++v1296)
                                {
                                    const bool v1297 = (((((input.m_config.m_arp.m_settings[v1064].m_rhythm.m_gate) >> v1296) & 1u) != 0) == true);
                                    size_t v1299;
                                    if (v1297)
                                    {
                                        const size_t v1298 = CodegenInteger::Add<size_t>(loop_v1295, 1);
                                        v1299 = v1298;
                                    }
                                    else
                                    {
                                        v1299 = loop_v1295;
                                    }

                                    loop_v1295 = v1299;
                                }

                                const bool v1300 = (input.m_config.m_arp.m_settings[v1064].m_retro == true);
                                std::int64_t v1303;
                                if (v1300)
                                {
                                    const std::int64_t v1301 = CodegenInteger::FromIndex(loop_v1295);
                                    const std::int64_t v1302 = CodegenInteger::Subtract(v1301, v1241);
                                    v1303 = v1302;
                                }
                                else
                                {
                                    v1303 = v1241;
                                }

                                const double v1304 = static_cast<double>(v1303);
                                const double v1305 = (v1304 * input.m_config.m_arp.m_settings[v1064].m_interval);
                                const double v1306 = (input.m_config.m_arp.m_settings[v1064].m_offset + v1305);
                                const double v1307 = static_cast<double>(v1240);
                                const double v1308 = (v1307 * input.m_config.m_arp.m_settings[v1064].m_pageInterval);
                                const double v1309 = (v1306 + v1308);
                                const double v1310 = std::floor(v1309);
                                const double v1311 = (v1294 - v1310);
                                v1312 = v1311;
                            }

                            const bool v1313 = (input.m_config.m_arp.m_settings[v1064].m_invert == true);
                            double v1315;
                            if (v1313)
                            {
                                const double v1314 = (1.0 - v1312);
                                v1315 = v1314;
                            }
                            else
                            {
                                v1315 = v1312;
                            }

                            const double v1316 = (input.m_config.m_arp.m_settings[v1064].m_max - input.m_config.m_arp.m_settings[v1064].m_min);
                            const double v1317 = (v1315 * v1316);
                            const double v1318 = (input.m_config.m_arp.m_settings[v1064].m_min + v1317);
                            v1319 = v1318;
                        }

                        const std::int64_t v1320 = static_cast<std::int64_t>(1);
                        const std::int64_t v1321 = (v105 - v1320);
                        const size_t v1322 = CodegenInteger::NatDiv(v1064, 3);
                        [[maybe_unused]] const auto v1323 = SelectNonagonPitch::EvaluateFields(input.m_config.m_harmonic, v1064, loop_v985, v1319);
                        std::get<0>(std::get<0>(v1063[v1064])) = v1321;
                        std::get<1>(std::get<0>(v1063[v1064])) = loop_v985;
                        std::get<0>(std::get<2>(std::get<0>(v1063[v1064]))) = std::get<0>(v1034[v1020[v1322]]);
                        std::get<1>(std::get<2>(std::get<0>(v1063[v1064]))) = std::get<1>(v1034[v1020[v1322]]);
                        std::get<1>(v1063[v1064]) = v1319;
                        std::get<0>(std::get<0>(std::get<2>(v1063[v1064])))[0] = v1323.m_selectedSection.m_high[0];
                        std::get<0>(std::get<0>(std::get<2>(v1063[v1064])))[1] = v1323.m_selectedSection.m_high[1];
                        std::get<0>(std::get<0>(std::get<2>(v1063[v1064])))[2] = v1323.m_selectedSection.m_high[2];
                        std::get<1>(std::get<0>(std::get<2>(v1063[v1064])))[0] = v1323.m_selectedSection.m_total[0];
                        std::get<1>(std::get<0>(std::get<2>(v1063[v1064])))[1] = v1323.m_selectedSection.m_total[1];
                        std::get<1>(std::get<0>(std::get<2>(v1063[v1064])))[2] = v1323.m_selectedSection.m_total[2];
                        std::get<0>(std::get<0>(std::get<1>(std::get<2>(v1063[v1064])))) = v1323.m_value.m_fraction.m_numerator;
                        std::get<1>(std::get<0>(std::get<1>(std::get<2>(v1063[v1064])))) = v1323.m_value.m_fraction.m_denominator;
                        std::get<1>(std::get<1>(std::get<2>(v1063[v1064]))) = v1323.m_value.m_octave;
                        std::get<2>(std::get<1>(std::get<2>(v1063[v1064]))) = v1323.m_value.m_fractionOctaves;
                    }

                    [[maybe_unused]] unsigned char loop_v1324;
                    loop_v1324 = static_cast<unsigned char>(0ULL);
                    for (std::size_t v1325 = 0; v1325 < 6; ++v1325)
                    {
                        const std::int64_t v1326 = static_cast<std::int64_t>(input.m_config.m_time.m_period[v1325]);
                        const std::int64_t v1327 = CodegenInteger::FloorDiv(v105, v1326);
                        bool v1328;
                        size_t v1329;
                        if (input.m_config.m_time.m_rhythm[v1325].m_reset.m_present)
                        {
                            v1328 = true;
                            v1329 = input.m_config.m_time.m_period[input.m_config.m_time.m_rhythm[v1325].m_reset.m_value];
                        }
                        else
                        {
                            v1328 = false;
                            v1329 = size_t{};
                        }

                        size_t v1336;
                        if (v1328)
                        {
                            const size_t v1330 = CodegenInteger::NatMod(v1329, input.m_config.m_time.m_period[v1325]);
                            const bool v1331 = (v1330 == 0);
                            bool v1332;
                            if (v1331)
                            {
                                v1332 = true;
                            }
                            else
                            {
                                v1332 = false;
                            }

                            const bool v1333 = (v1332 == true);
                            size_t v1335;
                            if (v1333)
                            {
                                const size_t v1334 = CodegenInteger::NatDiv(v1329, input.m_config.m_time.m_period[v1325]);
                                v1335 = v1334;
                            }
                            else
                            {
                                v1335 = 0;
                            }

                            v1336 = v1335;
                        }
                        else
                        {
                            v1336 = 0;
                        }

                        const bool v1337 = (0 < v1336);
                        std::int64_t v1341;
                        if (v1337)
                        {
                            const std::int64_t v1338 = static_cast<std::int64_t>(v1336);
                            const std::int64_t v1339 = CodegenInteger::EuclideanMod(v1327, v1338);
                            v1341 = v1339;
                        }
                        else
                        {
                            v1341 = v1327;
                        }

                        const std::int64_t v1342 = CodegenInteger::FromIndex(input.m_config.m_time.m_rhythm[v1325].m_gates.m_size);
                        const std::int64_t v1343 = CodegenInteger::EuclideanMod(v1341, v1342);
                        const size_t v1344 = static_cast<size_t>(v1343);
                        const bool v1345 = (((((input.m_config.m_time.m_rhythm[v1325].m_gates.m_gate) >> v1344) & 1u) != 0) == true);
                        unsigned char v1348;
                        if (v1345)
                        {
                            const unsigned char v1346 = static_cast<unsigned char>((v1325 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v1325 : 0ULL) & 63ULL);
                            const unsigned char v1347 = (loop_v1324 | v1346);
                            v1348 = v1347;
                        }
                        else
                        {
                            v1348 = loop_v1324;
                        }

                        loop_v1324 = v1348;
                    }

                    std::array<std::tuple<size_t, size_t>, 3> v1349;
                    for (std::size_t v1350 = 0; v1350 < 3; ++v1350)
                    {
                        bool v1351;
                        size_t v1352;
                        if (input.m_config.m_arp.m_clock[v1350].m_present)
                        {
                            v1351 = true;
                            v1352 = input.m_config.m_arp.m_clock[v1350].m_value;
                        }
                        else
                        {
                            v1351 = false;
                            v1352 = size_t{};
                        }

                        size_t v1353;
                        if (v1351)
                        {
                            v1353 = v1352;
                        }
                        else
                        {
                            v1353 = 6;
                        }

                        bool v1354;
                        size_t v1355;
                        if (input.m_config.m_arp.m_reset[v1350].m_present)
                        {
                            v1354 = true;
                            v1355 = input.m_config.m_arp.m_reset[v1350].m_value;
                        }
                        else
                        {
                            v1354 = false;
                            v1355 = size_t{};
                        }

                        size_t v1356;
                        if (v1354)
                        {
                            v1356 = v1355;
                        }
                        else
                        {
                            v1356 = 6;
                        }

                        std::get<0>(v1349[v1350]) = v1353;
                        std::get<1>(v1349[v1350]) = v1356;
                    }

                    std::array<size_t, 3> v1357;
                    for (std::size_t v1358 = 0; v1358 < 3; ++v1358)
                    {
                        [[maybe_unused]] size_t loop_v1359;
                        loop_v1359 = v1358;
                        for (std::size_t v1360 = 0; v1360 < 3; ++v1360)
                        {
                            const bool v1361 = (v1360 < loop_v1359);
                            bool v1362;
                            if (v1361)
                            {
                                v1362 = true;
                            }
                            else
                            {
                                v1362 = false;
                            }

                            bool v1365;
                            if (v1362)
                            {
                                const bool v1363 = (std::get<0>(v1349[v1360]) == std::get<0>(v1349[v1358]));
                                bool v1364;
                                if (v1363)
                                {
                                    v1364 = true;
                                }
                                else
                                {
                                    v1364 = false;
                                }

                                v1365 = v1364;
                            }
                            else
                            {
                                v1365 = false;
                            }

                            bool v1368;
                            if (v1365)
                            {
                                const bool v1366 = (std::get<1>(v1349[v1360]) == std::get<1>(v1349[v1358]));
                                bool v1367;
                                if (v1366)
                                {
                                    v1367 = true;
                                }
                                else
                                {
                                    v1367 = false;
                                }

                                v1368 = v1367;
                            }
                            else
                            {
                                v1368 = false;
                            }

                            const bool v1369 = (v1368 == true);
                            size_t v1370;
                            if (v1369)
                            {
                                v1370 = v1360;
                            }
                            else
                            {
                                v1370 = loop_v1359;
                            }

                            loop_v1359 = v1370;
                        }

                        v1357[v1358] = loop_v1359;
                    }

                    std::array<std::tuple<size_t, std::int64_t>, 3> v1371;
                    for (std::size_t v1372 = 0; v1372 < 3; ++v1372)
                    {
                        const bool v1373 = (v1357[v1372] == v1372);
                        bool v1374;
                        if (v1373)
                        {
                            v1374 = true;
                        }
                        else
                        {
                            v1374 = false;
                        }

                        const bool v1375 = (v1374 == true);
                        size_t v1396;
                        std::int64_t v1397;
                        if (v1375)
                        {
                            size_t v1393;
                            std::int64_t v1394;
                            if (input.m_config.m_arp.m_clock[v1372].m_present)
                            {
                                const std::int64_t v1376 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v1372].m_value]);
                                const std::int64_t v1377 = CodegenInteger::FloorDiv(v105, v1376);
                                bool v1378;
                                size_t v1379;
                                if (input.m_config.m_arp.m_reset[v1372].m_present)
                                {
                                    v1378 = true;
                                    v1379 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v1372].m_value];
                                }
                                else
                                {
                                    v1378 = false;
                                    v1379 = size_t{};
                                }

                                size_t v1386;
                                if (v1378)
                                {
                                    const size_t v1380 = CodegenInteger::NatMod(v1379, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v1372].m_value]);
                                    const bool v1381 = (v1380 == 0);
                                    bool v1382;
                                    if (v1381)
                                    {
                                        v1382 = true;
                                    }
                                    else
                                    {
                                        v1382 = false;
                                    }

                                    const bool v1383 = (v1382 == true);
                                    size_t v1385;
                                    if (v1383)
                                    {
                                        const size_t v1384 = CodegenInteger::NatDiv(v1379, input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v1372].m_value]);
                                        v1385 = v1384;
                                    }
                                    else
                                    {
                                        v1385 = 0;
                                    }

                                    v1386 = v1385;
                                }
                                else
                                {
                                    v1386 = 0;
                                }

                                const bool v1387 = (0 < v1386);
                                size_t v1390;
                                std::int64_t v1391;
                                if (v1387)
                                {
                                    const std::int64_t v1388 = static_cast<std::int64_t>(v1386);
                                    const std::int64_t v1389 = CodegenInteger::EuclideanMod(v1377, v1388);
                                    v1390 = v1386;
                                    v1391 = v1389;
                                }
                                else
                                {
                                    v1390 = v1386;
                                    v1391 = v1377;
                                }

                                v1393 = v1390;
                                v1394 = v1391;
                            }
                            else
                            {
                                const std::int64_t v1392 = CodegenInteger::FromIndex(0);
                                v1393 = 0;
                                v1394 = v1392;
                            }

                            v1396 = v1393;
                            v1397 = v1394;
                        }
                        else
                        {
                            const std::int64_t v1395 = CodegenInteger::FromIndex(0);
                            v1396 = 0;
                            v1397 = v1395;
                        }

                        std::get<0>(v1371[v1372]) = v1396;
                        std::get<1>(v1371[v1372]) = v1397;
                    }

                    std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v1398;
                    for (std::size_t v1399 = 0; v1399 < 9; ++v1399)
                    {
                        const size_t v1400 = CodegenInteger::NatDiv(v1399, 3);
                        const bool v1401 = !input.m_config.m_arp.m_clock[v1400].m_present;
                        const bool v1402 = (v1401 == true);
                        double v1654;
                        if (v1402)
                        {
                            const bool v1403 = (input.m_config.m_arp.m_settings[v1399].m_cycle == true);
                            double v1485;
                            if (v1403)
                            {
                                [[maybe_unused]] size_t loop_v1404;
                                loop_v1404 = 0;
                                for (std::size_t v1405 = 0; v1405 < 8; ++v1405)
                                {
                                    const bool v1406 = (((((input.m_config.m_arp.m_settings[v1399].m_rhythm.m_gate) >> v1405) & 1u) != 0) == true);
                                    size_t v1408;
                                    if (v1406)
                                    {
                                        const size_t v1407 = CodegenInteger::Add<size_t>(loop_v1404, 1);
                                        v1408 = v1407;
                                    }
                                    else
                                    {
                                        v1408 = loop_v1404;
                                    }

                                    loop_v1404 = v1408;
                                }

                                const bool v1409 = (input.m_config.m_arp.m_settings[v1399].m_retro == true);
                                std::int64_t v1414;
                                if (v1409)
                                {
                                    const std::int64_t v1410 = CodegenInteger::FromIndex(loop_v1404);
                                    const std::int64_t v1411 = CodegenInteger::FromIndex(0);
                                    const std::int64_t v1412 = CodegenInteger::Subtract(v1410, v1411);
                                    v1414 = v1412;
                                }
                                else
                                {
                                    const std::int64_t v1413 = CodegenInteger::FromIndex(0);
                                    v1414 = v1413;
                                }

                                const double v1415 = static_cast<double>(v1414);
                                const double v1416 = (v1415 * input.m_config.m_arp.m_settings[v1399].m_interval);
                                const double v1417 = (input.m_config.m_arp.m_settings[v1399].m_offset + v1416);
                                const std::int64_t v1418 = CodegenInteger::FromIndex(0);
                                const double v1419 = static_cast<double>(v1418);
                                const double v1420 = (v1419 * input.m_config.m_arp.m_settings[v1399].m_pageInterval);
                                const double v1421 = (v1417 + v1420);
                                [[maybe_unused]] size_t loop_v1422;
                                loop_v1422 = 0;
                                for (std::size_t v1423 = 0; v1423 < 8; ++v1423)
                                {
                                    const bool v1424 = (((((input.m_config.m_arp.m_settings[v1399].m_rhythm.m_gate) >> v1423) & 1u) != 0) == true);
                                    size_t v1426;
                                    if (v1424)
                                    {
                                        const size_t v1425 = CodegenInteger::Add<size_t>(loop_v1422, 1);
                                        v1426 = v1425;
                                    }
                                    else
                                    {
                                        v1426 = loop_v1422;
                                    }

                                    loop_v1422 = v1426;
                                }

                                const bool v1427 = (input.m_config.m_arp.m_settings[v1399].m_retro == true);
                                std::int64_t v1432;
                                if (v1427)
                                {
                                    const std::int64_t v1428 = CodegenInteger::FromIndex(loop_v1422);
                                    const std::int64_t v1429 = CodegenInteger::FromIndex(0);
                                    const std::int64_t v1430 = CodegenInteger::Subtract(v1428, v1429);
                                    v1432 = v1430;
                                }
                                else
                                {
                                    const std::int64_t v1431 = CodegenInteger::FromIndex(0);
                                    v1432 = v1431;
                                }

                                const double v1433 = static_cast<double>(v1432);
                                const double v1434 = (v1433 * input.m_config.m_arp.m_settings[v1399].m_interval);
                                const double v1435 = (input.m_config.m_arp.m_settings[v1399].m_offset + v1434);
                                const std::int64_t v1436 = CodegenInteger::FromIndex(0);
                                const double v1437 = static_cast<double>(v1436);
                                const double v1438 = (v1437 * input.m_config.m_arp.m_settings[v1399].m_pageInterval);
                                const double v1439 = (v1435 + v1438);
                                const double v1440 = (v1439 / 0x10000000000000p-51);
                                const double v1441 = std::floor(v1440);
                                const double v1442 = (0x10000000000000p-51 * v1441);
                                const double v1443 = (v1421 - v1442);
                                const bool v1444 = (1.0 < v1443);
                                double v1446;
                                if (v1444)
                                {
                                    const double v1445 = (0x10000000000000p-51 - v1443);
                                    v1446 = v1445;
                                }
                                else
                                {
                                    v1446 = v1443;
                                }

                                v1485 = v1446;
                            }
                            else
                            {
                                [[maybe_unused]] size_t loop_v1447;
                                loop_v1447 = 0;
                                for (std::size_t v1448 = 0; v1448 < 8; ++v1448)
                                {
                                    const bool v1449 = (((((input.m_config.m_arp.m_settings[v1399].m_rhythm.m_gate) >> v1448) & 1u) != 0) == true);
                                    size_t v1451;
                                    if (v1449)
                                    {
                                        const size_t v1450 = CodegenInteger::Add<size_t>(loop_v1447, 1);
                                        v1451 = v1450;
                                    }
                                    else
                                    {
                                        v1451 = loop_v1447;
                                    }

                                    loop_v1447 = v1451;
                                }

                                const bool v1452 = (input.m_config.m_arp.m_settings[v1399].m_retro == true);
                                std::int64_t v1457;
                                if (v1452)
                                {
                                    const std::int64_t v1453 = CodegenInteger::FromIndex(loop_v1447);
                                    const std::int64_t v1454 = CodegenInteger::FromIndex(0);
                                    const std::int64_t v1455 = CodegenInteger::Subtract(v1453, v1454);
                                    v1457 = v1455;
                                }
                                else
                                {
                                    const std::int64_t v1456 = CodegenInteger::FromIndex(0);
                                    v1457 = v1456;
                                }

                                const double v1458 = static_cast<double>(v1457);
                                const double v1459 = (v1458 * input.m_config.m_arp.m_settings[v1399].m_interval);
                                const double v1460 = (input.m_config.m_arp.m_settings[v1399].m_offset + v1459);
                                const std::int64_t v1461 = CodegenInteger::FromIndex(0);
                                const double v1462 = static_cast<double>(v1461);
                                const double v1463 = (v1462 * input.m_config.m_arp.m_settings[v1399].m_pageInterval);
                                const double v1464 = (v1460 + v1463);
                                [[maybe_unused]] size_t loop_v1465;
                                loop_v1465 = 0;
                                for (std::size_t v1466 = 0; v1466 < 8; ++v1466)
                                {
                                    const bool v1467 = (((((input.m_config.m_arp.m_settings[v1399].m_rhythm.m_gate) >> v1466) & 1u) != 0) == true);
                                    size_t v1469;
                                    if (v1467)
                                    {
                                        const size_t v1468 = CodegenInteger::Add<size_t>(loop_v1465, 1);
                                        v1469 = v1468;
                                    }
                                    else
                                    {
                                        v1469 = loop_v1465;
                                    }

                                    loop_v1465 = v1469;
                                }

                                const bool v1470 = (input.m_config.m_arp.m_settings[v1399].m_retro == true);
                                std::int64_t v1475;
                                if (v1470)
                                {
                                    const std::int64_t v1471 = CodegenInteger::FromIndex(loop_v1465);
                                    const std::int64_t v1472 = CodegenInteger::FromIndex(0);
                                    const std::int64_t v1473 = CodegenInteger::Subtract(v1471, v1472);
                                    v1475 = v1473;
                                }
                                else
                                {
                                    const std::int64_t v1474 = CodegenInteger::FromIndex(0);
                                    v1475 = v1474;
                                }

                                const double v1476 = static_cast<double>(v1475);
                                const double v1477 = (v1476 * input.m_config.m_arp.m_settings[v1399].m_interval);
                                const double v1478 = (input.m_config.m_arp.m_settings[v1399].m_offset + v1477);
                                const std::int64_t v1479 = CodegenInteger::FromIndex(0);
                                const double v1480 = static_cast<double>(v1479);
                                const double v1481 = (v1480 * input.m_config.m_arp.m_settings[v1399].m_pageInterval);
                                const double v1482 = (v1478 + v1481);
                                const double v1483 = std::floor(v1482);
                                const double v1484 = (v1464 - v1483);
                                v1485 = v1484;
                            }

                            const bool v1486 = (input.m_config.m_arp.m_settings[v1399].m_invert == true);
                            double v1488;
                            if (v1486)
                            {
                                const double v1487 = (1.0 - v1485);
                                v1488 = v1487;
                            }
                            else
                            {
                                v1488 = v1485;
                            }

                            const double v1489 = (input.m_config.m_arp.m_settings[v1399].m_max - input.m_config.m_arp.m_settings[v1399].m_min);
                            const double v1490 = (v1488 * v1489);
                            const double v1491 = (input.m_config.m_arp.m_settings[v1399].m_min + v1490);
                            v1654 = v1491;
                        }
                        else
                        {
                            const size_t v1492 = CodegenInteger::NatDiv(v1399, 3);
                            const std::int64_t v1493 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v1399].m_rhythm.m_size);
                            const std::int64_t v1494 = CodegenInteger::EuclideanMod(std::get<1>(v1371[v1357[v1492]]), v1493);
                            const size_t v1495 = static_cast<size_t>(v1494);
                            const size_t v1496 = CodegenInteger::NatDiv(v1399, 3);
                            const std::int64_t v1497 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v1399].m_rhythm.m_size);
                            const std::int64_t v1498 = CodegenInteger::EuclideanDiv(std::get<1>(v1371[v1357[v1496]]), v1497);
                            [[maybe_unused]] size_t loop_v1499;
                            loop_v1499 = 0;
                            for (std::size_t v1500 = 0; v1500 < 8; ++v1500)
                            {
                                const bool v1501 = (v1500 <= v1495);
                                bool v1502;
                                if (v1501)
                                {
                                    v1502 = true;
                                }
                                else
                                {
                                    v1502 = false;
                                }

                                bool v1503;
                                if (v1502)
                                {
                                    v1503 = ((((input.m_config.m_arp.m_settings[v1399].m_rhythm.m_gate) >> v1500) & 1u) != 0);
                                }
                                else
                                {
                                    v1503 = false;
                                }

                                const bool v1504 = (v1503 == true);
                                size_t v1506;
                                if (v1504)
                                {
                                    const size_t v1505 = CodegenInteger::Add<size_t>(loop_v1499, 1);
                                    v1506 = v1505;
                                }
                                else
                                {
                                    v1506 = loop_v1499;
                                }

                                loop_v1499 = v1506;
                            }

                            const std::int64_t v1507 = CodegenInteger::FromIndex(loop_v1499);
                            const std::int64_t v1508 = CodegenInteger::FromIndex(1);
                            const std::int64_t v1509 = CodegenInteger::Subtract(v1507, v1508);
                            const bool v1510 = (((((input.m_config.m_arp.m_settings[v1399].m_rhythm.m_gate) >> v1495) & 1u) != 0) == true);
                            std::int64_t v1575;
                            std::int64_t v1576;
                            if (v1510)
                            {
                                v1575 = v1498;
                                v1576 = v1509;
                            }
                            else
                            {
                                const size_t v1511 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_config.m_arp.m_settings[v1399].m_rhythm.m_size));
                                const size_t v1512 = CodegenInteger::NatDiv(v1399, 3);
                                const bool v1513 = (std::get<0>(v1371[v1357[v1512]]) == 0);
                                bool v1514;
                                if (v1513)
                                {
                                    v1514 = true;
                                }
                                else
                                {
                                    v1514 = false;
                                }

                                const bool v1515 = (v1514 == true);
                                size_t v1520;
                                if (v1515)
                                {
                                    v1520 = input.m_config.m_arp.m_settings[v1399].m_rhythm.m_size;
                                }
                                else
                                {
                                    const size_t v1516 = CodegenInteger::NatDiv(v1399, 3);
                                    const bool v1517 = (v1511 <= std::get<0>(v1371[v1357[v1516]]));
                                    size_t v1519;
                                    if (v1517)
                                    {
                                        v1519 = v1511;
                                    }
                                    else
                                    {
                                        const size_t v1518 = CodegenInteger::NatDiv(v1399, 3);
                                        v1519 = std::get<0>(v1371[v1357[v1518]]);
                                    }

                                    v1520 = v1519;
                                }

                                const std::int64_t v1521 = CodegenInteger::FromIndex(0);
                                const std::int64_t v1522 = CodegenInteger::FromIndex(0);
                                struct loop_v1523_Type
                                {
                                    size_t m_rhythmSlot;
                                    std::int64_t m_motivePosition;
                                    std::int64_t m_noteIndex;
                                };

                                [[maybe_unused]] loop_v1523_Type loop_v1523;
                                loop_v1523.m_rhythmSlot = v1495;
                                loop_v1523.m_motivePosition = v1521;
                                loop_v1523.m_noteIndex = v1522;
                                for (std::size_t v1524 = 0; v1524 < 15; ++v1524)
                                {
                                    const size_t v1525 = (15 < v1524 ? 0 : 15 - v1524);
                                    const bool v1526 = (v1525 < v1520);
                                    size_t v1571;
                                    std::int64_t v1572;
                                    std::int64_t v1573;
                                    if (v1526)
                                    {
                                        const std::int64_t v1527 = static_cast<std::int64_t>(v1525);
                                        const size_t v1528 = CodegenInteger::NatDiv(v1399, 3);
                                        const std::int64_t v1529 = (std::get<1>(v1371[v1357[v1528]]) - v1527);
                                        const size_t v1530 = CodegenInteger::NatDiv(v1399, 3);
                                        const bool v1531 = (0 < std::get<0>(v1371[v1357[v1530]]));
                                        std::int64_t v1538;
                                        if (v1531)
                                        {
                                            const std::int64_t v1532 = CodegenInteger::FromIndex(0);
                                            const bool v1533 = (v1529 < v1532);
                                            std::int64_t v1537;
                                            if (v1533)
                                            {
                                                const size_t v1534 = CodegenInteger::NatDiv(v1399, 3);
                                                const std::int64_t v1535 = static_cast<std::int64_t>(std::get<0>(v1371[v1357[v1534]]));
                                                const std::int64_t v1536 = (v1529 + v1535);
                                                v1537 = v1536;
                                            }
                                            else
                                            {
                                                v1537 = v1529;
                                            }

                                            v1538 = v1537;
                                        }
                                        else
                                        {
                                            v1538 = v1529;
                                        }

                                        const std::int64_t v1539 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v1399].m_rhythm.m_size);
                                        const std::int64_t v1540 = CodegenInteger::EuclideanMod(v1538, v1539);
                                        const size_t v1541 = static_cast<size_t>(v1540);
                                        const std::int64_t v1542 = static_cast<std::int64_t>(v1525);
                                        const size_t v1543 = CodegenInteger::NatDiv(v1399, 3);
                                        const std::int64_t v1544 = (std::get<1>(v1371[v1357[v1543]]) - v1542);
                                        const size_t v1545 = CodegenInteger::NatDiv(v1399, 3);
                                        const bool v1546 = (0 < std::get<0>(v1371[v1357[v1545]]));
                                        std::int64_t v1553;
                                        if (v1546)
                                        {
                                            const std::int64_t v1547 = CodegenInteger::FromIndex(0);
                                            const bool v1548 = (v1544 < v1547);
                                            std::int64_t v1552;
                                            if (v1548)
                                            {
                                                const size_t v1549 = CodegenInteger::NatDiv(v1399, 3);
                                                const std::int64_t v1550 = static_cast<std::int64_t>(std::get<0>(v1371[v1357[v1549]]));
                                                const std::int64_t v1551 = (v1544 + v1550);
                                                v1552 = v1551;
                                            }
                                            else
                                            {
                                                v1552 = v1544;
                                            }

                                            v1553 = v1552;
                                        }
                                        else
                                        {
                                            v1553 = v1544;
                                        }

                                        const std::int64_t v1554 = CodegenInteger::FromIndex(input.m_config.m_arp.m_settings[v1399].m_rhythm.m_size);
                                        const std::int64_t v1555 = CodegenInteger::EuclideanDiv(v1553, v1554);
                                        [[maybe_unused]] size_t loop_v1556;
                                        loop_v1556 = 0;
                                        for (std::size_t v1557 = 0; v1557 < 8; ++v1557)
                                        {
                                            const bool v1558 = (v1557 <= v1541);
                                            bool v1559;
                                            if (v1558)
                                            {
                                                v1559 = true;
                                            }
                                            else
                                            {
                                                v1559 = false;
                                            }

                                            bool v1560;
                                            if (v1559)
                                            {
                                                v1560 = ((((input.m_config.m_arp.m_settings[v1399].m_rhythm.m_gate) >> v1557) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v1560 = false;
                                            }

                                            const bool v1561 = (v1560 == true);
                                            size_t v1563;
                                            if (v1561)
                                            {
                                                const size_t v1562 = CodegenInteger::Add<size_t>(loop_v1556, 1);
                                                v1563 = v1562;
                                            }
                                            else
                                            {
                                                v1563 = loop_v1556;
                                            }

                                            loop_v1556 = v1563;
                                        }

                                        const std::int64_t v1564 = CodegenInteger::FromIndex(loop_v1556);
                                        const std::int64_t v1565 = CodegenInteger::FromIndex(1);
                                        const std::int64_t v1566 = CodegenInteger::Subtract(v1564, v1565);
                                        const bool v1567 = (((((input.m_config.m_arp.m_settings[v1399].m_rhythm.m_gate) >> v1541) & 1u) != 0) == true);
                                        size_t v1568;
                                        std::int64_t v1569;
                                        std::int64_t v1570;
                                        if (v1567)
                                        {
                                            v1568 = v1541;
                                            v1569 = v1555;
                                            v1570 = v1566;
                                        }
                                        else
                                        {
                                            v1568 = loop_v1523.m_rhythmSlot;
                                            v1569 = loop_v1523.m_motivePosition;
                                            v1570 = loop_v1523.m_noteIndex;
                                        }

                                        v1571 = v1568;
                                        v1572 = v1569;
                                        v1573 = v1570;
                                    }
                                    else
                                    {
                                        v1571 = loop_v1523.m_rhythmSlot;
                                        v1572 = loop_v1523.m_motivePosition;
                                        v1573 = loop_v1523.m_noteIndex;
                                    }

                                    loop_v1523.m_rhythmSlot = v1571;
                                    loop_v1523.m_motivePosition = v1572;
                                    loop_v1523.m_noteIndex = v1573;
                                }

                                v1575 = loop_v1523.m_motivePosition;
                                v1576 = loop_v1523.m_noteIndex;
                            }

                            const bool v1577 = (input.m_config.m_arp.m_settings[v1399].m_cycle == true);
                            double v1647;
                            if (v1577)
                            {
                                [[maybe_unused]] size_t loop_v1578;
                                loop_v1578 = 0;
                                for (std::size_t v1579 = 0; v1579 < 8; ++v1579)
                                {
                                    const bool v1580 = (((((input.m_config.m_arp.m_settings[v1399].m_rhythm.m_gate) >> v1579) & 1u) != 0) == true);
                                    size_t v1582;
                                    if (v1580)
                                    {
                                        const size_t v1581 = CodegenInteger::Add<size_t>(loop_v1578, 1);
                                        v1582 = v1581;
                                    }
                                    else
                                    {
                                        v1582 = loop_v1578;
                                    }

                                    loop_v1578 = v1582;
                                }

                                const bool v1583 = (input.m_config.m_arp.m_settings[v1399].m_retro == true);
                                std::int64_t v1586;
                                if (v1583)
                                {
                                    const std::int64_t v1584 = CodegenInteger::FromIndex(loop_v1578);
                                    const std::int64_t v1585 = CodegenInteger::Subtract(v1584, v1576);
                                    v1586 = v1585;
                                }
                                else
                                {
                                    v1586 = v1576;
                                }

                                const double v1587 = static_cast<double>(v1586);
                                const double v1588 = (v1587 * input.m_config.m_arp.m_settings[v1399].m_interval);
                                const double v1589 = (input.m_config.m_arp.m_settings[v1399].m_offset + v1588);
                                const double v1590 = static_cast<double>(v1575);
                                const double v1591 = (v1590 * input.m_config.m_arp.m_settings[v1399].m_pageInterval);
                                const double v1592 = (v1589 + v1591);
                                [[maybe_unused]] size_t loop_v1593;
                                loop_v1593 = 0;
                                for (std::size_t v1594 = 0; v1594 < 8; ++v1594)
                                {
                                    const bool v1595 = (((((input.m_config.m_arp.m_settings[v1399].m_rhythm.m_gate) >> v1594) & 1u) != 0) == true);
                                    size_t v1597;
                                    if (v1595)
                                    {
                                        const size_t v1596 = CodegenInteger::Add<size_t>(loop_v1593, 1);
                                        v1597 = v1596;
                                    }
                                    else
                                    {
                                        v1597 = loop_v1593;
                                    }

                                    loop_v1593 = v1597;
                                }

                                const bool v1598 = (input.m_config.m_arp.m_settings[v1399].m_retro == true);
                                std::int64_t v1601;
                                if (v1598)
                                {
                                    const std::int64_t v1599 = CodegenInteger::FromIndex(loop_v1593);
                                    const std::int64_t v1600 = CodegenInteger::Subtract(v1599, v1576);
                                    v1601 = v1600;
                                }
                                else
                                {
                                    v1601 = v1576;
                                }

                                const double v1602 = static_cast<double>(v1601);
                                const double v1603 = (v1602 * input.m_config.m_arp.m_settings[v1399].m_interval);
                                const double v1604 = (input.m_config.m_arp.m_settings[v1399].m_offset + v1603);
                                const double v1605 = static_cast<double>(v1575);
                                const double v1606 = (v1605 * input.m_config.m_arp.m_settings[v1399].m_pageInterval);
                                const double v1607 = (v1604 + v1606);
                                const double v1608 = (v1607 / 0x10000000000000p-51);
                                const double v1609 = std::floor(v1608);
                                const double v1610 = (0x10000000000000p-51 * v1609);
                                const double v1611 = (v1592 - v1610);
                                const bool v1612 = (1.0 < v1611);
                                double v1614;
                                if (v1612)
                                {
                                    const double v1613 = (0x10000000000000p-51 - v1611);
                                    v1614 = v1613;
                                }
                                else
                                {
                                    v1614 = v1611;
                                }

                                v1647 = v1614;
                            }
                            else
                            {
                                [[maybe_unused]] size_t loop_v1615;
                                loop_v1615 = 0;
                                for (std::size_t v1616 = 0; v1616 < 8; ++v1616)
                                {
                                    const bool v1617 = (((((input.m_config.m_arp.m_settings[v1399].m_rhythm.m_gate) >> v1616) & 1u) != 0) == true);
                                    size_t v1619;
                                    if (v1617)
                                    {
                                        const size_t v1618 = CodegenInteger::Add<size_t>(loop_v1615, 1);
                                        v1619 = v1618;
                                    }
                                    else
                                    {
                                        v1619 = loop_v1615;
                                    }

                                    loop_v1615 = v1619;
                                }

                                const bool v1620 = (input.m_config.m_arp.m_settings[v1399].m_retro == true);
                                std::int64_t v1623;
                                if (v1620)
                                {
                                    const std::int64_t v1621 = CodegenInteger::FromIndex(loop_v1615);
                                    const std::int64_t v1622 = CodegenInteger::Subtract(v1621, v1576);
                                    v1623 = v1622;
                                }
                                else
                                {
                                    v1623 = v1576;
                                }

                                const double v1624 = static_cast<double>(v1623);
                                const double v1625 = (v1624 * input.m_config.m_arp.m_settings[v1399].m_interval);
                                const double v1626 = (input.m_config.m_arp.m_settings[v1399].m_offset + v1625);
                                const double v1627 = static_cast<double>(v1575);
                                const double v1628 = (v1627 * input.m_config.m_arp.m_settings[v1399].m_pageInterval);
                                const double v1629 = (v1626 + v1628);
                                [[maybe_unused]] size_t loop_v1630;
                                loop_v1630 = 0;
                                for (std::size_t v1631 = 0; v1631 < 8; ++v1631)
                                {
                                    const bool v1632 = (((((input.m_config.m_arp.m_settings[v1399].m_rhythm.m_gate) >> v1631) & 1u) != 0) == true);
                                    size_t v1634;
                                    if (v1632)
                                    {
                                        const size_t v1633 = CodegenInteger::Add<size_t>(loop_v1630, 1);
                                        v1634 = v1633;
                                    }
                                    else
                                    {
                                        v1634 = loop_v1630;
                                    }

                                    loop_v1630 = v1634;
                                }

                                const bool v1635 = (input.m_config.m_arp.m_settings[v1399].m_retro == true);
                                std::int64_t v1638;
                                if (v1635)
                                {
                                    const std::int64_t v1636 = CodegenInteger::FromIndex(loop_v1630);
                                    const std::int64_t v1637 = CodegenInteger::Subtract(v1636, v1576);
                                    v1638 = v1637;
                                }
                                else
                                {
                                    v1638 = v1576;
                                }

                                const double v1639 = static_cast<double>(v1638);
                                const double v1640 = (v1639 * input.m_config.m_arp.m_settings[v1399].m_interval);
                                const double v1641 = (input.m_config.m_arp.m_settings[v1399].m_offset + v1640);
                                const double v1642 = static_cast<double>(v1575);
                                const double v1643 = (v1642 * input.m_config.m_arp.m_settings[v1399].m_pageInterval);
                                const double v1644 = (v1641 + v1643);
                                const double v1645 = std::floor(v1644);
                                const double v1646 = (v1629 - v1645);
                                v1647 = v1646;
                            }

                            const bool v1648 = (input.m_config.m_arp.m_settings[v1399].m_invert == true);
                            double v1650;
                            if (v1648)
                            {
                                const double v1649 = (1.0 - v1647);
                                v1650 = v1649;
                            }
                            else
                            {
                                v1650 = v1647;
                            }

                            const double v1651 = (input.m_config.m_arp.m_settings[v1399].m_max - input.m_config.m_arp.m_settings[v1399].m_min);
                            const double v1652 = (v1650 * v1651);
                            const double v1653 = (input.m_config.m_arp.m_settings[v1399].m_min + v1652);
                            v1654 = v1653;
                        }

                        const size_t v1655 = CodegenInteger::NatDiv(v1399, 3);
                        [[maybe_unused]] const auto v1656 = SelectNonagonPitch::EvaluateFields(input.m_config.m_harmonic, v1399, loop_v1324, v1654);
                        std::get<0>(std::get<0>(v1398[v1399])) = v105;
                        std::get<1>(std::get<0>(v1398[v1399])) = loop_v1324;
                        std::get<0>(std::get<2>(std::get<0>(v1398[v1399]))) = std::get<0>(v1371[v1357[v1655]]);
                        std::get<1>(std::get<2>(std::get<0>(v1398[v1399]))) = std::get<1>(v1371[v1357[v1655]]);
                        std::get<1>(v1398[v1399]) = v1654;
                        std::get<0>(std::get<0>(std::get<2>(v1398[v1399])))[0] = v1656.m_selectedSection.m_high[0];
                        std::get<0>(std::get<0>(std::get<2>(v1398[v1399])))[1] = v1656.m_selectedSection.m_high[1];
                        std::get<0>(std::get<0>(std::get<2>(v1398[v1399])))[2] = v1656.m_selectedSection.m_high[2];
                        std::get<1>(std::get<0>(std::get<2>(v1398[v1399])))[0] = v1656.m_selectedSection.m_total[0];
                        std::get<1>(std::get<0>(std::get<2>(v1398[v1399])))[1] = v1656.m_selectedSection.m_total[1];
                        std::get<1>(std::get<0>(std::get<2>(v1398[v1399])))[2] = v1656.m_selectedSection.m_total[2];
                        std::get<0>(std::get<0>(std::get<1>(std::get<2>(v1398[v1399])))) = v1656.m_value.m_fraction.m_numerator;
                        std::get<1>(std::get<0>(std::get<1>(std::get<2>(v1398[v1399])))) = v1656.m_value.m_fraction.m_denominator;
                        std::get<1>(std::get<1>(std::get<2>(v1398[v1399]))) = v1656.m_value.m_octave;
                        std::get<2>(std::get<1>(std::get<2>(v1398[v1399]))) = v1656.m_value.m_fractionOctaves;
                    }

                    bool v1659;
                    if (input.m_routing.m_unisonMaster[0].m_present)
                    {
                        v1659 = true;
                    }
                    else
                    {
                        v1659 = false;
                    }

                    if (v1659)
                    {
                    }
                    else
                    {
                    }

                    bool v1664;
                    if (input.m_routing.m_unisonMaster[0].m_present)
                    {
                        v1664 = true;
                    }
                    else
                    {
                        v1664 = false;
                    }

                    if (v1664)
                    {
                    }
                    else
                    {
                    }

                    bool v1669;
                    if (input.m_routing.m_unisonMaster[0].m_present)
                    {
                        v1669 = true;
                    }
                    else
                    {
                        v1669 = false;
                    }

                    if (v1669)
                    {
                    }
                    else
                    {
                    }

                    bool v1674;
                    if (input.m_routing.m_unisonMaster[1].m_present)
                    {
                        v1674 = true;
                    }
                    else
                    {
                        v1674 = false;
                    }

                    if (v1674)
                    {
                    }
                    else
                    {
                    }

                    bool v1679;
                    if (input.m_routing.m_unisonMaster[1].m_present)
                    {
                        v1679 = true;
                    }
                    else
                    {
                        v1679 = false;
                    }

                    if (v1679)
                    {
                    }
                    else
                    {
                    }

                    bool v1684;
                    if (input.m_routing.m_unisonMaster[1].m_present)
                    {
                        v1684 = true;
                    }
                    else
                    {
                        v1684 = false;
                    }

                    if (v1684)
                    {
                    }
                    else
                    {
                    }

                    bool v1689;
                    if (input.m_routing.m_unisonMaster[2].m_present)
                    {
                        v1689 = true;
                    }
                    else
                    {
                        v1689 = false;
                    }

                    if (v1689)
                    {
                    }
                    else
                    {
                    }

                    bool v1694;
                    if (input.m_routing.m_unisonMaster[2].m_present)
                    {
                        v1694 = true;
                    }
                    else
                    {
                        v1694 = false;
                    }

                    if (v1694)
                    {
                    }
                    else
                    {
                    }

                    bool v1699;
                    if (input.m_routing.m_unisonMaster[2].m_present)
                    {
                        v1699 = true;
                    }
                    else
                    {
                        v1699 = false;
                    }

                    if (v1699)
                    {
                    }
                    else
                    {
                    }

                    bool v1702;
                    if (((((v983) >> input.m_voice) & 1u) != 0))
                    {
                        v1702 = true;
                    }
                    else
                    {
                        v1702 = false;
                    }

                    bool v1704;
                    if (v1702)
                    {
                        const bool v1703 = !((((input.m_routing.m_muted) >> input.m_voice) & 1u) != 0);
                        v1704 = v1703;
                    }
                    else
                    {
                        v1704 = false;
                    }

                    const bool v1705 = (v1704 == true);
                    bool v1709;
                    double v1710;
                    if (v1705)
                    {
                        const double v1706 = static_cast<double>(v60);
                        const double v1707 = (v1706 * v28);
                        const double v1708 = (v1707 + input.m_duration);
                        v1709 = true;
                        v1710 = v1708;
                    }
                    else
                    {
                        v1709 = false;
                        v1710 = double{};
                    }

                    v1711 = v1709;
                    v1712 = v1710;
                }
                else
                {
                    v1711 = false;
                    v1712 = double{};
                }

                v1713 = v1711;
                v1714 = v1712;
            }

            v1715 = v1713;
            v1716 = v1714;
        }
        else
        {
            v1715 = false;
            v1716 = double{};
        }

        Output output;
        output.m_present = v1715;
        output.m_value = v1716;
        return output;
    }

    template<typename Field0, typename Field1, typename Field2, typename Field6>
    struct InputView
    {
        const Field0& m_config;
        const Field1& m_routing;
        const Field2& m_crossing;
        size_t m_voice;
        bool m_forward;
        double m_duration;
        const Field6& m_enteredCellTrigger;
    };

    template<typename Field0, typename Field1, typename Field2, typename Field6>
    static Output EvaluateFields(const Field0& field0, const Field1& field1, const Field2& field2, size_t field3, bool field4, double field5, const Field6& field6)
    {
        return Evaluate(InputView<Field0, Field1, Field2, Field6>{field0, field1, field2, field3, field4, field5, field6});
    }

};
