#pragma once

// Generated from PhaseTime.TheoryOfTimeRuntime.stepBase. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "PhaseClockStep.hpp"
struct TheoryOfTimeBaseStep
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            double m_unmodulatedPhase;
            double m_modulatedPhase;
            double m_modulatedPhaseIncrement;
            struct
            {
                bool m_present;
                double m_value;
            } m_turnaroundPhase{};

            std::int64_t m_unmodulatedGlobalTickPosition;
            std::int64_t m_modulatedGlobalTickPosition;
            std::int64_t m_previousModulatedGlobalTickPosition;
            std::array<std::tuple<std::tuple<size_t, size_t>, std::tuple<std::int64_t, std::int64_t, std::array<bool, 16>>, size_t, size_t, bool, bool, bool>, 6> m_loops;
            bool m_running;
            bool m_anyChange;
            bool m_started;
            bool m_rebased;
        } m_sample;

        struct
        {
            double m_phase;
            double m_musicalPhase;
            double m_offset;
            double m_transportOrigin;
            double m_increment;
            bool m_running;
        } m_phaseClock;

        struct
        {
            double m_phase;
            double m_musicalPhase;
            double m_offset;
            double m_transportOrigin;
            double m_increment;
            bool m_running;
        } m_unmodulatedPhaseClock;

        double m_globalPeriodSamples;
        struct
        {
            std::array<std::tuple<size_t, size_t>, 5> m_edges;
            std::array<std::tuple<std::int64_t, std::int64_t, std::array<bool, 16>>, 6> m_rhythms;
        } m_requested;

    };

    struct Input
    {
        double m_phase;
        double m_offset;
        double m_periodSamples;
        bool m_running;
        bool m_restart;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const double v0 = state.m_sample.m_unmodulatedPhase;
        const double v1 = state.m_sample.m_modulatedPhase;
        const double v2 = state.m_sample.m_modulatedPhaseIncrement;
        const bool v9 = state.m_sample.m_running;
        const bool v28 = (input.m_running == true);
        double v46;
        double v47;
        double v48;
        bool v49;
        double v50;
        bool v51;
        if (v28)
        {
            bool v30;
            if (input.m_restart)
            {
                v30 = true;
            }
            else
            {
                const bool v29 = !v9;
                v30 = v29;
            }

            const double v31 = (input.m_phase + input.m_offset);
            const bool v32 = (v30 == true);
            double v35;
            if (v32)
            {
                const double v33 = (1.0 / input.m_periodSamples);
                v35 = v33;
            }
            else
            {
                const double v34 = (v31 - v1);
                v35 = v34;
            }

            const bool v36 = !v30;
            bool v39;
            if (v36)
            {
                const bool v37 = (v2 < 0.0);
                bool v38;
                if (v37)
                {
                    v38 = true;
                }
                else
                {
                    v38 = false;
                }

                v39 = v38;
            }
            else
            {
                v39 = false;
            }

            bool v42;
            if (v39)
            {
                const bool v40 = (0.0 <= v35);
                bool v41;
                if (v40)
                {
                    v41 = true;
                }
                else
                {
                    v41 = false;
                }

                v42 = v41;
            }
            else
            {
                v42 = false;
            }

            const bool v43 = (v42 == true);
            bool v44;
            double v45;
            if (v43)
            {
                v44 = true;
                v45 = v1;
            }
            else
            {
                v44 = false;
                v45 = double{};
            }

            v46 = input.m_phase;
            v47 = v31;
            v48 = v35;
            v49 = v44;
            v50 = v45;
            v51 = v30;
        }
        else
        {
            v46 = 0.0;
            v47 = 0.0;
            v48 = 0.0;
            v49 = false;
            v50 = double{};
            v51 = false;
        }

        const bool v52 = input.m_running;
        const bool v53 = false;
        state.m_sample.m_unmodulatedPhase = v46;
        state.m_sample.m_modulatedPhase = v47;
        state.m_sample.m_modulatedPhaseIncrement = v48;
        state.m_sample.m_turnaroundPhase.m_present = v49;
        state.m_sample.m_turnaroundPhase.m_value = v50;
        state.m_sample.m_running = v52;
        state.m_sample.m_started = v51;
        state.m_sample.m_rebased = v53;
        const bool v54 = !input.m_running;
        const bool v55 = (v54 == true);
        if (v55)
        {
            [[maybe_unused]] unsigned char loop_v56;
            loop_v56 = static_cast<unsigned char>(0ULL);
            for (std::size_t v57 = 0; v57 < 5; ++v57)
            {
                const bool v58 = (std::get<0>(std::get<0>(state.m_sample.m_loops[v57])) == std::get<0>(state.m_requested.m_edges[v57]));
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
                bool v64;
                if (v60)
                {
                    v64 = true;
                }
                else
                {
                    const bool v61 = (std::get<1>(std::get<0>(state.m_sample.m_loops[v57])) == std::get<1>(state.m_requested.m_edges[v57]));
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
                    v64 = v63;
                }

                bool v65;
                if (v64)
                {
                    v65 = true;
                }
                else
                {
                    v65 = false;
                }

                const bool v66 = (v65 == true);
                unsigned char v69;
                if (v66)
                {
                    const unsigned char v67 = static_cast<unsigned char>((v57 < 5 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v57 : 0ULL) & 31ULL);
                    const unsigned char v68 = (loop_v56 | v67);
                    v69 = v68;
                }
                else
                {
                    v69 = loop_v56;
                }

                loop_v56 = v69;
            }

            const unsigned char v70 = loop_v56;
            const bool v71 = (v70 == static_cast<unsigned char>(0ULL));
            bool v72;
            if (v71)
            {
                v72 = true;
            }
            else
            {
                v72 = false;
            }

            const bool v73 = (v72 == true);
            bool v121;
            if (v73)
            {
                v121 = false;
            }
            else
            {
                std::array<std::tuple<size_t, size_t>, 5> v74;
                for (std::size_t v75 = 0; v75 < 5; ++v75)
                {
                    const bool v76 = (((static_cast<unsigned long long>(v70) >> v75) & 1u) != 0);
                    const bool v77 = (v76 == true);
                    size_t v78;
                    size_t v79;
                    if (v77)
                    {
                        v78 = std::get<0>(state.m_requested.m_edges[v75]);
                        v79 = std::get<1>(state.m_requested.m_edges[v75]);
                    }
                    else
                    {
                        v78 = std::get<0>(std::get<0>(state.m_sample.m_loops[v75]));
                        v79 = std::get<1>(std::get<0>(state.m_sample.m_loops[v75]));
                    }

                    std::get<0>(v74[v75]) = v78;
                    std::get<1>(v74[v75]) = v79;
                }

                std::array<size_t, 6> v80;
                for (std::size_t v81 = 0; v81 < 6; ++v81)
                {
                    v80[v81] = 1;
                }

                struct loop_v82_Type
                {
                    bool m_present;
                    struct
                    {
                        std::array<size_t, 6> m_ratios;
                        size_t m_common;
                    } m_value;

                };

                [[maybe_unused]] loop_v82_Type loop_v82;
                loop_v82.m_present = true;
                loop_v82.m_value.m_ratios = v80;
                loop_v82.m_value.m_common = 1;
                for (std::size_t v83 = 0; v83 < 5; ++v83)
                {
                    bool v104;
                    std::array<size_t, 6> v105;
                    size_t v106;
                    if (loop_v82.m_present)
                    {
                        const size_t v84 = (static_cast<size_t>(4) - static_cast<size_t>(v83));
                        const size_t v85 = (static_cast<size_t>(9223372036854775807) / static_cast<size_t>(loop_v82.m_value.m_ratios[std::get<0>(v74[v84])]));
                        const bool v86 = (std::get<1>(v74[v84]) <= v85);
                        bool v88;
                        size_t v89;
                        if (v86)
                        {
                            const size_t v87 = (static_cast<size_t>(loop_v82.m_value.m_ratios[std::get<0>(v74[v84])]) * static_cast<size_t>(std::get<1>(v74[v84])));
                            v88 = true;
                            v89 = v87;
                        }
                        else
                        {
                            v88 = false;
                            v89 = size_t{};
                        }

                        bool v101;
                        std::array<size_t, 6> v102;
                        size_t v103;
                        if (v88)
                        {
                            const size_t v90 = std::gcd<size_t, size_t>(loop_v82.m_value.m_common, v89);
                            const size_t v91 = (static_cast<size_t>(loop_v82.m_value.m_common) / static_cast<size_t>(v90));
                            const size_t v92 = (static_cast<size_t>(9223372036854775807) / static_cast<size_t>(v91));
                            const bool v93 = (v89 <= v92);
                            bool v95;
                            size_t v96;
                            if (v93)
                            {
                                const size_t v94 = (static_cast<size_t>(v91) * static_cast<size_t>(v89));
                                v95 = true;
                                v96 = v94;
                            }
                            else
                            {
                                v95 = false;
                                v96 = size_t{};
                            }

                            bool v97;
                            std::array<size_t, 6> v98;
                            size_t v100;
                            if (v95)
                            {
                                v97 = true;
                                std::array<size_t, 6> v99 = loop_v82.m_value.m_ratios;
                                v99[v84] = v89;
                                v98 = v99;
                                v100 = v96;
                            }
                            else
                            {
                                v97 = false;
                                v98 = std::array<size_t, 6>{};
                                v100 = size_t{};
                            }

                            v101 = v97;
                            v102 = v98;
                            v103 = v100;
                        }
                        else
                        {
                            v101 = false;
                            v102 = std::array<size_t, 6>{};
                            v103 = size_t{};
                        }

                        v104 = v101;
                        v105 = v102;
                        v106 = v103;
                    }
                    else
                    {
                        v104 = false;
                        v105 = std::array<size_t, 6>{};
                        v106 = size_t{};
                    }

                    loop_v82.m_present = v104;
                    loop_v82.m_value.m_ratios = v105;
                    loop_v82.m_value.m_common = v106;
                }

                bool v110;
                std::array<size_t, 6> v111;
                std::array<size_t, 6> v112;
                if (loop_v82.m_present)
                {
                    std::array<size_t, 6> v107;
                    for (std::size_t v108 = 0; v108 < 6; ++v108)
                    {
                        const size_t v109 = (static_cast<size_t>(loop_v82.m_value.m_common) / static_cast<size_t>(loop_v82.m_value.m_ratios[v108]));
                        v107[v108] = v109;
                    }

                    v110 = true;
                    v111 = loop_v82.m_value.m_ratios;
                    v112 = v107;
                }
                else
                {
                    v110 = false;
                    v111 = std::array<size_t, 6>{};
                    v112 = std::array<size_t, 6>{};
                }

                bool v120;
                if (v110)
                {
                    struct loop_v113_Type
                    {
                    };

                    [[maybe_unused]] loop_v113_Type loop_v113;
                    for (std::size_t v114 = 0; v114 < 6; ++v114)
                    {
                        const bool v115 = (v114 < 5);
                        size_t v116;
                        size_t v117;
                        if (v115)
                        {
                            v116 = std::get<0>(v74[v114]);
                            v117 = std::get<1>(v74[v114]);
                        }
                        else
                        {
                            v116 = std::get<0>(std::get<0>(state.m_sample.m_loops[v114]));
                            v117 = std::get<1>(std::get<0>(state.m_sample.m_loops[v114]));
                        }

                        const size_t v118 = v111[v114];
                        const size_t v119 = v112[v114];
                        std::get<0>(std::get<0>(state.m_sample.m_loops[v114])) = v116;
                        std::get<1>(std::get<0>(state.m_sample.m_loops[v114])) = v117;
                        std::get<2>(state.m_sample.m_loops[v114]) = v118;
                        std::get<3>(state.m_sample.m_loops[v114]) = v119;
                    }

                    v120 = true;
                }
                else
                {
                    v120 = false;
                }

                v121 = v120;
            }

            const std::int64_t v122 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
            const double v123 = static_cast<double>(v122);
            const double v124 = (state.m_sample.m_unmodulatedPhase * v123);
            const double v125 = std::floor(v124);
            const std::int64_t v126 = CodegenInteger::SaturatingFromFloat(v125);
            const std::int64_t v127 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
            const double v128 = static_cast<double>(v127);
            const double v129 = (state.m_sample.m_modulatedPhase * v128);
            const double v130 = std::floor(v129);
            const std::int64_t v131 = CodegenInteger::SaturatingFromFloat(v130);
            state.m_sample.m_unmodulatedGlobalTickPosition = v126;
            state.m_sample.m_modulatedGlobalTickPosition = v131;
            struct loop_v132_Type
            {
            };

            [[maybe_unused]] loop_v132_Type loop_v132;
            for (std::size_t v133 = 0; v133 < 6; ++v133)
            {
                const std::int64_t v134 = std::get<0>(state.m_requested.m_rhythms[v133]);
                const std::int64_t v135 = std::get<1>(state.m_requested.m_rhythms[v133]);
                const std::array<bool, 16> v136 = std::get<2>(state.m_requested.m_rhythms[v133]);
                const bool v137 = false;
                const bool v138 = false;
                const bool v139 = false;
                std::get<0>(std::get<1>(state.m_sample.m_loops[v133])) = v134;
                std::get<1>(std::get<1>(state.m_sample.m_loops[v133])) = v135;
                std::get<2>(std::get<1>(state.m_sample.m_loops[v133])) = v136;
                std::get<4>(state.m_sample.m_loops[v133]) = v137;
                std::get<5>(state.m_sample.m_loops[v133]) = v138;
                std::get<6>(state.m_sample.m_loops[v133]) = v139;
            }

            const std::int64_t v140 = static_cast<std::int64_t>(0LL);
            bool v141;
            if (v9)
            {
                v141 = true;
            }
            else
            {
                v141 = v121;
            }

            state.m_sample.m_previousModulatedGlobalTickPosition = v140;
            state.m_sample.m_anyChange = v141;
        }
        else
        {
            const bool v142 = (v51 == true);
            if (v142)
            {
                [[maybe_unused]] unsigned char loop_v143;
                loop_v143 = static_cast<unsigned char>(0ULL);
                for (std::size_t v144 = 0; v144 < 5; ++v144)
                {
                    const bool v145 = (std::get<0>(std::get<0>(state.m_sample.m_loops[v144])) == std::get<0>(state.m_requested.m_edges[v144]));
                    bool v146;
                    if (v145)
                    {
                        v146 = true;
                    }
                    else
                    {
                        v146 = false;
                    }

                    const bool v147 = !v146;
                    bool v151;
                    if (v147)
                    {
                        v151 = true;
                    }
                    else
                    {
                        const bool v148 = (std::get<1>(std::get<0>(state.m_sample.m_loops[v144])) == std::get<1>(state.m_requested.m_edges[v144]));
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
                        v151 = v150;
                    }

                    bool v152;
                    if (v151)
                    {
                        v152 = true;
                    }
                    else
                    {
                        v152 = false;
                    }

                    const bool v153 = (v152 == true);
                    unsigned char v156;
                    if (v153)
                    {
                        const unsigned char v154 = static_cast<unsigned char>((v144 < 5 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v144 : 0ULL) & 31ULL);
                        const unsigned char v155 = (loop_v143 | v154);
                        v156 = v155;
                    }
                    else
                    {
                        v156 = loop_v143;
                    }

                    loop_v143 = v156;
                }

                const unsigned char v157 = loop_v143;
                const bool v158 = (v157 == static_cast<unsigned char>(0ULL));
                bool v159;
                if (v158)
                {
                    v159 = true;
                }
                else
                {
                    v159 = false;
                }

                const bool v160 = (v159 == true);
                [[maybe_unused]] bool v208;
                if (v160)
                {
                    v208 = false;
                }
                else
                {
                    std::array<std::tuple<size_t, size_t>, 5> v161;
                    for (std::size_t v162 = 0; v162 < 5; ++v162)
                    {
                        const bool v163 = (((static_cast<unsigned long long>(v157) >> v162) & 1u) != 0);
                        const bool v164 = (v163 == true);
                        size_t v165;
                        size_t v166;
                        if (v164)
                        {
                            v165 = std::get<0>(state.m_requested.m_edges[v162]);
                            v166 = std::get<1>(state.m_requested.m_edges[v162]);
                        }
                        else
                        {
                            v165 = std::get<0>(std::get<0>(state.m_sample.m_loops[v162]));
                            v166 = std::get<1>(std::get<0>(state.m_sample.m_loops[v162]));
                        }

                        std::get<0>(v161[v162]) = v165;
                        std::get<1>(v161[v162]) = v166;
                    }

                    std::array<size_t, 6> v167;
                    for (std::size_t v168 = 0; v168 < 6; ++v168)
                    {
                        v167[v168] = 1;
                    }

                    struct loop_v169_Type
                    {
                        bool m_present;
                        struct
                        {
                            std::array<size_t, 6> m_ratios;
                            size_t m_common;
                        } m_value;

                    };

                    [[maybe_unused]] loop_v169_Type loop_v169;
                    loop_v169.m_present = true;
                    loop_v169.m_value.m_ratios = v167;
                    loop_v169.m_value.m_common = 1;
                    for (std::size_t v170 = 0; v170 < 5; ++v170)
                    {
                        bool v191;
                        std::array<size_t, 6> v192;
                        size_t v193;
                        if (loop_v169.m_present)
                        {
                            const size_t v171 = (static_cast<size_t>(4) - static_cast<size_t>(v170));
                            const size_t v172 = (static_cast<size_t>(9223372036854775807) / static_cast<size_t>(loop_v169.m_value.m_ratios[std::get<0>(v161[v171])]));
                            const bool v173 = (std::get<1>(v161[v171]) <= v172);
                            bool v175;
                            size_t v176;
                            if (v173)
                            {
                                const size_t v174 = (static_cast<size_t>(loop_v169.m_value.m_ratios[std::get<0>(v161[v171])]) * static_cast<size_t>(std::get<1>(v161[v171])));
                                v175 = true;
                                v176 = v174;
                            }
                            else
                            {
                                v175 = false;
                                v176 = size_t{};
                            }

                            bool v188;
                            std::array<size_t, 6> v189;
                            size_t v190;
                            if (v175)
                            {
                                const size_t v177 = std::gcd<size_t, size_t>(loop_v169.m_value.m_common, v176);
                                const size_t v178 = (static_cast<size_t>(loop_v169.m_value.m_common) / static_cast<size_t>(v177));
                                const size_t v179 = (static_cast<size_t>(9223372036854775807) / static_cast<size_t>(v178));
                                const bool v180 = (v176 <= v179);
                                bool v182;
                                size_t v183;
                                if (v180)
                                {
                                    const size_t v181 = (static_cast<size_t>(v178) * static_cast<size_t>(v176));
                                    v182 = true;
                                    v183 = v181;
                                }
                                else
                                {
                                    v182 = false;
                                    v183 = size_t{};
                                }

                                bool v184;
                                std::array<size_t, 6> v185;
                                size_t v187;
                                if (v182)
                                {
                                    v184 = true;
                                    std::array<size_t, 6> v186 = loop_v169.m_value.m_ratios;
                                    v186[v171] = v176;
                                    v185 = v186;
                                    v187 = v183;
                                }
                                else
                                {
                                    v184 = false;
                                    v185 = std::array<size_t, 6>{};
                                    v187 = size_t{};
                                }

                                v188 = v184;
                                v189 = v185;
                                v190 = v187;
                            }
                            else
                            {
                                v188 = false;
                                v189 = std::array<size_t, 6>{};
                                v190 = size_t{};
                            }

                            v191 = v188;
                            v192 = v189;
                            v193 = v190;
                        }
                        else
                        {
                            v191 = false;
                            v192 = std::array<size_t, 6>{};
                            v193 = size_t{};
                        }

                        loop_v169.m_present = v191;
                        loop_v169.m_value.m_ratios = v192;
                        loop_v169.m_value.m_common = v193;
                    }

                    bool v197;
                    std::array<size_t, 6> v198;
                    std::array<size_t, 6> v199;
                    if (loop_v169.m_present)
                    {
                        std::array<size_t, 6> v194;
                        for (std::size_t v195 = 0; v195 < 6; ++v195)
                        {
                            const size_t v196 = (static_cast<size_t>(loop_v169.m_value.m_common) / static_cast<size_t>(loop_v169.m_value.m_ratios[v195]));
                            v194[v195] = v196;
                        }

                        v197 = true;
                        v198 = loop_v169.m_value.m_ratios;
                        v199 = v194;
                    }
                    else
                    {
                        v197 = false;
                        v198 = std::array<size_t, 6>{};
                        v199 = std::array<size_t, 6>{};
                    }

                    [[maybe_unused]] bool v207;
                    if (v197)
                    {
                        struct loop_v200_Type
                        {
                        };

                        [[maybe_unused]] loop_v200_Type loop_v200;
                        for (std::size_t v201 = 0; v201 < 6; ++v201)
                        {
                            const bool v202 = (v201 < 5);
                            size_t v203;
                            size_t v204;
                            if (v202)
                            {
                                v203 = std::get<0>(v161[v201]);
                                v204 = std::get<1>(v161[v201]);
                            }
                            else
                            {
                                v203 = std::get<0>(std::get<0>(state.m_sample.m_loops[v201]));
                                v204 = std::get<1>(std::get<0>(state.m_sample.m_loops[v201]));
                            }

                            const size_t v205 = v198[v201];
                            const size_t v206 = v199[v201];
                            std::get<0>(std::get<0>(state.m_sample.m_loops[v201])) = v203;
                            std::get<1>(std::get<0>(state.m_sample.m_loops[v201])) = v204;
                            std::get<2>(state.m_sample.m_loops[v201]) = v205;
                            std::get<3>(state.m_sample.m_loops[v201]) = v206;
                        }

                        v207 = true;
                    }
                    else
                    {
                        v207 = false;
                    }

                    v208 = v207;
                }

                const std::int64_t v209 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                const double v210 = static_cast<double>(v209);
                const double v211 = (state.m_sample.m_unmodulatedPhase * v210);
                const double v212 = std::floor(v211);
                const std::int64_t v213 = CodegenInteger::SaturatingFromFloat(v212);
                const std::int64_t v214 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                const double v215 = static_cast<double>(v214);
                const double v216 = (state.m_sample.m_modulatedPhase * v215);
                const double v217 = std::floor(v216);
                const std::int64_t v218 = CodegenInteger::SaturatingFromFloat(v217);
                state.m_sample.m_unmodulatedGlobalTickPosition = v213;
                state.m_sample.m_modulatedGlobalTickPosition = v218;
                const std::int64_t v224 = state.m_sample.m_unmodulatedGlobalTickPosition;
                const std::int64_t v225 = state.m_sample.m_modulatedGlobalTickPosition;
                bool v250;
                if (v51)
                {
                    v250 = true;
                }
                else
                {
                    const size_t v238 = std::get<3>(state.m_sample.m_loops[5]);
                    const std::int64_t v242 = static_cast<std::int64_t>(v238);
                    const double v243 = static_cast<double>(v242);
                    const double v244 = (v1 * v243);
                    const double v245 = std::floor(v244);
                    const std::int64_t v246 = CodegenInteger::SaturatingFromFloat(v245);
                    const bool v247 = (v225 == v246);
                    bool v248;
                    if (v247)
                    {
                        v248 = true;
                    }
                    else
                    {
                        v248 = false;
                    }

                    const bool v249 = !v248;
                    v250 = v249;
                }

                struct loop_v251_Type
                {
                    unsigned char m_unmodulated;
                    unsigned char m_modulated;
                    bool m_anyChange;
                };

                [[maybe_unused]] loop_v251_Type loop_v251;
                loop_v251.m_unmodulated = static_cast<unsigned char>(0ULL);
                loop_v251.m_modulated = static_cast<unsigned char>(0ULL);
                loop_v251.m_anyChange = v250;
                for (std::size_t v252 = 0; v252 < 6; ++v252)
                {
                    const size_t v259 = std::get<3>(state.m_sample.m_loops[v252]);
                    const unsigned char v263 = static_cast<unsigned char>((v252 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v252 : 0ULL) & 63ULL);
                    bool v286;
                    if (v51)
                    {
                        v286 = true;
                    }
                    else
                    {
                        const std::int64_t v264 = static_cast<std::int64_t>(v259);
                        const std::int64_t v265 = CodegenInteger::FloorDiv(v224, v264);
                        const size_t v272 = std::get<3>(state.m_sample.m_loops[5]);
                        const std::int64_t v276 = static_cast<std::int64_t>(v272);
                        const double v277 = static_cast<double>(v276);
                        const double v278 = (v0 * v277);
                        const double v279 = std::floor(v278);
                        const std::int64_t v280 = CodegenInteger::SaturatingFromFloat(v279);
                        const std::int64_t v281 = static_cast<std::int64_t>(v259);
                        const std::int64_t v282 = CodegenInteger::FloorDiv(v280, v281);
                        const bool v283 = (v265 == v282);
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
                        v286 = v285;
                    }

                    const bool v287 = (v286 == true);
                    unsigned char v289;
                    if (v287)
                    {
                        const unsigned char v288 = (loop_v251.m_unmodulated | v263);
                        v289 = v288;
                    }
                    else
                    {
                        v289 = loop_v251.m_unmodulated;
                    }

                    bool v312;
                    if (v51)
                    {
                        v312 = true;
                    }
                    else
                    {
                        const std::int64_t v290 = static_cast<std::int64_t>(v259);
                        const std::int64_t v291 = CodegenInteger::FloorDiv(v225, v290);
                        const size_t v298 = std::get<3>(state.m_sample.m_loops[5]);
                        const std::int64_t v302 = static_cast<std::int64_t>(v298);
                        const double v303 = static_cast<double>(v302);
                        const double v304 = (v1 * v303);
                        const double v305 = std::floor(v304);
                        const std::int64_t v306 = CodegenInteger::SaturatingFromFloat(v305);
                        const std::int64_t v307 = static_cast<std::int64_t>(v259);
                        const std::int64_t v308 = CodegenInteger::FloorDiv(v306, v307);
                        const bool v309 = (v291 == v308);
                        bool v310;
                        if (v309)
                        {
                            v310 = true;
                        }
                        else
                        {
                            v310 = false;
                        }

                        const bool v311 = !v310;
                        v312 = v311;
                    }

                    const bool v313 = (v312 == true);
                    unsigned char v315;
                    if (v313)
                    {
                        const unsigned char v314 = (loop_v251.m_modulated | v263);
                        v315 = v314;
                    }
                    else
                    {
                        v315 = loop_v251.m_modulated;
                    }

                    loop_v251.m_unmodulated = v289;
                    loop_v251.m_modulated = v315;
                }

                const bool v316 = loop_v251.m_anyChange;
                state.m_sample.m_anyChange = v316;
                struct loop_v317_Type
                {
                };

                [[maybe_unused]] loop_v317_Type loop_v317;
                for (std::size_t v318 = 0; v318 < 6; ++v318)
                {
                    const bool v319 = (((static_cast<unsigned long long>(loop_v251.m_unmodulated) >> v318) & 1u) != 0);
                    const bool v320 = (((static_cast<unsigned long long>(loop_v251.m_modulated) >> v318) & 1u) != 0);
                    std::get<5>(state.m_sample.m_loops[v318]) = v319;
                    std::get<6>(state.m_sample.m_loops[v318]) = v320;
                }

                const bool v321 = !v51;
                const bool v322 = (v321 == true);
                if (v322)
                {
                    [[maybe_unused]] unsigned char loop_v323;
                    loop_v323 = static_cast<unsigned char>(0ULL);
                    for (std::size_t v324 = 0; v324 < 5; ++v324)
                    {
                        const bool v325 = (std::get<0>(std::get<0>(state.m_sample.m_loops[v324])) == std::get<0>(state.m_requested.m_edges[v324]));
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
                        bool v331;
                        if (v327)
                        {
                            v331 = true;
                        }
                        else
                        {
                            const bool v328 = (std::get<1>(std::get<0>(state.m_sample.m_loops[v324])) == std::get<1>(state.m_requested.m_edges[v324]));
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
                            v331 = v330;
                        }

                        bool v333;
                        if (v331)
                        {
                            bool v332;
                            if (std::get<6>(state.m_sample.m_loops[std::get<0>(std::get<0>(state.m_sample.m_loops[v324]))]))
                            {
                                v332 = std::get<6>(state.m_sample.m_loops[std::get<0>(state.m_requested.m_edges[v324])]);
                            }
                            else
                            {
                                v332 = false;
                            }

                            v333 = v332;
                        }
                        else
                        {
                            v333 = false;
                        }

                        const bool v334 = (v333 == true);
                        unsigned char v337;
                        if (v334)
                        {
                            const unsigned char v335 = static_cast<unsigned char>((v324 < 5 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v324 : 0ULL) & 31ULL);
                            const unsigned char v336 = (loop_v323 | v335);
                            v337 = v336;
                        }
                        else
                        {
                            v337 = loop_v323;
                        }

                        loop_v323 = v337;
                    }

                    const unsigned char v338 = loop_v323;
                    const bool v339 = (v338 == static_cast<unsigned char>(0ULL));
                    bool v340;
                    if (v339)
                    {
                        v340 = true;
                    }
                    else
                    {
                        v340 = false;
                    }

                    const bool v341 = (v340 == true);
                    bool v389;
                    if (v341)
                    {
                        v389 = false;
                    }
                    else
                    {
                        std::array<std::tuple<size_t, size_t>, 5> v342;
                        for (std::size_t v343 = 0; v343 < 5; ++v343)
                        {
                            const bool v344 = (((static_cast<unsigned long long>(v338) >> v343) & 1u) != 0);
                            const bool v345 = (v344 == true);
                            size_t v346;
                            size_t v347;
                            if (v345)
                            {
                                v346 = std::get<0>(state.m_requested.m_edges[v343]);
                                v347 = std::get<1>(state.m_requested.m_edges[v343]);
                            }
                            else
                            {
                                v346 = std::get<0>(std::get<0>(state.m_sample.m_loops[v343]));
                                v347 = std::get<1>(std::get<0>(state.m_sample.m_loops[v343]));
                            }

                            std::get<0>(v342[v343]) = v346;
                            std::get<1>(v342[v343]) = v347;
                        }

                        std::array<size_t, 6> v348;
                        for (std::size_t v349 = 0; v349 < 6; ++v349)
                        {
                            v348[v349] = 1;
                        }

                        struct loop_v350_Type
                        {
                            bool m_present;
                            struct
                            {
                                std::array<size_t, 6> m_ratios;
                                size_t m_common;
                            } m_value;

                        };

                        [[maybe_unused]] loop_v350_Type loop_v350;
                        loop_v350.m_present = true;
                        loop_v350.m_value.m_ratios = v348;
                        loop_v350.m_value.m_common = 1;
                        for (std::size_t v351 = 0; v351 < 5; ++v351)
                        {
                            bool v372;
                            std::array<size_t, 6> v373;
                            size_t v374;
                            if (loop_v350.m_present)
                            {
                                const size_t v352 = (static_cast<size_t>(4) - static_cast<size_t>(v351));
                                const size_t v353 = (static_cast<size_t>(9223372036854775807) / static_cast<size_t>(loop_v350.m_value.m_ratios[std::get<0>(v342[v352])]));
                                const bool v354 = (std::get<1>(v342[v352]) <= v353);
                                bool v356;
                                size_t v357;
                                if (v354)
                                {
                                    const size_t v355 = (static_cast<size_t>(loop_v350.m_value.m_ratios[std::get<0>(v342[v352])]) * static_cast<size_t>(std::get<1>(v342[v352])));
                                    v356 = true;
                                    v357 = v355;
                                }
                                else
                                {
                                    v356 = false;
                                    v357 = size_t{};
                                }

                                bool v369;
                                std::array<size_t, 6> v370;
                                size_t v371;
                                if (v356)
                                {
                                    const size_t v358 = std::gcd<size_t, size_t>(loop_v350.m_value.m_common, v357);
                                    const size_t v359 = (static_cast<size_t>(loop_v350.m_value.m_common) / static_cast<size_t>(v358));
                                    const size_t v360 = (static_cast<size_t>(9223372036854775807) / static_cast<size_t>(v359));
                                    const bool v361 = (v357 <= v360);
                                    bool v363;
                                    size_t v364;
                                    if (v361)
                                    {
                                        const size_t v362 = (static_cast<size_t>(v359) * static_cast<size_t>(v357));
                                        v363 = true;
                                        v364 = v362;
                                    }
                                    else
                                    {
                                        v363 = false;
                                        v364 = size_t{};
                                    }

                                    bool v365;
                                    std::array<size_t, 6> v366;
                                    size_t v368;
                                    if (v363)
                                    {
                                        v365 = true;
                                        std::array<size_t, 6> v367 = loop_v350.m_value.m_ratios;
                                        v367[v352] = v357;
                                        v366 = v367;
                                        v368 = v364;
                                    }
                                    else
                                    {
                                        v365 = false;
                                        v366 = std::array<size_t, 6>{};
                                        v368 = size_t{};
                                    }

                                    v369 = v365;
                                    v370 = v366;
                                    v371 = v368;
                                }
                                else
                                {
                                    v369 = false;
                                    v370 = std::array<size_t, 6>{};
                                    v371 = size_t{};
                                }

                                v372 = v369;
                                v373 = v370;
                                v374 = v371;
                            }
                            else
                            {
                                v372 = false;
                                v373 = std::array<size_t, 6>{};
                                v374 = size_t{};
                            }

                            loop_v350.m_present = v372;
                            loop_v350.m_value.m_ratios = v373;
                            loop_v350.m_value.m_common = v374;
                        }

                        bool v378;
                        std::array<size_t, 6> v379;
                        std::array<size_t, 6> v380;
                        if (loop_v350.m_present)
                        {
                            std::array<size_t, 6> v375;
                            for (std::size_t v376 = 0; v376 < 6; ++v376)
                            {
                                const size_t v377 = (static_cast<size_t>(loop_v350.m_value.m_common) / static_cast<size_t>(loop_v350.m_value.m_ratios[v376]));
                                v375[v376] = v377;
                            }

                            v378 = true;
                            v379 = loop_v350.m_value.m_ratios;
                            v380 = v375;
                        }
                        else
                        {
                            v378 = false;
                            v379 = std::array<size_t, 6>{};
                            v380 = std::array<size_t, 6>{};
                        }

                        bool v388;
                        if (v378)
                        {
                            struct loop_v381_Type
                            {
                            };

                            [[maybe_unused]] loop_v381_Type loop_v381;
                            for (std::size_t v382 = 0; v382 < 6; ++v382)
                            {
                                const bool v383 = (v382 < 5);
                                size_t v384;
                                size_t v385;
                                if (v383)
                                {
                                    v384 = std::get<0>(v342[v382]);
                                    v385 = std::get<1>(v342[v382]);
                                }
                                else
                                {
                                    v384 = std::get<0>(std::get<0>(state.m_sample.m_loops[v382]));
                                    v385 = std::get<1>(std::get<0>(state.m_sample.m_loops[v382]));
                                }

                                const size_t v386 = v379[v382];
                                const size_t v387 = v380[v382];
                                std::get<0>(std::get<0>(state.m_sample.m_loops[v382])) = v384;
                                std::get<1>(std::get<0>(state.m_sample.m_loops[v382])) = v385;
                                std::get<2>(state.m_sample.m_loops[v382]) = v386;
                                std::get<3>(state.m_sample.m_loops[v382]) = v387;
                            }

                            v388 = true;
                        }
                        else
                        {
                            v388 = false;
                        }

                        v389 = v388;
                    }

                    const bool v390 = (v389 == true);
                    if (v390)
                    {
                        const std::int64_t v391 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                        const double v392 = static_cast<double>(v391);
                        const double v393 = (state.m_sample.m_unmodulatedPhase * v392);
                        const double v394 = std::floor(v393);
                        const std::int64_t v395 = CodegenInteger::SaturatingFromFloat(v394);
                        const std::int64_t v396 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                        const double v397 = static_cast<double>(v396);
                        const double v398 = (state.m_sample.m_modulatedPhase * v397);
                        const double v399 = std::floor(v398);
                        const std::int64_t v400 = CodegenInteger::SaturatingFromFloat(v399);
                        state.m_sample.m_unmodulatedGlobalTickPosition = v395;
                        state.m_sample.m_modulatedGlobalTickPosition = v400;
                        const bool v401 = true;
                        const bool v402 = true;
                        state.m_sample.m_anyChange = v401;
                        state.m_sample.m_rebased = v402;
                        const bool v403 = (v51 == true);
                        std::int64_t v409;
                        if (v403)
                        {
                            v409 = static_cast<std::int64_t>(-1LL);
                        }
                        else
                        {
                            const std::int64_t v404 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                            const double v405 = static_cast<double>(v404);
                            const double v406 = (v1 * v405);
                            const double v407 = std::floor(v406);
                            const std::int64_t v408 = CodegenInteger::SaturatingFromFloat(v407);
                            v409 = v408;
                        }

                        state.m_sample.m_previousModulatedGlobalTickPosition = v409;
                        struct loop_v410_Type
                        {
                        };

                        [[maybe_unused]] loop_v410_Type loop_v410;
                        for (std::size_t v411 = 0; v411 < 6; ++v411)
                        {
                            const bool v412 = (std::get<6>(state.m_sample.m_loops[v411]) == true);
                            if (v412)
                            {
                                const bool v413 = (static_cast<std::int64_t>(0LL) <= std::get<0>(state.m_requested.m_rhythms[v411]));
                                bool v415;
                                size_t v416;
                                if (v413)
                                {
                                    const size_t v414 = static_cast<size_t>(std::get<0>(state.m_requested.m_rhythms[v411]));
                                    v415 = true;
                                    v416 = std::get<3>(state.m_sample.m_loops[v414]);
                                }
                                else
                                {
                                    v415 = false;
                                    v416 = size_t{};
                                }

                                const std::int64_t v417 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[v411]));
                                const std::int64_t v418 = CodegenInteger::FloorDiv(state.m_sample.m_modulatedGlobalTickPosition, v417);
                                bool v424;
                                size_t v425;
                                if (v415)
                                {
                                    const size_t v419 = (static_cast<size_t>(v416) % static_cast<size_t>(std::get<3>(state.m_sample.m_loops[v411])));
                                    const bool v420 = (v419 == 0);
                                    bool v422;
                                    size_t v423;
                                    if (v420)
                                    {
                                        const size_t v421 = (static_cast<size_t>(v416) / static_cast<size_t>(std::get<3>(state.m_sample.m_loops[v411])));
                                        v422 = true;
                                        v423 = v421;
                                    }
                                    else
                                    {
                                        v422 = false;
                                        v423 = size_t{};
                                    }

                                    v424 = v422;
                                    v425 = v423;
                                }
                                else
                                {
                                    v424 = false;
                                    v425 = size_t{};
                                }

                                std::int64_t v428;
                                if (v424)
                                {
                                    const std::int64_t v426 = static_cast<std::int64_t>(v425);
                                    const std::int64_t v427 = CodegenInteger::FloorMod(v418, v426);
                                    v428 = v427;
                                }
                                else
                                {
                                    v428 = v418;
                                }

                                const std::int64_t v429 = CodegenInteger::FloorMod(v428, std::get<1>(state.m_requested.m_rhythms[v411]));
                                const size_t v430 = static_cast<size_t>(v429);
                                const std::int64_t v431 = std::get<0>(state.m_requested.m_rhythms[v411]);
                                const std::int64_t v432 = std::get<1>(state.m_requested.m_rhythms[v411]);
                                const std::array<bool, 16> v433 = std::get<2>(state.m_requested.m_rhythms[v411]);
                                const bool v434 = std::get<2>(state.m_requested.m_rhythms[v411])[v430];
                                std::get<0>(std::get<1>(state.m_sample.m_loops[v411])) = v431;
                                std::get<1>(std::get<1>(state.m_sample.m_loops[v411])) = v432;
                                std::get<2>(std::get<1>(state.m_sample.m_loops[v411])) = v433;
                                std::get<4>(state.m_sample.m_loops[v411]) = v434;
                            }
                            else
                            {
                            }

                        }

                    }
                    else
                    {
                        const bool v435 = (v51 == true);
                        std::int64_t v441;
                        if (v435)
                        {
                            v441 = static_cast<std::int64_t>(-1LL);
                        }
                        else
                        {
                            const std::int64_t v436 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                            const double v437 = static_cast<double>(v436);
                            const double v438 = (v1 * v437);
                            const double v439 = std::floor(v438);
                            const std::int64_t v440 = CodegenInteger::SaturatingFromFloat(v439);
                            v441 = v440;
                        }

                        state.m_sample.m_previousModulatedGlobalTickPosition = v441;
                        struct loop_v442_Type
                        {
                        };

                        [[maybe_unused]] loop_v442_Type loop_v442;
                        for (std::size_t v443 = 0; v443 < 6; ++v443)
                        {
                            const bool v444 = (std::get<6>(state.m_sample.m_loops[v443]) == true);
                            if (v444)
                            {
                                const bool v445 = (static_cast<std::int64_t>(0LL) <= std::get<0>(state.m_requested.m_rhythms[v443]));
                                bool v447;
                                size_t v448;
                                if (v445)
                                {
                                    const size_t v446 = static_cast<size_t>(std::get<0>(state.m_requested.m_rhythms[v443]));
                                    v447 = true;
                                    v448 = std::get<3>(state.m_sample.m_loops[v446]);
                                }
                                else
                                {
                                    v447 = false;
                                    v448 = size_t{};
                                }

                                const std::int64_t v449 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[v443]));
                                const std::int64_t v450 = CodegenInteger::FloorDiv(state.m_sample.m_modulatedGlobalTickPosition, v449);
                                bool v456;
                                size_t v457;
                                if (v447)
                                {
                                    const size_t v451 = (static_cast<size_t>(v448) % static_cast<size_t>(std::get<3>(state.m_sample.m_loops[v443])));
                                    const bool v452 = (v451 == 0);
                                    bool v454;
                                    size_t v455;
                                    if (v452)
                                    {
                                        const size_t v453 = (static_cast<size_t>(v448) / static_cast<size_t>(std::get<3>(state.m_sample.m_loops[v443])));
                                        v454 = true;
                                        v455 = v453;
                                    }
                                    else
                                    {
                                        v454 = false;
                                        v455 = size_t{};
                                    }

                                    v456 = v454;
                                    v457 = v455;
                                }
                                else
                                {
                                    v456 = false;
                                    v457 = size_t{};
                                }

                                std::int64_t v460;
                                if (v456)
                                {
                                    const std::int64_t v458 = static_cast<std::int64_t>(v457);
                                    const std::int64_t v459 = CodegenInteger::FloorMod(v450, v458);
                                    v460 = v459;
                                }
                                else
                                {
                                    v460 = v450;
                                }

                                const std::int64_t v461 = CodegenInteger::FloorMod(v460, std::get<1>(state.m_requested.m_rhythms[v443]));
                                const size_t v462 = static_cast<size_t>(v461);
                                const std::int64_t v463 = std::get<0>(state.m_requested.m_rhythms[v443]);
                                const std::int64_t v464 = std::get<1>(state.m_requested.m_rhythms[v443]);
                                const std::array<bool, 16> v465 = std::get<2>(state.m_requested.m_rhythms[v443]);
                                const bool v466 = std::get<2>(state.m_requested.m_rhythms[v443])[v462];
                                std::get<0>(std::get<1>(state.m_sample.m_loops[v443])) = v463;
                                std::get<1>(std::get<1>(state.m_sample.m_loops[v443])) = v464;
                                std::get<2>(std::get<1>(state.m_sample.m_loops[v443])) = v465;
                                std::get<4>(state.m_sample.m_loops[v443]) = v466;
                            }
                            else
                            {
                            }

                        }

                    }

                }
                else
                {
                    const bool v467 = (v51 == true);
                    std::int64_t v473;
                    if (v467)
                    {
                        v473 = static_cast<std::int64_t>(-1LL);
                    }
                    else
                    {
                        const std::int64_t v468 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                        const double v469 = static_cast<double>(v468);
                        const double v470 = (v1 * v469);
                        const double v471 = std::floor(v470);
                        const std::int64_t v472 = CodegenInteger::SaturatingFromFloat(v471);
                        v473 = v472;
                    }

                    state.m_sample.m_previousModulatedGlobalTickPosition = v473;
                    struct loop_v474_Type
                    {
                    };

                    [[maybe_unused]] loop_v474_Type loop_v474;
                    for (std::size_t v475 = 0; v475 < 6; ++v475)
                    {
                        const bool v476 = (std::get<6>(state.m_sample.m_loops[v475]) == true);
                        if (v476)
                        {
                            const bool v477 = (static_cast<std::int64_t>(0LL) <= std::get<0>(state.m_requested.m_rhythms[v475]));
                            bool v479;
                            size_t v480;
                            if (v477)
                            {
                                const size_t v478 = static_cast<size_t>(std::get<0>(state.m_requested.m_rhythms[v475]));
                                v479 = true;
                                v480 = std::get<3>(state.m_sample.m_loops[v478]);
                            }
                            else
                            {
                                v479 = false;
                                v480 = size_t{};
                            }

                            const std::int64_t v481 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[v475]));
                            const std::int64_t v482 = CodegenInteger::FloorDiv(state.m_sample.m_modulatedGlobalTickPosition, v481);
                            bool v488;
                            size_t v489;
                            if (v479)
                            {
                                const size_t v483 = (static_cast<size_t>(v480) % static_cast<size_t>(std::get<3>(state.m_sample.m_loops[v475])));
                                const bool v484 = (v483 == 0);
                                bool v486;
                                size_t v487;
                                if (v484)
                                {
                                    const size_t v485 = (static_cast<size_t>(v480) / static_cast<size_t>(std::get<3>(state.m_sample.m_loops[v475])));
                                    v486 = true;
                                    v487 = v485;
                                }
                                else
                                {
                                    v486 = false;
                                    v487 = size_t{};
                                }

                                v488 = v486;
                                v489 = v487;
                            }
                            else
                            {
                                v488 = false;
                                v489 = size_t{};
                            }

                            std::int64_t v492;
                            if (v488)
                            {
                                const std::int64_t v490 = static_cast<std::int64_t>(v489);
                                const std::int64_t v491 = CodegenInteger::FloorMod(v482, v490);
                                v492 = v491;
                            }
                            else
                            {
                                v492 = v482;
                            }

                            const std::int64_t v493 = CodegenInteger::FloorMod(v492, std::get<1>(state.m_requested.m_rhythms[v475]));
                            const size_t v494 = static_cast<size_t>(v493);
                            const std::int64_t v495 = std::get<0>(state.m_requested.m_rhythms[v475]);
                            const std::int64_t v496 = std::get<1>(state.m_requested.m_rhythms[v475]);
                            const std::array<bool, 16> v497 = std::get<2>(state.m_requested.m_rhythms[v475]);
                            const bool v498 = std::get<2>(state.m_requested.m_rhythms[v475])[v494];
                            std::get<0>(std::get<1>(state.m_sample.m_loops[v475])) = v495;
                            std::get<1>(std::get<1>(state.m_sample.m_loops[v475])) = v496;
                            std::get<2>(std::get<1>(state.m_sample.m_loops[v475])) = v497;
                            std::get<4>(state.m_sample.m_loops[v475]) = v498;
                        }
                        else
                        {
                        }

                    }

                }

            }
            else
            {
                const std::int64_t v499 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                const double v500 = static_cast<double>(v499);
                const double v501 = (state.m_sample.m_unmodulatedPhase * v500);
                const double v502 = std::floor(v501);
                const std::int64_t v503 = CodegenInteger::SaturatingFromFloat(v502);
                const std::int64_t v504 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                const double v505 = static_cast<double>(v504);
                const double v506 = (state.m_sample.m_modulatedPhase * v505);
                const double v507 = std::floor(v506);
                const std::int64_t v508 = CodegenInteger::SaturatingFromFloat(v507);
                state.m_sample.m_unmodulatedGlobalTickPosition = v503;
                state.m_sample.m_modulatedGlobalTickPosition = v508;
                const std::int64_t v514 = state.m_sample.m_unmodulatedGlobalTickPosition;
                const std::int64_t v515 = state.m_sample.m_modulatedGlobalTickPosition;
                bool v540;
                if (v51)
                {
                    v540 = true;
                }
                else
                {
                    const size_t v528 = std::get<3>(state.m_sample.m_loops[5]);
                    const std::int64_t v532 = static_cast<std::int64_t>(v528);
                    const double v533 = static_cast<double>(v532);
                    const double v534 = (v1 * v533);
                    const double v535 = std::floor(v534);
                    const std::int64_t v536 = CodegenInteger::SaturatingFromFloat(v535);
                    const bool v537 = (v515 == v536);
                    bool v538;
                    if (v537)
                    {
                        v538 = true;
                    }
                    else
                    {
                        v538 = false;
                    }

                    const bool v539 = !v538;
                    v540 = v539;
                }

                struct loop_v541_Type
                {
                    unsigned char m_unmodulated;
                    unsigned char m_modulated;
                    bool m_anyChange;
                };

                [[maybe_unused]] loop_v541_Type loop_v541;
                loop_v541.m_unmodulated = static_cast<unsigned char>(0ULL);
                loop_v541.m_modulated = static_cast<unsigned char>(0ULL);
                loop_v541.m_anyChange = v540;
                for (std::size_t v542 = 0; v542 < 6; ++v542)
                {
                    const size_t v549 = std::get<3>(state.m_sample.m_loops[v542]);
                    const unsigned char v553 = static_cast<unsigned char>((v542 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v542 : 0ULL) & 63ULL);
                    bool v576;
                    if (v51)
                    {
                        v576 = true;
                    }
                    else
                    {
                        const std::int64_t v554 = static_cast<std::int64_t>(v549);
                        const std::int64_t v555 = CodegenInteger::FloorDiv(v514, v554);
                        const size_t v562 = std::get<3>(state.m_sample.m_loops[5]);
                        const std::int64_t v566 = static_cast<std::int64_t>(v562);
                        const double v567 = static_cast<double>(v566);
                        const double v568 = (v0 * v567);
                        const double v569 = std::floor(v568);
                        const std::int64_t v570 = CodegenInteger::SaturatingFromFloat(v569);
                        const std::int64_t v571 = static_cast<std::int64_t>(v549);
                        const std::int64_t v572 = CodegenInteger::FloorDiv(v570, v571);
                        const bool v573 = (v555 == v572);
                        bool v574;
                        if (v573)
                        {
                            v574 = true;
                        }
                        else
                        {
                            v574 = false;
                        }

                        const bool v575 = !v574;
                        v576 = v575;
                    }

                    const bool v577 = (v576 == true);
                    unsigned char v579;
                    if (v577)
                    {
                        const unsigned char v578 = (loop_v541.m_unmodulated | v553);
                        v579 = v578;
                    }
                    else
                    {
                        v579 = loop_v541.m_unmodulated;
                    }

                    bool v602;
                    if (v51)
                    {
                        v602 = true;
                    }
                    else
                    {
                        const std::int64_t v580 = static_cast<std::int64_t>(v549);
                        const std::int64_t v581 = CodegenInteger::FloorDiv(v515, v580);
                        const size_t v588 = std::get<3>(state.m_sample.m_loops[5]);
                        const std::int64_t v592 = static_cast<std::int64_t>(v588);
                        const double v593 = static_cast<double>(v592);
                        const double v594 = (v1 * v593);
                        const double v595 = std::floor(v594);
                        const std::int64_t v596 = CodegenInteger::SaturatingFromFloat(v595);
                        const std::int64_t v597 = static_cast<std::int64_t>(v549);
                        const std::int64_t v598 = CodegenInteger::FloorDiv(v596, v597);
                        const bool v599 = (v581 == v598);
                        bool v600;
                        if (v599)
                        {
                            v600 = true;
                        }
                        else
                        {
                            v600 = false;
                        }

                        const bool v601 = !v600;
                        v602 = v601;
                    }

                    const bool v603 = (v602 == true);
                    unsigned char v605;
                    if (v603)
                    {
                        const unsigned char v604 = (loop_v541.m_modulated | v553);
                        v605 = v604;
                    }
                    else
                    {
                        v605 = loop_v541.m_modulated;
                    }

                    loop_v541.m_unmodulated = v579;
                    loop_v541.m_modulated = v605;
                }

                const bool v606 = loop_v541.m_anyChange;
                state.m_sample.m_anyChange = v606;
                struct loop_v607_Type
                {
                };

                [[maybe_unused]] loop_v607_Type loop_v607;
                for (std::size_t v608 = 0; v608 < 6; ++v608)
                {
                    const bool v609 = (((static_cast<unsigned long long>(loop_v541.m_unmodulated) >> v608) & 1u) != 0);
                    const bool v610 = (((static_cast<unsigned long long>(loop_v541.m_modulated) >> v608) & 1u) != 0);
                    std::get<5>(state.m_sample.m_loops[v608]) = v609;
                    std::get<6>(state.m_sample.m_loops[v608]) = v610;
                }

                const bool v611 = !v51;
                const bool v612 = (v611 == true);
                if (v612)
                {
                    [[maybe_unused]] unsigned char loop_v613;
                    loop_v613 = static_cast<unsigned char>(0ULL);
                    for (std::size_t v614 = 0; v614 < 5; ++v614)
                    {
                        const bool v615 = (std::get<0>(std::get<0>(state.m_sample.m_loops[v614])) == std::get<0>(state.m_requested.m_edges[v614]));
                        bool v616;
                        if (v615)
                        {
                            v616 = true;
                        }
                        else
                        {
                            v616 = false;
                        }

                        const bool v617 = !v616;
                        bool v621;
                        if (v617)
                        {
                            v621 = true;
                        }
                        else
                        {
                            const bool v618 = (std::get<1>(std::get<0>(state.m_sample.m_loops[v614])) == std::get<1>(state.m_requested.m_edges[v614]));
                            bool v619;
                            if (v618)
                            {
                                v619 = true;
                            }
                            else
                            {
                                v619 = false;
                            }

                            const bool v620 = !v619;
                            v621 = v620;
                        }

                        bool v623;
                        if (v621)
                        {
                            bool v622;
                            if (std::get<6>(state.m_sample.m_loops[std::get<0>(std::get<0>(state.m_sample.m_loops[v614]))]))
                            {
                                v622 = std::get<6>(state.m_sample.m_loops[std::get<0>(state.m_requested.m_edges[v614])]);
                            }
                            else
                            {
                                v622 = false;
                            }

                            v623 = v622;
                        }
                        else
                        {
                            v623 = false;
                        }

                        const bool v624 = (v623 == true);
                        unsigned char v627;
                        if (v624)
                        {
                            const unsigned char v625 = static_cast<unsigned char>((v614 < 5 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v614 : 0ULL) & 31ULL);
                            const unsigned char v626 = (loop_v613 | v625);
                            v627 = v626;
                        }
                        else
                        {
                            v627 = loop_v613;
                        }

                        loop_v613 = v627;
                    }

                    const unsigned char v628 = loop_v613;
                    const bool v629 = (v628 == static_cast<unsigned char>(0ULL));
                    bool v630;
                    if (v629)
                    {
                        v630 = true;
                    }
                    else
                    {
                        v630 = false;
                    }

                    const bool v631 = (v630 == true);
                    bool v679;
                    if (v631)
                    {
                        v679 = false;
                    }
                    else
                    {
                        std::array<std::tuple<size_t, size_t>, 5> v632;
                        for (std::size_t v633 = 0; v633 < 5; ++v633)
                        {
                            const bool v634 = (((static_cast<unsigned long long>(v628) >> v633) & 1u) != 0);
                            const bool v635 = (v634 == true);
                            size_t v636;
                            size_t v637;
                            if (v635)
                            {
                                v636 = std::get<0>(state.m_requested.m_edges[v633]);
                                v637 = std::get<1>(state.m_requested.m_edges[v633]);
                            }
                            else
                            {
                                v636 = std::get<0>(std::get<0>(state.m_sample.m_loops[v633]));
                                v637 = std::get<1>(std::get<0>(state.m_sample.m_loops[v633]));
                            }

                            std::get<0>(v632[v633]) = v636;
                            std::get<1>(v632[v633]) = v637;
                        }

                        std::array<size_t, 6> v638;
                        for (std::size_t v639 = 0; v639 < 6; ++v639)
                        {
                            v638[v639] = 1;
                        }

                        struct loop_v640_Type
                        {
                            bool m_present;
                            struct
                            {
                                std::array<size_t, 6> m_ratios;
                                size_t m_common;
                            } m_value;

                        };

                        [[maybe_unused]] loop_v640_Type loop_v640;
                        loop_v640.m_present = true;
                        loop_v640.m_value.m_ratios = v638;
                        loop_v640.m_value.m_common = 1;
                        for (std::size_t v641 = 0; v641 < 5; ++v641)
                        {
                            bool v662;
                            std::array<size_t, 6> v663;
                            size_t v664;
                            if (loop_v640.m_present)
                            {
                                const size_t v642 = (static_cast<size_t>(4) - static_cast<size_t>(v641));
                                const size_t v643 = (static_cast<size_t>(9223372036854775807) / static_cast<size_t>(loop_v640.m_value.m_ratios[std::get<0>(v632[v642])]));
                                const bool v644 = (std::get<1>(v632[v642]) <= v643);
                                bool v646;
                                size_t v647;
                                if (v644)
                                {
                                    const size_t v645 = (static_cast<size_t>(loop_v640.m_value.m_ratios[std::get<0>(v632[v642])]) * static_cast<size_t>(std::get<1>(v632[v642])));
                                    v646 = true;
                                    v647 = v645;
                                }
                                else
                                {
                                    v646 = false;
                                    v647 = size_t{};
                                }

                                bool v659;
                                std::array<size_t, 6> v660;
                                size_t v661;
                                if (v646)
                                {
                                    const size_t v648 = std::gcd<size_t, size_t>(loop_v640.m_value.m_common, v647);
                                    const size_t v649 = (static_cast<size_t>(loop_v640.m_value.m_common) / static_cast<size_t>(v648));
                                    const size_t v650 = (static_cast<size_t>(9223372036854775807) / static_cast<size_t>(v649));
                                    const bool v651 = (v647 <= v650);
                                    bool v653;
                                    size_t v654;
                                    if (v651)
                                    {
                                        const size_t v652 = (static_cast<size_t>(v649) * static_cast<size_t>(v647));
                                        v653 = true;
                                        v654 = v652;
                                    }
                                    else
                                    {
                                        v653 = false;
                                        v654 = size_t{};
                                    }

                                    bool v655;
                                    std::array<size_t, 6> v656;
                                    size_t v658;
                                    if (v653)
                                    {
                                        v655 = true;
                                        std::array<size_t, 6> v657 = loop_v640.m_value.m_ratios;
                                        v657[v642] = v647;
                                        v656 = v657;
                                        v658 = v654;
                                    }
                                    else
                                    {
                                        v655 = false;
                                        v656 = std::array<size_t, 6>{};
                                        v658 = size_t{};
                                    }

                                    v659 = v655;
                                    v660 = v656;
                                    v661 = v658;
                                }
                                else
                                {
                                    v659 = false;
                                    v660 = std::array<size_t, 6>{};
                                    v661 = size_t{};
                                }

                                v662 = v659;
                                v663 = v660;
                                v664 = v661;
                            }
                            else
                            {
                                v662 = false;
                                v663 = std::array<size_t, 6>{};
                                v664 = size_t{};
                            }

                            loop_v640.m_present = v662;
                            loop_v640.m_value.m_ratios = v663;
                            loop_v640.m_value.m_common = v664;
                        }

                        bool v668;
                        std::array<size_t, 6> v669;
                        std::array<size_t, 6> v670;
                        if (loop_v640.m_present)
                        {
                            std::array<size_t, 6> v665;
                            for (std::size_t v666 = 0; v666 < 6; ++v666)
                            {
                                const size_t v667 = (static_cast<size_t>(loop_v640.m_value.m_common) / static_cast<size_t>(loop_v640.m_value.m_ratios[v666]));
                                v665[v666] = v667;
                            }

                            v668 = true;
                            v669 = loop_v640.m_value.m_ratios;
                            v670 = v665;
                        }
                        else
                        {
                            v668 = false;
                            v669 = std::array<size_t, 6>{};
                            v670 = std::array<size_t, 6>{};
                        }

                        bool v678;
                        if (v668)
                        {
                            struct loop_v671_Type
                            {
                            };

                            [[maybe_unused]] loop_v671_Type loop_v671;
                            for (std::size_t v672 = 0; v672 < 6; ++v672)
                            {
                                const bool v673 = (v672 < 5);
                                size_t v674;
                                size_t v675;
                                if (v673)
                                {
                                    v674 = std::get<0>(v632[v672]);
                                    v675 = std::get<1>(v632[v672]);
                                }
                                else
                                {
                                    v674 = std::get<0>(std::get<0>(state.m_sample.m_loops[v672]));
                                    v675 = std::get<1>(std::get<0>(state.m_sample.m_loops[v672]));
                                }

                                const size_t v676 = v669[v672];
                                const size_t v677 = v670[v672];
                                std::get<0>(std::get<0>(state.m_sample.m_loops[v672])) = v674;
                                std::get<1>(std::get<0>(state.m_sample.m_loops[v672])) = v675;
                                std::get<2>(state.m_sample.m_loops[v672]) = v676;
                                std::get<3>(state.m_sample.m_loops[v672]) = v677;
                            }

                            v678 = true;
                        }
                        else
                        {
                            v678 = false;
                        }

                        v679 = v678;
                    }

                    const bool v680 = (v679 == true);
                    if (v680)
                    {
                        const std::int64_t v681 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                        const double v682 = static_cast<double>(v681);
                        const double v683 = (state.m_sample.m_unmodulatedPhase * v682);
                        const double v684 = std::floor(v683);
                        const std::int64_t v685 = CodegenInteger::SaturatingFromFloat(v684);
                        const std::int64_t v686 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                        const double v687 = static_cast<double>(v686);
                        const double v688 = (state.m_sample.m_modulatedPhase * v687);
                        const double v689 = std::floor(v688);
                        const std::int64_t v690 = CodegenInteger::SaturatingFromFloat(v689);
                        state.m_sample.m_unmodulatedGlobalTickPosition = v685;
                        state.m_sample.m_modulatedGlobalTickPosition = v690;
                        const bool v691 = true;
                        const bool v692 = true;
                        state.m_sample.m_anyChange = v691;
                        state.m_sample.m_rebased = v692;
                        const bool v693 = (v51 == true);
                        std::int64_t v699;
                        if (v693)
                        {
                            v699 = static_cast<std::int64_t>(-1LL);
                        }
                        else
                        {
                            const std::int64_t v694 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                            const double v695 = static_cast<double>(v694);
                            const double v696 = (v1 * v695);
                            const double v697 = std::floor(v696);
                            const std::int64_t v698 = CodegenInteger::SaturatingFromFloat(v697);
                            v699 = v698;
                        }

                        state.m_sample.m_previousModulatedGlobalTickPosition = v699;
                        struct loop_v700_Type
                        {
                        };

                        [[maybe_unused]] loop_v700_Type loop_v700;
                        for (std::size_t v701 = 0; v701 < 6; ++v701)
                        {
                            const bool v702 = (std::get<6>(state.m_sample.m_loops[v701]) == true);
                            if (v702)
                            {
                                const bool v703 = (static_cast<std::int64_t>(0LL) <= std::get<0>(state.m_requested.m_rhythms[v701]));
                                bool v705;
                                size_t v706;
                                if (v703)
                                {
                                    const size_t v704 = static_cast<size_t>(std::get<0>(state.m_requested.m_rhythms[v701]));
                                    v705 = true;
                                    v706 = std::get<3>(state.m_sample.m_loops[v704]);
                                }
                                else
                                {
                                    v705 = false;
                                    v706 = size_t{};
                                }

                                const std::int64_t v707 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[v701]));
                                const std::int64_t v708 = CodegenInteger::FloorDiv(state.m_sample.m_modulatedGlobalTickPosition, v707);
                                bool v714;
                                size_t v715;
                                if (v705)
                                {
                                    const size_t v709 = (static_cast<size_t>(v706) % static_cast<size_t>(std::get<3>(state.m_sample.m_loops[v701])));
                                    const bool v710 = (v709 == 0);
                                    bool v712;
                                    size_t v713;
                                    if (v710)
                                    {
                                        const size_t v711 = (static_cast<size_t>(v706) / static_cast<size_t>(std::get<3>(state.m_sample.m_loops[v701])));
                                        v712 = true;
                                        v713 = v711;
                                    }
                                    else
                                    {
                                        v712 = false;
                                        v713 = size_t{};
                                    }

                                    v714 = v712;
                                    v715 = v713;
                                }
                                else
                                {
                                    v714 = false;
                                    v715 = size_t{};
                                }

                                std::int64_t v718;
                                if (v714)
                                {
                                    const std::int64_t v716 = static_cast<std::int64_t>(v715);
                                    const std::int64_t v717 = CodegenInteger::FloorMod(v708, v716);
                                    v718 = v717;
                                }
                                else
                                {
                                    v718 = v708;
                                }

                                const std::int64_t v719 = CodegenInteger::FloorMod(v718, std::get<1>(state.m_requested.m_rhythms[v701]));
                                const size_t v720 = static_cast<size_t>(v719);
                                const std::int64_t v721 = std::get<0>(state.m_requested.m_rhythms[v701]);
                                const std::int64_t v722 = std::get<1>(state.m_requested.m_rhythms[v701]);
                                const std::array<bool, 16> v723 = std::get<2>(state.m_requested.m_rhythms[v701]);
                                const bool v724 = std::get<2>(state.m_requested.m_rhythms[v701])[v720];
                                std::get<0>(std::get<1>(state.m_sample.m_loops[v701])) = v721;
                                std::get<1>(std::get<1>(state.m_sample.m_loops[v701])) = v722;
                                std::get<2>(std::get<1>(state.m_sample.m_loops[v701])) = v723;
                                std::get<4>(state.m_sample.m_loops[v701]) = v724;
                            }
                            else
                            {
                            }

                        }

                    }
                    else
                    {
                        const bool v725 = (v51 == true);
                        std::int64_t v731;
                        if (v725)
                        {
                            v731 = static_cast<std::int64_t>(-1LL);
                        }
                        else
                        {
                            const std::int64_t v726 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                            const double v727 = static_cast<double>(v726);
                            const double v728 = (v1 * v727);
                            const double v729 = std::floor(v728);
                            const std::int64_t v730 = CodegenInteger::SaturatingFromFloat(v729);
                            v731 = v730;
                        }

                        state.m_sample.m_previousModulatedGlobalTickPosition = v731;
                        struct loop_v732_Type
                        {
                        };

                        [[maybe_unused]] loop_v732_Type loop_v732;
                        for (std::size_t v733 = 0; v733 < 6; ++v733)
                        {
                            const bool v734 = (std::get<6>(state.m_sample.m_loops[v733]) == true);
                            if (v734)
                            {
                                const bool v735 = (static_cast<std::int64_t>(0LL) <= std::get<0>(state.m_requested.m_rhythms[v733]));
                                bool v737;
                                size_t v738;
                                if (v735)
                                {
                                    const size_t v736 = static_cast<size_t>(std::get<0>(state.m_requested.m_rhythms[v733]));
                                    v737 = true;
                                    v738 = std::get<3>(state.m_sample.m_loops[v736]);
                                }
                                else
                                {
                                    v737 = false;
                                    v738 = size_t{};
                                }

                                const std::int64_t v739 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[v733]));
                                const std::int64_t v740 = CodegenInteger::FloorDiv(state.m_sample.m_modulatedGlobalTickPosition, v739);
                                bool v746;
                                size_t v747;
                                if (v737)
                                {
                                    const size_t v741 = (static_cast<size_t>(v738) % static_cast<size_t>(std::get<3>(state.m_sample.m_loops[v733])));
                                    const bool v742 = (v741 == 0);
                                    bool v744;
                                    size_t v745;
                                    if (v742)
                                    {
                                        const size_t v743 = (static_cast<size_t>(v738) / static_cast<size_t>(std::get<3>(state.m_sample.m_loops[v733])));
                                        v744 = true;
                                        v745 = v743;
                                    }
                                    else
                                    {
                                        v744 = false;
                                        v745 = size_t{};
                                    }

                                    v746 = v744;
                                    v747 = v745;
                                }
                                else
                                {
                                    v746 = false;
                                    v747 = size_t{};
                                }

                                std::int64_t v750;
                                if (v746)
                                {
                                    const std::int64_t v748 = static_cast<std::int64_t>(v747);
                                    const std::int64_t v749 = CodegenInteger::FloorMod(v740, v748);
                                    v750 = v749;
                                }
                                else
                                {
                                    v750 = v740;
                                }

                                const std::int64_t v751 = CodegenInteger::FloorMod(v750, std::get<1>(state.m_requested.m_rhythms[v733]));
                                const size_t v752 = static_cast<size_t>(v751);
                                const std::int64_t v753 = std::get<0>(state.m_requested.m_rhythms[v733]);
                                const std::int64_t v754 = std::get<1>(state.m_requested.m_rhythms[v733]);
                                const std::array<bool, 16> v755 = std::get<2>(state.m_requested.m_rhythms[v733]);
                                const bool v756 = std::get<2>(state.m_requested.m_rhythms[v733])[v752];
                                std::get<0>(std::get<1>(state.m_sample.m_loops[v733])) = v753;
                                std::get<1>(std::get<1>(state.m_sample.m_loops[v733])) = v754;
                                std::get<2>(std::get<1>(state.m_sample.m_loops[v733])) = v755;
                                std::get<4>(state.m_sample.m_loops[v733]) = v756;
                            }
                            else
                            {
                            }

                        }

                    }

                }
                else
                {
                    const bool v757 = (v51 == true);
                    std::int64_t v763;
                    if (v757)
                    {
                        v763 = static_cast<std::int64_t>(-1LL);
                    }
                    else
                    {
                        const std::int64_t v758 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[5]));
                        const double v759 = static_cast<double>(v758);
                        const double v760 = (v1 * v759);
                        const double v761 = std::floor(v760);
                        const std::int64_t v762 = CodegenInteger::SaturatingFromFloat(v761);
                        v763 = v762;
                    }

                    state.m_sample.m_previousModulatedGlobalTickPosition = v763;
                    struct loop_v764_Type
                    {
                    };

                    [[maybe_unused]] loop_v764_Type loop_v764;
                    for (std::size_t v765 = 0; v765 < 6; ++v765)
                    {
                        const bool v766 = (std::get<6>(state.m_sample.m_loops[v765]) == true);
                        if (v766)
                        {
                            const bool v767 = (static_cast<std::int64_t>(0LL) <= std::get<0>(state.m_requested.m_rhythms[v765]));
                            bool v769;
                            size_t v770;
                            if (v767)
                            {
                                const size_t v768 = static_cast<size_t>(std::get<0>(state.m_requested.m_rhythms[v765]));
                                v769 = true;
                                v770 = std::get<3>(state.m_sample.m_loops[v768]);
                            }
                            else
                            {
                                v769 = false;
                                v770 = size_t{};
                            }

                            const std::int64_t v771 = static_cast<std::int64_t>(std::get<3>(state.m_sample.m_loops[v765]));
                            const std::int64_t v772 = CodegenInteger::FloorDiv(state.m_sample.m_modulatedGlobalTickPosition, v771);
                            bool v778;
                            size_t v779;
                            if (v769)
                            {
                                const size_t v773 = (static_cast<size_t>(v770) % static_cast<size_t>(std::get<3>(state.m_sample.m_loops[v765])));
                                const bool v774 = (v773 == 0);
                                bool v776;
                                size_t v777;
                                if (v774)
                                {
                                    const size_t v775 = (static_cast<size_t>(v770) / static_cast<size_t>(std::get<3>(state.m_sample.m_loops[v765])));
                                    v776 = true;
                                    v777 = v775;
                                }
                                else
                                {
                                    v776 = false;
                                    v777 = size_t{};
                                }

                                v778 = v776;
                                v779 = v777;
                            }
                            else
                            {
                                v778 = false;
                                v779 = size_t{};
                            }

                            std::int64_t v782;
                            if (v778)
                            {
                                const std::int64_t v780 = static_cast<std::int64_t>(v779);
                                const std::int64_t v781 = CodegenInteger::FloorMod(v772, v780);
                                v782 = v781;
                            }
                            else
                            {
                                v782 = v772;
                            }

                            const std::int64_t v783 = CodegenInteger::FloorMod(v782, std::get<1>(state.m_requested.m_rhythms[v765]));
                            const size_t v784 = static_cast<size_t>(v783);
                            const std::int64_t v785 = std::get<0>(state.m_requested.m_rhythms[v765]);
                            const std::int64_t v786 = std::get<1>(state.m_requested.m_rhythms[v765]);
                            const std::array<bool, 16> v787 = std::get<2>(state.m_requested.m_rhythms[v765]);
                            const bool v788 = std::get<2>(state.m_requested.m_rhythms[v765])[v784];
                            std::get<0>(std::get<1>(state.m_sample.m_loops[v765])) = v785;
                            std::get<1>(std::get<1>(state.m_sample.m_loops[v765])) = v786;
                            std::get<2>(std::get<1>(state.m_sample.m_loops[v765])) = v787;
                            std::get<4>(state.m_sample.m_loops[v765]) = v788;
                        }
                        else
                        {
                        }

                    }

                }

            }

        }

        const double v790 = state.m_sample.m_modulatedPhase;
        const double v817 = (1.0 / input.m_periodSamples);
        PhaseClockStep::Input v818;
        v818.m_musicalPhase = v790;
        v818.m_nominalIncrement = v817;
        v818.m_running = input.m_running;
        v818.m_restart = v51;
        PhaseClockStep::Process(state.m_phaseClock, v818);
        const double v819 = state.m_sample.m_unmodulatedPhase;
        PhaseClockStep::Input v847;
        v847.m_musicalPhase = v819;
        v847.m_nominalIncrement = v817;
        v847.m_running = input.m_running;
        v847.m_restart = v51;
        PhaseClockStep::Process(state.m_unmodulatedPhaseClock, v847);
        const double v848 = input.m_periodSamples;
        state.m_globalPeriodSamples = v848;
    }

};
