#pragma once

// Generated from Nonagon.Runtime.window. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct NonagonMelodyWindow
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Output
    {
        std::int64_t m_start;
        std::int64_t m_endExclusive;
        struct
        {
            bool m_present;
            size_t m_value;
        } m_alignedPeriod{};

    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        std::array<std::tuple<bool, size_t>, 6> v0;
        for (std::size_t v1 = 0; v1 < 6; ++v1)
        {
            const bool v2 = (((static_cast<unsigned long long>(input.m_lens) >> v1) & 1u) != 0);
            const bool v3 = (v2 == true);
            bool v70;
            size_t v71;
            if (v3)
            {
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

                const bool v13 = (v12 == 0);
                bool v14;
                if (v13)
                {
                    v14 = true;
                }
                else
                {
                    v14 = false;
                }

                const bool v15 = (v14 == true);
                size_t v16;
                if (v15)
                {
                    v16 = input.m_time.m_rhythm[v1].m_gates.m_size;
                }
                else
                {
                    v16 = v12;
                }

                const bool v17 = (v16 < input.m_time.m_rhythm[v1].m_gates.m_size);
                size_t v18;
                if (v17)
                {
                    v18 = v16;
                }
                else
                {
                    v18 = input.m_time.m_rhythm[v1].m_gates.m_size;
                }

                [[maybe_unused]] bool loop_v19;
                loop_v19 = true;
                for (std::size_t v20 = 0; v20 < v18; ++v20)
                {
                    bool v23;
                    if (loop_v19)
                    {
                        const bool v21 = (((((input.m_time.m_rhythm[v1].m_gates.m_gate) >> v20) & 1u) != 0) == ((((input.m_time.m_rhythm[v1].m_gates.m_gate) >> 0) & 1u) != 0));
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
                    else
                    {
                        v23 = false;
                    }

                    loop_v19 = v23;
                }

                const bool v24 = (loop_v19 == true);
                bool v68;
                size_t v69;
                if (v24)
                {
                    v68 = true;
                    v69 = 1;
                }
                else
                {
                    const size_t v25 = (static_cast<size_t>(256) / static_cast<size_t>(input.m_time.m_period[v1]));
                    const bool v26 = (v16 < v25);
                    size_t v28;
                    if (v26)
                    {
                        v28 = v16;
                    }
                    else
                    {
                        const size_t v27 = (static_cast<size_t>(256) / static_cast<size_t>(input.m_time.m_period[v1]));
                        v28 = v27;
                    }

                    struct loop_v29_Type
                    {
                        bool m_present;
                        size_t m_value;
                    };

                    [[maybe_unused]] loop_v29_Type loop_v29;
                    loop_v29.m_present = false;
                    loop_v29.m_value = size_t{};
                    for (std::size_t v30 = 0; v30 < v28; ++v30)
                    {
                        const bool v31 = (loop_v29.m_present == true);
                        bool v66;
                        size_t v67;
                        if (v31)
                        {
                            v66 = loop_v29.m_present;
                            v67 = loop_v29.m_value;
                        }
                        else
                        {
                            const size_t v32 = (static_cast<size_t>(v30) + static_cast<size_t>(1));
                            const size_t v33 = (static_cast<size_t>(v16) % static_cast<size_t>(v32));
                            const bool v34 = (v33 == 0);
                            bool v35;
                            if (v34)
                            {
                                v35 = true;
                            }
                            else
                            {
                                v35 = false;
                            }

                            const bool v36 = (v35 == true);
                            bool v64;
                            size_t v65;
                            if (v36)
                            {
                                const size_t v37 = std::gcd<size_t, size_t>(input.m_time.m_rhythm[v1].m_gates.m_size, v32);
                                const size_t v38 = (static_cast<size_t>(input.m_time.m_rhythm[v1].m_gates.m_size) * static_cast<size_t>(v32));
                                const size_t v39 = (static_cast<size_t>(v38) / static_cast<size_t>(v37));
                                const bool v40 = (v16 < v39);
                                size_t v44;
                                if (v40)
                                {
                                    v44 = v16;
                                }
                                else
                                {
                                    const size_t v41 = std::gcd<size_t, size_t>(input.m_time.m_rhythm[v1].m_gates.m_size, v32);
                                    const size_t v42 = (static_cast<size_t>(input.m_time.m_rhythm[v1].m_gates.m_size) * static_cast<size_t>(v32));
                                    const size_t v43 = (static_cast<size_t>(v42) / static_cast<size_t>(v41));
                                    v44 = v43;
                                }

                                [[maybe_unused]] bool loop_v45;
                                loop_v45 = true;
                                for (std::size_t v46 = 0; v46 < v44; ++v46)
                                {
                                    bool v55;
                                    if (loop_v45)
                                    {
                                        const bool v47 = (v46 < v32);
                                        bool v48;
                                        if (v47)
                                        {
                                            v48 = true;
                                        }
                                        else
                                        {
                                            v48 = false;
                                        }

                                        bool v54;
                                        if (v48)
                                        {
                                            v54 = true;
                                        }
                                        else
                                        {
                                            const size_t v49 = (static_cast<size_t>(v46) % static_cast<size_t>(input.m_time.m_rhythm[v1].m_gates.m_size));
                                            const size_t v50 = (static_cast<size_t>(v46) % static_cast<size_t>(v32));
                                            const size_t v51 = (static_cast<size_t>(v50) % static_cast<size_t>(input.m_time.m_rhythm[v1].m_gates.m_size));
                                            const bool v52 = (((((input.m_time.m_rhythm[v1].m_gates.m_gate) >> v49) & 1u) != 0) == ((((input.m_time.m_rhythm[v1].m_gates.m_gate) >> v51) & 1u) != 0));
                                            bool v53;
                                            if (v52)
                                            {
                                                v53 = true;
                                            }
                                            else
                                            {
                                                v53 = false;
                                            }

                                            v54 = v53;
                                        }

                                        v55 = v54;
                                    }
                                    else
                                    {
                                        v55 = false;
                                    }

                                    loop_v45 = v55;
                                }

                                const bool v56 = (loop_v45 == true);
                                bool v62;
                                size_t v63;
                                if (v56)
                                {
                                    const size_t v57 = (static_cast<size_t>(256) / static_cast<size_t>(v32));
                                    const bool v58 = (input.m_time.m_period[v1] <= v57);
                                    bool v60;
                                    size_t v61;
                                    if (v58)
                                    {
                                        const size_t v59 = (static_cast<size_t>(input.m_time.m_period[v1]) * static_cast<size_t>(v32));
                                        v60 = true;
                                        v61 = v59;
                                    }
                                    else
                                    {
                                        v60 = false;
                                        v61 = size_t{};
                                    }

                                    v62 = v60;
                                    v63 = v61;
                                }
                                else
                                {
                                    v62 = false;
                                    v63 = size_t{};
                                }

                                v64 = v62;
                                v65 = v63;
                            }
                            else
                            {
                                v64 = false;
                                v65 = size_t{};
                            }

                            v66 = v64;
                            v67 = v65;
                        }

                        loop_v29.m_present = v66;
                        loop_v29.m_value = v67;
                    }

                    v68 = loop_v29.m_present;
                    v69 = loop_v29.m_value;
                }

                v70 = v68;
                v71 = v69;
            }
            else
            {
                v70 = true;
                v71 = 1;
            }

            std::get<0>(v0[v1]) = v70;
            std::get<1>(v0[v1]) = v71;
        }

        struct loop_v72_Type
        {
            bool m_present;
            size_t m_value;
        };

        [[maybe_unused]] loop_v72_Type loop_v72;
        loop_v72.m_present = true;
        loop_v72.m_value = 1;
        for (std::size_t v73 = 0; v73 < 6; ++v73)
        {
            bool v83;
            size_t v84;
            if (loop_v72.m_present)
            {
                bool v81;
                size_t v82;
                if (std::get<0>(v0[v73]))
                {
                    const size_t v74 = std::gcd<size_t, size_t>(loop_v72.m_value, std::get<1>(v0[v73]));
                    const size_t v75 = (static_cast<size_t>(loop_v72.m_value) / static_cast<size_t>(v74));
                    const size_t v76 = (static_cast<size_t>(256) / static_cast<size_t>(std::get<1>(v0[v73])));
                    const bool v77 = (v75 <= v76);
                    bool v79;
                    size_t v80;
                    if (v77)
                    {
                        const size_t v78 = (static_cast<size_t>(v75) * static_cast<size_t>(std::get<1>(v0[v73])));
                        v79 = true;
                        v80 = v78;
                    }
                    else
                    {
                        v79 = false;
                        v80 = size_t{};
                    }

                    v81 = v79;
                    v82 = v80;
                }
                else
                {
                    v81 = false;
                    v82 = size_t{};
                }

                v83 = v81;
                v84 = v82;
            }
            else
            {
                v83 = false;
                v84 = size_t{};
            }

            loop_v72.m_present = v83;
            loop_v72.m_value = v84;
        }

        bool v159;
        size_t v160;
        if (loop_v72.m_present)
        {
            [[maybe_unused]] bool loop_v85;
            loop_v85 = true;
            for (std::size_t v86 = 0; v86 < 9; ++v86)
            {
                bool v90;
                if (loop_v85)
                {
                    const bool v87 = !((((input.m_visible) >> v86) & 1u) != 0);
                    bool v89;
                    if (v87)
                    {
                        v89 = true;
                    }
                    else
                    {
                        const bool v88 = (input.m_arp.m_settings[v86].m_pageInterval == 0.0);
                        v89 = v88;
                    }

                    v90 = v89;
                }
                else
                {
                    v90 = false;
                }

                loop_v85 = v90;
            }

            struct loop_v91_Type
            {
                bool m_present;
                size_t m_value;
            };

            [[maybe_unused]] loop_v91_Type loop_v91;
            loop_v91.m_present = true;
            loop_v91.m_value = 1;
            for (std::size_t v92 = 0; v92 < 9; ++v92)
            {
                const bool v93 = (((((input.m_visible) >> v92) & 1u) != 0) == true);
                bool v148;
                size_t v149;
                if (v93)
                {
                    const size_t v94 = (static_cast<size_t>(v92) / static_cast<size_t>(3));
                    bool v146;
                    size_t v147;
                    if (input.m_arp.m_clock[v94].m_present)
                    {
                        const size_t v95 = (static_cast<size_t>(v92) / static_cast<size_t>(3));
                        bool v96;
                        size_t v97;
                        if (input.m_arp.m_reset[v95].m_present)
                        {
                            v96 = true;
                            v97 = input.m_time.m_period[input.m_arp.m_reset[v95].m_value];
                        }
                        else
                        {
                            v96 = false;
                            v97 = size_t{};
                        }

                        size_t v104;
                        if (v96)
                        {
                            const size_t v98 = (static_cast<size_t>(v97) % static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v94].m_value]));
                            const bool v99 = (v98 == 0);
                            bool v100;
                            if (v99)
                            {
                                v100 = true;
                            }
                            else
                            {
                                v100 = false;
                            }

                            const bool v101 = (v100 == true);
                            size_t v103;
                            if (v101)
                            {
                                const size_t v102 = (static_cast<size_t>(v97) / static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v94].m_value]));
                                v103 = v102;
                            }
                            else
                            {
                                v103 = 0;
                            }

                            v104 = v103;
                        }
                        else
                        {
                            v104 = 0;
                        }

                        const bool v105 = (0 < v104);
                        bool v106;
                        if (v105)
                        {
                            v106 = true;
                        }
                        else
                        {
                            v106 = false;
                        }

                        bool v113;
                        if (v106)
                        {
                            const bool v107 = !loop_v85;
                            bool v112;
                            if (v107)
                            {
                                v112 = true;
                            }
                            else
                            {
                                const size_t v108 = (static_cast<size_t>(v104) % static_cast<size_t>(input.m_arp.m_settings[v92].m_rhythm.m_size));
                                const bool v109 = (v108 == 0);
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
                                v112 = v111;
                            }

                            v113 = v112;
                        }
                        else
                        {
                            v113 = false;
                        }

                        const bool v114 = (v113 == true);
                        bool v133;
                        size_t v134;
                        if (v114)
                        {
                            bool v123;
                            size_t v124;
                            if (v96)
                            {
                                const bool v115 = (0 < v97);
                                bool v116;
                                if (v115)
                                {
                                    v116 = true;
                                }
                                else
                                {
                                    v116 = false;
                                }

                                bool v121;
                                size_t v122;
                                if (v116)
                                {
                                    const bool v117 = (v97 <= 256);
                                    bool v118;
                                    if (v117)
                                    {
                                        v118 = true;
                                    }
                                    else
                                    {
                                        v118 = false;
                                    }

                                    bool v119;
                                    size_t v120;
                                    if (v118)
                                    {
                                        v119 = true;
                                        v120 = v97;
                                    }
                                    else
                                    {
                                        v119 = false;
                                        v120 = size_t{};
                                    }

                                    v121 = v119;
                                    v122 = v120;
                                }
                                else
                                {
                                    v121 = false;
                                    v122 = size_t{};
                                }

                                v123 = v121;
                                v124 = v122;
                            }
                            else
                            {
                                v123 = false;
                                v124 = size_t{};
                            }

                            v133 = v123;
                            v134 = v124;
                        }
                        else
                        {
                            const bool v125 = (loop_v85 == true);
                            bool v131;
                            size_t v132;
                            if (v125)
                            {
                                const size_t v126 = (static_cast<size_t>(256) / static_cast<size_t>(input.m_arp.m_settings[v92].m_rhythm.m_size));
                                const bool v127 = (input.m_time.m_period[input.m_arp.m_clock[v94].m_value] <= v126);
                                bool v129;
                                size_t v130;
                                if (v127)
                                {
                                    const size_t v128 = (static_cast<size_t>(input.m_time.m_period[input.m_arp.m_clock[v94].m_value]) * static_cast<size_t>(input.m_arp.m_settings[v92].m_rhythm.m_size));
                                    v129 = true;
                                    v130 = v128;
                                }
                                else
                                {
                                    v129 = false;
                                    v130 = size_t{};
                                }

                                v131 = v129;
                                v132 = v130;
                            }
                            else
                            {
                                v131 = false;
                                v132 = size_t{};
                            }

                            v133 = v131;
                            v134 = v132;
                        }

                        bool v144;
                        size_t v145;
                        if (loop_v91.m_present)
                        {
                            bool v142;
                            size_t v143;
                            if (v133)
                            {
                                const size_t v135 = std::gcd<size_t, size_t>(loop_v91.m_value, v134);
                                const size_t v136 = (static_cast<size_t>(loop_v91.m_value) / static_cast<size_t>(v135));
                                const size_t v137 = (static_cast<size_t>(256) / static_cast<size_t>(v134));
                                const bool v138 = (v136 <= v137);
                                bool v140;
                                size_t v141;
                                if (v138)
                                {
                                    const size_t v139 = (static_cast<size_t>(v136) * static_cast<size_t>(v134));
                                    v140 = true;
                                    v141 = v139;
                                }
                                else
                                {
                                    v140 = false;
                                    v141 = size_t{};
                                }

                                v142 = v140;
                                v143 = v141;
                            }
                            else
                            {
                                v142 = false;
                                v143 = size_t{};
                            }

                            v144 = v142;
                            v145 = v143;
                        }
                        else
                        {
                            v144 = false;
                            v145 = size_t{};
                        }

                        v146 = v144;
                        v147 = v145;
                    }
                    else
                    {
                        v146 = loop_v91.m_present;
                        v147 = loop_v91.m_value;
                    }

                    v148 = v146;
                    v149 = v147;
                }
                else
                {
                    v148 = loop_v91.m_present;
                    v149 = loop_v91.m_value;
                }

                loop_v91.m_present = v148;
                loop_v91.m_value = v149;
            }

            bool v157;
            size_t v158;
            if (loop_v91.m_present)
            {
                const size_t v150 = std::gcd<size_t, size_t>(loop_v72.m_value, loop_v91.m_value);
                const size_t v151 = (static_cast<size_t>(loop_v72.m_value) / static_cast<size_t>(v150));
                const size_t v152 = (static_cast<size_t>(256) / static_cast<size_t>(loop_v91.m_value));
                const bool v153 = (v151 <= v152);
                bool v155;
                size_t v156;
                if (v153)
                {
                    const size_t v154 = (static_cast<size_t>(v151) * static_cast<size_t>(loop_v91.m_value));
                    v155 = true;
                    v156 = v154;
                }
                else
                {
                    v155 = false;
                    v156 = size_t{};
                }

                v157 = v155;
                v158 = v156;
            }
            else
            {
                v157 = false;
                v158 = size_t{};
            }

            v159 = v157;
            v160 = v158;
        }
        else
        {
            v159 = false;
            v160 = size_t{};
        }

        const bool v161 = (v159 == true);
        bool v202;
        size_t v203;
        if (v161)
        {
            v202 = v159;
            v203 = v160;
        }
        else
        {
            struct loop_v162_Type
            {
                bool m_present;
                size_t m_value;
            };

            [[maybe_unused]] loop_v162_Type loop_v162;
            loop_v162.m_present = loop_v72.m_present;
            loop_v162.m_value = loop_v72.m_value;
            for (std::size_t v163 = 0; v163 < 6; ++v163)
            {
                bool v167;
                if (loop_v162.m_present)
                {
                    v167 = true;
                }
                else
                {
                    bool v166;
                    if (std::get<0>(v0[v163]))
                    {
                        const bool v164 = (std::get<1>(v0[v163]) == 1);
                        bool v165;
                        if (v164)
                        {
                            v165 = true;
                        }
                        else
                        {
                            v165 = false;
                        }

                        v166 = v165;
                    }
                    else
                    {
                        v166 = false;
                    }

                    v167 = v166;
                }

                const bool v168 = (v167 == true);
                bool v200;
                size_t v201;
                if (v168)
                {
                    v200 = loop_v162.m_present;
                    v201 = loop_v162.m_value;
                }
                else
                {
                    struct loop_v169_Type
                    {
                        bool m_present;
                        size_t m_value;
                    };

                    [[maybe_unused]] loop_v169_Type loop_v169;
                    loop_v169.m_present = true;
                    loop_v169.m_value = 1;
                    for (std::size_t v170 = 0; v170 < 6; ++v170)
                    {
                        bool v198;
                        size_t v199;
                        if (loop_v169.m_present)
                        {
                            const bool v171 = (v170 <= v163);
                            bool v172;
                            if (v171)
                            {
                                v172 = true;
                            }
                            else
                            {
                                v172 = false;
                            }

                            bool v177;
                            if (v172)
                            {
                                bool v175;
                                if (std::get<0>(v0[v170]))
                                {
                                    const bool v173 = (std::get<1>(v0[v170]) == 1);
                                    bool v174;
                                    if (v173)
                                    {
                                        v174 = true;
                                    }
                                    else
                                    {
                                        v174 = false;
                                    }

                                    v175 = v174;
                                }
                                else
                                {
                                    v175 = false;
                                }

                                const bool v176 = !v175;
                                v177 = v176;
                            }
                            else
                            {
                                v177 = false;
                            }

                            const bool v178 = (v177 == true);
                            bool v187;
                            size_t v188;
                            if (v178)
                            {
                                const bool v179 = (0 < input.m_time.m_period[v170]);
                                bool v180;
                                if (v179)
                                {
                                    v180 = true;
                                }
                                else
                                {
                                    v180 = false;
                                }

                                bool v185;
                                size_t v186;
                                if (v180)
                                {
                                    const bool v181 = (input.m_time.m_period[v170] <= 256);
                                    bool v182;
                                    if (v181)
                                    {
                                        v182 = true;
                                    }
                                    else
                                    {
                                        v182 = false;
                                    }

                                    bool v183;
                                    size_t v184;
                                    if (v182)
                                    {
                                        v183 = true;
                                        v184 = input.m_time.m_period[v170];
                                    }
                                    else
                                    {
                                        v183 = false;
                                        v184 = size_t{};
                                    }

                                    v185 = v183;
                                    v186 = v184;
                                }
                                else
                                {
                                    v185 = false;
                                    v186 = size_t{};
                                }

                                v187 = v185;
                                v188 = v186;
                            }
                            else
                            {
                                v187 = std::get<0>(v0[v170]);
                                v188 = std::get<1>(v0[v170]);
                            }

                            bool v196;
                            size_t v197;
                            if (v187)
                            {
                                const size_t v189 = std::gcd<size_t, size_t>(loop_v169.m_value, v188);
                                const size_t v190 = (static_cast<size_t>(loop_v169.m_value) / static_cast<size_t>(v189));
                                const size_t v191 = (static_cast<size_t>(256) / static_cast<size_t>(v188));
                                const bool v192 = (v190 <= v191);
                                bool v194;
                                size_t v195;
                                if (v192)
                                {
                                    const size_t v193 = (static_cast<size_t>(v190) * static_cast<size_t>(v188));
                                    v194 = true;
                                    v195 = v193;
                                }
                                else
                                {
                                    v194 = false;
                                    v195 = size_t{};
                                }

                                v196 = v194;
                                v197 = v195;
                            }
                            else
                            {
                                v196 = false;
                                v197 = size_t{};
                            }

                            v198 = v196;
                            v199 = v197;
                        }
                        else
                        {
                            v198 = false;
                            v199 = size_t{};
                        }

                        loop_v169.m_present = v198;
                        loop_v169.m_value = v199;
                    }

                    v200 = loop_v169.m_present;
                    v201 = loop_v169.m_value;
                }

                loop_v162.m_present = v200;
                loop_v162.m_value = v201;
            }

            v202 = loop_v162.m_present;
            v203 = loop_v162.m_value;
        }

        std::int64_t v211;
        std::int64_t v212;
        bool v213;
        size_t v214;
        if (v202)
        {
            const std::int64_t v204 = static_cast<std::int64_t>(v203);
            const std::int64_t v205 = CodegenInteger::FloorMod(input.m_tick, v204);
            const std::int64_t v206 = (static_cast<std::int64_t>(input.m_tick) - static_cast<std::int64_t>(v205));
            const std::int64_t v207 = (static_cast<std::int64_t>(v206) + static_cast<std::int64_t>(v204));
            v211 = v206;
            v212 = v207;
            v213 = true;
            v214 = v203;
        }
        else
        {
            const std::int64_t v208 = static_cast<std::int64_t>(128);
            const std::int64_t v209 = (static_cast<std::int64_t>(input.m_tick) - static_cast<std::int64_t>(v208));
            const std::int64_t v210 = (static_cast<std::int64_t>(input.m_tick) + static_cast<std::int64_t>(v208));
            v211 = v209;
            v212 = v210;
            v213 = false;
            v214 = size_t{};
        }

        Output output;
        output.m_start = v211;
        output.m_endExclusive = v212;
        output.m_alignedPeriod.m_present = v213;
        output.m_alignedPeriod.m_value = v214;
        return output;
    }

};
