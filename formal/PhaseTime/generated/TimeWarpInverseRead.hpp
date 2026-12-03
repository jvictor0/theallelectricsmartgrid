#pragma once

// Generated from PhaseTime.InverseRuntime.readAtomicFloat. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "AtomicStorage.hpp"
struct TimeWarpInverseRead
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Output
    {
        bool m_present;
        double m_value;
    };

    template<typename State>
    static Output Process(State& state, double input_m_phase, double input_m_cutoff, double input_m_missing)
    {
        [[maybe_unused]] const auto v0 = state.m_payload.m_revision.load();
        const std::uint64_t v1 = (v0 & static_cast<std::uint64_t>(1ULL));
        const bool v2 = (v1 == static_cast<std::uint64_t>(0ULL));
        bool v3;
        if (v2)
        {
            v3 = true;
        }
        else
        {
            v3 = false;
        }

        const bool v4 = (v3 == true);
        bool v173;
        double v174;
        if (v4)
        {
            [[maybe_unused]] const auto v5 = state.m_payload.m_frontierPhase.load();
            [[maybe_unused]] const auto v6 = state.m_payload.m_frontierTime.load();
            const bool v7 = std::isfinite(v6);
            const bool v8 = (v7 == true);
            bool v9;
            double v10;
            if (v8)
            {
                v9 = true;
                v10 = v6;
            }
            else
            {
                v9 = false;
                v10 = double{};
            }

            bool v11;
            double v12;
            double v13;
            if (v9)
            {
                v11 = true;
                v12 = v5;
                v13 = v10;
            }
            else
            {
                v11 = false;
                v12 = double{};
                v13 = double{};
            }

            bool v15;
            if (v11)
            {
                const bool v14 = (input_m_phase == v12);
                v15 = v14;
            }
            else
            {
                v15 = false;
            }

            const bool v16 = (v15 == true);
            bool v164;
            double v165;
            if (v16)
            {
                bool v22;
                double v23;
                if (v11)
                {
                    const bool v17 = (v13 <= input_m_cutoff);
                    bool v18;
                    if (v17)
                    {
                        v18 = true;
                    }
                    else
                    {
                        v18 = false;
                    }

                    const bool v19 = (v18 == true);
                    bool v20;
                    double v21;
                    if (v19)
                    {
                        v20 = true;
                        v21 = v13;
                    }
                    else
                    {
                        v20 = false;
                        v21 = double{};
                    }

                    v22 = v20;
                    v23 = v21;
                }
                else
                {
                    v22 = false;
                    v23 = double{};
                }

                v164 = v22;
                v165 = v23;
            }
            else
            {
                const double v24 = std::floor(input_m_phase);
                const std::int64_t v25 = static_cast<std::int64_t>(v24);
                const std::int64_t v26 = static_cast<std::int64_t>(State::x_capacity);
                const std::int64_t v27 = CodegenInteger::FloorMod(v25, v26);
                const size_t v28 = static_cast<size_t>(v27);
                [[maybe_unused]] const auto v29 = state.m_payload.m_base[v28].load();
                const bool v30 = std::isfinite(v29);
                const bool v31 = (v30 == true);
                bool v32;
                double v33;
                if (v31)
                {
                    v32 = true;
                    v33 = v29;
                }
                else
                {
                    v32 = false;
                    v33 = double{};
                }

                bool v162;
                double v163;
                if (v32)
                {
                    const std::int64_t v34 = static_cast<std::int64_t>(State::x_capacity);
                    const std::int64_t v35 = CodegenInteger::FloorMod(v25, v34);
                    const size_t v36 = static_cast<size_t>(v35);
                    [[maybe_unused]] const auto v37 = state.m_payload.m_cut[v36].load();
                    const bool v38 = std::isfinite(v37);
                    const bool v39 = (v38 == true);
                    bool v40;
                    double v41;
                    if (v39)
                    {
                        v40 = true;
                        v41 = v37;
                    }
                    else
                    {
                        v40 = false;
                        v41 = double{};
                    }

                    bool v44;
                    if (v40)
                    {
                        const bool v42 = (v41 <= input_m_phase);
                        bool v43;
                        if (v42)
                        {
                            v43 = true;
                        }
                        else
                        {
                            v43 = false;
                        }

                        v44 = v43;
                    }
                    else
                    {
                        v44 = false;
                    }

                    const bool v45 = (v44 == true);
                    double v86;
                    double v87;
                    bool v88;
                    double v89;
                    if (v45)
                    {
                        const std::int64_t v46 = static_cast<std::int64_t>(State::x_capacity);
                        const std::int64_t v47 = CodegenInteger::FloorMod(v25, v46);
                        const size_t v48 = static_cast<size_t>(v47);
                        [[maybe_unused]] const auto v49 = state.m_payload.m_startDelta[v48].load();
                        const std::int64_t v50 = static_cast<std::int64_t>(State::x_capacity);
                        const std::int64_t v51 = CodegenInteger::FloorMod(v25, v50);
                        const size_t v52 = static_cast<size_t>(v51);
                        [[maybe_unused]] const auto v53 = state.m_payload.m_endDelta[v52].load();
                        const double v54 = static_cast<double>(v53);
                        const bool v55 = std::isfinite(v54);
                        const bool v56 = (v55 == true);
                        bool v57;
                        float v58;
                        if (v56)
                        {
                            v57 = true;
                            v58 = v53;
                        }
                        else
                        {
                            v57 = false;
                            v58 = float{};
                        }

                        double v59;
                        if (v40)
                        {
                            v59 = v41;
                        }
                        else
                        {
                            v59 = input_m_phase;
                        }

                        const double v60 = static_cast<double>(v49);
                        const double v61 = (v33 + v60);
                        bool v64;
                        double v65;
                        if (v57)
                        {
                            const double v62 = static_cast<double>(v58);
                            const double v63 = (v33 + v62);
                            v64 = true;
                            v65 = v63;
                        }
                        else
                        {
                            v64 = false;
                            v65 = double{};
                        }

                        v86 = v59;
                        v87 = v61;
                        v88 = v64;
                        v89 = v65;
                    }
                    else
                    {
                        [[maybe_unused]] const auto v66 = state.m_payload.m_seedPhase.load();
                        const bool v67 = std::isfinite(v66);
                        const bool v68 = (v67 == true);
                        bool v70;
                        double v71;
                        std::int64_t v72;
                        if (v68)
                        {
                            [[maybe_unused]] const auto v69 = state.m_payload.m_seedIndex.load();
                            v70 = true;
                            v71 = v66;
                            v72 = v69;
                        }
                        else
                        {
                            v70 = false;
                            v71 = double{};
                            v72 = std::int64_t{};
                        }

                        const std::int64_t v73 = static_cast<std::int64_t>(State::x_capacity);
                        const std::int64_t v74 = CodegenInteger::FloorMod(v25, v73);
                        const size_t v75 = static_cast<size_t>(v74);
                        [[maybe_unused]] const auto v76 = state.m_payload.m_fallback[v75].load();
                        const bool v77 = std::isfinite(v76);
                        const bool v78 = (v77 == true);
                        bool v79;
                        double v80;
                        if (v78)
                        {
                            v79 = true;
                            v80 = v76;
                        }
                        else
                        {
                            v79 = false;
                            v80 = double{};
                        }

                        double v85;
                        if (v70)
                        {
                            const bool v81 = (v72 == v25);
                            double v83;
                            if (v81)
                            {
                                v83 = v71;
                            }
                            else
                            {
                                const double v82 = static_cast<double>(v25);
                                v83 = v82;
                            }

                            v85 = v83;
                        }
                        else
                        {
                            const double v84 = static_cast<double>(v25);
                            v85 = v84;
                        }

                        v86 = v85;
                        v87 = v33;
                        v88 = v79;
                        v89 = v80;
                    }

                    const bool v90 = (v88 == true);
                    double v120;
                    bool v121;
                    double v122;
                    if (v90)
                    {
                        const double v91 = std::floor(input_m_phase);
                        const std::int64_t v92 = static_cast<std::int64_t>(v91);
                        const std::int64_t v93 = (static_cast<std::int64_t>(v92) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                        const double v94 = static_cast<double>(v93);
                        v120 = v94;
                        v121 = v88;
                        v122 = v89;
                    }
                    else
                    {
                        bool v104;
                        if (v11)
                        {
                            const bool v95 = (v86 <= v12);
                            bool v96;
                            if (v95)
                            {
                                v96 = true;
                            }
                            else
                            {
                                v96 = false;
                            }

                            bool v103;
                            if (v96)
                            {
                                const double v97 = std::floor(input_m_phase);
                                const std::int64_t v98 = static_cast<std::int64_t>(v97);
                                const std::int64_t v99 = (static_cast<std::int64_t>(v98) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const double v100 = static_cast<double>(v99);
                                const bool v101 = (v12 < v100);
                                bool v102;
                                if (v101)
                                {
                                    v102 = true;
                                }
                                else
                                {
                                    v102 = false;
                                }

                                v103 = v102;
                            }
                            else
                            {
                                v103 = false;
                            }

                            v104 = v103;
                        }
                        else
                        {
                            v104 = false;
                        }

                        const bool v105 = (v104 == true);
                        double v117;
                        bool v118;
                        double v119;
                        if (v105)
                        {
                            double v110;
                            if (v11)
                            {
                                v110 = v12;
                            }
                            else
                            {
                                const double v106 = std::floor(input_m_phase);
                                const std::int64_t v107 = static_cast<std::int64_t>(v106);
                                const std::int64_t v108 = (static_cast<std::int64_t>(v107) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                                const double v109 = static_cast<double>(v108);
                                v110 = v109;
                            }

                            bool v111;
                            double v112;
                            if (v11)
                            {
                                v111 = true;
                                v112 = v13;
                            }
                            else
                            {
                                v111 = false;
                                v112 = double{};
                            }

                            v117 = v110;
                            v118 = v111;
                            v119 = v112;
                        }
                        else
                        {
                            const double v113 = std::floor(input_m_phase);
                            const std::int64_t v114 = static_cast<std::int64_t>(v113);
                            const std::int64_t v115 = (static_cast<std::int64_t>(v114) + static_cast<std::int64_t>(static_cast<std::int64_t>(1LL)));
                            const double v116 = static_cast<double>(v115);
                            v117 = v116;
                            v118 = false;
                            v119 = double{};
                        }

                        v120 = v117;
                        v121 = v118;
                        v122 = v119;
                    }

                    double v123;
                    if (v121)
                    {
                        v123 = v122;
                    }
                    else
                    {
                        v123 = v87;
                    }

                    const bool v124 = (input_m_phase < v86);
                    bool v125;
                    if (v124)
                    {
                        v125 = true;
                    }
                    else
                    {
                        v125 = false;
                    }

                    const bool v126 = !v125;
                    bool v130;
                    if (v126)
                    {
                        const bool v127 = (input_m_cutoff < v87);
                        bool v128;
                        if (v127)
                        {
                            v128 = true;
                        }
                        else
                        {
                            v128 = false;
                        }

                        const bool v129 = !v128;
                        v130 = v129;
                    }
                    else
                    {
                        v130 = false;
                    }

                    const bool v131 = !v130;
                    const bool v132 = (v131 == true);
                    bool v160;
                    double v161;
                    if (v132)
                    {
                        v160 = false;
                        v161 = double{};
                    }
                    else
                    {
                        const bool v133 = (input_m_phase == v86);
                        const bool v134 = (v133 == true);
                        bool v158;
                        double v159;
                        if (v134)
                        {
                            v158 = true;
                            v159 = v87;
                        }
                        else
                        {
                            const bool v135 = !v121;
                            bool v143;
                            if (v135)
                            {
                                v143 = true;
                            }
                            else
                            {
                                const bool v136 = (v120 < input_m_phase);
                                bool v137;
                                if (v136)
                                {
                                    v137 = true;
                                }
                                else
                                {
                                    v137 = false;
                                }

                                const bool v138 = !v137;
                                bool v141;
                                if (v138)
                                {
                                    const bool v139 = (v86 < v120);
                                    bool v140;
                                    if (v139)
                                    {
                                        v140 = true;
                                    }
                                    else
                                    {
                                        v140 = false;
                                    }

                                    v141 = v140;
                                }
                                else
                                {
                                    v141 = false;
                                }

                                const bool v142 = !v141;
                                v143 = v142;
                            }

                            const bool v144 = (v143 == true);
                            bool v156;
                            double v157;
                            if (v144)
                            {
                                v156 = false;
                                v157 = double{};
                            }
                            else
                            {
                                const double v145 = (input_m_phase - v86);
                                const double v146 = (v120 - v86);
                                const double v147 = (v145 / v146);
                                const double v148 = (v123 - v87);
                                const double v149 = (v147 * v148);
                                const double v150 = (v87 + v149);
                                const bool v151 = (v150 <= input_m_cutoff);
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
                                bool v154;
                                double v155;
                                if (v153)
                                {
                                    v154 = true;
                                    v155 = v150;
                                }
                                else
                                {
                                    v154 = false;
                                    v155 = double{};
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
                else
                {
                    v162 = false;
                    v163 = double{};
                }

                v164 = v162;
                v165 = v163;
            }

            double v166;
            if (v164)
            {
                v166 = v165;
            }
            else
            {
                v166 = input_m_missing;
            }

            [[maybe_unused]] const auto v167 = state.m_payload.m_revision.load();
            const bool v168 = (v0 == v167);
            bool v169;
            if (v168)
            {
                v169 = true;
            }
            else
            {
                v169 = false;
            }

            const bool v170 = (v169 == true);
            bool v171;
            double v172;
            if (v170)
            {
                v171 = true;
                v172 = v166;
            }
            else
            {
                v171 = false;
                v172 = double{};
            }

            v173 = v171;
            v174 = v172;
        }
        else
        {
            v173 = false;
            v174 = double{};
        }

        Output output;
        output.m_present = v173;
        output.m_value = v174;
        return output;
    }

};
