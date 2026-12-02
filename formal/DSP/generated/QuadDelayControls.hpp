#pragma once

// Generated from DSP.QuadDelay.mapKnobs. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "Math.hpp"

#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct QuadDelayControls
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        double m_alpha;
        std::array<double, 4> m_phases;
    };

    struct Input
    {
        double m_writePhase;
        float m_ratio;
        std::array<size_t, 4> m_rotateSwitch;
        std::array<size_t, 4> m_loopSwitch;
        std::array<size_t, 4> m_speedSwitch;
        std::array<size_t, 4> m_shiftSwitch;
        Vector m_dampingBase;
        Vector m_dampingWidth;
        Vector m_feedback;
        Vector m_unison;
        Vector m_slew;
        Vector m_phaseModulation;
        Vector m_unisonLog2Base;
    };

    struct Output
    {
        float m_relativeWrite;
        std::array<size_t, 4> m_requestedLoop;
        std::array<double, 4> m_speed;
        std::array<std::tuple<size_t, size_t>, 4> m_shift;
        std::array<float, 4> m_rotation;
        Vector m_base;
        Vector m_width;
        Vector m_feedback;
        Vector m_unisonDetune;
        Vector m_unisonGain;
        Vector m_slew;
        Vector m_phaseModulation;
    };

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const double v0 = state.m_alpha;
        std::array<double, 4> v2;
        for (std::size_t v3 = 0; v3 < 4; ++v3)
        {
            const double v4 = static_cast<double>(input.m_rotateSwitch[v3]);
            const double v5 = (v4 * 0x10000000000000p-54);
            const double v6 = (1.0 - v0);
            const double v7 = state.m_phases[v3];
            const double v8 = (v6 * v7);
            const double v9 = std::fma(v0, v5, v8);
            v2[v3] = v9;
        }

        state.m_phases = v2;
        const Vector v10 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-20f : 0x14000000000000p-49)) * input.m_dampingBase);
        const Vector v11 = v10.Exp2();
        Vector v12{};
        for (std::size_t v13 = 0; v13 < Size; ++v13)
        {
            const float v14 = (0x800000p-12f * input.m_ratio);
            const float v15 = (1.0f / v14);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v12[v13] = v15;
        }

        const Vector v16 = (v11 * v12);
        const Vector v17 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb00000p-20f : 0x16000000000000p-49)) * input.m_dampingWidth);
        const Vector v18 = v17.Exp2();
        const Vector v19 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcae00dp-22f : 0x195c01a39fbd68p-51)) * input.m_feedback);
        const Vector v20 = v19.Exp2();
        const Vector v21 = (v20 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v22 = (v21 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-20f : 0x10000000000000p-49)));
        const Vector v23 = (v22 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-23f : 0x14000000000000p-52)));
        const Vector v24 = (input.m_unison * input.m_unisonLog2Base);
        const Vector v25 = v24.Exp2();
        const Vector v26 = (input.m_unison * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
        const Vector v27 = (input.m_unison * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
        const Vector v28 = Vector::IfLess(v26, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v27, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v29 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8a4d3cp-21f : 0x1149a784bcd1b9p-50)) * v28);
        const Vector v30 = v29.Exp2();
        const Vector v31 = (v30 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v32 = (v31 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x980000p-19f : 0x13000000000000p-48)));
        const Vector v33 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_slew);
        const Vector v34 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb00000p-20f : 0x16000000000000p-49)) * v33);
        const Vector v35 = v34.Exp2();
        const Vector v36 = (v35 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-35f : 0x10000000000000p-64)));
        const Vector v37 = Vector::IfLess(input.m_slew, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-28f : 0x1999999999999ap-57)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v36);
        Vector v38{};
        for (std::size_t v39 = 0; v39 < Size; ++v39)
        {
            const float v40 = (0x800000p-13f * input.m_ratio);
            const float v41 = (v40 - 0x800000p-22f);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v38[v39] = v41;
        }

        const Vector v42 = (input.m_phaseModulation * v38);
        const double v43 = std::floor(input.m_writePhase);
        const double v44 = (input.m_writePhase - v43);
        const float v45 = static_cast<float>(v44);
        std::array<size_t, 4> v46;
        for (std::size_t v47 = 0; v47 < 4; ++v47)
        {
            const size_t v48 = (static_cast<size_t>(5) - static_cast<size_t>(input.m_loopSwitch[v47]));
            v46[v47] = v48;
        }

        std::array<double, 4> v49;
        for (std::size_t v50 = 0; v50 < 4; ++v50)
        {
            const bool v51 = (input.m_speedSwitch[v50] == 0);
            bool v52;
            if (v51)
            {
                v52 = true;
            }
            else
            {
                v52 = false;
            }

            const bool v53 = (v52 == true);
            double v120;
            if (v53)
            {
                const double v54 = (-0x10000000000000p-50);
                v120 = v54;
            }
            else
            {
                const bool v55 = (input.m_speedSwitch[v50] == 1);
                bool v56;
                if (v55)
                {
                    v56 = true;
                }
                else
                {
                    v56 = false;
                }

                const bool v57 = (v56 == true);
                double v119;
                if (v57)
                {
                    const double v58 = (-0x18000000000000p-51);
                    v119 = v58;
                }
                else
                {
                    const bool v59 = (input.m_speedSwitch[v50] == 2);
                    bool v60;
                    if (v59)
                    {
                        v60 = true;
                    }
                    else
                    {
                        v60 = false;
                    }

                    const bool v61 = (v60 == true);
                    double v118;
                    if (v61)
                    {
                        const double v62 = (-0x10000000000000p-51);
                        v118 = v62;
                    }
                    else
                    {
                        const bool v63 = (input.m_speedSwitch[v50] == 3);
                        bool v64;
                        if (v63)
                        {
                            v64 = true;
                        }
                        else
                        {
                            v64 = false;
                        }

                        const bool v65 = (v64 == true);
                        double v117;
                        if (v65)
                        {
                            const double v66 = (-0x18000000000000p-52);
                            v117 = v66;
                        }
                        else
                        {
                            const bool v67 = (input.m_speedSwitch[v50] == 4);
                            bool v68;
                            if (v67)
                            {
                                v68 = true;
                            }
                            else
                            {
                                v68 = false;
                            }

                            const bool v69 = (v68 == true);
                            double v116;
                            if (v69)
                            {
                                const double v70 = (-0x10000000000000p-50);
                                const double v71 = (v70 / 0x18000000000000p-51);
                                v116 = v71;
                            }
                            else
                            {
                                const bool v72 = (input.m_speedSwitch[v50] == 5);
                                bool v73;
                                if (v72)
                                {
                                    v73 = true;
                                }
                                else
                                {
                                    v73 = false;
                                }

                                const bool v74 = (v73 == true);
                                double v115;
                                if (v74)
                                {
                                    const double v75 = (-1.0);
                                    v115 = v75;
                                }
                                else
                                {
                                    const bool v76 = (input.m_speedSwitch[v50] == 6);
                                    bool v77;
                                    if (v76)
                                    {
                                        v77 = true;
                                    }
                                    else
                                    {
                                        v77 = false;
                                    }

                                    const bool v78 = (v77 == true);
                                    double v114;
                                    if (v78)
                                    {
                                        const double v79 = (-0x10000000000000p-53);
                                        v114 = v79;
                                    }
                                    else
                                    {
                                        const bool v80 = (input.m_speedSwitch[v50] == 7);
                                        bool v81;
                                        if (v80)
                                        {
                                            v81 = true;
                                        }
                                        else
                                        {
                                            v81 = false;
                                        }

                                        const bool v82 = (v81 == true);
                                        double v113;
                                        if (v82)
                                        {
                                            const double v83 = (-0x10000000000000p-54);
                                            v113 = v83;
                                        }
                                        else
                                        {
                                            const bool v84 = (input.m_speedSwitch[v50] == 8);
                                            bool v85;
                                            if (v84)
                                            {
                                                v85 = true;
                                            }
                                            else
                                            {
                                                v85 = false;
                                            }

                                            const bool v86 = (v85 == true);
                                            double v112;
                                            if (v86)
                                            {
                                                v112 = 0x10000000000000p-54;
                                            }
                                            else
                                            {
                                                const bool v87 = (input.m_speedSwitch[v50] == 9);
                                                bool v88;
                                                if (v87)
                                                {
                                                    v88 = true;
                                                }
                                                else
                                                {
                                                    v88 = false;
                                                }

                                                const bool v89 = (v88 == true);
                                                double v111;
                                                if (v89)
                                                {
                                                    v111 = 0x10000000000000p-53;
                                                }
                                                else
                                                {
                                                    const bool v90 = (input.m_speedSwitch[v50] == 10);
                                                    bool v91;
                                                    if (v90)
                                                    {
                                                        v91 = true;
                                                    }
                                                    else
                                                    {
                                                        v91 = false;
                                                    }

                                                    const bool v92 = (v91 == true);
                                                    double v110;
                                                    if (v92)
                                                    {
                                                        v110 = 1.0;
                                                    }
                                                    else
                                                    {
                                                        const bool v93 = (input.m_speedSwitch[v50] == 11);
                                                        bool v94;
                                                        if (v93)
                                                        {
                                                            v94 = true;
                                                        }
                                                        else
                                                        {
                                                            v94 = false;
                                                        }

                                                        const bool v95 = (v94 == true);
                                                        double v109;
                                                        if (v95)
                                                        {
                                                            const double v96 = (0x10000000000000p-50 / 0x18000000000000p-51);
                                                            v109 = v96;
                                                        }
                                                        else
                                                        {
                                                            const bool v97 = (input.m_speedSwitch[v50] == 12);
                                                            bool v98;
                                                            if (v97)
                                                            {
                                                                v98 = true;
                                                            }
                                                            else
                                                            {
                                                                v98 = false;
                                                            }

                                                            const bool v99 = (v98 == true);
                                                            double v108;
                                                            if (v99)
                                                            {
                                                                v108 = 0x18000000000000p-52;
                                                            }
                                                            else
                                                            {
                                                                const bool v100 = (input.m_speedSwitch[v50] == 13);
                                                                bool v101;
                                                                if (v100)
                                                                {
                                                                    v101 = true;
                                                                }
                                                                else
                                                                {
                                                                    v101 = false;
                                                                }

                                                                const bool v102 = (v101 == true);
                                                                double v107;
                                                                if (v102)
                                                                {
                                                                    v107 = 0x10000000000000p-51;
                                                                }
                                                                else
                                                                {
                                                                    const bool v103 = (input.m_speedSwitch[v50] == 14);
                                                                    bool v104;
                                                                    if (v103)
                                                                    {
                                                                        v104 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v104 = false;
                                                                    }

                                                                    const bool v105 = (v104 == true);
                                                                    double v106;
                                                                    if (v105)
                                                                    {
                                                                        v106 = 0x18000000000000p-51;
                                                                    }
                                                                    else
                                                                    {
                                                                        v106 = 0x10000000000000p-50;
                                                                    }

                                                                    v107 = v106;
                                                                }

                                                                v108 = v107;
                                                            }

                                                            v109 = v108;
                                                        }

                                                        v110 = v109;
                                                    }

                                                    v111 = v110;
                                                }

                                                v112 = v111;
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

                        v118 = v117;
                    }

                    v119 = v118;
                }

                v120 = v119;
            }

            v49[v50] = v120;
        }

        std::array<std::tuple<size_t, size_t>, 4> v121;
        for (std::size_t v122 = 0; v122 < 4; ++v122)
        {
            const bool v123 = (input.m_shiftSwitch[v122] == 0);
            bool v124;
            if (v123)
            {
                v124 = true;
            }
            else
            {
                v124 = false;
            }

            const bool v125 = (v124 == true);
            size_t v166;
            size_t v167;
            if (v125)
            {
                v166 = 1;
                v167 = 2;
            }
            else
            {
                const bool v126 = (input.m_shiftSwitch[v122] == 1);
                bool v127;
                if (v126)
                {
                    v127 = true;
                }
                else
                {
                    v127 = false;
                }

                const bool v128 = (v127 == true);
                size_t v164;
                size_t v165;
                if (v128)
                {
                    v164 = 2;
                    v165 = 3;
                }
                else
                {
                    const bool v129 = (input.m_shiftSwitch[v122] == 2);
                    bool v130;
                    if (v129)
                    {
                        v130 = true;
                    }
                    else
                    {
                        v130 = false;
                    }

                    const bool v131 = (v130 == true);
                    size_t v162;
                    size_t v163;
                    if (v131)
                    {
                        v162 = 3;
                        v163 = 4;
                    }
                    else
                    {
                        const bool v132 = (input.m_shiftSwitch[v122] == 3);
                        bool v133;
                        if (v132)
                        {
                            v133 = true;
                        }
                        else
                        {
                            v133 = false;
                        }

                        const bool v134 = (v133 == true);
                        size_t v160;
                        size_t v161;
                        if (v134)
                        {
                            v160 = 3;
                            v161 = 5;
                        }
                        else
                        {
                            const bool v135 = (input.m_shiftSwitch[v122] == 4);
                            bool v136;
                            if (v135)
                            {
                                v136 = true;
                            }
                            else
                            {
                                v136 = false;
                            }

                            const bool v137 = (v136 == true);
                            size_t v158;
                            size_t v159;
                            if (v137)
                            {
                                v158 = 4;
                                v159 = 5;
                            }
                            else
                            {
                                const bool v138 = (input.m_shiftSwitch[v122] == 5);
                                bool v139;
                                if (v138)
                                {
                                    v139 = true;
                                }
                                else
                                {
                                    v139 = false;
                                }

                                const bool v140 = (v139 == true);
                                size_t v156;
                                size_t v157;
                                if (v140)
                                {
                                    v156 = 5;
                                    v157 = 4;
                                }
                                else
                                {
                                    const bool v141 = (input.m_shiftSwitch[v122] == 6);
                                    bool v142;
                                    if (v141)
                                    {
                                        v142 = true;
                                    }
                                    else
                                    {
                                        v142 = false;
                                    }

                                    const bool v143 = (v142 == true);
                                    size_t v154;
                                    size_t v155;
                                    if (v143)
                                    {
                                        v154 = 5;
                                        v155 = 3;
                                    }
                                    else
                                    {
                                        const bool v144 = (input.m_shiftSwitch[v122] == 7);
                                        bool v145;
                                        if (v144)
                                        {
                                            v145 = true;
                                        }
                                        else
                                        {
                                            v145 = false;
                                        }

                                        const bool v146 = (v145 == true);
                                        size_t v152;
                                        size_t v153;
                                        if (v146)
                                        {
                                            v152 = 4;
                                            v153 = 3;
                                        }
                                        else
                                        {
                                            const bool v147 = (input.m_shiftSwitch[v122] == 8);
                                            bool v148;
                                            if (v147)
                                            {
                                                v148 = true;
                                            }
                                            else
                                            {
                                                v148 = false;
                                            }

                                            const bool v149 = (v148 == true);
                                            size_t v150;
                                            size_t v151;
                                            if (v149)
                                            {
                                                v150 = 3;
                                                v151 = 2;
                                            }
                                            else
                                            {
                                                v150 = 2;
                                                v151 = 1;
                                            }

                                            v152 = v150;
                                            v153 = v151;
                                        }

                                        v154 = v152;
                                        v155 = v153;
                                    }

                                    v156 = v154;
                                    v157 = v155;
                                }

                                v158 = v156;
                                v159 = v157;
                            }

                            v160 = v158;
                            v161 = v159;
                        }

                        v162 = v160;
                        v163 = v161;
                    }

                    v164 = v162;
                    v165 = v163;
                }

                v166 = v164;
                v167 = v165;
            }

            std::get<0>(v121[v122]) = v166;
            std::get<1>(v121[v122]) = v167;
        }

        std::array<float, 4> v168;
        for (std::size_t v169 = 0; v169 < 4; ++v169)
        {
            const float v170 = static_cast<float>(v2[v169]);
            v168[v169] = v170;
        }

        Output output;
        output.m_relativeWrite = v45;
        output.m_requestedLoop = v46;
        output.m_speed = v49;
        output.m_shift = v121;
        output.m_rotation = v168;
        output.m_base = v16;
        output.m_width = v18;
        output.m_feedback = v23;
        output.m_unisonDetune = v25;
        output.m_unisonGain = v32;
        output.m_slew = v37;
        output.m_phaseModulation = v42;
        return output;
    }

};
