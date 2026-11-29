#pragma once

// Generated from DSP.WanderingRandomLFO.initializeFramed32. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "WanderingRandomLFORenewFrame32.hpp"
struct WanderingRandomLFOFramedInit32
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        double m_lambdaSamples;
        std::uint64_t m_seed;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const bool v0 = (1.0 < input.m_lambdaSamples);
        double v1;
        if (v0)
        {
            v1 = input.m_lambdaSamples;
        }
        else
        {
            v1 = 1.0;
        }

        const std::uint64_t v2 = (input.m_seed ^ static_cast<std::uint64_t>(16053923693885880380ULL));
        const std::uint64_t v3 = (input.m_seed + static_cast<std::uint64_t>(11400714819323198485ULL));
        const std::uint64_t v4 = (v3 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
        const std::uint64_t v5 = (v3 ^ v4);
        const std::uint64_t v6 = (v5 * static_cast<std::uint64_t>(13787848793156543929ULL));
        const std::uint64_t v7 = (v6 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
        const std::uint64_t v8 = (v6 ^ v7);
        const std::uint64_t v9 = (v8 * static_cast<std::uint64_t>(10723151780598845931ULL));
        const std::uint64_t v10 = (v9 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
        const std::uint64_t v11 = (v9 ^ v10);
        const std::uint64_t v12 = (v11 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
        const double v13 = static_cast<double>(v12);
        const double v14 = (v13 + 0x10000000000000p-53);
        const double v15 = (v14 / 0x10000000000000p0);
        const double v16 = (0x10000000000000p-51 * v15);
        const double v17 = (v16 - 1.0);
        const std::uint64_t v18 = (v3 + static_cast<std::uint64_t>(11400714819323198485ULL));
        const std::uint64_t v19 = (v18 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
        const std::uint64_t v20 = (v18 ^ v19);
        const std::uint64_t v21 = (v20 * static_cast<std::uint64_t>(13787848793156543929ULL));
        const std::uint64_t v22 = (v21 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
        const std::uint64_t v23 = (v21 ^ v22);
        const std::uint64_t v24 = (v23 * static_cast<std::uint64_t>(10723151780598845931ULL));
        const std::uint64_t v25 = (v24 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
        const std::uint64_t v26 = (v24 ^ v25);
        const std::uint64_t v27 = (v26 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
        const double v28 = static_cast<double>(v27);
        const double v29 = (v28 + 0x10000000000000p-53);
        const double v30 = (v29 / 0x10000000000000p0);
        const double v31 = (0x10000000000000p-51 * v30);
        const double v32 = (v31 - 1.0);
        const std::uint64_t v33 = (v18 + static_cast<std::uint64_t>(11400714819323198485ULL));
        const std::uint64_t v34 = (v33 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
        const std::uint64_t v35 = (v33 ^ v34);
        const std::uint64_t v36 = (v35 * static_cast<std::uint64_t>(13787848793156543929ULL));
        const std::uint64_t v37 = (v36 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
        const std::uint64_t v38 = (v36 ^ v37);
        const std::uint64_t v39 = (v38 * static_cast<std::uint64_t>(10723151780598845931ULL));
        const std::uint64_t v40 = (v39 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
        const std::uint64_t v41 = (v39 ^ v40);
        const std::uint64_t v42 = (v41 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
        const double v43 = static_cast<double>(v42);
        const double v44 = (v43 + 0x10000000000000p-53);
        const double v45 = (v44 / 0x10000000000000p0);
        const double v46 = (0x10000000000000p-51 * v45);
        const double v47 = (v46 - 1.0);
        const std::uint64_t v48 = (v33 + static_cast<std::uint64_t>(11400714819323198485ULL));
        const std::uint64_t v49 = (v48 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
        const std::uint64_t v50 = (v48 ^ v49);
        const std::uint64_t v51 = (v50 * static_cast<std::uint64_t>(13787848793156543929ULL));
        const std::uint64_t v52 = (v51 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
        const std::uint64_t v53 = (v51 ^ v52);
        const std::uint64_t v54 = (v53 * static_cast<std::uint64_t>(10723151780598845931ULL));
        const std::uint64_t v55 = (v54 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
        const std::uint64_t v56 = (v54 ^ v55);
        const std::uint64_t v57 = (v56 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
        const double v58 = static_cast<double>(v57);
        const double v59 = (v58 + 0x10000000000000p-53);
        const double v60 = (v59 / 0x10000000000000p0);
        const double v61 = (0x10000000000000p-51 * v60);
        const double v62 = (v61 - 1.0);
        const std::uint64_t v63 = (v48 + static_cast<std::uint64_t>(11400714819323198485ULL));
        const std::uint64_t v64 = (v63 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
        const std::uint64_t v65 = (v63 ^ v64);
        const std::uint64_t v66 = (v65 * static_cast<std::uint64_t>(13787848793156543929ULL));
        const std::uint64_t v67 = (v66 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
        const std::uint64_t v68 = (v66 ^ v67);
        const std::uint64_t v69 = (v68 * static_cast<std::uint64_t>(10723151780598845931ULL));
        const std::uint64_t v70 = (v69 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
        const std::uint64_t v71 = (v69 ^ v70);
        const std::uint64_t v72 = (v71 >> (static_cast<std::uint64_t>(12ULL) & 63ULL));
        const double v73 = static_cast<double>(v72);
        const double v74 = (v73 + 0x10000000000000p-53);
        const double v75 = (v74 / 0x10000000000000p0);
        const double v76 = (v47 - v32);
        const double v77 = (1.0 + 1.0);
        const double v78 = (v77 + 1.0);
        const double v79 = (v76 / v78);
        const double v80 = (v32 - v17);
        const double v81 = (1.0 + 1.0);
        const double v82 = (v81 + 1.0);
        const double v83 = (v80 / v82);
        const double v84 = (v79 - v83);
        const double v85 = (1.0 + 1.0);
        const double v86 = (v84 / v85);
        const double v87 = (1.0 * v86);
        const double v88 = (1.0 * v87);
        const double v95 = (v62 - v47);
        const double v96 = (1.0 + 1.0);
        const double v97 = (v96 + 1.0);
        const double v98 = (v95 / v97);
        const double v99 = (v47 - v32);
        const double v100 = (1.0 + 1.0);
        const double v101 = (v100 + 1.0);
        const double v102 = (v99 / v101);
        const double v103 = (v98 - v102);
        const double v104 = (1.0 + 1.0);
        const double v105 = (v103 / v104);
        const double v106 = (1.0 * v105);
        const double v107 = (1.0 * v106);
        const double v108 = (v107 - v88);
        const float v109 = static_cast<float>(v108);
        const double v110 = (v47 - v32);
        const double v111 = (1.0 + 1.0);
        const double v112 = (v111 + 1.0);
        const double v113 = (v110 / v112);
        const double v114 = (v32 - v17);
        const double v115 = (1.0 + 1.0);
        const double v116 = (v115 + 1.0);
        const double v117 = (v114 / v116);
        const double v118 = (v113 - v117);
        const double v119 = (1.0 + 1.0);
        const double v120 = (v118 / v119);
        const double v121 = (1.0 * v120);
        const double v122 = (1.0 * v121);
        const double v129 = (0x18000000000000p-51 * v122);
        const float v130 = static_cast<float>(v129);
        const double v131 = (v47 - v32);
        const double v132 = (1.0 + 1.0);
        const double v133 = (v132 + 1.0);
        const double v134 = (v131 / v133);
        const double v135 = (v32 - v17);
        const double v136 = (1.0 + 1.0);
        const double v137 = (v136 + 1.0);
        const double v138 = (v135 / v137);
        const double v139 = (v134 - v138);
        const double v140 = (1.0 + 1.0);
        const double v141 = (v139 / v140);
        const double v142 = (1.0 * v141);
        const double v143 = (1.0 * v142);
        const double v144 = (v47 - v32);
        const double v145 = (1.0 + 1.0);
        const double v146 = (v145 + 1.0);
        const double v147 = (v144 / v146);
        const double v148 = (1.0 * v147);
        const double v149 = (v148 - v143);
        const double v150 = (0x18000000000000p-51 * v149);
        const float v151 = static_cast<float>(v150);
        const double v152 = (v47 - v32);
        const double v153 = (1.0 + 1.0);
        const double v154 = (v153 + 1.0);
        const double v155 = (v152 / v154);
        const double v156 = (v32 - v17);
        const double v157 = (1.0 + 1.0);
        const double v158 = (v157 + 1.0);
        const double v159 = (v156 / v158);
        const double v160 = (v155 - v159);
        const double v161 = (1.0 + 1.0);
        const double v162 = (v160 / v161);
        const double v163 = (1.0 * v162);
        const double v164 = (1.0 * v163);
        const double v165 = (v47 - v32);
        const double v166 = (1.0 + 1.0);
        const double v167 = (v166 + 1.0);
        const double v168 = (v165 / v167);
        const double v169 = (1.0 * v168);
        const double v170 = (v169 - v164);
        const double v171 = (v47 - v32);
        const double v172 = (1.0 + 1.0);
        const double v173 = (v172 + 1.0);
        const double v174 = (v171 / v173);
        const double v175 = (v32 - v170);
        const double v176 = std::fma(1.0, v174, v175);
        const float v177 = static_cast<float>(v176);
        const double v178 = (1.0 / v1);
        const float v179 = static_cast<float>(v75);
        const float v180 = std::fma(v109, v179, v130);
        const float v181 = static_cast<float>(v75);
        const float v182 = std::fma(v180, v181, v151);
        const float v183 = static_cast<float>(v75);
        const float v184 = std::fma(v182, v183, v177);
        const float v185 = static_cast<float>(0.0);
        const double v186 = 1.0;
        const double v187 = 1.0;
        const double v188 = 1.0;
        const double v189 = 1.0;
        const double v190 = 1.0;
        const size_t v191 = 0;
        const size_t v192 = 0;
        state.m_endpoint.m_segment.m_p0 = v17;
        state.m_endpoint.m_segment.m_p1 = v32;
        state.m_endpoint.m_segment.m_p2 = v47;
        state.m_endpoint.m_segment.m_p3 = v62;
        state.m_endpoint.m_segment.m_beforePrevious = v186;
        state.m_endpoint.m_segment.m_previous = v187;
        state.m_endpoint.m_segment.m_width = v188;
        state.m_endpoint.m_segment.m_next = v189;
        state.m_endpoint.m_segment.m_afterNext = v190;
        state.m_endpoint.m_cubic.m_a = v109;
        state.m_endpoint.m_cubic.m_b = v130;
        state.m_endpoint.m_cubic.m_c = v151;
        state.m_endpoint.m_cubic.m_d = v177;
        state.m_endpoint.m_phase = v75;
        state.m_endpoint.m_phaseIncrement = v178;
        state.m_endpoint.m_lambdaSamples = v1;
        state.m_endpoint.m_frameRemaining = v191;
        state.m_endpoint.m_seed = v63;
        state.m_endpoint.m_speedSeed = v2;
        state.m_left = v184;
        state.m_right = v184;
        state.m_slope = v185;
        state.m_position = v192;
        WanderingRandomLFORenewFrame32::Process(state);
    }

};
