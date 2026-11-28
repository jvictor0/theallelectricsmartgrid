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
            const size_t v2 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
            const size_t v3 = (static_cast<size_t>(3) * static_cast<size_t>(v2));
            const size_t v4 = (static_cast<size_t>(v3) + static_cast<size_t>(0));
            const bool v5 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v4].m_lens) >> v1) & 1u) != 0);
            bool v16;
            if (v5)
            {
                v16 = true;
            }
            else
            {
                const size_t v6 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                const size_t v7 = (static_cast<size_t>(3) * static_cast<size_t>(v6));
                const size_t v8 = (static_cast<size_t>(v7) + static_cast<size_t>(1));
                const bool v9 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v8].m_lens) >> v1) & 1u) != 0);
                bool v15;
                if (v9)
                {
                    v15 = true;
                }
                else
                {
                    const size_t v10 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
                    const size_t v11 = (static_cast<size_t>(3) * static_cast<size_t>(v10));
                    const size_t v12 = (static_cast<size_t>(v11) + static_cast<size_t>(2));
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

            const size_t v17 = (static_cast<size_t>(input.m_voice) / static_cast<size_t>(3));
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
        bool v57;
        std::int64_t v58;
        if (v34)
        {
            const double v35 = (input.m_duration / v28);
            const double v36 = (v33 - v35);
            const double v37 = (-v36);
            const double v38 = std::floor(v37);
            const std::int64_t v39 = CodegenInteger::SaturatingFromFloat(v38);
            const std::int64_t v40 = static_cast<std::int64_t>(9223372036854775807);
            const std::int64_t v41 = (static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)) - static_cast<std::int64_t>(v40));
            const bool v42 = (v41 <= v39);
            bool v43;
            if (v42)
            {
                v43 = true;
            }
            else
            {
                v43 = false;
            }

            bool v50;
            std::int64_t v51;
            if (v43)
            {
                const std::int64_t v44 = static_cast<std::int64_t>(9223372036854775807);
                const bool v45 = (v39 <= v44);
                bool v46;
                if (v45)
                {
                    v46 = true;
                }
                else
                {
                    v46 = false;
                }

                bool v48;
                std::int64_t v49;
                if (v46)
                {
                    const std::int64_t v47 = (static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)) - static_cast<std::int64_t>(v39));
                    v48 = true;
                    v49 = v47;
                }
                else
                {
                    v48 = false;
                    v49 = std::int64_t{};
                }

                v50 = v48;
                v51 = v49;
            }
            else
            {
                v50 = false;
                v51 = std::int64_t{};
            }

            v57 = v50;
            v58 = v51;
        }
        else
        {
            const double v52 = (v33 + 1.0);
            const double v53 = (input.m_duration / v28);
            const double v54 = (v52 - v53);
            const double v55 = std::floor(v54);
            const std::int64_t v56 = CodegenInteger::SaturatingFromFloat(v55);
            v57 = true;
            v58 = v56;
        }

        bool v1756;
        double v1757;
        if (v57)
        {
            const bool v59 = (input.m_crossing.m_direction == 1u);
            bool v60;
            if (v59)
            {
                v60 = true;
            }
            else
            {
                v60 = false;
            }

            bool v63;
            if (v60)
            {
                const bool v61 = (v58 == static_cast<std::int64_t>(-1LL));
                bool v62;
                if (v61)
                {
                    v62 = true;
                }
                else
                {
                    v62 = false;
                }

                v63 = v62;
            }
            else
            {
                v63 = false;
            }

            const bool v64 = (v63 == true);
            bool v65;
            bool v66;
            if (v64)
            {
                v65 = input.m_enteredCellTrigger.m_present;
                v66 = input.m_enteredCellTrigger.m_value;
            }
            else
            {
                v65 = false;
                v66 = bool{};
            }

            bool v1754;
            double v1755;
            if (v65)
            {
                const bool v67 = (v66 == true);
                bool v71;
                double v72;
                if (v67)
                {
                    const double v68 = static_cast<double>(v58);
                    const double v69 = (v68 * v28);
                    const double v70 = (v69 + input.m_duration);
                    v71 = true;
                    v72 = v70;
                }
                else
                {
                    v71 = false;
                    v72 = double{};
                }

                v1754 = v71;
                v1755 = v72;
            }
            else
            {
                const std::int64_t v73 = static_cast<std::int64_t>(loop_v0);
                const std::int64_t v74 = static_cast<std::int64_t>(9223372036854775807);
                const std::int64_t v75 = (static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)) - static_cast<std::int64_t>(v74));
                const std::int64_t v76 = (static_cast<std::int64_t>(v75) + static_cast<std::int64_t>(static_cast<std::int64_t>(15LL)));
                const std::int64_t v77 = static_cast<std::int64_t>(9223372036854775807);
                const std::int64_t v78 = CodegenInteger::FloorDiv(v77, v73);
                const std::int64_t v79 = (static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)) - static_cast<std::int64_t>(v78));
                const bool v80 = (v79 <= v58);
                bool v94;
                std::int64_t v95;
                if (v80)
                {
                    const bool v81 = (v58 <= static_cast<std::int64_t>(0LL));
                    bool v92;
                    std::int64_t v93;
                    if (v81)
                    {
                        const std::int64_t v82 = (static_cast<std::int64_t>(v58) * static_cast<std::int64_t>(v73));
                        const bool v83 = (input.m_crossing.m_tick <= static_cast<std::int64_t>(15LL));
                        std::int64_t v87;
                        if (v83)
                        {
                            const std::int64_t v84 = (static_cast<std::int64_t>(v76) - static_cast<std::int64_t>(input.m_crossing.m_tick));
                            v87 = v84;
                        }
                        else
                        {
                            const std::int64_t v85 = static_cast<std::int64_t>(9223372036854775807);
                            const std::int64_t v86 = (static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)) - static_cast<std::int64_t>(v85));
                            v87 = v86;
                        }

                        const bool v88 = (v87 <= v82);
                        bool v90;
                        std::int64_t v91;
                        if (v88)
                        {
                            const std::int64_t v89 = (static_cast<std::int64_t>(input.m_crossing.m_tick) + static_cast<std::int64_t>(v82));
                            v90 = true;
                            v91 = v89;
                        }
                        else
                        {
                            v90 = false;
                            v91 = std::int64_t{};
                        }

                        v92 = v90;
                        v93 = v91;
                    }
                    else
                    {
                        v92 = false;
                        v93 = std::int64_t{};
                    }

                    v94 = v92;
                    v95 = v93;
                }
                else
                {
                    v94 = false;
                    v95 = std::int64_t{};
                }

                bool v1752;
                double v1753;
                if (v94)
                {
                    std::array<bool, 9> v96;
                    for (std::size_t v97 = 0; v97 < 9; ++v97)
                    {
                        v96[v97] = false;
                    }

                    [[maybe_unused]] std::array<bool, 9> loop_v98;
                    loop_v98 = v96;
                    for (std::size_t v99 = 0; v99 < 9; ++v99)
                    {
                        const size_t v100 = (static_cast<size_t>(v99) / static_cast<size_t>(3));
                        const size_t v101 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                        const bool v102 = (0 < v99);
                        bool v103;
                        if (v102)
                        {
                            v103 = true;
                        }
                        else
                        {
                            v103 = false;
                        }

                        bool v109;
                        if (v103)
                        {
                            const bool v104 = (v101 == v100);
                            bool v105;
                            if (v104)
                            {
                                v105 = true;
                            }
                            else
                            {
                                v105 = false;
                            }

                            const bool v106 = !v105;
                            bool v108;
                            if (v106)
                            {
                                v108 = true;
                            }
                            else
                            {
                                const bool v107 = !input.m_routing.m_unisonMaster[v100].m_present;
                                v108 = v107;
                            }

                            v109 = v108;
                        }
                        else
                        {
                            v109 = false;
                        }

                        bool v110;
                        if (v109)
                        {
                            v110 = ((((input.m_routing.m_interrupts[v100]) >> v101) & 1u) != 0);
                        }
                        else
                        {
                            v110 = false;
                        }

                        bool v111;
                        if (v110)
                        {
                            v111 = loop_v98[0];
                        }
                        else
                        {
                            v111 = false;
                        }

                        bool v113;
                        if (v111)
                        {
                            const bool v112 = !((((input.m_routing.m_muted) >> 0) & 1u) != 0);
                            v113 = v112;
                        }
                        else
                        {
                            v113 = false;
                        }

                        bool v226;
                        if (v113)
                        {
                            v226 = true;
                        }
                        else
                        {
                            const size_t v114 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                            const bool v115 = (1 < v99);
                            bool v116;
                            if (v115)
                            {
                                v116 = true;
                            }
                            else
                            {
                                v116 = false;
                            }

                            bool v122;
                            if (v116)
                            {
                                const bool v117 = (v114 == v100);
                                bool v118;
                                if (v117)
                                {
                                    v118 = true;
                                }
                                else
                                {
                                    v118 = false;
                                }

                                const bool v119 = !v118;
                                bool v121;
                                if (v119)
                                {
                                    v121 = true;
                                }
                                else
                                {
                                    const bool v120 = !input.m_routing.m_unisonMaster[v100].m_present;
                                    v121 = v120;
                                }

                                v122 = v121;
                            }
                            else
                            {
                                v122 = false;
                            }

                            bool v123;
                            if (v122)
                            {
                                v123 = ((((input.m_routing.m_interrupts[v100]) >> v114) & 1u) != 0);
                            }
                            else
                            {
                                v123 = false;
                            }

                            bool v124;
                            if (v123)
                            {
                                v124 = loop_v98[1];
                            }
                            else
                            {
                                v124 = false;
                            }

                            bool v126;
                            if (v124)
                            {
                                const bool v125 = !((((input.m_routing.m_muted) >> 1) & 1u) != 0);
                                v126 = v125;
                            }
                            else
                            {
                                v126 = false;
                            }

                            bool v225;
                            if (v126)
                            {
                                v225 = true;
                            }
                            else
                            {
                                const size_t v127 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                                const bool v128 = (2 < v99);
                                bool v129;
                                if (v128)
                                {
                                    v129 = true;
                                }
                                else
                                {
                                    v129 = false;
                                }

                                bool v135;
                                if (v129)
                                {
                                    const bool v130 = (v127 == v100);
                                    bool v131;
                                    if (v130)
                                    {
                                        v131 = true;
                                    }
                                    else
                                    {
                                        v131 = false;
                                    }

                                    const bool v132 = !v131;
                                    bool v134;
                                    if (v132)
                                    {
                                        v134 = true;
                                    }
                                    else
                                    {
                                        const bool v133 = !input.m_routing.m_unisonMaster[v100].m_present;
                                        v134 = v133;
                                    }

                                    v135 = v134;
                                }
                                else
                                {
                                    v135 = false;
                                }

                                bool v136;
                                if (v135)
                                {
                                    v136 = ((((input.m_routing.m_interrupts[v100]) >> v127) & 1u) != 0);
                                }
                                else
                                {
                                    v136 = false;
                                }

                                bool v137;
                                if (v136)
                                {
                                    v137 = loop_v98[2];
                                }
                                else
                                {
                                    v137 = false;
                                }

                                bool v139;
                                if (v137)
                                {
                                    const bool v138 = !((((input.m_routing.m_muted) >> 2) & 1u) != 0);
                                    v139 = v138;
                                }
                                else
                                {
                                    v139 = false;
                                }

                                bool v224;
                                if (v139)
                                {
                                    v224 = true;
                                }
                                else
                                {
                                    const size_t v140 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                                    const bool v141 = (3 < v99);
                                    bool v142;
                                    if (v141)
                                    {
                                        v142 = true;
                                    }
                                    else
                                    {
                                        v142 = false;
                                    }

                                    bool v148;
                                    if (v142)
                                    {
                                        const bool v143 = (v140 == v100);
                                        bool v144;
                                        if (v143)
                                        {
                                            v144 = true;
                                        }
                                        else
                                        {
                                            v144 = false;
                                        }

                                        const bool v145 = !v144;
                                        bool v147;
                                        if (v145)
                                        {
                                            v147 = true;
                                        }
                                        else
                                        {
                                            const bool v146 = !input.m_routing.m_unisonMaster[v100].m_present;
                                            v147 = v146;
                                        }

                                        v148 = v147;
                                    }
                                    else
                                    {
                                        v148 = false;
                                    }

                                    bool v149;
                                    if (v148)
                                    {
                                        v149 = ((((input.m_routing.m_interrupts[v100]) >> v140) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v149 = false;
                                    }

                                    bool v150;
                                    if (v149)
                                    {
                                        v150 = loop_v98[3];
                                    }
                                    else
                                    {
                                        v150 = false;
                                    }

                                    bool v152;
                                    if (v150)
                                    {
                                        const bool v151 = !((((input.m_routing.m_muted) >> 3) & 1u) != 0);
                                        v152 = v151;
                                    }
                                    else
                                    {
                                        v152 = false;
                                    }

                                    bool v223;
                                    if (v152)
                                    {
                                        v223 = true;
                                    }
                                    else
                                    {
                                        const size_t v153 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                                        const bool v154 = (4 < v99);
                                        bool v155;
                                        if (v154)
                                        {
                                            v155 = true;
                                        }
                                        else
                                        {
                                            v155 = false;
                                        }

                                        bool v161;
                                        if (v155)
                                        {
                                            const bool v156 = (v153 == v100);
                                            bool v157;
                                            if (v156)
                                            {
                                                v157 = true;
                                            }
                                            else
                                            {
                                                v157 = false;
                                            }

                                            const bool v158 = !v157;
                                            bool v160;
                                            if (v158)
                                            {
                                                v160 = true;
                                            }
                                            else
                                            {
                                                const bool v159 = !input.m_routing.m_unisonMaster[v100].m_present;
                                                v160 = v159;
                                            }

                                            v161 = v160;
                                        }
                                        else
                                        {
                                            v161 = false;
                                        }

                                        bool v162;
                                        if (v161)
                                        {
                                            v162 = ((((input.m_routing.m_interrupts[v100]) >> v153) & 1u) != 0);
                                        }
                                        else
                                        {
                                            v162 = false;
                                        }

                                        bool v163;
                                        if (v162)
                                        {
                                            v163 = loop_v98[4];
                                        }
                                        else
                                        {
                                            v163 = false;
                                        }

                                        bool v165;
                                        if (v163)
                                        {
                                            const bool v164 = !((((input.m_routing.m_muted) >> 4) & 1u) != 0);
                                            v165 = v164;
                                        }
                                        else
                                        {
                                            v165 = false;
                                        }

                                        bool v222;
                                        if (v165)
                                        {
                                            v222 = true;
                                        }
                                        else
                                        {
                                            const size_t v166 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                                            const bool v167 = (5 < v99);
                                            bool v168;
                                            if (v167)
                                            {
                                                v168 = true;
                                            }
                                            else
                                            {
                                                v168 = false;
                                            }

                                            bool v174;
                                            if (v168)
                                            {
                                                const bool v169 = (v166 == v100);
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
                                                bool v173;
                                                if (v171)
                                                {
                                                    v173 = true;
                                                }
                                                else
                                                {
                                                    const bool v172 = !input.m_routing.m_unisonMaster[v100].m_present;
                                                    v173 = v172;
                                                }

                                                v174 = v173;
                                            }
                                            else
                                            {
                                                v174 = false;
                                            }

                                            bool v175;
                                            if (v174)
                                            {
                                                v175 = ((((input.m_routing.m_interrupts[v100]) >> v166) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v175 = false;
                                            }

                                            bool v176;
                                            if (v175)
                                            {
                                                v176 = loop_v98[5];
                                            }
                                            else
                                            {
                                                v176 = false;
                                            }

                                            bool v178;
                                            if (v176)
                                            {
                                                const bool v177 = !((((input.m_routing.m_muted) >> 5) & 1u) != 0);
                                                v178 = v177;
                                            }
                                            else
                                            {
                                                v178 = false;
                                            }

                                            bool v221;
                                            if (v178)
                                            {
                                                v221 = true;
                                            }
                                            else
                                            {
                                                const size_t v179 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                                                const bool v180 = (6 < v99);
                                                bool v181;
                                                if (v180)
                                                {
                                                    v181 = true;
                                                }
                                                else
                                                {
                                                    v181 = false;
                                                }

                                                bool v187;
                                                if (v181)
                                                {
                                                    const bool v182 = (v179 == v100);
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
                                                    bool v186;
                                                    if (v184)
                                                    {
                                                        v186 = true;
                                                    }
                                                    else
                                                    {
                                                        const bool v185 = !input.m_routing.m_unisonMaster[v100].m_present;
                                                        v186 = v185;
                                                    }

                                                    v187 = v186;
                                                }
                                                else
                                                {
                                                    v187 = false;
                                                }

                                                bool v188;
                                                if (v187)
                                                {
                                                    v188 = ((((input.m_routing.m_interrupts[v100]) >> v179) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v188 = false;
                                                }

                                                bool v189;
                                                if (v188)
                                                {
                                                    v189 = loop_v98[6];
                                                }
                                                else
                                                {
                                                    v189 = false;
                                                }

                                                bool v191;
                                                if (v189)
                                                {
                                                    const bool v190 = !((((input.m_routing.m_muted) >> 6) & 1u) != 0);
                                                    v191 = v190;
                                                }
                                                else
                                                {
                                                    v191 = false;
                                                }

                                                bool v220;
                                                if (v191)
                                                {
                                                    v220 = true;
                                                }
                                                else
                                                {
                                                    const size_t v192 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                                                    const bool v193 = (7 < v99);
                                                    bool v194;
                                                    if (v193)
                                                    {
                                                        v194 = true;
                                                    }
                                                    else
                                                    {
                                                        v194 = false;
                                                    }

                                                    bool v200;
                                                    if (v194)
                                                    {
                                                        const bool v195 = (v192 == v100);
                                                        bool v196;
                                                        if (v195)
                                                        {
                                                            v196 = true;
                                                        }
                                                        else
                                                        {
                                                            v196 = false;
                                                        }

                                                        const bool v197 = !v196;
                                                        bool v199;
                                                        if (v197)
                                                        {
                                                            v199 = true;
                                                        }
                                                        else
                                                        {
                                                            const bool v198 = !input.m_routing.m_unisonMaster[v100].m_present;
                                                            v199 = v198;
                                                        }

                                                        v200 = v199;
                                                    }
                                                    else
                                                    {
                                                        v200 = false;
                                                    }

                                                    bool v201;
                                                    if (v200)
                                                    {
                                                        v201 = ((((input.m_routing.m_interrupts[v100]) >> v192) & 1u) != 0);
                                                    }
                                                    else
                                                    {
                                                        v201 = false;
                                                    }

                                                    bool v202;
                                                    if (v201)
                                                    {
                                                        v202 = loop_v98[7];
                                                    }
                                                    else
                                                    {
                                                        v202 = false;
                                                    }

                                                    bool v204;
                                                    if (v202)
                                                    {
                                                        const bool v203 = !((((input.m_routing.m_muted) >> 7) & 1u) != 0);
                                                        v204 = v203;
                                                    }
                                                    else
                                                    {
                                                        v204 = false;
                                                    }

                                                    bool v219;
                                                    if (v204)
                                                    {
                                                        v219 = true;
                                                    }
                                                    else
                                                    {
                                                        const size_t v205 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                                                        const bool v206 = (8 < v99);
                                                        bool v207;
                                                        if (v206)
                                                        {
                                                            v207 = true;
                                                        }
                                                        else
                                                        {
                                                            v207 = false;
                                                        }

                                                        bool v213;
                                                        if (v207)
                                                        {
                                                            const bool v208 = (v205 == v100);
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
                                                            bool v212;
                                                            if (v210)
                                                            {
                                                                v212 = true;
                                                            }
                                                            else
                                                            {
                                                                const bool v211 = !input.m_routing.m_unisonMaster[v100].m_present;
                                                                v212 = v211;
                                                            }

                                                            v213 = v212;
                                                        }
                                                        else
                                                        {
                                                            v213 = false;
                                                        }

                                                        bool v214;
                                                        if (v213)
                                                        {
                                                            v214 = ((((input.m_routing.m_interrupts[v100]) >> v205) & 1u) != 0);
                                                        }
                                                        else
                                                        {
                                                            v214 = false;
                                                        }

                                                        bool v215;
                                                        if (v214)
                                                        {
                                                            v215 = loop_v98[8];
                                                        }
                                                        else
                                                        {
                                                            v215 = false;
                                                        }

                                                        bool v217;
                                                        if (v215)
                                                        {
                                                            const bool v216 = !((((input.m_routing.m_muted) >> 8) & 1u) != 0);
                                                            v217 = v216;
                                                        }
                                                        else
                                                        {
                                                            v217 = false;
                                                        }

                                                        bool v218;
                                                        if (v217)
                                                        {
                                                            v218 = true;
                                                        }
                                                        else
                                                        {
                                                            v218 = false;
                                                        }

                                                        v219 = v218;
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

                        const size_t v227 = (static_cast<size_t>(v99) / static_cast<size_t>(3));
                        [[maybe_unused]] unsigned char loop_v228;
                        loop_v228 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v229 = 0; v229 < 6; ++v229)
                        {
                            const std::int64_t v230 = static_cast<std::int64_t>(1);
                            const std::int64_t v231 = (static_cast<std::int64_t>(v95) - static_cast<std::int64_t>(v230));
                            const std::int64_t v232 = static_cast<std::int64_t>(input.m_config.m_time.m_period[v229]);
                            const std::int64_t v233 = CodegenInteger::FloorDiv(v231, v232);
                            bool v234;
                            size_t v235;
                            if (input.m_config.m_time.m_rhythm[v229].m_reset.m_present)
                            {
                                v234 = true;
                                v235 = input.m_config.m_time.m_period[input.m_config.m_time.m_rhythm[v229].m_reset.m_value];
                            }
                            else
                            {
                                v234 = false;
                                v235 = size_t{};
                            }

                            size_t v242;
                            if (v234)
                            {
                                const size_t v236 = (static_cast<size_t>(v235) % static_cast<size_t>(input.m_config.m_time.m_period[v229]));
                                const bool v237 = (v236 == 0);
                                bool v238;
                                if (v237)
                                {
                                    v238 = true;
                                }
                                else
                                {
                                    v238 = false;
                                }

                                const bool v239 = (v238 == true);
                                size_t v241;
                                if (v239)
                                {
                                    const size_t v240 = (static_cast<size_t>(v235) / static_cast<size_t>(input.m_config.m_time.m_period[v229]));
                                    v241 = v240;
                                }
                                else
                                {
                                    v241 = 0;
                                }

                                v242 = v241;
                            }
                            else
                            {
                                v242 = 0;
                            }

                            const bool v243 = (0 < v242);
                            std::int64_t v247;
                            if (v243)
                            {
                                const std::int64_t v244 = static_cast<std::int64_t>(v242);
                                const std::int64_t v245 = CodegenInteger::FloorMod(v233, v244);
                                v247 = v245;
                            }
                            else
                            {
                                v247 = v233;
                            }

                            const std::int64_t v248 = static_cast<std::int64_t>(input.m_config.m_time.m_rhythm[v229].m_gates.m_size);
                            const std::int64_t v249 = CodegenInteger::FloorMod(v247, v248);
                            const size_t v250 = static_cast<size_t>(v249);
                            const bool v251 = (((((input.m_config.m_time.m_rhythm[v229].m_gates.m_gate) >> v250) & 1u) != 0) == true);
                            unsigned char v254;
                            if (v251)
                            {
                                const unsigned char v252 = static_cast<unsigned char>((v229 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v229 : 0ULL) & 63ULL);
                                const unsigned char v253 = (loop_v228 | v252);
                                v254 = v253;
                            }
                            else
                            {
                                v254 = loop_v228;
                            }

                            loop_v228 = v254;
                        }

                        std::array<std::tuple<size_t, size_t>, 3> v255;
                        for (std::size_t v256 = 0; v256 < 3; ++v256)
                        {
                            bool v257;
                            size_t v258;
                            if (input.m_config.m_arp.m_clock[v256].m_present)
                            {
                                v257 = true;
                                v258 = input.m_config.m_arp.m_clock[v256].m_value;
                            }
                            else
                            {
                                v257 = false;
                                v258 = size_t{};
                            }

                            size_t v259;
                            if (v257)
                            {
                                v259 = v258;
                            }
                            else
                            {
                                v259 = 6;
                            }

                            bool v260;
                            size_t v261;
                            if (input.m_config.m_arp.m_reset[v256].m_present)
                            {
                                v260 = true;
                                v261 = input.m_config.m_arp.m_reset[v256].m_value;
                            }
                            else
                            {
                                v260 = false;
                                v261 = size_t{};
                            }

                            size_t v262;
                            if (v260)
                            {
                                v262 = v261;
                            }
                            else
                            {
                                v262 = 6;
                            }

                            std::get<0>(v255[v256]) = v259;
                            std::get<1>(v255[v256]) = v262;
                        }

                        std::array<size_t, 3> v263;
                        for (std::size_t v264 = 0; v264 < 3; ++v264)
                        {
                            [[maybe_unused]] size_t loop_v265;
                            loop_v265 = v264;
                            for (std::size_t v266 = 0; v266 < 3; ++v266)
                            {
                                const bool v267 = (v266 < loop_v265);
                                bool v268;
                                if (v267)
                                {
                                    v268 = true;
                                }
                                else
                                {
                                    v268 = false;
                                }

                                bool v271;
                                if (v268)
                                {
                                    const bool v269 = (std::get<0>(v255[v266]) == std::get<0>(v255[v264]));
                                    bool v270;
                                    if (v269)
                                    {
                                        v270 = true;
                                    }
                                    else
                                    {
                                        v270 = false;
                                    }

                                    v271 = v270;
                                }
                                else
                                {
                                    v271 = false;
                                }

                                bool v274;
                                if (v271)
                                {
                                    const bool v272 = (std::get<1>(v255[v266]) == std::get<1>(v255[v264]));
                                    bool v273;
                                    if (v272)
                                    {
                                        v273 = true;
                                    }
                                    else
                                    {
                                        v273 = false;
                                    }

                                    v274 = v273;
                                }
                                else
                                {
                                    v274 = false;
                                }

                                const bool v275 = (v274 == true);
                                size_t v276;
                                if (v275)
                                {
                                    v276 = v266;
                                }
                                else
                                {
                                    v276 = loop_v265;
                                }

                                loop_v265 = v276;
                            }

                            v263[v264] = loop_v265;
                        }

                        std::array<std::tuple<size_t, std::int64_t>, 3> v277;
                        for (std::size_t v278 = 0; v278 < 3; ++v278)
                        {
                            const bool v279 = (v263[v278] == v278);
                            bool v280;
                            if (v279)
                            {
                                v280 = true;
                            }
                            else
                            {
                                v280 = false;
                            }

                            const bool v281 = (v280 == true);
                            size_t v302;
                            std::int64_t v303;
                            if (v281)
                            {
                                size_t v300;
                                std::int64_t v301;
                                if (input.m_config.m_arp.m_clock[v278].m_present)
                                {
                                    const std::int64_t v282 = static_cast<std::int64_t>(1);
                                    const std::int64_t v283 = (static_cast<std::int64_t>(v95) - static_cast<std::int64_t>(v282));
                                    const std::int64_t v284 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v278].m_value]);
                                    const std::int64_t v285 = CodegenInteger::FloorDiv(v283, v284);
                                    bool v286;
                                    size_t v287;
                                    if (input.m_config.m_arp.m_reset[v278].m_present)
                                    {
                                        v286 = true;
                                        v287 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v278].m_value];
                                    }
                                    else
                                    {
                                        v286 = false;
                                        v287 = size_t{};
                                    }

                                    size_t v294;
                                    if (v286)
                                    {
                                        const size_t v288 = (static_cast<size_t>(v287) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v278].m_value]));
                                        const bool v289 = (v288 == 0);
                                        bool v290;
                                        if (v289)
                                        {
                                            v290 = true;
                                        }
                                        else
                                        {
                                            v290 = false;
                                        }

                                        const bool v291 = (v290 == true);
                                        size_t v293;
                                        if (v291)
                                        {
                                            const size_t v292 = (static_cast<size_t>(v287) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v278].m_value]));
                                            v293 = v292;
                                        }
                                        else
                                        {
                                            v293 = 0;
                                        }

                                        v294 = v293;
                                    }
                                    else
                                    {
                                        v294 = 0;
                                    }

                                    const bool v295 = (0 < v294);
                                    size_t v298;
                                    std::int64_t v299;
                                    if (v295)
                                    {
                                        const std::int64_t v296 = static_cast<std::int64_t>(v294);
                                        const std::int64_t v297 = CodegenInteger::FloorMod(v285, v296);
                                        v298 = v294;
                                        v299 = v297;
                                    }
                                    else
                                    {
                                        v298 = v294;
                                        v299 = v285;
                                    }

                                    v300 = v298;
                                    v301 = v299;
                                }
                                else
                                {
                                    v300 = 0;
                                    v301 = static_cast<std::int64_t>(0LL);
                                }

                                v302 = v300;
                                v303 = v301;
                            }
                            else
                            {
                                v302 = 0;
                                v303 = static_cast<std::int64_t>(0LL);
                            }

                            std::get<0>(v277[v278]) = v302;
                            std::get<1>(v277[v278]) = v303;
                        }

                        std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v304;
                        for (std::size_t v305 = 0; v305 < 9; ++v305)
                        {
                            const size_t v306 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                            const bool v307 = !input.m_config.m_arp.m_clock[v306].m_present;
                            const bool v308 = (v307 == true);
                            double v572;
                            if (v308)
                            {
                                const bool v309 = (input.m_config.m_arp.m_settings[v305].m_cycle == true);
                                double v391;
                                if (v309)
                                {
                                    [[maybe_unused]] unsigned char loop_v310;
                                    loop_v310 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v311 = 0; v311 < 8; ++v311)
                                    {
                                        const bool v312 = (((((input.m_config.m_arp.m_settings[v305].m_rhythm.m_gate) >> v311) & 1u) != 0) == true);
                                        unsigned char v316;
                                        if (v312)
                                        {
                                            const size_t v313 = static_cast<size_t>(loop_v310);
                                            const size_t v314 = (static_cast<size_t>(v313) + static_cast<size_t>(1));
                                            const unsigned char v315 = static_cast<unsigned char>((static_cast<unsigned long long>(v314)) & 127ULL);
                                            v316 = v315;
                                        }
                                        else
                                        {
                                            v316 = loop_v310;
                                        }

                                        loop_v310 = v316;
                                    }

                                    const size_t v317 = static_cast<size_t>(loop_v310);
                                    const bool v318 = (input.m_config.m_arp.m_settings[v305].m_retro == true);
                                    std::int64_t v321;
                                    if (v318)
                                    {
                                        const std::int64_t v319 = static_cast<std::int64_t>(v317);
                                        const std::int64_t v320 = (static_cast<std::int64_t>(v319) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v321 = v320;
                                    }
                                    else
                                    {
                                        v321 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v322 = static_cast<double>(v321);
                                    const double v323 = (v322 * input.m_config.m_arp.m_settings[v305].m_interval);
                                    const double v324 = (input.m_config.m_arp.m_settings[v305].m_offset + v323);
                                    const double v325 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v326 = (v325 * input.m_config.m_arp.m_settings[v305].m_pageInterval);
                                    const double v327 = (v324 + v326);
                                    [[maybe_unused]] unsigned char loop_v328;
                                    loop_v328 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v329 = 0; v329 < 8; ++v329)
                                    {
                                        const bool v330 = (((((input.m_config.m_arp.m_settings[v305].m_rhythm.m_gate) >> v329) & 1u) != 0) == true);
                                        unsigned char v334;
                                        if (v330)
                                        {
                                            const size_t v331 = static_cast<size_t>(loop_v328);
                                            const size_t v332 = (static_cast<size_t>(v331) + static_cast<size_t>(1));
                                            const unsigned char v333 = static_cast<unsigned char>((static_cast<unsigned long long>(v332)) & 127ULL);
                                            v334 = v333;
                                        }
                                        else
                                        {
                                            v334 = loop_v328;
                                        }

                                        loop_v328 = v334;
                                    }

                                    const size_t v335 = static_cast<size_t>(loop_v328);
                                    const bool v336 = (input.m_config.m_arp.m_settings[v305].m_retro == true);
                                    std::int64_t v339;
                                    if (v336)
                                    {
                                        const std::int64_t v337 = static_cast<std::int64_t>(v335);
                                        const std::int64_t v338 = (static_cast<std::int64_t>(v337) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v339 = v338;
                                    }
                                    else
                                    {
                                        v339 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v340 = static_cast<double>(v339);
                                    const double v341 = (v340 * input.m_config.m_arp.m_settings[v305].m_interval);
                                    const double v342 = (input.m_config.m_arp.m_settings[v305].m_offset + v341);
                                    const double v343 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v344 = (v343 * input.m_config.m_arp.m_settings[v305].m_pageInterval);
                                    const double v345 = (v342 + v344);
                                    const double v346 = (v345 / 0x10000000000000p-51);
                                    const double v347 = std::floor(v346);
                                    const double v348 = (0x10000000000000p-51 * v347);
                                    const double v349 = (v327 - v348);
                                    const bool v350 = (1.0 < v349);
                                    double v352;
                                    if (v350)
                                    {
                                        const double v351 = (0x10000000000000p-51 - v349);
                                        v352 = v351;
                                    }
                                    else
                                    {
                                        v352 = v349;
                                    }

                                    v391 = v352;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v353;
                                    loop_v353 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v354 = 0; v354 < 8; ++v354)
                                    {
                                        const bool v355 = (((((input.m_config.m_arp.m_settings[v305].m_rhythm.m_gate) >> v354) & 1u) != 0) == true);
                                        unsigned char v359;
                                        if (v355)
                                        {
                                            const size_t v356 = static_cast<size_t>(loop_v353);
                                            const size_t v357 = (static_cast<size_t>(v356) + static_cast<size_t>(1));
                                            const unsigned char v358 = static_cast<unsigned char>((static_cast<unsigned long long>(v357)) & 127ULL);
                                            v359 = v358;
                                        }
                                        else
                                        {
                                            v359 = loop_v353;
                                        }

                                        loop_v353 = v359;
                                    }

                                    const size_t v360 = static_cast<size_t>(loop_v353);
                                    const bool v361 = (input.m_config.m_arp.m_settings[v305].m_retro == true);
                                    std::int64_t v364;
                                    if (v361)
                                    {
                                        const std::int64_t v362 = static_cast<std::int64_t>(v360);
                                        const std::int64_t v363 = (static_cast<std::int64_t>(v362) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v364 = v363;
                                    }
                                    else
                                    {
                                        v364 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v365 = static_cast<double>(v364);
                                    const double v366 = (v365 * input.m_config.m_arp.m_settings[v305].m_interval);
                                    const double v367 = (input.m_config.m_arp.m_settings[v305].m_offset + v366);
                                    const double v368 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v369 = (v368 * input.m_config.m_arp.m_settings[v305].m_pageInterval);
                                    const double v370 = (v367 + v369);
                                    [[maybe_unused]] unsigned char loop_v371;
                                    loop_v371 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v372 = 0; v372 < 8; ++v372)
                                    {
                                        const bool v373 = (((((input.m_config.m_arp.m_settings[v305].m_rhythm.m_gate) >> v372) & 1u) != 0) == true);
                                        unsigned char v377;
                                        if (v373)
                                        {
                                            const size_t v374 = static_cast<size_t>(loop_v371);
                                            const size_t v375 = (static_cast<size_t>(v374) + static_cast<size_t>(1));
                                            const unsigned char v376 = static_cast<unsigned char>((static_cast<unsigned long long>(v375)) & 127ULL);
                                            v377 = v376;
                                        }
                                        else
                                        {
                                            v377 = loop_v371;
                                        }

                                        loop_v371 = v377;
                                    }

                                    const size_t v378 = static_cast<size_t>(loop_v371);
                                    const bool v379 = (input.m_config.m_arp.m_settings[v305].m_retro == true);
                                    std::int64_t v382;
                                    if (v379)
                                    {
                                        const std::int64_t v380 = static_cast<std::int64_t>(v378);
                                        const std::int64_t v381 = (static_cast<std::int64_t>(v380) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v382 = v381;
                                    }
                                    else
                                    {
                                        v382 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v383 = static_cast<double>(v382);
                                    const double v384 = (v383 * input.m_config.m_arp.m_settings[v305].m_interval);
                                    const double v385 = (input.m_config.m_arp.m_settings[v305].m_offset + v384);
                                    const double v386 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v387 = (v386 * input.m_config.m_arp.m_settings[v305].m_pageInterval);
                                    const double v388 = (v385 + v387);
                                    const double v389 = std::floor(v388);
                                    const double v390 = (v370 - v389);
                                    v391 = v390;
                                }

                                const bool v392 = (input.m_config.m_arp.m_settings[v305].m_invert == true);
                                double v394;
                                if (v392)
                                {
                                    const double v393 = (1.0 - v391);
                                    v394 = v393;
                                }
                                else
                                {
                                    v394 = v391;
                                }

                                const double v395 = (input.m_config.m_arp.m_settings[v305].m_max - input.m_config.m_arp.m_settings[v305].m_min);
                                const double v396 = (v394 * v395);
                                const double v397 = (input.m_config.m_arp.m_settings[v305].m_min + v396);
                                v572 = v397;
                            }
                            else
                            {
                                const std::int64_t v398 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v305].m_rhythm.m_size);
                                const size_t v399 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                                const std::int64_t v400 = CodegenInteger::FloorMod(std::get<1>(v277[v263[v399]]), v398);
                                const size_t v401 = static_cast<size_t>(v400);
                                const std::int64_t v402 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v305].m_rhythm.m_size);
                                const size_t v403 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                                const std::int64_t v404 = CodegenInteger::FloorDiv(std::get<1>(v277[v263[v403]]), v402);
                                [[maybe_unused]] unsigned char loop_v405;
                                loop_v405 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v406 = 0; v406 < 8; ++v406)
                                {
                                    const bool v407 = (v406 <= v401);
                                    bool v408;
                                    if (v407)
                                    {
                                        v408 = true;
                                    }
                                    else
                                    {
                                        v408 = false;
                                    }

                                    bool v409;
                                    if (v408)
                                    {
                                        v409 = ((((input.m_config.m_arp.m_settings[v305].m_rhythm.m_gate) >> v406) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v409 = false;
                                    }

                                    const bool v410 = (v409 == true);
                                    unsigned char v414;
                                    if (v410)
                                    {
                                        const size_t v411 = static_cast<size_t>(loop_v405);
                                        const size_t v412 = (static_cast<size_t>(v411) + static_cast<size_t>(1));
                                        const unsigned char v413 = static_cast<unsigned char>((static_cast<unsigned long long>(v412)) & 127ULL);
                                        v414 = v413;
                                    }
                                    else
                                    {
                                        v414 = loop_v405;
                                    }

                                    loop_v405 = v414;
                                }

                                const size_t v415 = static_cast<size_t>(loop_v405);
                                const std::int64_t v416 = static_cast<std::int64_t>(v415);
                                const std::int64_t v417 = (static_cast<std::int64_t>(v416) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const bool v418 = (((((input.m_config.m_arp.m_settings[v305].m_rhythm.m_gate) >> v401) & 1u) != 0) == true);
                                std::int64_t v481;
                                std::int64_t v482;
                                if (v418)
                                {
                                    v481 = v404;
                                    v482 = v417;
                                }
                                else
                                {
                                    const size_t v419 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_config.m_arp.m_settings[v305].m_rhythm.m_size));
                                    const size_t v420 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                                    const bool v421 = (std::get<0>(v277[v263[v420]]) == 0);
                                    bool v422;
                                    if (v421)
                                    {
                                        v422 = true;
                                    }
                                    else
                                    {
                                        v422 = false;
                                    }

                                    const bool v423 = (v422 == true);
                                    size_t v428;
                                    if (v423)
                                    {
                                        v428 = input.m_config.m_arp.m_settings[v305].m_rhythm.m_size;
                                    }
                                    else
                                    {
                                        const size_t v424 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                                        const bool v425 = (v419 <= std::get<0>(v277[v263[v424]]));
                                        size_t v427;
                                        if (v425)
                                        {
                                            v427 = v419;
                                        }
                                        else
                                        {
                                            const size_t v426 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                                            v427 = std::get<0>(v277[v263[v426]]);
                                        }

                                        v428 = v427;
                                    }

                                    struct loop_v429_Type
                                    {
                                        size_t m_rhythmSlot;
                                        std::int64_t m_motivePosition;
                                        std::int64_t m_noteIndex;
                                    };

                                    [[maybe_unused]] loop_v429_Type loop_v429;
                                    loop_v429.m_rhythmSlot = v401;
                                    loop_v429.m_motivePosition = static_cast<std::int64_t>(0LL);
                                    loop_v429.m_noteIndex = static_cast<std::int64_t>(0LL);
                                    for (std::size_t v430 = 0; v430 < 15; ++v430)
                                    {
                                        const size_t v431 = (static_cast<size_t>(15) - static_cast<size_t>(v430));
                                        const bool v432 = (v431 < v428);
                                        size_t v477;
                                        std::int64_t v478;
                                        std::int64_t v479;
                                        if (v432)
                                        {
                                            const std::int64_t v433 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v305].m_rhythm.m_size);
                                            const std::int64_t v434 = static_cast<std::int64_t>(v431);
                                            const size_t v435 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                                            const std::int64_t v436 = (static_cast<std::int64_t>(std::get<1>(v277[v263[v435]])) - static_cast<std::int64_t>(v434));
                                            const size_t v437 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                                            const bool v438 = (0 < std::get<0>(v277[v263[v437]]));
                                            std::int64_t v444;
                                            if (v438)
                                            {
                                                const bool v439 = (v436 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v443;
                                                if (v439)
                                                {
                                                    const size_t v440 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                                                    const std::int64_t v441 = static_cast<std::int64_t>(std::get<0>(v277[v263[v440]]));
                                                    const std::int64_t v442 = (static_cast<std::int64_t>(v436) + static_cast<std::int64_t>(v441));
                                                    v443 = v442;
                                                }
                                                else
                                                {
                                                    v443 = v436;
                                                }

                                                v444 = v443;
                                            }
                                            else
                                            {
                                                v444 = v436;
                                            }

                                            const std::int64_t v445 = CodegenInteger::FloorMod(v444, v433);
                                            const size_t v446 = static_cast<size_t>(v445);
                                            const std::int64_t v447 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v305].m_rhythm.m_size);
                                            const std::int64_t v448 = static_cast<std::int64_t>(v431);
                                            const size_t v449 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                                            const std::int64_t v450 = (static_cast<std::int64_t>(std::get<1>(v277[v263[v449]])) - static_cast<std::int64_t>(v448));
                                            const size_t v451 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                                            const bool v452 = (0 < std::get<0>(v277[v263[v451]]));
                                            std::int64_t v458;
                                            if (v452)
                                            {
                                                const bool v453 = (v450 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v457;
                                                if (v453)
                                                {
                                                    const size_t v454 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                                                    const std::int64_t v455 = static_cast<std::int64_t>(std::get<0>(v277[v263[v454]]));
                                                    const std::int64_t v456 = (static_cast<std::int64_t>(v450) + static_cast<std::int64_t>(v455));
                                                    v457 = v456;
                                                }
                                                else
                                                {
                                                    v457 = v450;
                                                }

                                                v458 = v457;
                                            }
                                            else
                                            {
                                                v458 = v450;
                                            }

                                            const std::int64_t v459 = CodegenInteger::FloorDiv(v458, v447);
                                            [[maybe_unused]] unsigned char loop_v460;
                                            loop_v460 = static_cast<unsigned char>(0ULL);
                                            for (std::size_t v461 = 0; v461 < 8; ++v461)
                                            {
                                                const bool v462 = (v461 <= v446);
                                                bool v463;
                                                if (v462)
                                                {
                                                    v463 = true;
                                                }
                                                else
                                                {
                                                    v463 = false;
                                                }

                                                bool v464;
                                                if (v463)
                                                {
                                                    v464 = ((((input.m_config.m_arp.m_settings[v305].m_rhythm.m_gate) >> v461) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v464 = false;
                                                }

                                                const bool v465 = (v464 == true);
                                                unsigned char v469;
                                                if (v465)
                                                {
                                                    const size_t v466 = static_cast<size_t>(loop_v460);
                                                    const size_t v467 = (static_cast<size_t>(v466) + static_cast<size_t>(1));
                                                    const unsigned char v468 = static_cast<unsigned char>((static_cast<unsigned long long>(v467)) & 127ULL);
                                                    v469 = v468;
                                                }
                                                else
                                                {
                                                    v469 = loop_v460;
                                                }

                                                loop_v460 = v469;
                                            }

                                            const size_t v470 = static_cast<size_t>(loop_v460);
                                            const std::int64_t v471 = static_cast<std::int64_t>(v470);
                                            const std::int64_t v472 = (static_cast<std::int64_t>(v471) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const bool v473 = (((((input.m_config.m_arp.m_settings[v305].m_rhythm.m_gate) >> v446) & 1u) != 0) == true);
                                            size_t v474;
                                            std::int64_t v475;
                                            std::int64_t v476;
                                            if (v473)
                                            {
                                                v474 = v446;
                                                v475 = v459;
                                                v476 = v472;
                                            }
                                            else
                                            {
                                                v474 = loop_v429.m_rhythmSlot;
                                                v475 = loop_v429.m_motivePosition;
                                                v476 = loop_v429.m_noteIndex;
                                            }

                                            v477 = v474;
                                            v478 = v475;
                                            v479 = v476;
                                        }
                                        else
                                        {
                                            v477 = loop_v429.m_rhythmSlot;
                                            v478 = loop_v429.m_motivePosition;
                                            v479 = loop_v429.m_noteIndex;
                                        }

                                        loop_v429.m_rhythmSlot = v477;
                                        loop_v429.m_motivePosition = v478;
                                        loop_v429.m_noteIndex = v479;
                                    }

                                    v481 = loop_v429.m_motivePosition;
                                    v482 = loop_v429.m_noteIndex;
                                }

                                const bool v483 = (input.m_config.m_arp.m_settings[v305].m_cycle == true);
                                double v565;
                                if (v483)
                                {
                                    [[maybe_unused]] unsigned char loop_v484;
                                    loop_v484 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v485 = 0; v485 < 8; ++v485)
                                    {
                                        const bool v486 = (((((input.m_config.m_arp.m_settings[v305].m_rhythm.m_gate) >> v485) & 1u) != 0) == true);
                                        unsigned char v490;
                                        if (v486)
                                        {
                                            const size_t v487 = static_cast<size_t>(loop_v484);
                                            const size_t v488 = (static_cast<size_t>(v487) + static_cast<size_t>(1));
                                            const unsigned char v489 = static_cast<unsigned char>((static_cast<unsigned long long>(v488)) & 127ULL);
                                            v490 = v489;
                                        }
                                        else
                                        {
                                            v490 = loop_v484;
                                        }

                                        loop_v484 = v490;
                                    }

                                    const size_t v491 = static_cast<size_t>(loop_v484);
                                    const bool v492 = (input.m_config.m_arp.m_settings[v305].m_retro == true);
                                    std::int64_t v495;
                                    if (v492)
                                    {
                                        const std::int64_t v493 = static_cast<std::int64_t>(v491);
                                        const std::int64_t v494 = (static_cast<std::int64_t>(v493) - static_cast<std::int64_t>(v482));
                                        v495 = v494;
                                    }
                                    else
                                    {
                                        v495 = v482;
                                    }

                                    const double v496 = static_cast<double>(v495);
                                    const double v497 = (v496 * input.m_config.m_arp.m_settings[v305].m_interval);
                                    const double v498 = (input.m_config.m_arp.m_settings[v305].m_offset + v497);
                                    const double v499 = static_cast<double>(v481);
                                    const double v500 = (v499 * input.m_config.m_arp.m_settings[v305].m_pageInterval);
                                    const double v501 = (v498 + v500);
                                    [[maybe_unused]] unsigned char loop_v502;
                                    loop_v502 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v503 = 0; v503 < 8; ++v503)
                                    {
                                        const bool v504 = (((((input.m_config.m_arp.m_settings[v305].m_rhythm.m_gate) >> v503) & 1u) != 0) == true);
                                        unsigned char v508;
                                        if (v504)
                                        {
                                            const size_t v505 = static_cast<size_t>(loop_v502);
                                            const size_t v506 = (static_cast<size_t>(v505) + static_cast<size_t>(1));
                                            const unsigned char v507 = static_cast<unsigned char>((static_cast<unsigned long long>(v506)) & 127ULL);
                                            v508 = v507;
                                        }
                                        else
                                        {
                                            v508 = loop_v502;
                                        }

                                        loop_v502 = v508;
                                    }

                                    const size_t v509 = static_cast<size_t>(loop_v502);
                                    const bool v510 = (input.m_config.m_arp.m_settings[v305].m_retro == true);
                                    std::int64_t v513;
                                    if (v510)
                                    {
                                        const std::int64_t v511 = static_cast<std::int64_t>(v509);
                                        const std::int64_t v512 = (static_cast<std::int64_t>(v511) - static_cast<std::int64_t>(v482));
                                        v513 = v512;
                                    }
                                    else
                                    {
                                        v513 = v482;
                                    }

                                    const double v514 = static_cast<double>(v513);
                                    const double v515 = (v514 * input.m_config.m_arp.m_settings[v305].m_interval);
                                    const double v516 = (input.m_config.m_arp.m_settings[v305].m_offset + v515);
                                    const double v517 = static_cast<double>(v481);
                                    const double v518 = (v517 * input.m_config.m_arp.m_settings[v305].m_pageInterval);
                                    const double v519 = (v516 + v518);
                                    const double v520 = (v519 / 0x10000000000000p-51);
                                    const double v521 = std::floor(v520);
                                    const double v522 = (0x10000000000000p-51 * v521);
                                    const double v523 = (v501 - v522);
                                    const bool v524 = (1.0 < v523);
                                    double v526;
                                    if (v524)
                                    {
                                        const double v525 = (0x10000000000000p-51 - v523);
                                        v526 = v525;
                                    }
                                    else
                                    {
                                        v526 = v523;
                                    }

                                    v565 = v526;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v527;
                                    loop_v527 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v528 = 0; v528 < 8; ++v528)
                                    {
                                        const bool v529 = (((((input.m_config.m_arp.m_settings[v305].m_rhythm.m_gate) >> v528) & 1u) != 0) == true);
                                        unsigned char v533;
                                        if (v529)
                                        {
                                            const size_t v530 = static_cast<size_t>(loop_v527);
                                            const size_t v531 = (static_cast<size_t>(v530) + static_cast<size_t>(1));
                                            const unsigned char v532 = static_cast<unsigned char>((static_cast<unsigned long long>(v531)) & 127ULL);
                                            v533 = v532;
                                        }
                                        else
                                        {
                                            v533 = loop_v527;
                                        }

                                        loop_v527 = v533;
                                    }

                                    const size_t v534 = static_cast<size_t>(loop_v527);
                                    const bool v535 = (input.m_config.m_arp.m_settings[v305].m_retro == true);
                                    std::int64_t v538;
                                    if (v535)
                                    {
                                        const std::int64_t v536 = static_cast<std::int64_t>(v534);
                                        const std::int64_t v537 = (static_cast<std::int64_t>(v536) - static_cast<std::int64_t>(v482));
                                        v538 = v537;
                                    }
                                    else
                                    {
                                        v538 = v482;
                                    }

                                    const double v539 = static_cast<double>(v538);
                                    const double v540 = (v539 * input.m_config.m_arp.m_settings[v305].m_interval);
                                    const double v541 = (input.m_config.m_arp.m_settings[v305].m_offset + v540);
                                    const double v542 = static_cast<double>(v481);
                                    const double v543 = (v542 * input.m_config.m_arp.m_settings[v305].m_pageInterval);
                                    const double v544 = (v541 + v543);
                                    [[maybe_unused]] unsigned char loop_v545;
                                    loop_v545 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v546 = 0; v546 < 8; ++v546)
                                    {
                                        const bool v547 = (((((input.m_config.m_arp.m_settings[v305].m_rhythm.m_gate) >> v546) & 1u) != 0) == true);
                                        unsigned char v551;
                                        if (v547)
                                        {
                                            const size_t v548 = static_cast<size_t>(loop_v545);
                                            const size_t v549 = (static_cast<size_t>(v548) + static_cast<size_t>(1));
                                            const unsigned char v550 = static_cast<unsigned char>((static_cast<unsigned long long>(v549)) & 127ULL);
                                            v551 = v550;
                                        }
                                        else
                                        {
                                            v551 = loop_v545;
                                        }

                                        loop_v545 = v551;
                                    }

                                    const size_t v552 = static_cast<size_t>(loop_v545);
                                    const bool v553 = (input.m_config.m_arp.m_settings[v305].m_retro == true);
                                    std::int64_t v556;
                                    if (v553)
                                    {
                                        const std::int64_t v554 = static_cast<std::int64_t>(v552);
                                        const std::int64_t v555 = (static_cast<std::int64_t>(v554) - static_cast<std::int64_t>(v482));
                                        v556 = v555;
                                    }
                                    else
                                    {
                                        v556 = v482;
                                    }

                                    const double v557 = static_cast<double>(v556);
                                    const double v558 = (v557 * input.m_config.m_arp.m_settings[v305].m_interval);
                                    const double v559 = (input.m_config.m_arp.m_settings[v305].m_offset + v558);
                                    const double v560 = static_cast<double>(v481);
                                    const double v561 = (v560 * input.m_config.m_arp.m_settings[v305].m_pageInterval);
                                    const double v562 = (v559 + v561);
                                    const double v563 = std::floor(v562);
                                    const double v564 = (v544 - v563);
                                    v565 = v564;
                                }

                                const bool v566 = (input.m_config.m_arp.m_settings[v305].m_invert == true);
                                double v568;
                                if (v566)
                                {
                                    const double v567 = (1.0 - v565);
                                    v568 = v567;
                                }
                                else
                                {
                                    v568 = v565;
                                }

                                const double v569 = (input.m_config.m_arp.m_settings[v305].m_max - input.m_config.m_arp.m_settings[v305].m_min);
                                const double v570 = (v568 * v569);
                                const double v571 = (input.m_config.m_arp.m_settings[v305].m_min + v570);
                                v572 = v571;
                            }

                            const std::int64_t v573 = static_cast<std::int64_t>(1);
                            const std::int64_t v574 = (static_cast<std::int64_t>(v95) - static_cast<std::int64_t>(v573));
                            const size_t v575 = (static_cast<size_t>(v305) / static_cast<size_t>(3));
                            [[maybe_unused]] const auto v576 = SelectNonagonPitch::EvaluateFields(input.m_config.m_harmonic, v305, loop_v228, v572);
                            std::get<0>(std::get<0>(v304[v305])) = v574;
                            std::get<1>(std::get<0>(v304[v305])) = loop_v228;
                            std::get<0>(std::get<2>(std::get<0>(v304[v305]))) = std::get<0>(v277[v263[v575]]);
                            std::get<1>(std::get<2>(std::get<0>(v304[v305]))) = std::get<1>(v277[v263[v575]]);
                            std::get<1>(v304[v305]) = v572;
                            std::get<0>(std::get<0>(std::get<2>(v304[v305])))[0] = v576.m_selectedSection.m_high[0];
                            std::get<0>(std::get<0>(std::get<2>(v304[v305])))[1] = v576.m_selectedSection.m_high[1];
                            std::get<0>(std::get<0>(std::get<2>(v304[v305])))[2] = v576.m_selectedSection.m_high[2];
                            std::get<1>(std::get<0>(std::get<2>(v304[v305])))[0] = v576.m_selectedSection.m_total[0];
                            std::get<1>(std::get<0>(std::get<2>(v304[v305])))[1] = v576.m_selectedSection.m_total[1];
                            std::get<1>(std::get<0>(std::get<2>(v304[v305])))[2] = v576.m_selectedSection.m_total[2];
                            std::get<0>(std::get<0>(std::get<1>(std::get<2>(v304[v305])))) = v576.m_value.m_fraction.m_numerator;
                            std::get<1>(std::get<0>(std::get<1>(std::get<2>(v304[v305])))) = v576.m_value.m_fraction.m_denominator;
                            std::get<1>(std::get<1>(std::get<2>(v304[v305]))) = v576.m_value.m_octave;
                            std::get<2>(std::get<1>(std::get<2>(v304[v305]))) = v576.m_value.m_fractionOctaves;
                        }

                        [[maybe_unused]] unsigned char loop_v577;
                        loop_v577 = static_cast<unsigned char>(0ULL);
                        for (std::size_t v578 = 0; v578 < 6; ++v578)
                        {
                            const std::int64_t v579 = static_cast<std::int64_t>(input.m_config.m_time.m_period[v578]);
                            const std::int64_t v580 = CodegenInteger::FloorDiv(v95, v579);
                            bool v581;
                            size_t v582;
                            if (input.m_config.m_time.m_rhythm[v578].m_reset.m_present)
                            {
                                v581 = true;
                                v582 = input.m_config.m_time.m_period[input.m_config.m_time.m_rhythm[v578].m_reset.m_value];
                            }
                            else
                            {
                                v581 = false;
                                v582 = size_t{};
                            }

                            size_t v589;
                            if (v581)
                            {
                                const size_t v583 = (static_cast<size_t>(v582) % static_cast<size_t>(input.m_config.m_time.m_period[v578]));
                                const bool v584 = (v583 == 0);
                                bool v585;
                                if (v584)
                                {
                                    v585 = true;
                                }
                                else
                                {
                                    v585 = false;
                                }

                                const bool v586 = (v585 == true);
                                size_t v588;
                                if (v586)
                                {
                                    const size_t v587 = (static_cast<size_t>(v582) / static_cast<size_t>(input.m_config.m_time.m_period[v578]));
                                    v588 = v587;
                                }
                                else
                                {
                                    v588 = 0;
                                }

                                v589 = v588;
                            }
                            else
                            {
                                v589 = 0;
                            }

                            const bool v590 = (0 < v589);
                            std::int64_t v594;
                            if (v590)
                            {
                                const std::int64_t v591 = static_cast<std::int64_t>(v589);
                                const std::int64_t v592 = CodegenInteger::FloorMod(v580, v591);
                                v594 = v592;
                            }
                            else
                            {
                                v594 = v580;
                            }

                            const std::int64_t v595 = static_cast<std::int64_t>(input.m_config.m_time.m_rhythm[v578].m_gates.m_size);
                            const std::int64_t v596 = CodegenInteger::FloorMod(v594, v595);
                            const size_t v597 = static_cast<size_t>(v596);
                            const bool v598 = (((((input.m_config.m_time.m_rhythm[v578].m_gates.m_gate) >> v597) & 1u) != 0) == true);
                            unsigned char v601;
                            if (v598)
                            {
                                const unsigned char v599 = static_cast<unsigned char>((v578 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v578 : 0ULL) & 63ULL);
                                const unsigned char v600 = (loop_v577 | v599);
                                v601 = v600;
                            }
                            else
                            {
                                v601 = loop_v577;
                            }

                            loop_v577 = v601;
                        }

                        std::array<std::tuple<size_t, size_t>, 3> v602;
                        for (std::size_t v603 = 0; v603 < 3; ++v603)
                        {
                            bool v604;
                            size_t v605;
                            if (input.m_config.m_arp.m_clock[v603].m_present)
                            {
                                v604 = true;
                                v605 = input.m_config.m_arp.m_clock[v603].m_value;
                            }
                            else
                            {
                                v604 = false;
                                v605 = size_t{};
                            }

                            size_t v606;
                            if (v604)
                            {
                                v606 = v605;
                            }
                            else
                            {
                                v606 = 6;
                            }

                            bool v607;
                            size_t v608;
                            if (input.m_config.m_arp.m_reset[v603].m_present)
                            {
                                v607 = true;
                                v608 = input.m_config.m_arp.m_reset[v603].m_value;
                            }
                            else
                            {
                                v607 = false;
                                v608 = size_t{};
                            }

                            size_t v609;
                            if (v607)
                            {
                                v609 = v608;
                            }
                            else
                            {
                                v609 = 6;
                            }

                            std::get<0>(v602[v603]) = v606;
                            std::get<1>(v602[v603]) = v609;
                        }

                        std::array<size_t, 3> v610;
                        for (std::size_t v611 = 0; v611 < 3; ++v611)
                        {
                            [[maybe_unused]] size_t loop_v612;
                            loop_v612 = v611;
                            for (std::size_t v613 = 0; v613 < 3; ++v613)
                            {
                                const bool v614 = (v613 < loop_v612);
                                bool v615;
                                if (v614)
                                {
                                    v615 = true;
                                }
                                else
                                {
                                    v615 = false;
                                }

                                bool v618;
                                if (v615)
                                {
                                    const bool v616 = (std::get<0>(v602[v613]) == std::get<0>(v602[v611]));
                                    bool v617;
                                    if (v616)
                                    {
                                        v617 = true;
                                    }
                                    else
                                    {
                                        v617 = false;
                                    }

                                    v618 = v617;
                                }
                                else
                                {
                                    v618 = false;
                                }

                                bool v621;
                                if (v618)
                                {
                                    const bool v619 = (std::get<1>(v602[v613]) == std::get<1>(v602[v611]));
                                    bool v620;
                                    if (v619)
                                    {
                                        v620 = true;
                                    }
                                    else
                                    {
                                        v620 = false;
                                    }

                                    v621 = v620;
                                }
                                else
                                {
                                    v621 = false;
                                }

                                const bool v622 = (v621 == true);
                                size_t v623;
                                if (v622)
                                {
                                    v623 = v613;
                                }
                                else
                                {
                                    v623 = loop_v612;
                                }

                                loop_v612 = v623;
                            }

                            v610[v611] = loop_v612;
                        }

                        std::array<std::tuple<size_t, std::int64_t>, 3> v624;
                        for (std::size_t v625 = 0; v625 < 3; ++v625)
                        {
                            const bool v626 = (v610[v625] == v625);
                            bool v627;
                            if (v626)
                            {
                                v627 = true;
                            }
                            else
                            {
                                v627 = false;
                            }

                            const bool v628 = (v627 == true);
                            size_t v647;
                            std::int64_t v648;
                            if (v628)
                            {
                                size_t v645;
                                std::int64_t v646;
                                if (input.m_config.m_arp.m_clock[v625].m_present)
                                {
                                    const std::int64_t v629 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v625].m_value]);
                                    const std::int64_t v630 = CodegenInteger::FloorDiv(v95, v629);
                                    bool v631;
                                    size_t v632;
                                    if (input.m_config.m_arp.m_reset[v625].m_present)
                                    {
                                        v631 = true;
                                        v632 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v625].m_value];
                                    }
                                    else
                                    {
                                        v631 = false;
                                        v632 = size_t{};
                                    }

                                    size_t v639;
                                    if (v631)
                                    {
                                        const size_t v633 = (static_cast<size_t>(v632) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v625].m_value]));
                                        const bool v634 = (v633 == 0);
                                        bool v635;
                                        if (v634)
                                        {
                                            v635 = true;
                                        }
                                        else
                                        {
                                            v635 = false;
                                        }

                                        const bool v636 = (v635 == true);
                                        size_t v638;
                                        if (v636)
                                        {
                                            const size_t v637 = (static_cast<size_t>(v632) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v625].m_value]));
                                            v638 = v637;
                                        }
                                        else
                                        {
                                            v638 = 0;
                                        }

                                        v639 = v638;
                                    }
                                    else
                                    {
                                        v639 = 0;
                                    }

                                    const bool v640 = (0 < v639);
                                    size_t v643;
                                    std::int64_t v644;
                                    if (v640)
                                    {
                                        const std::int64_t v641 = static_cast<std::int64_t>(v639);
                                        const std::int64_t v642 = CodegenInteger::FloorMod(v630, v641);
                                        v643 = v639;
                                        v644 = v642;
                                    }
                                    else
                                    {
                                        v643 = v639;
                                        v644 = v630;
                                    }

                                    v645 = v643;
                                    v646 = v644;
                                }
                                else
                                {
                                    v645 = 0;
                                    v646 = static_cast<std::int64_t>(0LL);
                                }

                                v647 = v645;
                                v648 = v646;
                            }
                            else
                            {
                                v647 = 0;
                                v648 = static_cast<std::int64_t>(0LL);
                            }

                            std::get<0>(v624[v625]) = v647;
                            std::get<1>(v624[v625]) = v648;
                        }

                        std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v649;
                        for (std::size_t v650 = 0; v650 < 9; ++v650)
                        {
                            const size_t v651 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                            const bool v652 = !input.m_config.m_arp.m_clock[v651].m_present;
                            const bool v653 = (v652 == true);
                            double v917;
                            if (v653)
                            {
                                const bool v654 = (input.m_config.m_arp.m_settings[v650].m_cycle == true);
                                double v736;
                                if (v654)
                                {
                                    [[maybe_unused]] unsigned char loop_v655;
                                    loop_v655 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v656 = 0; v656 < 8; ++v656)
                                    {
                                        const bool v657 = (((((input.m_config.m_arp.m_settings[v650].m_rhythm.m_gate) >> v656) & 1u) != 0) == true);
                                        unsigned char v661;
                                        if (v657)
                                        {
                                            const size_t v658 = static_cast<size_t>(loop_v655);
                                            const size_t v659 = (static_cast<size_t>(v658) + static_cast<size_t>(1));
                                            const unsigned char v660 = static_cast<unsigned char>((static_cast<unsigned long long>(v659)) & 127ULL);
                                            v661 = v660;
                                        }
                                        else
                                        {
                                            v661 = loop_v655;
                                        }

                                        loop_v655 = v661;
                                    }

                                    const size_t v662 = static_cast<size_t>(loop_v655);
                                    const bool v663 = (input.m_config.m_arp.m_settings[v650].m_retro == true);
                                    std::int64_t v666;
                                    if (v663)
                                    {
                                        const std::int64_t v664 = static_cast<std::int64_t>(v662);
                                        const std::int64_t v665 = (static_cast<std::int64_t>(v664) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v666 = v665;
                                    }
                                    else
                                    {
                                        v666 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v667 = static_cast<double>(v666);
                                    const double v668 = (v667 * input.m_config.m_arp.m_settings[v650].m_interval);
                                    const double v669 = (input.m_config.m_arp.m_settings[v650].m_offset + v668);
                                    const double v670 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v671 = (v670 * input.m_config.m_arp.m_settings[v650].m_pageInterval);
                                    const double v672 = (v669 + v671);
                                    [[maybe_unused]] unsigned char loop_v673;
                                    loop_v673 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v674 = 0; v674 < 8; ++v674)
                                    {
                                        const bool v675 = (((((input.m_config.m_arp.m_settings[v650].m_rhythm.m_gate) >> v674) & 1u) != 0) == true);
                                        unsigned char v679;
                                        if (v675)
                                        {
                                            const size_t v676 = static_cast<size_t>(loop_v673);
                                            const size_t v677 = (static_cast<size_t>(v676) + static_cast<size_t>(1));
                                            const unsigned char v678 = static_cast<unsigned char>((static_cast<unsigned long long>(v677)) & 127ULL);
                                            v679 = v678;
                                        }
                                        else
                                        {
                                            v679 = loop_v673;
                                        }

                                        loop_v673 = v679;
                                    }

                                    const size_t v680 = static_cast<size_t>(loop_v673);
                                    const bool v681 = (input.m_config.m_arp.m_settings[v650].m_retro == true);
                                    std::int64_t v684;
                                    if (v681)
                                    {
                                        const std::int64_t v682 = static_cast<std::int64_t>(v680);
                                        const std::int64_t v683 = (static_cast<std::int64_t>(v682) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v684 = v683;
                                    }
                                    else
                                    {
                                        v684 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v685 = static_cast<double>(v684);
                                    const double v686 = (v685 * input.m_config.m_arp.m_settings[v650].m_interval);
                                    const double v687 = (input.m_config.m_arp.m_settings[v650].m_offset + v686);
                                    const double v688 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v689 = (v688 * input.m_config.m_arp.m_settings[v650].m_pageInterval);
                                    const double v690 = (v687 + v689);
                                    const double v691 = (v690 / 0x10000000000000p-51);
                                    const double v692 = std::floor(v691);
                                    const double v693 = (0x10000000000000p-51 * v692);
                                    const double v694 = (v672 - v693);
                                    const bool v695 = (1.0 < v694);
                                    double v697;
                                    if (v695)
                                    {
                                        const double v696 = (0x10000000000000p-51 - v694);
                                        v697 = v696;
                                    }
                                    else
                                    {
                                        v697 = v694;
                                    }

                                    v736 = v697;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v698;
                                    loop_v698 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v699 = 0; v699 < 8; ++v699)
                                    {
                                        const bool v700 = (((((input.m_config.m_arp.m_settings[v650].m_rhythm.m_gate) >> v699) & 1u) != 0) == true);
                                        unsigned char v704;
                                        if (v700)
                                        {
                                            const size_t v701 = static_cast<size_t>(loop_v698);
                                            const size_t v702 = (static_cast<size_t>(v701) + static_cast<size_t>(1));
                                            const unsigned char v703 = static_cast<unsigned char>((static_cast<unsigned long long>(v702)) & 127ULL);
                                            v704 = v703;
                                        }
                                        else
                                        {
                                            v704 = loop_v698;
                                        }

                                        loop_v698 = v704;
                                    }

                                    const size_t v705 = static_cast<size_t>(loop_v698);
                                    const bool v706 = (input.m_config.m_arp.m_settings[v650].m_retro == true);
                                    std::int64_t v709;
                                    if (v706)
                                    {
                                        const std::int64_t v707 = static_cast<std::int64_t>(v705);
                                        const std::int64_t v708 = (static_cast<std::int64_t>(v707) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v709 = v708;
                                    }
                                    else
                                    {
                                        v709 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v710 = static_cast<double>(v709);
                                    const double v711 = (v710 * input.m_config.m_arp.m_settings[v650].m_interval);
                                    const double v712 = (input.m_config.m_arp.m_settings[v650].m_offset + v711);
                                    const double v713 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v714 = (v713 * input.m_config.m_arp.m_settings[v650].m_pageInterval);
                                    const double v715 = (v712 + v714);
                                    [[maybe_unused]] unsigned char loop_v716;
                                    loop_v716 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v717 = 0; v717 < 8; ++v717)
                                    {
                                        const bool v718 = (((((input.m_config.m_arp.m_settings[v650].m_rhythm.m_gate) >> v717) & 1u) != 0) == true);
                                        unsigned char v722;
                                        if (v718)
                                        {
                                            const size_t v719 = static_cast<size_t>(loop_v716);
                                            const size_t v720 = (static_cast<size_t>(v719) + static_cast<size_t>(1));
                                            const unsigned char v721 = static_cast<unsigned char>((static_cast<unsigned long long>(v720)) & 127ULL);
                                            v722 = v721;
                                        }
                                        else
                                        {
                                            v722 = loop_v716;
                                        }

                                        loop_v716 = v722;
                                    }

                                    const size_t v723 = static_cast<size_t>(loop_v716);
                                    const bool v724 = (input.m_config.m_arp.m_settings[v650].m_retro == true);
                                    std::int64_t v727;
                                    if (v724)
                                    {
                                        const std::int64_t v725 = static_cast<std::int64_t>(v723);
                                        const std::int64_t v726 = (static_cast<std::int64_t>(v725) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                        v727 = v726;
                                    }
                                    else
                                    {
                                        v727 = static_cast<std::int64_t>(0LL);
                                    }

                                    const double v728 = static_cast<double>(v727);
                                    const double v729 = (v728 * input.m_config.m_arp.m_settings[v650].m_interval);
                                    const double v730 = (input.m_config.m_arp.m_settings[v650].m_offset + v729);
                                    const double v731 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                    const double v732 = (v731 * input.m_config.m_arp.m_settings[v650].m_pageInterval);
                                    const double v733 = (v730 + v732);
                                    const double v734 = std::floor(v733);
                                    const double v735 = (v715 - v734);
                                    v736 = v735;
                                }

                                const bool v737 = (input.m_config.m_arp.m_settings[v650].m_invert == true);
                                double v739;
                                if (v737)
                                {
                                    const double v738 = (1.0 - v736);
                                    v739 = v738;
                                }
                                else
                                {
                                    v739 = v736;
                                }

                                const double v740 = (input.m_config.m_arp.m_settings[v650].m_max - input.m_config.m_arp.m_settings[v650].m_min);
                                const double v741 = (v739 * v740);
                                const double v742 = (input.m_config.m_arp.m_settings[v650].m_min + v741);
                                v917 = v742;
                            }
                            else
                            {
                                const std::int64_t v743 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v650].m_rhythm.m_size);
                                const size_t v744 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                                const std::int64_t v745 = CodegenInteger::FloorMod(std::get<1>(v624[v610[v744]]), v743);
                                const size_t v746 = static_cast<size_t>(v745);
                                const std::int64_t v747 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v650].m_rhythm.m_size);
                                const size_t v748 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                                const std::int64_t v749 = CodegenInteger::FloorDiv(std::get<1>(v624[v610[v748]]), v747);
                                [[maybe_unused]] unsigned char loop_v750;
                                loop_v750 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v751 = 0; v751 < 8; ++v751)
                                {
                                    const bool v752 = (v751 <= v746);
                                    bool v753;
                                    if (v752)
                                    {
                                        v753 = true;
                                    }
                                    else
                                    {
                                        v753 = false;
                                    }

                                    bool v754;
                                    if (v753)
                                    {
                                        v754 = ((((input.m_config.m_arp.m_settings[v650].m_rhythm.m_gate) >> v751) & 1u) != 0);
                                    }
                                    else
                                    {
                                        v754 = false;
                                    }

                                    const bool v755 = (v754 == true);
                                    unsigned char v759;
                                    if (v755)
                                    {
                                        const size_t v756 = static_cast<size_t>(loop_v750);
                                        const size_t v757 = (static_cast<size_t>(v756) + static_cast<size_t>(1));
                                        const unsigned char v758 = static_cast<unsigned char>((static_cast<unsigned long long>(v757)) & 127ULL);
                                        v759 = v758;
                                    }
                                    else
                                    {
                                        v759 = loop_v750;
                                    }

                                    loop_v750 = v759;
                                }

                                const size_t v760 = static_cast<size_t>(loop_v750);
                                const std::int64_t v761 = static_cast<std::int64_t>(v760);
                                const std::int64_t v762 = (static_cast<std::int64_t>(v761) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const bool v763 = (((((input.m_config.m_arp.m_settings[v650].m_rhythm.m_gate) >> v746) & 1u) != 0) == true);
                                std::int64_t v826;
                                std::int64_t v827;
                                if (v763)
                                {
                                    v826 = v749;
                                    v827 = v762;
                                }
                                else
                                {
                                    const size_t v764 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_config.m_arp.m_settings[v650].m_rhythm.m_size));
                                    const size_t v765 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                                    const bool v766 = (std::get<0>(v624[v610[v765]]) == 0);
                                    bool v767;
                                    if (v766)
                                    {
                                        v767 = true;
                                    }
                                    else
                                    {
                                        v767 = false;
                                    }

                                    const bool v768 = (v767 == true);
                                    size_t v773;
                                    if (v768)
                                    {
                                        v773 = input.m_config.m_arp.m_settings[v650].m_rhythm.m_size;
                                    }
                                    else
                                    {
                                        const size_t v769 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                                        const bool v770 = (v764 <= std::get<0>(v624[v610[v769]]));
                                        size_t v772;
                                        if (v770)
                                        {
                                            v772 = v764;
                                        }
                                        else
                                        {
                                            const size_t v771 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                                            v772 = std::get<0>(v624[v610[v771]]);
                                        }

                                        v773 = v772;
                                    }

                                    struct loop_v774_Type
                                    {
                                        size_t m_rhythmSlot;
                                        std::int64_t m_motivePosition;
                                        std::int64_t m_noteIndex;
                                    };

                                    [[maybe_unused]] loop_v774_Type loop_v774;
                                    loop_v774.m_rhythmSlot = v746;
                                    loop_v774.m_motivePosition = static_cast<std::int64_t>(0LL);
                                    loop_v774.m_noteIndex = static_cast<std::int64_t>(0LL);
                                    for (std::size_t v775 = 0; v775 < 15; ++v775)
                                    {
                                        const size_t v776 = (static_cast<size_t>(15) - static_cast<size_t>(v775));
                                        const bool v777 = (v776 < v773);
                                        size_t v822;
                                        std::int64_t v823;
                                        std::int64_t v824;
                                        if (v777)
                                        {
                                            const std::int64_t v778 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v650].m_rhythm.m_size);
                                            const std::int64_t v779 = static_cast<std::int64_t>(v776);
                                            const size_t v780 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                                            const std::int64_t v781 = (static_cast<std::int64_t>(std::get<1>(v624[v610[v780]])) - static_cast<std::int64_t>(v779));
                                            const size_t v782 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                                            const bool v783 = (0 < std::get<0>(v624[v610[v782]]));
                                            std::int64_t v789;
                                            if (v783)
                                            {
                                                const bool v784 = (v781 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v788;
                                                if (v784)
                                                {
                                                    const size_t v785 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                                                    const std::int64_t v786 = static_cast<std::int64_t>(std::get<0>(v624[v610[v785]]));
                                                    const std::int64_t v787 = (static_cast<std::int64_t>(v781) + static_cast<std::int64_t>(v786));
                                                    v788 = v787;
                                                }
                                                else
                                                {
                                                    v788 = v781;
                                                }

                                                v789 = v788;
                                            }
                                            else
                                            {
                                                v789 = v781;
                                            }

                                            const std::int64_t v790 = CodegenInteger::FloorMod(v789, v778);
                                            const size_t v791 = static_cast<size_t>(v790);
                                            const std::int64_t v792 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v650].m_rhythm.m_size);
                                            const std::int64_t v793 = static_cast<std::int64_t>(v776);
                                            const size_t v794 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                                            const std::int64_t v795 = (static_cast<std::int64_t>(std::get<1>(v624[v610[v794]])) - static_cast<std::int64_t>(v793));
                                            const size_t v796 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                                            const bool v797 = (0 < std::get<0>(v624[v610[v796]]));
                                            std::int64_t v803;
                                            if (v797)
                                            {
                                                const bool v798 = (v795 < static_cast<std::int64_t>(0LL));
                                                std::int64_t v802;
                                                if (v798)
                                                {
                                                    const size_t v799 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                                                    const std::int64_t v800 = static_cast<std::int64_t>(std::get<0>(v624[v610[v799]]));
                                                    const std::int64_t v801 = (static_cast<std::int64_t>(v795) + static_cast<std::int64_t>(v800));
                                                    v802 = v801;
                                                }
                                                else
                                                {
                                                    v802 = v795;
                                                }

                                                v803 = v802;
                                            }
                                            else
                                            {
                                                v803 = v795;
                                            }

                                            const std::int64_t v804 = CodegenInteger::FloorDiv(v803, v792);
                                            [[maybe_unused]] unsigned char loop_v805;
                                            loop_v805 = static_cast<unsigned char>(0ULL);
                                            for (std::size_t v806 = 0; v806 < 8; ++v806)
                                            {
                                                const bool v807 = (v806 <= v791);
                                                bool v808;
                                                if (v807)
                                                {
                                                    v808 = true;
                                                }
                                                else
                                                {
                                                    v808 = false;
                                                }

                                                bool v809;
                                                if (v808)
                                                {
                                                    v809 = ((((input.m_config.m_arp.m_settings[v650].m_rhythm.m_gate) >> v806) & 1u) != 0);
                                                }
                                                else
                                                {
                                                    v809 = false;
                                                }

                                                const bool v810 = (v809 == true);
                                                unsigned char v814;
                                                if (v810)
                                                {
                                                    const size_t v811 = static_cast<size_t>(loop_v805);
                                                    const size_t v812 = (static_cast<size_t>(v811) + static_cast<size_t>(1));
                                                    const unsigned char v813 = static_cast<unsigned char>((static_cast<unsigned long long>(v812)) & 127ULL);
                                                    v814 = v813;
                                                }
                                                else
                                                {
                                                    v814 = loop_v805;
                                                }

                                                loop_v805 = v814;
                                            }

                                            const size_t v815 = static_cast<size_t>(loop_v805);
                                            const std::int64_t v816 = static_cast<std::int64_t>(v815);
                                            const std::int64_t v817 = (static_cast<std::int64_t>(v816) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                            const bool v818 = (((((input.m_config.m_arp.m_settings[v650].m_rhythm.m_gate) >> v791) & 1u) != 0) == true);
                                            size_t v819;
                                            std::int64_t v820;
                                            std::int64_t v821;
                                            if (v818)
                                            {
                                                v819 = v791;
                                                v820 = v804;
                                                v821 = v817;
                                            }
                                            else
                                            {
                                                v819 = loop_v774.m_rhythmSlot;
                                                v820 = loop_v774.m_motivePosition;
                                                v821 = loop_v774.m_noteIndex;
                                            }

                                            v822 = v819;
                                            v823 = v820;
                                            v824 = v821;
                                        }
                                        else
                                        {
                                            v822 = loop_v774.m_rhythmSlot;
                                            v823 = loop_v774.m_motivePosition;
                                            v824 = loop_v774.m_noteIndex;
                                        }

                                        loop_v774.m_rhythmSlot = v822;
                                        loop_v774.m_motivePosition = v823;
                                        loop_v774.m_noteIndex = v824;
                                    }

                                    v826 = loop_v774.m_motivePosition;
                                    v827 = loop_v774.m_noteIndex;
                                }

                                const bool v828 = (input.m_config.m_arp.m_settings[v650].m_cycle == true);
                                double v910;
                                if (v828)
                                {
                                    [[maybe_unused]] unsigned char loop_v829;
                                    loop_v829 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v830 = 0; v830 < 8; ++v830)
                                    {
                                        const bool v831 = (((((input.m_config.m_arp.m_settings[v650].m_rhythm.m_gate) >> v830) & 1u) != 0) == true);
                                        unsigned char v835;
                                        if (v831)
                                        {
                                            const size_t v832 = static_cast<size_t>(loop_v829);
                                            const size_t v833 = (static_cast<size_t>(v832) + static_cast<size_t>(1));
                                            const unsigned char v834 = static_cast<unsigned char>((static_cast<unsigned long long>(v833)) & 127ULL);
                                            v835 = v834;
                                        }
                                        else
                                        {
                                            v835 = loop_v829;
                                        }

                                        loop_v829 = v835;
                                    }

                                    const size_t v836 = static_cast<size_t>(loop_v829);
                                    const bool v837 = (input.m_config.m_arp.m_settings[v650].m_retro == true);
                                    std::int64_t v840;
                                    if (v837)
                                    {
                                        const std::int64_t v838 = static_cast<std::int64_t>(v836);
                                        const std::int64_t v839 = (static_cast<std::int64_t>(v838) - static_cast<std::int64_t>(v827));
                                        v840 = v839;
                                    }
                                    else
                                    {
                                        v840 = v827;
                                    }

                                    const double v841 = static_cast<double>(v840);
                                    const double v842 = (v841 * input.m_config.m_arp.m_settings[v650].m_interval);
                                    const double v843 = (input.m_config.m_arp.m_settings[v650].m_offset + v842);
                                    const double v844 = static_cast<double>(v826);
                                    const double v845 = (v844 * input.m_config.m_arp.m_settings[v650].m_pageInterval);
                                    const double v846 = (v843 + v845);
                                    [[maybe_unused]] unsigned char loop_v847;
                                    loop_v847 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v848 = 0; v848 < 8; ++v848)
                                    {
                                        const bool v849 = (((((input.m_config.m_arp.m_settings[v650].m_rhythm.m_gate) >> v848) & 1u) != 0) == true);
                                        unsigned char v853;
                                        if (v849)
                                        {
                                            const size_t v850 = static_cast<size_t>(loop_v847);
                                            const size_t v851 = (static_cast<size_t>(v850) + static_cast<size_t>(1));
                                            const unsigned char v852 = static_cast<unsigned char>((static_cast<unsigned long long>(v851)) & 127ULL);
                                            v853 = v852;
                                        }
                                        else
                                        {
                                            v853 = loop_v847;
                                        }

                                        loop_v847 = v853;
                                    }

                                    const size_t v854 = static_cast<size_t>(loop_v847);
                                    const bool v855 = (input.m_config.m_arp.m_settings[v650].m_retro == true);
                                    std::int64_t v858;
                                    if (v855)
                                    {
                                        const std::int64_t v856 = static_cast<std::int64_t>(v854);
                                        const std::int64_t v857 = (static_cast<std::int64_t>(v856) - static_cast<std::int64_t>(v827));
                                        v858 = v857;
                                    }
                                    else
                                    {
                                        v858 = v827;
                                    }

                                    const double v859 = static_cast<double>(v858);
                                    const double v860 = (v859 * input.m_config.m_arp.m_settings[v650].m_interval);
                                    const double v861 = (input.m_config.m_arp.m_settings[v650].m_offset + v860);
                                    const double v862 = static_cast<double>(v826);
                                    const double v863 = (v862 * input.m_config.m_arp.m_settings[v650].m_pageInterval);
                                    const double v864 = (v861 + v863);
                                    const double v865 = (v864 / 0x10000000000000p-51);
                                    const double v866 = std::floor(v865);
                                    const double v867 = (0x10000000000000p-51 * v866);
                                    const double v868 = (v846 - v867);
                                    const bool v869 = (1.0 < v868);
                                    double v871;
                                    if (v869)
                                    {
                                        const double v870 = (0x10000000000000p-51 - v868);
                                        v871 = v870;
                                    }
                                    else
                                    {
                                        v871 = v868;
                                    }

                                    v910 = v871;
                                }
                                else
                                {
                                    [[maybe_unused]] unsigned char loop_v872;
                                    loop_v872 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v873 = 0; v873 < 8; ++v873)
                                    {
                                        const bool v874 = (((((input.m_config.m_arp.m_settings[v650].m_rhythm.m_gate) >> v873) & 1u) != 0) == true);
                                        unsigned char v878;
                                        if (v874)
                                        {
                                            const size_t v875 = static_cast<size_t>(loop_v872);
                                            const size_t v876 = (static_cast<size_t>(v875) + static_cast<size_t>(1));
                                            const unsigned char v877 = static_cast<unsigned char>((static_cast<unsigned long long>(v876)) & 127ULL);
                                            v878 = v877;
                                        }
                                        else
                                        {
                                            v878 = loop_v872;
                                        }

                                        loop_v872 = v878;
                                    }

                                    const size_t v879 = static_cast<size_t>(loop_v872);
                                    const bool v880 = (input.m_config.m_arp.m_settings[v650].m_retro == true);
                                    std::int64_t v883;
                                    if (v880)
                                    {
                                        const std::int64_t v881 = static_cast<std::int64_t>(v879);
                                        const std::int64_t v882 = (static_cast<std::int64_t>(v881) - static_cast<std::int64_t>(v827));
                                        v883 = v882;
                                    }
                                    else
                                    {
                                        v883 = v827;
                                    }

                                    const double v884 = static_cast<double>(v883);
                                    const double v885 = (v884 * input.m_config.m_arp.m_settings[v650].m_interval);
                                    const double v886 = (input.m_config.m_arp.m_settings[v650].m_offset + v885);
                                    const double v887 = static_cast<double>(v826);
                                    const double v888 = (v887 * input.m_config.m_arp.m_settings[v650].m_pageInterval);
                                    const double v889 = (v886 + v888);
                                    [[maybe_unused]] unsigned char loop_v890;
                                    loop_v890 = static_cast<unsigned char>(0ULL);
                                    for (std::size_t v891 = 0; v891 < 8; ++v891)
                                    {
                                        const bool v892 = (((((input.m_config.m_arp.m_settings[v650].m_rhythm.m_gate) >> v891) & 1u) != 0) == true);
                                        unsigned char v896;
                                        if (v892)
                                        {
                                            const size_t v893 = static_cast<size_t>(loop_v890);
                                            const size_t v894 = (static_cast<size_t>(v893) + static_cast<size_t>(1));
                                            const unsigned char v895 = static_cast<unsigned char>((static_cast<unsigned long long>(v894)) & 127ULL);
                                            v896 = v895;
                                        }
                                        else
                                        {
                                            v896 = loop_v890;
                                        }

                                        loop_v890 = v896;
                                    }

                                    const size_t v897 = static_cast<size_t>(loop_v890);
                                    const bool v898 = (input.m_config.m_arp.m_settings[v650].m_retro == true);
                                    std::int64_t v901;
                                    if (v898)
                                    {
                                        const std::int64_t v899 = static_cast<std::int64_t>(v897);
                                        const std::int64_t v900 = (static_cast<std::int64_t>(v899) - static_cast<std::int64_t>(v827));
                                        v901 = v900;
                                    }
                                    else
                                    {
                                        v901 = v827;
                                    }

                                    const double v902 = static_cast<double>(v901);
                                    const double v903 = (v902 * input.m_config.m_arp.m_settings[v650].m_interval);
                                    const double v904 = (input.m_config.m_arp.m_settings[v650].m_offset + v903);
                                    const double v905 = static_cast<double>(v826);
                                    const double v906 = (v905 * input.m_config.m_arp.m_settings[v650].m_pageInterval);
                                    const double v907 = (v904 + v906);
                                    const double v908 = std::floor(v907);
                                    const double v909 = (v889 - v908);
                                    v910 = v909;
                                }

                                const bool v911 = (input.m_config.m_arp.m_settings[v650].m_invert == true);
                                double v913;
                                if (v911)
                                {
                                    const double v912 = (1.0 - v910);
                                    v913 = v912;
                                }
                                else
                                {
                                    v913 = v910;
                                }

                                const double v914 = (input.m_config.m_arp.m_settings[v650].m_max - input.m_config.m_arp.m_settings[v650].m_min);
                                const double v915 = (v913 * v914);
                                const double v916 = (input.m_config.m_arp.m_settings[v650].m_min + v915);
                                v917 = v916;
                            }

                            const size_t v918 = (static_cast<size_t>(v650) / static_cast<size_t>(3));
                            [[maybe_unused]] const auto v919 = SelectNonagonPitch::EvaluateFields(input.m_config.m_harmonic, v650, loop_v577, v917);
                            std::get<0>(std::get<0>(v649[v650])) = v95;
                            std::get<1>(std::get<0>(v649[v650])) = loop_v577;
                            std::get<0>(std::get<2>(std::get<0>(v649[v650]))) = std::get<0>(v624[v610[v918]]);
                            std::get<1>(std::get<2>(std::get<0>(v649[v650]))) = std::get<1>(v624[v610[v918]]);
                            std::get<1>(v649[v650]) = v917;
                            std::get<0>(std::get<0>(std::get<2>(v649[v650])))[0] = v919.m_selectedSection.m_high[0];
                            std::get<0>(std::get<0>(std::get<2>(v649[v650])))[1] = v919.m_selectedSection.m_high[1];
                            std::get<0>(std::get<0>(std::get<2>(v649[v650])))[2] = v919.m_selectedSection.m_high[2];
                            std::get<1>(std::get<0>(std::get<2>(v649[v650])))[0] = v919.m_selectedSection.m_total[0];
                            std::get<1>(std::get<0>(std::get<2>(v649[v650])))[1] = v919.m_selectedSection.m_total[1];
                            std::get<1>(std::get<0>(std::get<2>(v649[v650])))[2] = v919.m_selectedSection.m_total[2];
                            std::get<0>(std::get<0>(std::get<1>(std::get<2>(v649[v650])))) = v919.m_value.m_fraction.m_numerator;
                            std::get<1>(std::get<0>(std::get<1>(std::get<2>(v649[v650])))) = v919.m_value.m_fraction.m_denominator;
                            std::get<1>(std::get<1>(std::get<2>(v649[v650]))) = v919.m_value.m_octave;
                            std::get<2>(std::get<1>(std::get<2>(v649[v650]))) = v919.m_value.m_fractionOctaves;
                        }

                        std::array<std::tuple<bool, bool>, 9> v920;
                        for (std::size_t v921 = 0; v921 < 9; ++v921)
                        {
                            const bool v922 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v921].m_lens) >> 0) & 1u) != 0);
                            bool v927;
                            if (v922)
                            {
                                const std::int64_t v923 = static_cast<std::int64_t>(input.m_config.m_time.m_period[0]);
                                const std::int64_t v924 = CodegenInteger::FloorMod(v95, v923);
                                const bool v925 = (v924 == static_cast<std::int64_t>(0LL));
                                bool v926;
                                if (v925)
                                {
                                    v926 = true;
                                }
                                else
                                {
                                    v926 = false;
                                }

                                v927 = v926;
                            }
                            else
                            {
                                v927 = false;
                            }

                            bool v963;
                            if (v927)
                            {
                                v963 = true;
                            }
                            else
                            {
                                const bool v928 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v921].m_lens) >> 1) & 1u) != 0);
                                bool v933;
                                if (v928)
                                {
                                    const std::int64_t v929 = static_cast<std::int64_t>(input.m_config.m_time.m_period[1]);
                                    const std::int64_t v930 = CodegenInteger::FloorMod(v95, v929);
                                    const bool v931 = (v930 == static_cast<std::int64_t>(0LL));
                                    bool v932;
                                    if (v931)
                                    {
                                        v932 = true;
                                    }
                                    else
                                    {
                                        v932 = false;
                                    }

                                    v933 = v932;
                                }
                                else
                                {
                                    v933 = false;
                                }

                                bool v962;
                                if (v933)
                                {
                                    v962 = true;
                                }
                                else
                                {
                                    const bool v934 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v921].m_lens) >> 2) & 1u) != 0);
                                    bool v939;
                                    if (v934)
                                    {
                                        const std::int64_t v935 = static_cast<std::int64_t>(input.m_config.m_time.m_period[2]);
                                        const std::int64_t v936 = CodegenInteger::FloorMod(v95, v935);
                                        const bool v937 = (v936 == static_cast<std::int64_t>(0LL));
                                        bool v938;
                                        if (v937)
                                        {
                                            v938 = true;
                                        }
                                        else
                                        {
                                            v938 = false;
                                        }

                                        v939 = v938;
                                    }
                                    else
                                    {
                                        v939 = false;
                                    }

                                    bool v961;
                                    if (v939)
                                    {
                                        v961 = true;
                                    }
                                    else
                                    {
                                        const bool v940 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v921].m_lens) >> 3) & 1u) != 0);
                                        bool v945;
                                        if (v940)
                                        {
                                            const std::int64_t v941 = static_cast<std::int64_t>(input.m_config.m_time.m_period[3]);
                                            const std::int64_t v942 = CodegenInteger::FloorMod(v95, v941);
                                            const bool v943 = (v942 == static_cast<std::int64_t>(0LL));
                                            bool v944;
                                            if (v943)
                                            {
                                                v944 = true;
                                            }
                                            else
                                            {
                                                v944 = false;
                                            }

                                            v945 = v944;
                                        }
                                        else
                                        {
                                            v945 = false;
                                        }

                                        bool v960;
                                        if (v945)
                                        {
                                            v960 = true;
                                        }
                                        else
                                        {
                                            const bool v946 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v921].m_lens) >> 4) & 1u) != 0);
                                            bool v951;
                                            if (v946)
                                            {
                                                const std::int64_t v947 = static_cast<std::int64_t>(input.m_config.m_time.m_period[4]);
                                                const std::int64_t v948 = CodegenInteger::FloorMod(v95, v947);
                                                const bool v949 = (v948 == static_cast<std::int64_t>(0LL));
                                                bool v950;
                                                if (v949)
                                                {
                                                    v950 = true;
                                                }
                                                else
                                                {
                                                    v950 = false;
                                                }

                                                v951 = v950;
                                            }
                                            else
                                            {
                                                v951 = false;
                                            }

                                            bool v959;
                                            if (v951)
                                            {
                                                v959 = true;
                                            }
                                            else
                                            {
                                                const bool v952 = (((static_cast<unsigned long long>(input.m_config.m_harmonic.m_chooser[v921].m_lens) >> 5) & 1u) != 0);
                                                bool v957;
                                                if (v952)
                                                {
                                                    const std::int64_t v953 = static_cast<std::int64_t>(input.m_config.m_time.m_period[5]);
                                                    const std::int64_t v954 = CodegenInteger::FloorMod(v95, v953);
                                                    const bool v955 = (v954 == static_cast<std::int64_t>(0LL));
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
                                                if (v957)
                                                {
                                                    v958 = true;
                                                }
                                                else
                                                {
                                                    v958 = false;
                                                }

                                                v959 = v958;
                                            }

                                            v960 = v959;
                                        }

                                        v961 = v960;
                                    }

                                    v962 = v961;
                                }

                                v963 = v962;
                            }

                            const size_t v964 = (static_cast<size_t>(v921) / static_cast<size_t>(3));
                            bool v969;
                            if (input.m_config.m_arp.m_clock[v964].m_present)
                            {
                                const std::int64_t v965 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v964].m_value]);
                                const std::int64_t v966 = CodegenInteger::FloorMod(v95, v965);
                                const bool v967 = (v966 == static_cast<std::int64_t>(0LL));
                                bool v968;
                                if (v967)
                                {
                                    v968 = true;
                                }
                                else
                                {
                                    v968 = false;
                                }

                                v969 = v968;
                            }
                            else
                            {
                                v969 = false;
                            }

                            bool v970;
                            if (v963)
                            {
                                v970 = true;
                            }
                            else
                            {
                                v970 = v969;
                            }

                            bool v979;
                            if (v970)
                            {
                                const bool v971 = (std::get<1>(std::get<1>(std::get<2>(v304[v921]))) == std::get<1>(std::get<1>(std::get<2>(v649[v921]))));
                                bool v972;
                                if (v971)
                                {
                                    v972 = true;
                                }
                                else
                                {
                                    v972 = false;
                                }

                                bool v977;
                                if (v972)
                                {
                                    const size_t v973 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(v304[v921]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(v649[v921]))))));
                                    const size_t v974 = (static_cast<size_t>(std::get<0>(std::get<0>(std::get<1>(std::get<2>(v649[v921]))))) * static_cast<size_t>(std::get<1>(std::get<0>(std::get<1>(std::get<2>(v304[v921]))))));
                                    const bool v975 = (v973 == v974);
                                    bool v976;
                                    if (v975)
                                    {
                                        v976 = true;
                                    }
                                    else
                                    {
                                        v976 = false;
                                    }

                                    v977 = v976;
                                }
                                else
                                {
                                    v977 = false;
                                }

                                const bool v978 = !v977;
                                v979 = v978;
                            }
                            else
                            {
                                v979 = false;
                            }

                            bool v983;
                            if (v969)
                            {
                                const std::int64_t v980 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v921].m_rhythm.m_size);
                                const std::int64_t v981 = CodegenInteger::FloorMod(std::get<1>(std::get<2>(std::get<0>(v649[v921]))), v980);
                                const size_t v982 = static_cast<size_t>(v981);
                                v983 = ((((input.m_config.m_arp.m_settings[v921].m_rhythm.m_gate) >> v982) & 1u) != 0);
                            }
                            else
                            {
                                v983 = false;
                            }

                            std::get<0>(v920[v921]) = v979;
                            std::get<1>(v920[v921]) = v983;
                        }

                        const size_t v984 = (static_cast<size_t>(v99) / static_cast<size_t>(3));
                        bool v987;
                        size_t v988;
                        if (input.m_routing.m_unisonMaster[v984].m_present)
                        {
                            const size_t v985 = (static_cast<size_t>(3) * static_cast<size_t>(v984));
                            const size_t v986 = (static_cast<size_t>(v985) + static_cast<size_t>(input.m_routing.m_unisonMaster[v984].m_value));
                            v987 = true;
                            v988 = v986;
                        }
                        else
                        {
                            v987 = false;
                            v988 = size_t{};
                        }

                        size_t v989;
                        if (v987)
                        {
                            v989 = v988;
                        }
                        else
                        {
                            v989 = v99;
                        }

                        bool v990;
                        if (((((input.m_routing.m_onPitchChange) >> v227) & 1u) != 0))
                        {
                            v990 = std::get<0>(v920[v989]);
                        }
                        else
                        {
                            v990 = false;
                        }

                        bool v992;
                        if (v990)
                        {
                            v992 = true;
                        }
                        else
                        {
                            bool v991;
                            if (((((input.m_routing.m_onSubTrigger) >> v227) & 1u) != 0))
                            {
                                v991 = std::get<1>(v920[v989]);
                            }
                            else
                            {
                                v991 = false;
                            }

                            v992 = v991;
                        }

                        bool v994;
                        if (v992)
                        {
                            const bool v993 = !v226;
                            v994 = v993;
                        }
                        else
                        {
                            v994 = false;
                        }

                        loop_v98[v99] = v994;
                    }

                    unsigned short v995{};
                    for (std::size_t v996 = 0; v996 < 9; ++v996)
                    {
                        v995 |= static_cast<unsigned short>(static_cast<unsigned long long>(loop_v98[v996]) << v996);
                    }

                    [[maybe_unused]] unsigned char loop_v997;
                    loop_v997 = static_cast<unsigned char>(0ULL);
                    for (std::size_t v998 = 0; v998 < 6; ++v998)
                    {
                        const std::int64_t v999 = static_cast<std::int64_t>(1);
                        const std::int64_t v1000 = (static_cast<std::int64_t>(v95) - static_cast<std::int64_t>(v999));
                        const std::int64_t v1001 = static_cast<std::int64_t>(input.m_config.m_time.m_period[v998]);
                        const std::int64_t v1002 = CodegenInteger::FloorDiv(v1000, v1001);
                        bool v1003;
                        size_t v1004;
                        if (input.m_config.m_time.m_rhythm[v998].m_reset.m_present)
                        {
                            v1003 = true;
                            v1004 = input.m_config.m_time.m_period[input.m_config.m_time.m_rhythm[v998].m_reset.m_value];
                        }
                        else
                        {
                            v1003 = false;
                            v1004 = size_t{};
                        }

                        size_t v1011;
                        if (v1003)
                        {
                            const size_t v1005 = (static_cast<size_t>(v1004) % static_cast<size_t>(input.m_config.m_time.m_period[v998]));
                            const bool v1006 = (v1005 == 0);
                            bool v1007;
                            if (v1006)
                            {
                                v1007 = true;
                            }
                            else
                            {
                                v1007 = false;
                            }

                            const bool v1008 = (v1007 == true);
                            size_t v1010;
                            if (v1008)
                            {
                                const size_t v1009 = (static_cast<size_t>(v1004) / static_cast<size_t>(input.m_config.m_time.m_period[v998]));
                                v1010 = v1009;
                            }
                            else
                            {
                                v1010 = 0;
                            }

                            v1011 = v1010;
                        }
                        else
                        {
                            v1011 = 0;
                        }

                        const bool v1012 = (0 < v1011);
                        std::int64_t v1016;
                        if (v1012)
                        {
                            const std::int64_t v1013 = static_cast<std::int64_t>(v1011);
                            const std::int64_t v1014 = CodegenInteger::FloorMod(v1002, v1013);
                            v1016 = v1014;
                        }
                        else
                        {
                            v1016 = v1002;
                        }

                        const std::int64_t v1017 = static_cast<std::int64_t>(input.m_config.m_time.m_rhythm[v998].m_gates.m_size);
                        const std::int64_t v1018 = CodegenInteger::FloorMod(v1016, v1017);
                        const size_t v1019 = static_cast<size_t>(v1018);
                        const bool v1020 = (((((input.m_config.m_time.m_rhythm[v998].m_gates.m_gate) >> v1019) & 1u) != 0) == true);
                        unsigned char v1023;
                        if (v1020)
                        {
                            const unsigned char v1021 = static_cast<unsigned char>((v998 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v998 : 0ULL) & 63ULL);
                            const unsigned char v1022 = (loop_v997 | v1021);
                            v1023 = v1022;
                        }
                        else
                        {
                            v1023 = loop_v997;
                        }

                        loop_v997 = v1023;
                    }

                    std::array<std::tuple<size_t, size_t>, 3> v1024;
                    for (std::size_t v1025 = 0; v1025 < 3; ++v1025)
                    {
                        bool v1026;
                        size_t v1027;
                        if (input.m_config.m_arp.m_clock[v1025].m_present)
                        {
                            v1026 = true;
                            v1027 = input.m_config.m_arp.m_clock[v1025].m_value;
                        }
                        else
                        {
                            v1026 = false;
                            v1027 = size_t{};
                        }

                        size_t v1028;
                        if (v1026)
                        {
                            v1028 = v1027;
                        }
                        else
                        {
                            v1028 = 6;
                        }

                        bool v1029;
                        size_t v1030;
                        if (input.m_config.m_arp.m_reset[v1025].m_present)
                        {
                            v1029 = true;
                            v1030 = input.m_config.m_arp.m_reset[v1025].m_value;
                        }
                        else
                        {
                            v1029 = false;
                            v1030 = size_t{};
                        }

                        size_t v1031;
                        if (v1029)
                        {
                            v1031 = v1030;
                        }
                        else
                        {
                            v1031 = 6;
                        }

                        std::get<0>(v1024[v1025]) = v1028;
                        std::get<1>(v1024[v1025]) = v1031;
                    }

                    std::array<size_t, 3> v1032;
                    for (std::size_t v1033 = 0; v1033 < 3; ++v1033)
                    {
                        [[maybe_unused]] size_t loop_v1034;
                        loop_v1034 = v1033;
                        for (std::size_t v1035 = 0; v1035 < 3; ++v1035)
                        {
                            const bool v1036 = (v1035 < loop_v1034);
                            bool v1037;
                            if (v1036)
                            {
                                v1037 = true;
                            }
                            else
                            {
                                v1037 = false;
                            }

                            bool v1040;
                            if (v1037)
                            {
                                const bool v1038 = (std::get<0>(v1024[v1035]) == std::get<0>(v1024[v1033]));
                                bool v1039;
                                if (v1038)
                                {
                                    v1039 = true;
                                }
                                else
                                {
                                    v1039 = false;
                                }

                                v1040 = v1039;
                            }
                            else
                            {
                                v1040 = false;
                            }

                            bool v1043;
                            if (v1040)
                            {
                                const bool v1041 = (std::get<1>(v1024[v1035]) == std::get<1>(v1024[v1033]));
                                bool v1042;
                                if (v1041)
                                {
                                    v1042 = true;
                                }
                                else
                                {
                                    v1042 = false;
                                }

                                v1043 = v1042;
                            }
                            else
                            {
                                v1043 = false;
                            }

                            const bool v1044 = (v1043 == true);
                            size_t v1045;
                            if (v1044)
                            {
                                v1045 = v1035;
                            }
                            else
                            {
                                v1045 = loop_v1034;
                            }

                            loop_v1034 = v1045;
                        }

                        v1032[v1033] = loop_v1034;
                    }

                    std::array<std::tuple<size_t, std::int64_t>, 3> v1046;
                    for (std::size_t v1047 = 0; v1047 < 3; ++v1047)
                    {
                        const bool v1048 = (v1032[v1047] == v1047);
                        bool v1049;
                        if (v1048)
                        {
                            v1049 = true;
                        }
                        else
                        {
                            v1049 = false;
                        }

                        const bool v1050 = (v1049 == true);
                        size_t v1071;
                        std::int64_t v1072;
                        if (v1050)
                        {
                            size_t v1069;
                            std::int64_t v1070;
                            if (input.m_config.m_arp.m_clock[v1047].m_present)
                            {
                                const std::int64_t v1051 = static_cast<std::int64_t>(1);
                                const std::int64_t v1052 = (static_cast<std::int64_t>(v95) - static_cast<std::int64_t>(v1051));
                                const std::int64_t v1053 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v1047].m_value]);
                                const std::int64_t v1054 = CodegenInteger::FloorDiv(v1052, v1053);
                                bool v1055;
                                size_t v1056;
                                if (input.m_config.m_arp.m_reset[v1047].m_present)
                                {
                                    v1055 = true;
                                    v1056 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v1047].m_value];
                                }
                                else
                                {
                                    v1055 = false;
                                    v1056 = size_t{};
                                }

                                size_t v1063;
                                if (v1055)
                                {
                                    const size_t v1057 = (static_cast<size_t>(v1056) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v1047].m_value]));
                                    const bool v1058 = (v1057 == 0);
                                    bool v1059;
                                    if (v1058)
                                    {
                                        v1059 = true;
                                    }
                                    else
                                    {
                                        v1059 = false;
                                    }

                                    const bool v1060 = (v1059 == true);
                                    size_t v1062;
                                    if (v1060)
                                    {
                                        const size_t v1061 = (static_cast<size_t>(v1056) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v1047].m_value]));
                                        v1062 = v1061;
                                    }
                                    else
                                    {
                                        v1062 = 0;
                                    }

                                    v1063 = v1062;
                                }
                                else
                                {
                                    v1063 = 0;
                                }

                                const bool v1064 = (0 < v1063);
                                size_t v1067;
                                std::int64_t v1068;
                                if (v1064)
                                {
                                    const std::int64_t v1065 = static_cast<std::int64_t>(v1063);
                                    const std::int64_t v1066 = CodegenInteger::FloorMod(v1054, v1065);
                                    v1067 = v1063;
                                    v1068 = v1066;
                                }
                                else
                                {
                                    v1067 = v1063;
                                    v1068 = v1054;
                                }

                                v1069 = v1067;
                                v1070 = v1068;
                            }
                            else
                            {
                                v1069 = 0;
                                v1070 = static_cast<std::int64_t>(0LL);
                            }

                            v1071 = v1069;
                            v1072 = v1070;
                        }
                        else
                        {
                            v1071 = 0;
                            v1072 = static_cast<std::int64_t>(0LL);
                        }

                        std::get<0>(v1046[v1047]) = v1071;
                        std::get<1>(v1046[v1047]) = v1072;
                    }

                    std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v1073;
                    for (std::size_t v1074 = 0; v1074 < 9; ++v1074)
                    {
                        const size_t v1075 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                        const bool v1076 = !input.m_config.m_arp.m_clock[v1075].m_present;
                        const bool v1077 = (v1076 == true);
                        double v1341;
                        if (v1077)
                        {
                            const bool v1078 = (input.m_config.m_arp.m_settings[v1074].m_cycle == true);
                            double v1160;
                            if (v1078)
                            {
                                [[maybe_unused]] unsigned char loop_v1079;
                                loop_v1079 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1080 = 0; v1080 < 8; ++v1080)
                                {
                                    const bool v1081 = (((((input.m_config.m_arp.m_settings[v1074].m_rhythm.m_gate) >> v1080) & 1u) != 0) == true);
                                    unsigned char v1085;
                                    if (v1081)
                                    {
                                        const size_t v1082 = static_cast<size_t>(loop_v1079);
                                        const size_t v1083 = (static_cast<size_t>(v1082) + static_cast<size_t>(1));
                                        const unsigned char v1084 = static_cast<unsigned char>((static_cast<unsigned long long>(v1083)) & 127ULL);
                                        v1085 = v1084;
                                    }
                                    else
                                    {
                                        v1085 = loop_v1079;
                                    }

                                    loop_v1079 = v1085;
                                }

                                const size_t v1086 = static_cast<size_t>(loop_v1079);
                                const bool v1087 = (input.m_config.m_arp.m_settings[v1074].m_retro == true);
                                std::int64_t v1090;
                                if (v1087)
                                {
                                    const std::int64_t v1088 = static_cast<std::int64_t>(v1086);
                                    const std::int64_t v1089 = (static_cast<std::int64_t>(v1088) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                    v1090 = v1089;
                                }
                                else
                                {
                                    v1090 = static_cast<std::int64_t>(0LL);
                                }

                                const double v1091 = static_cast<double>(v1090);
                                const double v1092 = (v1091 * input.m_config.m_arp.m_settings[v1074].m_interval);
                                const double v1093 = (input.m_config.m_arp.m_settings[v1074].m_offset + v1092);
                                const double v1094 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                const double v1095 = (v1094 * input.m_config.m_arp.m_settings[v1074].m_pageInterval);
                                const double v1096 = (v1093 + v1095);
                                [[maybe_unused]] unsigned char loop_v1097;
                                loop_v1097 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1098 = 0; v1098 < 8; ++v1098)
                                {
                                    const bool v1099 = (((((input.m_config.m_arp.m_settings[v1074].m_rhythm.m_gate) >> v1098) & 1u) != 0) == true);
                                    unsigned char v1103;
                                    if (v1099)
                                    {
                                        const size_t v1100 = static_cast<size_t>(loop_v1097);
                                        const size_t v1101 = (static_cast<size_t>(v1100) + static_cast<size_t>(1));
                                        const unsigned char v1102 = static_cast<unsigned char>((static_cast<unsigned long long>(v1101)) & 127ULL);
                                        v1103 = v1102;
                                    }
                                    else
                                    {
                                        v1103 = loop_v1097;
                                    }

                                    loop_v1097 = v1103;
                                }

                                const size_t v1104 = static_cast<size_t>(loop_v1097);
                                const bool v1105 = (input.m_config.m_arp.m_settings[v1074].m_retro == true);
                                std::int64_t v1108;
                                if (v1105)
                                {
                                    const std::int64_t v1106 = static_cast<std::int64_t>(v1104);
                                    const std::int64_t v1107 = (static_cast<std::int64_t>(v1106) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                    v1108 = v1107;
                                }
                                else
                                {
                                    v1108 = static_cast<std::int64_t>(0LL);
                                }

                                const double v1109 = static_cast<double>(v1108);
                                const double v1110 = (v1109 * input.m_config.m_arp.m_settings[v1074].m_interval);
                                const double v1111 = (input.m_config.m_arp.m_settings[v1074].m_offset + v1110);
                                const double v1112 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                const double v1113 = (v1112 * input.m_config.m_arp.m_settings[v1074].m_pageInterval);
                                const double v1114 = (v1111 + v1113);
                                const double v1115 = (v1114 / 0x10000000000000p-51);
                                const double v1116 = std::floor(v1115);
                                const double v1117 = (0x10000000000000p-51 * v1116);
                                const double v1118 = (v1096 - v1117);
                                const bool v1119 = (1.0 < v1118);
                                double v1121;
                                if (v1119)
                                {
                                    const double v1120 = (0x10000000000000p-51 - v1118);
                                    v1121 = v1120;
                                }
                                else
                                {
                                    v1121 = v1118;
                                }

                                v1160 = v1121;
                            }
                            else
                            {
                                [[maybe_unused]] unsigned char loop_v1122;
                                loop_v1122 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1123 = 0; v1123 < 8; ++v1123)
                                {
                                    const bool v1124 = (((((input.m_config.m_arp.m_settings[v1074].m_rhythm.m_gate) >> v1123) & 1u) != 0) == true);
                                    unsigned char v1128;
                                    if (v1124)
                                    {
                                        const size_t v1125 = static_cast<size_t>(loop_v1122);
                                        const size_t v1126 = (static_cast<size_t>(v1125) + static_cast<size_t>(1));
                                        const unsigned char v1127 = static_cast<unsigned char>((static_cast<unsigned long long>(v1126)) & 127ULL);
                                        v1128 = v1127;
                                    }
                                    else
                                    {
                                        v1128 = loop_v1122;
                                    }

                                    loop_v1122 = v1128;
                                }

                                const size_t v1129 = static_cast<size_t>(loop_v1122);
                                const bool v1130 = (input.m_config.m_arp.m_settings[v1074].m_retro == true);
                                std::int64_t v1133;
                                if (v1130)
                                {
                                    const std::int64_t v1131 = static_cast<std::int64_t>(v1129);
                                    const std::int64_t v1132 = (static_cast<std::int64_t>(v1131) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                    v1133 = v1132;
                                }
                                else
                                {
                                    v1133 = static_cast<std::int64_t>(0LL);
                                }

                                const double v1134 = static_cast<double>(v1133);
                                const double v1135 = (v1134 * input.m_config.m_arp.m_settings[v1074].m_interval);
                                const double v1136 = (input.m_config.m_arp.m_settings[v1074].m_offset + v1135);
                                const double v1137 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                const double v1138 = (v1137 * input.m_config.m_arp.m_settings[v1074].m_pageInterval);
                                const double v1139 = (v1136 + v1138);
                                [[maybe_unused]] unsigned char loop_v1140;
                                loop_v1140 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1141 = 0; v1141 < 8; ++v1141)
                                {
                                    const bool v1142 = (((((input.m_config.m_arp.m_settings[v1074].m_rhythm.m_gate) >> v1141) & 1u) != 0) == true);
                                    unsigned char v1146;
                                    if (v1142)
                                    {
                                        const size_t v1143 = static_cast<size_t>(loop_v1140);
                                        const size_t v1144 = (static_cast<size_t>(v1143) + static_cast<size_t>(1));
                                        const unsigned char v1145 = static_cast<unsigned char>((static_cast<unsigned long long>(v1144)) & 127ULL);
                                        v1146 = v1145;
                                    }
                                    else
                                    {
                                        v1146 = loop_v1140;
                                    }

                                    loop_v1140 = v1146;
                                }

                                const size_t v1147 = static_cast<size_t>(loop_v1140);
                                const bool v1148 = (input.m_config.m_arp.m_settings[v1074].m_retro == true);
                                std::int64_t v1151;
                                if (v1148)
                                {
                                    const std::int64_t v1149 = static_cast<std::int64_t>(v1147);
                                    const std::int64_t v1150 = (static_cast<std::int64_t>(v1149) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                    v1151 = v1150;
                                }
                                else
                                {
                                    v1151 = static_cast<std::int64_t>(0LL);
                                }

                                const double v1152 = static_cast<double>(v1151);
                                const double v1153 = (v1152 * input.m_config.m_arp.m_settings[v1074].m_interval);
                                const double v1154 = (input.m_config.m_arp.m_settings[v1074].m_offset + v1153);
                                const double v1155 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                const double v1156 = (v1155 * input.m_config.m_arp.m_settings[v1074].m_pageInterval);
                                const double v1157 = (v1154 + v1156);
                                const double v1158 = std::floor(v1157);
                                const double v1159 = (v1139 - v1158);
                                v1160 = v1159;
                            }

                            const bool v1161 = (input.m_config.m_arp.m_settings[v1074].m_invert == true);
                            double v1163;
                            if (v1161)
                            {
                                const double v1162 = (1.0 - v1160);
                                v1163 = v1162;
                            }
                            else
                            {
                                v1163 = v1160;
                            }

                            const double v1164 = (input.m_config.m_arp.m_settings[v1074].m_max - input.m_config.m_arp.m_settings[v1074].m_min);
                            const double v1165 = (v1163 * v1164);
                            const double v1166 = (input.m_config.m_arp.m_settings[v1074].m_min + v1165);
                            v1341 = v1166;
                        }
                        else
                        {
                            const std::int64_t v1167 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v1074].m_rhythm.m_size);
                            const size_t v1168 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                            const std::int64_t v1169 = CodegenInteger::FloorMod(std::get<1>(v1046[v1032[v1168]]), v1167);
                            const size_t v1170 = static_cast<size_t>(v1169);
                            const std::int64_t v1171 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v1074].m_rhythm.m_size);
                            const size_t v1172 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                            const std::int64_t v1173 = CodegenInteger::FloorDiv(std::get<1>(v1046[v1032[v1172]]), v1171);
                            [[maybe_unused]] unsigned char loop_v1174;
                            loop_v1174 = static_cast<unsigned char>(0ULL);
                            for (std::size_t v1175 = 0; v1175 < 8; ++v1175)
                            {
                                const bool v1176 = (v1175 <= v1170);
                                bool v1177;
                                if (v1176)
                                {
                                    v1177 = true;
                                }
                                else
                                {
                                    v1177 = false;
                                }

                                bool v1178;
                                if (v1177)
                                {
                                    v1178 = ((((input.m_config.m_arp.m_settings[v1074].m_rhythm.m_gate) >> v1175) & 1u) != 0);
                                }
                                else
                                {
                                    v1178 = false;
                                }

                                const bool v1179 = (v1178 == true);
                                unsigned char v1183;
                                if (v1179)
                                {
                                    const size_t v1180 = static_cast<size_t>(loop_v1174);
                                    const size_t v1181 = (static_cast<size_t>(v1180) + static_cast<size_t>(1));
                                    const unsigned char v1182 = static_cast<unsigned char>((static_cast<unsigned long long>(v1181)) & 127ULL);
                                    v1183 = v1182;
                                }
                                else
                                {
                                    v1183 = loop_v1174;
                                }

                                loop_v1174 = v1183;
                            }

                            const size_t v1184 = static_cast<size_t>(loop_v1174);
                            const std::int64_t v1185 = static_cast<std::int64_t>(v1184);
                            const std::int64_t v1186 = (static_cast<std::int64_t>(v1185) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                            const bool v1187 = (((((input.m_config.m_arp.m_settings[v1074].m_rhythm.m_gate) >> v1170) & 1u) != 0) == true);
                            std::int64_t v1250;
                            std::int64_t v1251;
                            if (v1187)
                            {
                                v1250 = v1173;
                                v1251 = v1186;
                            }
                            else
                            {
                                const size_t v1188 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_config.m_arp.m_settings[v1074].m_rhythm.m_size));
                                const size_t v1189 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                                const bool v1190 = (std::get<0>(v1046[v1032[v1189]]) == 0);
                                bool v1191;
                                if (v1190)
                                {
                                    v1191 = true;
                                }
                                else
                                {
                                    v1191 = false;
                                }

                                const bool v1192 = (v1191 == true);
                                size_t v1197;
                                if (v1192)
                                {
                                    v1197 = input.m_config.m_arp.m_settings[v1074].m_rhythm.m_size;
                                }
                                else
                                {
                                    const size_t v1193 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                                    const bool v1194 = (v1188 <= std::get<0>(v1046[v1032[v1193]]));
                                    size_t v1196;
                                    if (v1194)
                                    {
                                        v1196 = v1188;
                                    }
                                    else
                                    {
                                        const size_t v1195 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                                        v1196 = std::get<0>(v1046[v1032[v1195]]);
                                    }

                                    v1197 = v1196;
                                }

                                struct loop_v1198_Type
                                {
                                    size_t m_rhythmSlot;
                                    std::int64_t m_motivePosition;
                                    std::int64_t m_noteIndex;
                                };

                                [[maybe_unused]] loop_v1198_Type loop_v1198;
                                loop_v1198.m_rhythmSlot = v1170;
                                loop_v1198.m_motivePosition = static_cast<std::int64_t>(0LL);
                                loop_v1198.m_noteIndex = static_cast<std::int64_t>(0LL);
                                for (std::size_t v1199 = 0; v1199 < 15; ++v1199)
                                {
                                    const size_t v1200 = (static_cast<size_t>(15) - static_cast<size_t>(v1199));
                                    const bool v1201 = (v1200 < v1197);
                                    size_t v1246;
                                    std::int64_t v1247;
                                    std::int64_t v1248;
                                    if (v1201)
                                    {
                                        const std::int64_t v1202 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v1074].m_rhythm.m_size);
                                        const std::int64_t v1203 = static_cast<std::int64_t>(v1200);
                                        const size_t v1204 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                                        const std::int64_t v1205 = (static_cast<std::int64_t>(std::get<1>(v1046[v1032[v1204]])) - static_cast<std::int64_t>(v1203));
                                        const size_t v1206 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                                        const bool v1207 = (0 < std::get<0>(v1046[v1032[v1206]]));
                                        std::int64_t v1213;
                                        if (v1207)
                                        {
                                            const bool v1208 = (v1205 < static_cast<std::int64_t>(0LL));
                                            std::int64_t v1212;
                                            if (v1208)
                                            {
                                                const size_t v1209 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                                                const std::int64_t v1210 = static_cast<std::int64_t>(std::get<0>(v1046[v1032[v1209]]));
                                                const std::int64_t v1211 = (static_cast<std::int64_t>(v1205) + static_cast<std::int64_t>(v1210));
                                                v1212 = v1211;
                                            }
                                            else
                                            {
                                                v1212 = v1205;
                                            }

                                            v1213 = v1212;
                                        }
                                        else
                                        {
                                            v1213 = v1205;
                                        }

                                        const std::int64_t v1214 = CodegenInteger::FloorMod(v1213, v1202);
                                        const size_t v1215 = static_cast<size_t>(v1214);
                                        const std::int64_t v1216 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v1074].m_rhythm.m_size);
                                        const std::int64_t v1217 = static_cast<std::int64_t>(v1200);
                                        const size_t v1218 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                                        const std::int64_t v1219 = (static_cast<std::int64_t>(std::get<1>(v1046[v1032[v1218]])) - static_cast<std::int64_t>(v1217));
                                        const size_t v1220 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                                        const bool v1221 = (0 < std::get<0>(v1046[v1032[v1220]]));
                                        std::int64_t v1227;
                                        if (v1221)
                                        {
                                            const bool v1222 = (v1219 < static_cast<std::int64_t>(0LL));
                                            std::int64_t v1226;
                                            if (v1222)
                                            {
                                                const size_t v1223 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                                                const std::int64_t v1224 = static_cast<std::int64_t>(std::get<0>(v1046[v1032[v1223]]));
                                                const std::int64_t v1225 = (static_cast<std::int64_t>(v1219) + static_cast<std::int64_t>(v1224));
                                                v1226 = v1225;
                                            }
                                            else
                                            {
                                                v1226 = v1219;
                                            }

                                            v1227 = v1226;
                                        }
                                        else
                                        {
                                            v1227 = v1219;
                                        }

                                        const std::int64_t v1228 = CodegenInteger::FloorDiv(v1227, v1216);
                                        [[maybe_unused]] unsigned char loop_v1229;
                                        loop_v1229 = static_cast<unsigned char>(0ULL);
                                        for (std::size_t v1230 = 0; v1230 < 8; ++v1230)
                                        {
                                            const bool v1231 = (v1230 <= v1215);
                                            bool v1232;
                                            if (v1231)
                                            {
                                                v1232 = true;
                                            }
                                            else
                                            {
                                                v1232 = false;
                                            }

                                            bool v1233;
                                            if (v1232)
                                            {
                                                v1233 = ((((input.m_config.m_arp.m_settings[v1074].m_rhythm.m_gate) >> v1230) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v1233 = false;
                                            }

                                            const bool v1234 = (v1233 == true);
                                            unsigned char v1238;
                                            if (v1234)
                                            {
                                                const size_t v1235 = static_cast<size_t>(loop_v1229);
                                                const size_t v1236 = (static_cast<size_t>(v1235) + static_cast<size_t>(1));
                                                const unsigned char v1237 = static_cast<unsigned char>((static_cast<unsigned long long>(v1236)) & 127ULL);
                                                v1238 = v1237;
                                            }
                                            else
                                            {
                                                v1238 = loop_v1229;
                                            }

                                            loop_v1229 = v1238;
                                        }

                                        const size_t v1239 = static_cast<size_t>(loop_v1229);
                                        const std::int64_t v1240 = static_cast<std::int64_t>(v1239);
                                        const std::int64_t v1241 = (static_cast<std::int64_t>(v1240) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                        const bool v1242 = (((((input.m_config.m_arp.m_settings[v1074].m_rhythm.m_gate) >> v1215) & 1u) != 0) == true);
                                        size_t v1243;
                                        std::int64_t v1244;
                                        std::int64_t v1245;
                                        if (v1242)
                                        {
                                            v1243 = v1215;
                                            v1244 = v1228;
                                            v1245 = v1241;
                                        }
                                        else
                                        {
                                            v1243 = loop_v1198.m_rhythmSlot;
                                            v1244 = loop_v1198.m_motivePosition;
                                            v1245 = loop_v1198.m_noteIndex;
                                        }

                                        v1246 = v1243;
                                        v1247 = v1244;
                                        v1248 = v1245;
                                    }
                                    else
                                    {
                                        v1246 = loop_v1198.m_rhythmSlot;
                                        v1247 = loop_v1198.m_motivePosition;
                                        v1248 = loop_v1198.m_noteIndex;
                                    }

                                    loop_v1198.m_rhythmSlot = v1246;
                                    loop_v1198.m_motivePosition = v1247;
                                    loop_v1198.m_noteIndex = v1248;
                                }

                                v1250 = loop_v1198.m_motivePosition;
                                v1251 = loop_v1198.m_noteIndex;
                            }

                            const bool v1252 = (input.m_config.m_arp.m_settings[v1074].m_cycle == true);
                            double v1334;
                            if (v1252)
                            {
                                [[maybe_unused]] unsigned char loop_v1253;
                                loop_v1253 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1254 = 0; v1254 < 8; ++v1254)
                                {
                                    const bool v1255 = (((((input.m_config.m_arp.m_settings[v1074].m_rhythm.m_gate) >> v1254) & 1u) != 0) == true);
                                    unsigned char v1259;
                                    if (v1255)
                                    {
                                        const size_t v1256 = static_cast<size_t>(loop_v1253);
                                        const size_t v1257 = (static_cast<size_t>(v1256) + static_cast<size_t>(1));
                                        const unsigned char v1258 = static_cast<unsigned char>((static_cast<unsigned long long>(v1257)) & 127ULL);
                                        v1259 = v1258;
                                    }
                                    else
                                    {
                                        v1259 = loop_v1253;
                                    }

                                    loop_v1253 = v1259;
                                }

                                const size_t v1260 = static_cast<size_t>(loop_v1253);
                                const bool v1261 = (input.m_config.m_arp.m_settings[v1074].m_retro == true);
                                std::int64_t v1264;
                                if (v1261)
                                {
                                    const std::int64_t v1262 = static_cast<std::int64_t>(v1260);
                                    const std::int64_t v1263 = (static_cast<std::int64_t>(v1262) - static_cast<std::int64_t>(v1251));
                                    v1264 = v1263;
                                }
                                else
                                {
                                    v1264 = v1251;
                                }

                                const double v1265 = static_cast<double>(v1264);
                                const double v1266 = (v1265 * input.m_config.m_arp.m_settings[v1074].m_interval);
                                const double v1267 = (input.m_config.m_arp.m_settings[v1074].m_offset + v1266);
                                const double v1268 = static_cast<double>(v1250);
                                const double v1269 = (v1268 * input.m_config.m_arp.m_settings[v1074].m_pageInterval);
                                const double v1270 = (v1267 + v1269);
                                [[maybe_unused]] unsigned char loop_v1271;
                                loop_v1271 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1272 = 0; v1272 < 8; ++v1272)
                                {
                                    const bool v1273 = (((((input.m_config.m_arp.m_settings[v1074].m_rhythm.m_gate) >> v1272) & 1u) != 0) == true);
                                    unsigned char v1277;
                                    if (v1273)
                                    {
                                        const size_t v1274 = static_cast<size_t>(loop_v1271);
                                        const size_t v1275 = (static_cast<size_t>(v1274) + static_cast<size_t>(1));
                                        const unsigned char v1276 = static_cast<unsigned char>((static_cast<unsigned long long>(v1275)) & 127ULL);
                                        v1277 = v1276;
                                    }
                                    else
                                    {
                                        v1277 = loop_v1271;
                                    }

                                    loop_v1271 = v1277;
                                }

                                const size_t v1278 = static_cast<size_t>(loop_v1271);
                                const bool v1279 = (input.m_config.m_arp.m_settings[v1074].m_retro == true);
                                std::int64_t v1282;
                                if (v1279)
                                {
                                    const std::int64_t v1280 = static_cast<std::int64_t>(v1278);
                                    const std::int64_t v1281 = (static_cast<std::int64_t>(v1280) - static_cast<std::int64_t>(v1251));
                                    v1282 = v1281;
                                }
                                else
                                {
                                    v1282 = v1251;
                                }

                                const double v1283 = static_cast<double>(v1282);
                                const double v1284 = (v1283 * input.m_config.m_arp.m_settings[v1074].m_interval);
                                const double v1285 = (input.m_config.m_arp.m_settings[v1074].m_offset + v1284);
                                const double v1286 = static_cast<double>(v1250);
                                const double v1287 = (v1286 * input.m_config.m_arp.m_settings[v1074].m_pageInterval);
                                const double v1288 = (v1285 + v1287);
                                const double v1289 = (v1288 / 0x10000000000000p-51);
                                const double v1290 = std::floor(v1289);
                                const double v1291 = (0x10000000000000p-51 * v1290);
                                const double v1292 = (v1270 - v1291);
                                const bool v1293 = (1.0 < v1292);
                                double v1295;
                                if (v1293)
                                {
                                    const double v1294 = (0x10000000000000p-51 - v1292);
                                    v1295 = v1294;
                                }
                                else
                                {
                                    v1295 = v1292;
                                }

                                v1334 = v1295;
                            }
                            else
                            {
                                [[maybe_unused]] unsigned char loop_v1296;
                                loop_v1296 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1297 = 0; v1297 < 8; ++v1297)
                                {
                                    const bool v1298 = (((((input.m_config.m_arp.m_settings[v1074].m_rhythm.m_gate) >> v1297) & 1u) != 0) == true);
                                    unsigned char v1302;
                                    if (v1298)
                                    {
                                        const size_t v1299 = static_cast<size_t>(loop_v1296);
                                        const size_t v1300 = (static_cast<size_t>(v1299) + static_cast<size_t>(1));
                                        const unsigned char v1301 = static_cast<unsigned char>((static_cast<unsigned long long>(v1300)) & 127ULL);
                                        v1302 = v1301;
                                    }
                                    else
                                    {
                                        v1302 = loop_v1296;
                                    }

                                    loop_v1296 = v1302;
                                }

                                const size_t v1303 = static_cast<size_t>(loop_v1296);
                                const bool v1304 = (input.m_config.m_arp.m_settings[v1074].m_retro == true);
                                std::int64_t v1307;
                                if (v1304)
                                {
                                    const std::int64_t v1305 = static_cast<std::int64_t>(v1303);
                                    const std::int64_t v1306 = (static_cast<std::int64_t>(v1305) - static_cast<std::int64_t>(v1251));
                                    v1307 = v1306;
                                }
                                else
                                {
                                    v1307 = v1251;
                                }

                                const double v1308 = static_cast<double>(v1307);
                                const double v1309 = (v1308 * input.m_config.m_arp.m_settings[v1074].m_interval);
                                const double v1310 = (input.m_config.m_arp.m_settings[v1074].m_offset + v1309);
                                const double v1311 = static_cast<double>(v1250);
                                const double v1312 = (v1311 * input.m_config.m_arp.m_settings[v1074].m_pageInterval);
                                const double v1313 = (v1310 + v1312);
                                [[maybe_unused]] unsigned char loop_v1314;
                                loop_v1314 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1315 = 0; v1315 < 8; ++v1315)
                                {
                                    const bool v1316 = (((((input.m_config.m_arp.m_settings[v1074].m_rhythm.m_gate) >> v1315) & 1u) != 0) == true);
                                    unsigned char v1320;
                                    if (v1316)
                                    {
                                        const size_t v1317 = static_cast<size_t>(loop_v1314);
                                        const size_t v1318 = (static_cast<size_t>(v1317) + static_cast<size_t>(1));
                                        const unsigned char v1319 = static_cast<unsigned char>((static_cast<unsigned long long>(v1318)) & 127ULL);
                                        v1320 = v1319;
                                    }
                                    else
                                    {
                                        v1320 = loop_v1314;
                                    }

                                    loop_v1314 = v1320;
                                }

                                const size_t v1321 = static_cast<size_t>(loop_v1314);
                                const bool v1322 = (input.m_config.m_arp.m_settings[v1074].m_retro == true);
                                std::int64_t v1325;
                                if (v1322)
                                {
                                    const std::int64_t v1323 = static_cast<std::int64_t>(v1321);
                                    const std::int64_t v1324 = (static_cast<std::int64_t>(v1323) - static_cast<std::int64_t>(v1251));
                                    v1325 = v1324;
                                }
                                else
                                {
                                    v1325 = v1251;
                                }

                                const double v1326 = static_cast<double>(v1325);
                                const double v1327 = (v1326 * input.m_config.m_arp.m_settings[v1074].m_interval);
                                const double v1328 = (input.m_config.m_arp.m_settings[v1074].m_offset + v1327);
                                const double v1329 = static_cast<double>(v1250);
                                const double v1330 = (v1329 * input.m_config.m_arp.m_settings[v1074].m_pageInterval);
                                const double v1331 = (v1328 + v1330);
                                const double v1332 = std::floor(v1331);
                                const double v1333 = (v1313 - v1332);
                                v1334 = v1333;
                            }

                            const bool v1335 = (input.m_config.m_arp.m_settings[v1074].m_invert == true);
                            double v1337;
                            if (v1335)
                            {
                                const double v1336 = (1.0 - v1334);
                                v1337 = v1336;
                            }
                            else
                            {
                                v1337 = v1334;
                            }

                            const double v1338 = (input.m_config.m_arp.m_settings[v1074].m_max - input.m_config.m_arp.m_settings[v1074].m_min);
                            const double v1339 = (v1337 * v1338);
                            const double v1340 = (input.m_config.m_arp.m_settings[v1074].m_min + v1339);
                            v1341 = v1340;
                        }

                        const std::int64_t v1342 = static_cast<std::int64_t>(1);
                        const std::int64_t v1343 = (static_cast<std::int64_t>(v95) - static_cast<std::int64_t>(v1342));
                        const size_t v1344 = (static_cast<size_t>(v1074) / static_cast<size_t>(3));
                        [[maybe_unused]] const auto v1345 = SelectNonagonPitch::EvaluateFields(input.m_config.m_harmonic, v1074, loop_v997, v1341);
                        std::get<0>(std::get<0>(v1073[v1074])) = v1343;
                        std::get<1>(std::get<0>(v1073[v1074])) = loop_v997;
                        std::get<0>(std::get<2>(std::get<0>(v1073[v1074]))) = std::get<0>(v1046[v1032[v1344]]);
                        std::get<1>(std::get<2>(std::get<0>(v1073[v1074]))) = std::get<1>(v1046[v1032[v1344]]);
                        std::get<1>(v1073[v1074]) = v1341;
                        std::get<0>(std::get<0>(std::get<2>(v1073[v1074])))[0] = v1345.m_selectedSection.m_high[0];
                        std::get<0>(std::get<0>(std::get<2>(v1073[v1074])))[1] = v1345.m_selectedSection.m_high[1];
                        std::get<0>(std::get<0>(std::get<2>(v1073[v1074])))[2] = v1345.m_selectedSection.m_high[2];
                        std::get<1>(std::get<0>(std::get<2>(v1073[v1074])))[0] = v1345.m_selectedSection.m_total[0];
                        std::get<1>(std::get<0>(std::get<2>(v1073[v1074])))[1] = v1345.m_selectedSection.m_total[1];
                        std::get<1>(std::get<0>(std::get<2>(v1073[v1074])))[2] = v1345.m_selectedSection.m_total[2];
                        std::get<0>(std::get<0>(std::get<1>(std::get<2>(v1073[v1074])))) = v1345.m_value.m_fraction.m_numerator;
                        std::get<1>(std::get<0>(std::get<1>(std::get<2>(v1073[v1074])))) = v1345.m_value.m_fraction.m_denominator;
                        std::get<1>(std::get<1>(std::get<2>(v1073[v1074]))) = v1345.m_value.m_octave;
                        std::get<2>(std::get<1>(std::get<2>(v1073[v1074]))) = v1345.m_value.m_fractionOctaves;
                    }

                    [[maybe_unused]] unsigned char loop_v1346;
                    loop_v1346 = static_cast<unsigned char>(0ULL);
                    for (std::size_t v1347 = 0; v1347 < 6; ++v1347)
                    {
                        const std::int64_t v1348 = static_cast<std::int64_t>(input.m_config.m_time.m_period[v1347]);
                        const std::int64_t v1349 = CodegenInteger::FloorDiv(v95, v1348);
                        bool v1350;
                        size_t v1351;
                        if (input.m_config.m_time.m_rhythm[v1347].m_reset.m_present)
                        {
                            v1350 = true;
                            v1351 = input.m_config.m_time.m_period[input.m_config.m_time.m_rhythm[v1347].m_reset.m_value];
                        }
                        else
                        {
                            v1350 = false;
                            v1351 = size_t{};
                        }

                        size_t v1358;
                        if (v1350)
                        {
                            const size_t v1352 = (static_cast<size_t>(v1351) % static_cast<size_t>(input.m_config.m_time.m_period[v1347]));
                            const bool v1353 = (v1352 == 0);
                            bool v1354;
                            if (v1353)
                            {
                                v1354 = true;
                            }
                            else
                            {
                                v1354 = false;
                            }

                            const bool v1355 = (v1354 == true);
                            size_t v1357;
                            if (v1355)
                            {
                                const size_t v1356 = (static_cast<size_t>(v1351) / static_cast<size_t>(input.m_config.m_time.m_period[v1347]));
                                v1357 = v1356;
                            }
                            else
                            {
                                v1357 = 0;
                            }

                            v1358 = v1357;
                        }
                        else
                        {
                            v1358 = 0;
                        }

                        const bool v1359 = (0 < v1358);
                        std::int64_t v1363;
                        if (v1359)
                        {
                            const std::int64_t v1360 = static_cast<std::int64_t>(v1358);
                            const std::int64_t v1361 = CodegenInteger::FloorMod(v1349, v1360);
                            v1363 = v1361;
                        }
                        else
                        {
                            v1363 = v1349;
                        }

                        const std::int64_t v1364 = static_cast<std::int64_t>(input.m_config.m_time.m_rhythm[v1347].m_gates.m_size);
                        const std::int64_t v1365 = CodegenInteger::FloorMod(v1363, v1364);
                        const size_t v1366 = static_cast<size_t>(v1365);
                        const bool v1367 = (((((input.m_config.m_time.m_rhythm[v1347].m_gates.m_gate) >> v1366) & 1u) != 0) == true);
                        unsigned char v1370;
                        if (v1367)
                        {
                            const unsigned char v1368 = static_cast<unsigned char>((v1347 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v1347 : 0ULL) & 63ULL);
                            const unsigned char v1369 = (loop_v1346 | v1368);
                            v1370 = v1369;
                        }
                        else
                        {
                            v1370 = loop_v1346;
                        }

                        loop_v1346 = v1370;
                    }

                    std::array<std::tuple<size_t, size_t>, 3> v1371;
                    for (std::size_t v1372 = 0; v1372 < 3; ++v1372)
                    {
                        bool v1373;
                        size_t v1374;
                        if (input.m_config.m_arp.m_clock[v1372].m_present)
                        {
                            v1373 = true;
                            v1374 = input.m_config.m_arp.m_clock[v1372].m_value;
                        }
                        else
                        {
                            v1373 = false;
                            v1374 = size_t{};
                        }

                        size_t v1375;
                        if (v1373)
                        {
                            v1375 = v1374;
                        }
                        else
                        {
                            v1375 = 6;
                        }

                        bool v1376;
                        size_t v1377;
                        if (input.m_config.m_arp.m_reset[v1372].m_present)
                        {
                            v1376 = true;
                            v1377 = input.m_config.m_arp.m_reset[v1372].m_value;
                        }
                        else
                        {
                            v1376 = false;
                            v1377 = size_t{};
                        }

                        size_t v1378;
                        if (v1376)
                        {
                            v1378 = v1377;
                        }
                        else
                        {
                            v1378 = 6;
                        }

                        std::get<0>(v1371[v1372]) = v1375;
                        std::get<1>(v1371[v1372]) = v1378;
                    }

                    std::array<size_t, 3> v1379;
                    for (std::size_t v1380 = 0; v1380 < 3; ++v1380)
                    {
                        [[maybe_unused]] size_t loop_v1381;
                        loop_v1381 = v1380;
                        for (std::size_t v1382 = 0; v1382 < 3; ++v1382)
                        {
                            const bool v1383 = (v1382 < loop_v1381);
                            bool v1384;
                            if (v1383)
                            {
                                v1384 = true;
                            }
                            else
                            {
                                v1384 = false;
                            }

                            bool v1387;
                            if (v1384)
                            {
                                const bool v1385 = (std::get<0>(v1371[v1382]) == std::get<0>(v1371[v1380]));
                                bool v1386;
                                if (v1385)
                                {
                                    v1386 = true;
                                }
                                else
                                {
                                    v1386 = false;
                                }

                                v1387 = v1386;
                            }
                            else
                            {
                                v1387 = false;
                            }

                            bool v1390;
                            if (v1387)
                            {
                                const bool v1388 = (std::get<1>(v1371[v1382]) == std::get<1>(v1371[v1380]));
                                bool v1389;
                                if (v1388)
                                {
                                    v1389 = true;
                                }
                                else
                                {
                                    v1389 = false;
                                }

                                v1390 = v1389;
                            }
                            else
                            {
                                v1390 = false;
                            }

                            const bool v1391 = (v1390 == true);
                            size_t v1392;
                            if (v1391)
                            {
                                v1392 = v1382;
                            }
                            else
                            {
                                v1392 = loop_v1381;
                            }

                            loop_v1381 = v1392;
                        }

                        v1379[v1380] = loop_v1381;
                    }

                    std::array<std::tuple<size_t, std::int64_t>, 3> v1393;
                    for (std::size_t v1394 = 0; v1394 < 3; ++v1394)
                    {
                        const bool v1395 = (v1379[v1394] == v1394);
                        bool v1396;
                        if (v1395)
                        {
                            v1396 = true;
                        }
                        else
                        {
                            v1396 = false;
                        }

                        const bool v1397 = (v1396 == true);
                        size_t v1416;
                        std::int64_t v1417;
                        if (v1397)
                        {
                            size_t v1414;
                            std::int64_t v1415;
                            if (input.m_config.m_arp.m_clock[v1394].m_present)
                            {
                                const std::int64_t v1398 = static_cast<std::int64_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v1394].m_value]);
                                const std::int64_t v1399 = CodegenInteger::FloorDiv(v95, v1398);
                                bool v1400;
                                size_t v1401;
                                if (input.m_config.m_arp.m_reset[v1394].m_present)
                                {
                                    v1400 = true;
                                    v1401 = input.m_config.m_time.m_period[input.m_config.m_arp.m_reset[v1394].m_value];
                                }
                                else
                                {
                                    v1400 = false;
                                    v1401 = size_t{};
                                }

                                size_t v1408;
                                if (v1400)
                                {
                                    const size_t v1402 = (static_cast<size_t>(v1401) % static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v1394].m_value]));
                                    const bool v1403 = (v1402 == 0);
                                    bool v1404;
                                    if (v1403)
                                    {
                                        v1404 = true;
                                    }
                                    else
                                    {
                                        v1404 = false;
                                    }

                                    const bool v1405 = (v1404 == true);
                                    size_t v1407;
                                    if (v1405)
                                    {
                                        const size_t v1406 = (static_cast<size_t>(v1401) / static_cast<size_t>(input.m_config.m_time.m_period[input.m_config.m_arp.m_clock[v1394].m_value]));
                                        v1407 = v1406;
                                    }
                                    else
                                    {
                                        v1407 = 0;
                                    }

                                    v1408 = v1407;
                                }
                                else
                                {
                                    v1408 = 0;
                                }

                                const bool v1409 = (0 < v1408);
                                size_t v1412;
                                std::int64_t v1413;
                                if (v1409)
                                {
                                    const std::int64_t v1410 = static_cast<std::int64_t>(v1408);
                                    const std::int64_t v1411 = CodegenInteger::FloorMod(v1399, v1410);
                                    v1412 = v1408;
                                    v1413 = v1411;
                                }
                                else
                                {
                                    v1412 = v1408;
                                    v1413 = v1399;
                                }

                                v1414 = v1412;
                                v1415 = v1413;
                            }
                            else
                            {
                                v1414 = 0;
                                v1415 = static_cast<std::int64_t>(0LL);
                            }

                            v1416 = v1414;
                            v1417 = v1415;
                        }
                        else
                        {
                            v1416 = 0;
                            v1417 = static_cast<std::int64_t>(0LL);
                        }

                        std::get<0>(v1393[v1394]) = v1416;
                        std::get<1>(v1393[v1394]) = v1417;
                    }

                    std::array<std::tuple<std::tuple<std::int64_t, unsigned char, std::tuple<size_t, std::int64_t>>, double, std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, std::int64_t, double>>>, 9> v1418;
                    for (std::size_t v1419 = 0; v1419 < 9; ++v1419)
                    {
                        const size_t v1420 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                        const bool v1421 = !input.m_config.m_arp.m_clock[v1420].m_present;
                        const bool v1422 = (v1421 == true);
                        double v1686;
                        if (v1422)
                        {
                            const bool v1423 = (input.m_config.m_arp.m_settings[v1419].m_cycle == true);
                            double v1505;
                            if (v1423)
                            {
                                [[maybe_unused]] unsigned char loop_v1424;
                                loop_v1424 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1425 = 0; v1425 < 8; ++v1425)
                                {
                                    const bool v1426 = (((((input.m_config.m_arp.m_settings[v1419].m_rhythm.m_gate) >> v1425) & 1u) != 0) == true);
                                    unsigned char v1430;
                                    if (v1426)
                                    {
                                        const size_t v1427 = static_cast<size_t>(loop_v1424);
                                        const size_t v1428 = (static_cast<size_t>(v1427) + static_cast<size_t>(1));
                                        const unsigned char v1429 = static_cast<unsigned char>((static_cast<unsigned long long>(v1428)) & 127ULL);
                                        v1430 = v1429;
                                    }
                                    else
                                    {
                                        v1430 = loop_v1424;
                                    }

                                    loop_v1424 = v1430;
                                }

                                const size_t v1431 = static_cast<size_t>(loop_v1424);
                                const bool v1432 = (input.m_config.m_arp.m_settings[v1419].m_retro == true);
                                std::int64_t v1435;
                                if (v1432)
                                {
                                    const std::int64_t v1433 = static_cast<std::int64_t>(v1431);
                                    const std::int64_t v1434 = (static_cast<std::int64_t>(v1433) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                    v1435 = v1434;
                                }
                                else
                                {
                                    v1435 = static_cast<std::int64_t>(0LL);
                                }

                                const double v1436 = static_cast<double>(v1435);
                                const double v1437 = (v1436 * input.m_config.m_arp.m_settings[v1419].m_interval);
                                const double v1438 = (input.m_config.m_arp.m_settings[v1419].m_offset + v1437);
                                const double v1439 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                const double v1440 = (v1439 * input.m_config.m_arp.m_settings[v1419].m_pageInterval);
                                const double v1441 = (v1438 + v1440);
                                [[maybe_unused]] unsigned char loop_v1442;
                                loop_v1442 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1443 = 0; v1443 < 8; ++v1443)
                                {
                                    const bool v1444 = (((((input.m_config.m_arp.m_settings[v1419].m_rhythm.m_gate) >> v1443) & 1u) != 0) == true);
                                    unsigned char v1448;
                                    if (v1444)
                                    {
                                        const size_t v1445 = static_cast<size_t>(loop_v1442);
                                        const size_t v1446 = (static_cast<size_t>(v1445) + static_cast<size_t>(1));
                                        const unsigned char v1447 = static_cast<unsigned char>((static_cast<unsigned long long>(v1446)) & 127ULL);
                                        v1448 = v1447;
                                    }
                                    else
                                    {
                                        v1448 = loop_v1442;
                                    }

                                    loop_v1442 = v1448;
                                }

                                const size_t v1449 = static_cast<size_t>(loop_v1442);
                                const bool v1450 = (input.m_config.m_arp.m_settings[v1419].m_retro == true);
                                std::int64_t v1453;
                                if (v1450)
                                {
                                    const std::int64_t v1451 = static_cast<std::int64_t>(v1449);
                                    const std::int64_t v1452 = (static_cast<std::int64_t>(v1451) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                    v1453 = v1452;
                                }
                                else
                                {
                                    v1453 = static_cast<std::int64_t>(0LL);
                                }

                                const double v1454 = static_cast<double>(v1453);
                                const double v1455 = (v1454 * input.m_config.m_arp.m_settings[v1419].m_interval);
                                const double v1456 = (input.m_config.m_arp.m_settings[v1419].m_offset + v1455);
                                const double v1457 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                const double v1458 = (v1457 * input.m_config.m_arp.m_settings[v1419].m_pageInterval);
                                const double v1459 = (v1456 + v1458);
                                const double v1460 = (v1459 / 0x10000000000000p-51);
                                const double v1461 = std::floor(v1460);
                                const double v1462 = (0x10000000000000p-51 * v1461);
                                const double v1463 = (v1441 - v1462);
                                const bool v1464 = (1.0 < v1463);
                                double v1466;
                                if (v1464)
                                {
                                    const double v1465 = (0x10000000000000p-51 - v1463);
                                    v1466 = v1465;
                                }
                                else
                                {
                                    v1466 = v1463;
                                }

                                v1505 = v1466;
                            }
                            else
                            {
                                [[maybe_unused]] unsigned char loop_v1467;
                                loop_v1467 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1468 = 0; v1468 < 8; ++v1468)
                                {
                                    const bool v1469 = (((((input.m_config.m_arp.m_settings[v1419].m_rhythm.m_gate) >> v1468) & 1u) != 0) == true);
                                    unsigned char v1473;
                                    if (v1469)
                                    {
                                        const size_t v1470 = static_cast<size_t>(loop_v1467);
                                        const size_t v1471 = (static_cast<size_t>(v1470) + static_cast<size_t>(1));
                                        const unsigned char v1472 = static_cast<unsigned char>((static_cast<unsigned long long>(v1471)) & 127ULL);
                                        v1473 = v1472;
                                    }
                                    else
                                    {
                                        v1473 = loop_v1467;
                                    }

                                    loop_v1467 = v1473;
                                }

                                const size_t v1474 = static_cast<size_t>(loop_v1467);
                                const bool v1475 = (input.m_config.m_arp.m_settings[v1419].m_retro == true);
                                std::int64_t v1478;
                                if (v1475)
                                {
                                    const std::int64_t v1476 = static_cast<std::int64_t>(v1474);
                                    const std::int64_t v1477 = (static_cast<std::int64_t>(v1476) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                    v1478 = v1477;
                                }
                                else
                                {
                                    v1478 = static_cast<std::int64_t>(0LL);
                                }

                                const double v1479 = static_cast<double>(v1478);
                                const double v1480 = (v1479 * input.m_config.m_arp.m_settings[v1419].m_interval);
                                const double v1481 = (input.m_config.m_arp.m_settings[v1419].m_offset + v1480);
                                const double v1482 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                const double v1483 = (v1482 * input.m_config.m_arp.m_settings[v1419].m_pageInterval);
                                const double v1484 = (v1481 + v1483);
                                [[maybe_unused]] unsigned char loop_v1485;
                                loop_v1485 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1486 = 0; v1486 < 8; ++v1486)
                                {
                                    const bool v1487 = (((((input.m_config.m_arp.m_settings[v1419].m_rhythm.m_gate) >> v1486) & 1u) != 0) == true);
                                    unsigned char v1491;
                                    if (v1487)
                                    {
                                        const size_t v1488 = static_cast<size_t>(loop_v1485);
                                        const size_t v1489 = (static_cast<size_t>(v1488) + static_cast<size_t>(1));
                                        const unsigned char v1490 = static_cast<unsigned char>((static_cast<unsigned long long>(v1489)) & 127ULL);
                                        v1491 = v1490;
                                    }
                                    else
                                    {
                                        v1491 = loop_v1485;
                                    }

                                    loop_v1485 = v1491;
                                }

                                const size_t v1492 = static_cast<size_t>(loop_v1485);
                                const bool v1493 = (input.m_config.m_arp.m_settings[v1419].m_retro == true);
                                std::int64_t v1496;
                                if (v1493)
                                {
                                    const std::int64_t v1494 = static_cast<std::int64_t>(v1492);
                                    const std::int64_t v1495 = (static_cast<std::int64_t>(v1494) - static_cast<std::int64_t>(static_cast<std::int64_t>(0LL)));
                                    v1496 = v1495;
                                }
                                else
                                {
                                    v1496 = static_cast<std::int64_t>(0LL);
                                }

                                const double v1497 = static_cast<double>(v1496);
                                const double v1498 = (v1497 * input.m_config.m_arp.m_settings[v1419].m_interval);
                                const double v1499 = (input.m_config.m_arp.m_settings[v1419].m_offset + v1498);
                                const double v1500 = static_cast<double>(static_cast<std::int64_t>(0LL));
                                const double v1501 = (v1500 * input.m_config.m_arp.m_settings[v1419].m_pageInterval);
                                const double v1502 = (v1499 + v1501);
                                const double v1503 = std::floor(v1502);
                                const double v1504 = (v1484 - v1503);
                                v1505 = v1504;
                            }

                            const bool v1506 = (input.m_config.m_arp.m_settings[v1419].m_invert == true);
                            double v1508;
                            if (v1506)
                            {
                                const double v1507 = (1.0 - v1505);
                                v1508 = v1507;
                            }
                            else
                            {
                                v1508 = v1505;
                            }

                            const double v1509 = (input.m_config.m_arp.m_settings[v1419].m_max - input.m_config.m_arp.m_settings[v1419].m_min);
                            const double v1510 = (v1508 * v1509);
                            const double v1511 = (input.m_config.m_arp.m_settings[v1419].m_min + v1510);
                            v1686 = v1511;
                        }
                        else
                        {
                            const std::int64_t v1512 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v1419].m_rhythm.m_size);
                            const size_t v1513 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                            const std::int64_t v1514 = CodegenInteger::FloorMod(std::get<1>(v1393[v1379[v1513]]), v1512);
                            const size_t v1515 = static_cast<size_t>(v1514);
                            const std::int64_t v1516 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v1419].m_rhythm.m_size);
                            const size_t v1517 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                            const std::int64_t v1518 = CodegenInteger::FloorDiv(std::get<1>(v1393[v1379[v1517]]), v1516);
                            [[maybe_unused]] unsigned char loop_v1519;
                            loop_v1519 = static_cast<unsigned char>(0ULL);
                            for (std::size_t v1520 = 0; v1520 < 8; ++v1520)
                            {
                                const bool v1521 = (v1520 <= v1515);
                                bool v1522;
                                if (v1521)
                                {
                                    v1522 = true;
                                }
                                else
                                {
                                    v1522 = false;
                                }

                                bool v1523;
                                if (v1522)
                                {
                                    v1523 = ((((input.m_config.m_arp.m_settings[v1419].m_rhythm.m_gate) >> v1520) & 1u) != 0);
                                }
                                else
                                {
                                    v1523 = false;
                                }

                                const bool v1524 = (v1523 == true);
                                unsigned char v1528;
                                if (v1524)
                                {
                                    const size_t v1525 = static_cast<size_t>(loop_v1519);
                                    const size_t v1526 = (static_cast<size_t>(v1525) + static_cast<size_t>(1));
                                    const unsigned char v1527 = static_cast<unsigned char>((static_cast<unsigned long long>(v1526)) & 127ULL);
                                    v1528 = v1527;
                                }
                                else
                                {
                                    v1528 = loop_v1519;
                                }

                                loop_v1519 = v1528;
                            }

                            const size_t v1529 = static_cast<size_t>(loop_v1519);
                            const std::int64_t v1530 = static_cast<std::int64_t>(v1529);
                            const std::int64_t v1531 = (static_cast<std::int64_t>(v1530) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                            const bool v1532 = (((((input.m_config.m_arp.m_settings[v1419].m_rhythm.m_gate) >> v1515) & 1u) != 0) == true);
                            std::int64_t v1595;
                            std::int64_t v1596;
                            if (v1532)
                            {
                                v1595 = v1518;
                                v1596 = v1531;
                            }
                            else
                            {
                                const size_t v1533 = (static_cast<size_t>(2) * static_cast<size_t>(input.m_config.m_arp.m_settings[v1419].m_rhythm.m_size));
                                const size_t v1534 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                                const bool v1535 = (std::get<0>(v1393[v1379[v1534]]) == 0);
                                bool v1536;
                                if (v1535)
                                {
                                    v1536 = true;
                                }
                                else
                                {
                                    v1536 = false;
                                }

                                const bool v1537 = (v1536 == true);
                                size_t v1542;
                                if (v1537)
                                {
                                    v1542 = input.m_config.m_arp.m_settings[v1419].m_rhythm.m_size;
                                }
                                else
                                {
                                    const size_t v1538 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                                    const bool v1539 = (v1533 <= std::get<0>(v1393[v1379[v1538]]));
                                    size_t v1541;
                                    if (v1539)
                                    {
                                        v1541 = v1533;
                                    }
                                    else
                                    {
                                        const size_t v1540 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                                        v1541 = std::get<0>(v1393[v1379[v1540]]);
                                    }

                                    v1542 = v1541;
                                }

                                struct loop_v1543_Type
                                {
                                    size_t m_rhythmSlot;
                                    std::int64_t m_motivePosition;
                                    std::int64_t m_noteIndex;
                                };

                                [[maybe_unused]] loop_v1543_Type loop_v1543;
                                loop_v1543.m_rhythmSlot = v1515;
                                loop_v1543.m_motivePosition = static_cast<std::int64_t>(0LL);
                                loop_v1543.m_noteIndex = static_cast<std::int64_t>(0LL);
                                for (std::size_t v1544 = 0; v1544 < 15; ++v1544)
                                {
                                    const size_t v1545 = (static_cast<size_t>(15) - static_cast<size_t>(v1544));
                                    const bool v1546 = (v1545 < v1542);
                                    size_t v1591;
                                    std::int64_t v1592;
                                    std::int64_t v1593;
                                    if (v1546)
                                    {
                                        const std::int64_t v1547 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v1419].m_rhythm.m_size);
                                        const std::int64_t v1548 = static_cast<std::int64_t>(v1545);
                                        const size_t v1549 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                                        const std::int64_t v1550 = (static_cast<std::int64_t>(std::get<1>(v1393[v1379[v1549]])) - static_cast<std::int64_t>(v1548));
                                        const size_t v1551 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                                        const bool v1552 = (0 < std::get<0>(v1393[v1379[v1551]]));
                                        std::int64_t v1558;
                                        if (v1552)
                                        {
                                            const bool v1553 = (v1550 < static_cast<std::int64_t>(0LL));
                                            std::int64_t v1557;
                                            if (v1553)
                                            {
                                                const size_t v1554 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                                                const std::int64_t v1555 = static_cast<std::int64_t>(std::get<0>(v1393[v1379[v1554]]));
                                                const std::int64_t v1556 = (static_cast<std::int64_t>(v1550) + static_cast<std::int64_t>(v1555));
                                                v1557 = v1556;
                                            }
                                            else
                                            {
                                                v1557 = v1550;
                                            }

                                            v1558 = v1557;
                                        }
                                        else
                                        {
                                            v1558 = v1550;
                                        }

                                        const std::int64_t v1559 = CodegenInteger::FloorMod(v1558, v1547);
                                        const size_t v1560 = static_cast<size_t>(v1559);
                                        const std::int64_t v1561 = static_cast<std::int64_t>(input.m_config.m_arp.m_settings[v1419].m_rhythm.m_size);
                                        const std::int64_t v1562 = static_cast<std::int64_t>(v1545);
                                        const size_t v1563 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                                        const std::int64_t v1564 = (static_cast<std::int64_t>(std::get<1>(v1393[v1379[v1563]])) - static_cast<std::int64_t>(v1562));
                                        const size_t v1565 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                                        const bool v1566 = (0 < std::get<0>(v1393[v1379[v1565]]));
                                        std::int64_t v1572;
                                        if (v1566)
                                        {
                                            const bool v1567 = (v1564 < static_cast<std::int64_t>(0LL));
                                            std::int64_t v1571;
                                            if (v1567)
                                            {
                                                const size_t v1568 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                                                const std::int64_t v1569 = static_cast<std::int64_t>(std::get<0>(v1393[v1379[v1568]]));
                                                const std::int64_t v1570 = (static_cast<std::int64_t>(v1564) + static_cast<std::int64_t>(v1569));
                                                v1571 = v1570;
                                            }
                                            else
                                            {
                                                v1571 = v1564;
                                            }

                                            v1572 = v1571;
                                        }
                                        else
                                        {
                                            v1572 = v1564;
                                        }

                                        const std::int64_t v1573 = CodegenInteger::FloorDiv(v1572, v1561);
                                        [[maybe_unused]] unsigned char loop_v1574;
                                        loop_v1574 = static_cast<unsigned char>(0ULL);
                                        for (std::size_t v1575 = 0; v1575 < 8; ++v1575)
                                        {
                                            const bool v1576 = (v1575 <= v1560);
                                            bool v1577;
                                            if (v1576)
                                            {
                                                v1577 = true;
                                            }
                                            else
                                            {
                                                v1577 = false;
                                            }

                                            bool v1578;
                                            if (v1577)
                                            {
                                                v1578 = ((((input.m_config.m_arp.m_settings[v1419].m_rhythm.m_gate) >> v1575) & 1u) != 0);
                                            }
                                            else
                                            {
                                                v1578 = false;
                                            }

                                            const bool v1579 = (v1578 == true);
                                            unsigned char v1583;
                                            if (v1579)
                                            {
                                                const size_t v1580 = static_cast<size_t>(loop_v1574);
                                                const size_t v1581 = (static_cast<size_t>(v1580) + static_cast<size_t>(1));
                                                const unsigned char v1582 = static_cast<unsigned char>((static_cast<unsigned long long>(v1581)) & 127ULL);
                                                v1583 = v1582;
                                            }
                                            else
                                            {
                                                v1583 = loop_v1574;
                                            }

                                            loop_v1574 = v1583;
                                        }

                                        const size_t v1584 = static_cast<size_t>(loop_v1574);
                                        const std::int64_t v1585 = static_cast<std::int64_t>(v1584);
                                        const std::int64_t v1586 = (static_cast<std::int64_t>(v1585) - static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                        const bool v1587 = (((((input.m_config.m_arp.m_settings[v1419].m_rhythm.m_gate) >> v1560) & 1u) != 0) == true);
                                        size_t v1588;
                                        std::int64_t v1589;
                                        std::int64_t v1590;
                                        if (v1587)
                                        {
                                            v1588 = v1560;
                                            v1589 = v1573;
                                            v1590 = v1586;
                                        }
                                        else
                                        {
                                            v1588 = loop_v1543.m_rhythmSlot;
                                            v1589 = loop_v1543.m_motivePosition;
                                            v1590 = loop_v1543.m_noteIndex;
                                        }

                                        v1591 = v1588;
                                        v1592 = v1589;
                                        v1593 = v1590;
                                    }
                                    else
                                    {
                                        v1591 = loop_v1543.m_rhythmSlot;
                                        v1592 = loop_v1543.m_motivePosition;
                                        v1593 = loop_v1543.m_noteIndex;
                                    }

                                    loop_v1543.m_rhythmSlot = v1591;
                                    loop_v1543.m_motivePosition = v1592;
                                    loop_v1543.m_noteIndex = v1593;
                                }

                                v1595 = loop_v1543.m_motivePosition;
                                v1596 = loop_v1543.m_noteIndex;
                            }

                            const bool v1597 = (input.m_config.m_arp.m_settings[v1419].m_cycle == true);
                            double v1679;
                            if (v1597)
                            {
                                [[maybe_unused]] unsigned char loop_v1598;
                                loop_v1598 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1599 = 0; v1599 < 8; ++v1599)
                                {
                                    const bool v1600 = (((((input.m_config.m_arp.m_settings[v1419].m_rhythm.m_gate) >> v1599) & 1u) != 0) == true);
                                    unsigned char v1604;
                                    if (v1600)
                                    {
                                        const size_t v1601 = static_cast<size_t>(loop_v1598);
                                        const size_t v1602 = (static_cast<size_t>(v1601) + static_cast<size_t>(1));
                                        const unsigned char v1603 = static_cast<unsigned char>((static_cast<unsigned long long>(v1602)) & 127ULL);
                                        v1604 = v1603;
                                    }
                                    else
                                    {
                                        v1604 = loop_v1598;
                                    }

                                    loop_v1598 = v1604;
                                }

                                const size_t v1605 = static_cast<size_t>(loop_v1598);
                                const bool v1606 = (input.m_config.m_arp.m_settings[v1419].m_retro == true);
                                std::int64_t v1609;
                                if (v1606)
                                {
                                    const std::int64_t v1607 = static_cast<std::int64_t>(v1605);
                                    const std::int64_t v1608 = (static_cast<std::int64_t>(v1607) - static_cast<std::int64_t>(v1596));
                                    v1609 = v1608;
                                }
                                else
                                {
                                    v1609 = v1596;
                                }

                                const double v1610 = static_cast<double>(v1609);
                                const double v1611 = (v1610 * input.m_config.m_arp.m_settings[v1419].m_interval);
                                const double v1612 = (input.m_config.m_arp.m_settings[v1419].m_offset + v1611);
                                const double v1613 = static_cast<double>(v1595);
                                const double v1614 = (v1613 * input.m_config.m_arp.m_settings[v1419].m_pageInterval);
                                const double v1615 = (v1612 + v1614);
                                [[maybe_unused]] unsigned char loop_v1616;
                                loop_v1616 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1617 = 0; v1617 < 8; ++v1617)
                                {
                                    const bool v1618 = (((((input.m_config.m_arp.m_settings[v1419].m_rhythm.m_gate) >> v1617) & 1u) != 0) == true);
                                    unsigned char v1622;
                                    if (v1618)
                                    {
                                        const size_t v1619 = static_cast<size_t>(loop_v1616);
                                        const size_t v1620 = (static_cast<size_t>(v1619) + static_cast<size_t>(1));
                                        const unsigned char v1621 = static_cast<unsigned char>((static_cast<unsigned long long>(v1620)) & 127ULL);
                                        v1622 = v1621;
                                    }
                                    else
                                    {
                                        v1622 = loop_v1616;
                                    }

                                    loop_v1616 = v1622;
                                }

                                const size_t v1623 = static_cast<size_t>(loop_v1616);
                                const bool v1624 = (input.m_config.m_arp.m_settings[v1419].m_retro == true);
                                std::int64_t v1627;
                                if (v1624)
                                {
                                    const std::int64_t v1625 = static_cast<std::int64_t>(v1623);
                                    const std::int64_t v1626 = (static_cast<std::int64_t>(v1625) - static_cast<std::int64_t>(v1596));
                                    v1627 = v1626;
                                }
                                else
                                {
                                    v1627 = v1596;
                                }

                                const double v1628 = static_cast<double>(v1627);
                                const double v1629 = (v1628 * input.m_config.m_arp.m_settings[v1419].m_interval);
                                const double v1630 = (input.m_config.m_arp.m_settings[v1419].m_offset + v1629);
                                const double v1631 = static_cast<double>(v1595);
                                const double v1632 = (v1631 * input.m_config.m_arp.m_settings[v1419].m_pageInterval);
                                const double v1633 = (v1630 + v1632);
                                const double v1634 = (v1633 / 0x10000000000000p-51);
                                const double v1635 = std::floor(v1634);
                                const double v1636 = (0x10000000000000p-51 * v1635);
                                const double v1637 = (v1615 - v1636);
                                const bool v1638 = (1.0 < v1637);
                                double v1640;
                                if (v1638)
                                {
                                    const double v1639 = (0x10000000000000p-51 - v1637);
                                    v1640 = v1639;
                                }
                                else
                                {
                                    v1640 = v1637;
                                }

                                v1679 = v1640;
                            }
                            else
                            {
                                [[maybe_unused]] unsigned char loop_v1641;
                                loop_v1641 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1642 = 0; v1642 < 8; ++v1642)
                                {
                                    const bool v1643 = (((((input.m_config.m_arp.m_settings[v1419].m_rhythm.m_gate) >> v1642) & 1u) != 0) == true);
                                    unsigned char v1647;
                                    if (v1643)
                                    {
                                        const size_t v1644 = static_cast<size_t>(loop_v1641);
                                        const size_t v1645 = (static_cast<size_t>(v1644) + static_cast<size_t>(1));
                                        const unsigned char v1646 = static_cast<unsigned char>((static_cast<unsigned long long>(v1645)) & 127ULL);
                                        v1647 = v1646;
                                    }
                                    else
                                    {
                                        v1647 = loop_v1641;
                                    }

                                    loop_v1641 = v1647;
                                }

                                const size_t v1648 = static_cast<size_t>(loop_v1641);
                                const bool v1649 = (input.m_config.m_arp.m_settings[v1419].m_retro == true);
                                std::int64_t v1652;
                                if (v1649)
                                {
                                    const std::int64_t v1650 = static_cast<std::int64_t>(v1648);
                                    const std::int64_t v1651 = (static_cast<std::int64_t>(v1650) - static_cast<std::int64_t>(v1596));
                                    v1652 = v1651;
                                }
                                else
                                {
                                    v1652 = v1596;
                                }

                                const double v1653 = static_cast<double>(v1652);
                                const double v1654 = (v1653 * input.m_config.m_arp.m_settings[v1419].m_interval);
                                const double v1655 = (input.m_config.m_arp.m_settings[v1419].m_offset + v1654);
                                const double v1656 = static_cast<double>(v1595);
                                const double v1657 = (v1656 * input.m_config.m_arp.m_settings[v1419].m_pageInterval);
                                const double v1658 = (v1655 + v1657);
                                [[maybe_unused]] unsigned char loop_v1659;
                                loop_v1659 = static_cast<unsigned char>(0ULL);
                                for (std::size_t v1660 = 0; v1660 < 8; ++v1660)
                                {
                                    const bool v1661 = (((((input.m_config.m_arp.m_settings[v1419].m_rhythm.m_gate) >> v1660) & 1u) != 0) == true);
                                    unsigned char v1665;
                                    if (v1661)
                                    {
                                        const size_t v1662 = static_cast<size_t>(loop_v1659);
                                        const size_t v1663 = (static_cast<size_t>(v1662) + static_cast<size_t>(1));
                                        const unsigned char v1664 = static_cast<unsigned char>((static_cast<unsigned long long>(v1663)) & 127ULL);
                                        v1665 = v1664;
                                    }
                                    else
                                    {
                                        v1665 = loop_v1659;
                                    }

                                    loop_v1659 = v1665;
                                }

                                const size_t v1666 = static_cast<size_t>(loop_v1659);
                                const bool v1667 = (input.m_config.m_arp.m_settings[v1419].m_retro == true);
                                std::int64_t v1670;
                                if (v1667)
                                {
                                    const std::int64_t v1668 = static_cast<std::int64_t>(v1666);
                                    const std::int64_t v1669 = (static_cast<std::int64_t>(v1668) - static_cast<std::int64_t>(v1596));
                                    v1670 = v1669;
                                }
                                else
                                {
                                    v1670 = v1596;
                                }

                                const double v1671 = static_cast<double>(v1670);
                                const double v1672 = (v1671 * input.m_config.m_arp.m_settings[v1419].m_interval);
                                const double v1673 = (input.m_config.m_arp.m_settings[v1419].m_offset + v1672);
                                const double v1674 = static_cast<double>(v1595);
                                const double v1675 = (v1674 * input.m_config.m_arp.m_settings[v1419].m_pageInterval);
                                const double v1676 = (v1673 + v1675);
                                const double v1677 = std::floor(v1676);
                                const double v1678 = (v1658 - v1677);
                                v1679 = v1678;
                            }

                            const bool v1680 = (input.m_config.m_arp.m_settings[v1419].m_invert == true);
                            double v1682;
                            if (v1680)
                            {
                                const double v1681 = (1.0 - v1679);
                                v1682 = v1681;
                            }
                            else
                            {
                                v1682 = v1679;
                            }

                            const double v1683 = (input.m_config.m_arp.m_settings[v1419].m_max - input.m_config.m_arp.m_settings[v1419].m_min);
                            const double v1684 = (v1682 * v1683);
                            const double v1685 = (input.m_config.m_arp.m_settings[v1419].m_min + v1684);
                            v1686 = v1685;
                        }

                        const size_t v1687 = (static_cast<size_t>(v1419) / static_cast<size_t>(3));
                        [[maybe_unused]] const auto v1688 = SelectNonagonPitch::EvaluateFields(input.m_config.m_harmonic, v1419, loop_v1346, v1686);
                        std::get<0>(std::get<0>(v1418[v1419])) = v95;
                        std::get<1>(std::get<0>(v1418[v1419])) = loop_v1346;
                        std::get<0>(std::get<2>(std::get<0>(v1418[v1419]))) = std::get<0>(v1393[v1379[v1687]]);
                        std::get<1>(std::get<2>(std::get<0>(v1418[v1419]))) = std::get<1>(v1393[v1379[v1687]]);
                        std::get<1>(v1418[v1419]) = v1686;
                        std::get<0>(std::get<0>(std::get<2>(v1418[v1419])))[0] = v1688.m_selectedSection.m_high[0];
                        std::get<0>(std::get<0>(std::get<2>(v1418[v1419])))[1] = v1688.m_selectedSection.m_high[1];
                        std::get<0>(std::get<0>(std::get<2>(v1418[v1419])))[2] = v1688.m_selectedSection.m_high[2];
                        std::get<1>(std::get<0>(std::get<2>(v1418[v1419])))[0] = v1688.m_selectedSection.m_total[0];
                        std::get<1>(std::get<0>(std::get<2>(v1418[v1419])))[1] = v1688.m_selectedSection.m_total[1];
                        std::get<1>(std::get<0>(std::get<2>(v1418[v1419])))[2] = v1688.m_selectedSection.m_total[2];
                        std::get<0>(std::get<0>(std::get<1>(std::get<2>(v1418[v1419])))) = v1688.m_value.m_fraction.m_numerator;
                        std::get<1>(std::get<0>(std::get<1>(std::get<2>(v1418[v1419])))) = v1688.m_value.m_fraction.m_denominator;
                        std::get<1>(std::get<1>(std::get<2>(v1418[v1419]))) = v1688.m_value.m_octave;
                        std::get<2>(std::get<1>(std::get<2>(v1418[v1419]))) = v1688.m_value.m_fractionOctaves;
                    }

                    const size_t v1689 = (static_cast<size_t>(0) / static_cast<size_t>(3));
                    bool v1692;
                    if (input.m_routing.m_unisonMaster[v1689].m_present)
                    {
                        v1692 = true;
                    }
                    else
                    {
                        v1692 = false;
                    }

                    if (v1692)
                    {
                    }
                    else
                    {
                    }

                    const size_t v1695 = (static_cast<size_t>(1) / static_cast<size_t>(3));
                    bool v1698;
                    if (input.m_routing.m_unisonMaster[v1695].m_present)
                    {
                        v1698 = true;
                    }
                    else
                    {
                        v1698 = false;
                    }

                    if (v1698)
                    {
                    }
                    else
                    {
                    }

                    const size_t v1701 = (static_cast<size_t>(2) / static_cast<size_t>(3));
                    bool v1704;
                    if (input.m_routing.m_unisonMaster[v1701].m_present)
                    {
                        v1704 = true;
                    }
                    else
                    {
                        v1704 = false;
                    }

                    if (v1704)
                    {
                    }
                    else
                    {
                    }

                    const size_t v1707 = (static_cast<size_t>(3) / static_cast<size_t>(3));
                    bool v1710;
                    if (input.m_routing.m_unisonMaster[v1707].m_present)
                    {
                        v1710 = true;
                    }
                    else
                    {
                        v1710 = false;
                    }

                    if (v1710)
                    {
                    }
                    else
                    {
                    }

                    const size_t v1713 = (static_cast<size_t>(4) / static_cast<size_t>(3));
                    bool v1716;
                    if (input.m_routing.m_unisonMaster[v1713].m_present)
                    {
                        v1716 = true;
                    }
                    else
                    {
                        v1716 = false;
                    }

                    if (v1716)
                    {
                    }
                    else
                    {
                    }

                    const size_t v1719 = (static_cast<size_t>(5) / static_cast<size_t>(3));
                    bool v1722;
                    if (input.m_routing.m_unisonMaster[v1719].m_present)
                    {
                        v1722 = true;
                    }
                    else
                    {
                        v1722 = false;
                    }

                    if (v1722)
                    {
                    }
                    else
                    {
                    }

                    const size_t v1725 = (static_cast<size_t>(6) / static_cast<size_t>(3));
                    bool v1728;
                    if (input.m_routing.m_unisonMaster[v1725].m_present)
                    {
                        v1728 = true;
                    }
                    else
                    {
                        v1728 = false;
                    }

                    if (v1728)
                    {
                    }
                    else
                    {
                    }

                    const size_t v1731 = (static_cast<size_t>(7) / static_cast<size_t>(3));
                    bool v1734;
                    if (input.m_routing.m_unisonMaster[v1731].m_present)
                    {
                        v1734 = true;
                    }
                    else
                    {
                        v1734 = false;
                    }

                    if (v1734)
                    {
                    }
                    else
                    {
                    }

                    const size_t v1737 = (static_cast<size_t>(8) / static_cast<size_t>(3));
                    bool v1740;
                    if (input.m_routing.m_unisonMaster[v1737].m_present)
                    {
                        v1740 = true;
                    }
                    else
                    {
                        v1740 = false;
                    }

                    if (v1740)
                    {
                    }
                    else
                    {
                    }

                    bool v1743;
                    if (((((v995) >> input.m_voice) & 1u) != 0))
                    {
                        v1743 = true;
                    }
                    else
                    {
                        v1743 = false;
                    }

                    bool v1745;
                    if (v1743)
                    {
                        const bool v1744 = !((((input.m_routing.m_muted) >> input.m_voice) & 1u) != 0);
                        v1745 = v1744;
                    }
                    else
                    {
                        v1745 = false;
                    }

                    const bool v1746 = (v1745 == true);
                    bool v1750;
                    double v1751;
                    if (v1746)
                    {
                        const double v1747 = static_cast<double>(v58);
                        const double v1748 = (v1747 * v28);
                        const double v1749 = (v1748 + input.m_duration);
                        v1750 = true;
                        v1751 = v1749;
                    }
                    else
                    {
                        v1750 = false;
                        v1751 = double{};
                    }

                    v1752 = v1750;
                    v1753 = v1751;
                }
                else
                {
                    v1752 = false;
                    v1753 = double{};
                }

                v1754 = v1752;
                v1755 = v1753;
            }

            v1756 = v1754;
            v1757 = v1755;
        }
        else
        {
            v1756 = false;
            v1757 = double{};
        }

        Output output;
        output.m_present = v1756;
        output.m_value = v1757;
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
