#pragma once

// Generated from SmartGridOne.Mastering.processBus. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct MasteringProcessBus
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Vector m_x;
        bool m_monoBass;
    };

    struct Output
    {
        struct m_bands_Element
        {
            Vector m_before;
            Vector m_after;
        };

        std::array<m_bands_Element, 4> m_bands;
        struct
        {
            Vector m_before;
            Vector m_after;
        } m_master;

        Vector m_sub;
    };

    template<typename State>
    [[gnu::always_inline]] static Output Process(State& state, [[maybe_unused]] const Input& input)
    {
        const Vector v0 = (input.m_x - state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic2);
        const Vector v1 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic1);
        const Vector v2 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a2, v0, v1);
        const Vector v3 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic2);
        const Vector v4 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a3, v0, v3);
        const Vector v8 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic1);
        const Vector v9 = Vector::FusedMultiplyAdd(v2, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v8);
        const Vector v10 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic2);
        const Vector v11 = Vector::FusedMultiplyAdd(v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v10);
        const Vector v13 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_k);
        const Vector v14 = (v13 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v15 = Vector::FusedMultiplyAdd(v14, v2, input.m_x);
        const Vector v16 = (v4 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic2);
        const Vector v17 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic1);
        const Vector v18 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a2, v16, v17);
        const Vector v19 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic2);
        const Vector v20 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a3, v16, v19);
        const Vector v24 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic1);
        const Vector v25 = Vector::FusedMultiplyAdd(v18, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v24);
        const Vector v26 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic2);
        const Vector v27 = Vector::FusedMultiplyAdd(v20, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v26);
        const Vector v32 = (v20 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2);
        const Vector v33 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1);
        const Vector v34 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2, v32, v33);
        const Vector v35 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2);
        const Vector v36 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a3, v32, v35);
        const Vector v40 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1);
        const Vector v41 = Vector::FusedMultiplyAdd(v34, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v40);
        const Vector v42 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2);
        const Vector v43 = Vector::FusedMultiplyAdd(v36, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v42);
        const Vector v45 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_k);
        const Vector v46 = (v45 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v47 = Vector::FusedMultiplyAdd(v46, v34, v20);
        const Vector v48 = (v15 - v20);
        const Vector v49 = (v48 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2);
        const Vector v50 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1);
        const Vector v51 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2, v49, v50);
        const Vector v52 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2);
        const Vector v53 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a3, v49, v52);
        const Vector v58 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1);
        const Vector v59 = Vector::FusedMultiplyAdd(v51, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v58);
        const Vector v60 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2);
        const Vector v61 = Vector::FusedMultiplyAdd(v53, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v60);
        const Vector v63 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_k);
        const Vector v64 = (v63 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v65 = (v15 - v20);
        const Vector v66 = Vector::FusedMultiplyAdd(v64, v51, v65);
        const Vector v67 = (v47 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic2);
        const Vector v68 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic1);
        const Vector v69 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a2, v67, v68);
        const Vector v70 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic2);
        const Vector v71 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a3, v67, v70);
        const Vector v75 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic1);
        const Vector v76 = Vector::FusedMultiplyAdd(v69, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v75);
        const Vector v77 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic2);
        const Vector v78 = Vector::FusedMultiplyAdd(v71, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v77);
        const Vector v80 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_k);
        const Vector v81 = (v80 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v82 = Vector::FusedMultiplyAdd(v81, v69, v47);
        const Vector v83 = (v71 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic2);
        const Vector v84 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic1);
        const Vector v85 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a2, v83, v84);
        const Vector v86 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic2);
        const Vector v87 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a3, v83, v86);
        const Vector v91 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic1);
        const Vector v92 = Vector::FusedMultiplyAdd(v85, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v91);
        const Vector v93 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic2);
        const Vector v94 = Vector::FusedMultiplyAdd(v87, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v93);
        const Vector v99 = (v82 - v87);
        const Vector v100 = (v66 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic2);
        const Vector v101 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic1);
        const Vector v102 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a2, v100, v101);
        const Vector v103 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic2);
        const Vector v104 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a3, v100, v103);
        const Vector v108 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic1);
        const Vector v109 = Vector::FusedMultiplyAdd(v102, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v108);
        const Vector v110 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic2);
        const Vector v111 = Vector::FusedMultiplyAdd(v104, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v110);
        const Vector v113 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_k);
        const Vector v114 = (v113 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v115 = Vector::FusedMultiplyAdd(v114, v102, v66);
        const Vector v116 = (v104 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic2);
        const Vector v117 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic1);
        const Vector v118 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a2, v116, v117);
        const Vector v119 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic2);
        const Vector v120 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a3, v116, v119);
        const Vector v124 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic1);
        const Vector v125 = Vector::FusedMultiplyAdd(v118, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v124);
        const Vector v126 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic2);
        const Vector v127 = Vector::FusedMultiplyAdd(v120, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v126);
        const Vector v132 = (v115 - v120);
        const bool v133 = (0 == 0);
        bool v134;
        if (v133)
        {
            v134 = true;
        }
        else
        {
            v134 = false;
        }

        bool v135;
        if (v134)
        {
            v135 = input.m_monoBass;
        }
        else
        {
            v135 = false;
        }

        const bool v136 = (v135 == true);
        Vector v138;
        if (v136)
        {
            const Vector v137 = v87.MeanBroadcast();
            v138 = v137;
        }
        else
        {
            v138 = v87;
        }

        const Vector v139 = (v138 * state.m_processor.m_core.m_state.m_bandGain[0]);
        const Vector v140 = (v139 * v139);
        const Vector v141 = (v139 * (v140 + Vector::Splat(27)));
        const Vector v142 = Vector::FusedMultiplyAdd(v139 * Vector::Splat(9), v139, Vector::Splat(27));
        const Vector v143 = (v141 / v142);
        const Vector v144 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v143));
        const bool v145 = (1 == 0);
        bool v146;
        if (v145)
        {
            v146 = true;
        }
        else
        {
            v146 = false;
        }

        bool v147;
        if (v146)
        {
            v147 = input.m_monoBass;
        }
        else
        {
            v147 = false;
        }

        const bool v148 = (v147 == true);
        Vector v150;
        if (v148)
        {
            const Vector v149 = v99.MeanBroadcast();
            v150 = v149;
        }
        else
        {
            v150 = v99;
        }

        const Vector v151 = (v150 * state.m_processor.m_core.m_state.m_bandGain[1]);
        const Vector v152 = (v151 * v151);
        const Vector v153 = (v151 * (v152 + Vector::Splat(27)));
        const Vector v154 = Vector::FusedMultiplyAdd(v151 * Vector::Splat(9), v151, Vector::Splat(27));
        const Vector v155 = (v153 / v154);
        const Vector v156 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v155));
        const bool v157 = (2 == 0);
        bool v158;
        if (v157)
        {
            v158 = true;
        }
        else
        {
            v158 = false;
        }

        bool v159;
        if (v158)
        {
            v159 = input.m_monoBass;
        }
        else
        {
            v159 = false;
        }

        const bool v160 = (v159 == true);
        Vector v162;
        if (v160)
        {
            const Vector v161 = v120.MeanBroadcast();
            v162 = v161;
        }
        else
        {
            v162 = v120;
        }

        const Vector v163 = (v162 * state.m_processor.m_core.m_state.m_bandGain[2]);
        const Vector v164 = (v163 * v163);
        const Vector v165 = (v163 * (v164 + Vector::Splat(27)));
        const Vector v166 = Vector::FusedMultiplyAdd(v163 * Vector::Splat(9), v163, Vector::Splat(27));
        const Vector v167 = (v165 / v166);
        const Vector v168 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v167));
        const bool v169 = (3 == 0);
        bool v170;
        if (v169)
        {
            v170 = true;
        }
        else
        {
            v170 = false;
        }

        bool v171;
        if (v170)
        {
            v171 = input.m_monoBass;
        }
        else
        {
            v171 = false;
        }

        const bool v172 = (v171 == true);
        Vector v174;
        if (v172)
        {
            const Vector v173 = v132.MeanBroadcast();
            v174 = v173;
        }
        else
        {
            v174 = v132;
        }

        const Vector v175 = (v174 * state.m_processor.m_core.m_state.m_bandGain[3]);
        const Vector v176 = (v175 * v175);
        const Vector v177 = (v175 * (v176 + Vector::Splat(27)));
        const Vector v178 = Vector::FusedMultiplyAdd(v175 * Vector::Splat(9), v175, Vector::Splat(27));
        const Vector v179 = (v177 / v178);
        const Vector v180 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v179));
        const bool v181 = (0 == 0);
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
        if (v182)
        {
            v183 = input.m_monoBass;
        }
        else
        {
            v183 = false;
        }

        const bool v184 = (v183 == true);
        Vector v185;
        if (v184)
        {
            v185 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }
        else
        {
            v185 = v144;
        }

        const Vector v186 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) + v185);
        const bool v187 = (1 == 0);
        bool v188;
        if (v187)
        {
            v188 = true;
        }
        else
        {
            v188 = false;
        }

        bool v189;
        if (v188)
        {
            v189 = input.m_monoBass;
        }
        else
        {
            v189 = false;
        }

        const bool v190 = (v189 == true);
        Vector v191;
        if (v190)
        {
            v191 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }
        else
        {
            v191 = v156;
        }

        const Vector v192 = (v186 + v191);
        const bool v193 = (2 == 0);
        bool v194;
        if (v193)
        {
            v194 = true;
        }
        else
        {
            v194 = false;
        }

        bool v195;
        if (v194)
        {
            v195 = input.m_monoBass;
        }
        else
        {
            v195 = false;
        }

        const bool v196 = (v195 == true);
        Vector v197;
        if (v196)
        {
            v197 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }
        else
        {
            v197 = v168;
        }

        const Vector v198 = (v192 + v197);
        const bool v199 = (3 == 0);
        bool v200;
        if (v199)
        {
            v200 = true;
        }
        else
        {
            v200 = false;
        }

        bool v201;
        if (v200)
        {
            v201 = input.m_monoBass;
        }
        else
        {
            v201 = false;
        }

        const bool v202 = (v201 == true);
        Vector v203;
        if (v202)
        {
            v203 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }
        else
        {
            v203 = v180;
        }

        const Vector v204 = (v198 + v203);
        const bool v205 = (input.m_monoBass == true);
        Vector v206;
        if (v205)
        {
            v206 = v144;
        }
        else
        {
            v206 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }

        const Vector v207 = (v204 + v206);
        const Vector v208 = (v207 * state.m_processor.m_core.m_state.m_masterGain);
        const Vector v209 = (v208 * v208);
        const Vector v210 = (v208 * (v209 + Vector::Splat(27)));
        const Vector v211 = Vector::FusedMultiplyAdd(v208 * Vector::Splat(9), v208, Vector::Splat(27));
        const Vector v212 = (v210 / v211);
        const Vector v213 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v212));
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic1 = v9;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic2 = v11;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic1 = v25;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic2 = v27;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1 = v41;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2 = v43;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1 = v59;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2 = v61;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic1 = v76;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic2 = v78;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic1 = v92;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic2 = v94;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic1 = v109;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic2 = v111;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic1 = v125;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic2 = v127;
        Output output;
        output.m_bands[0].m_before = v139;
        output.m_bands[0].m_after = v144;
        output.m_bands[1].m_before = v151;
        output.m_bands[1].m_after = v156;
        output.m_bands[2].m_before = v163;
        output.m_bands[2].m_after = v168;
        output.m_bands[3].m_before = v175;
        output.m_bands[3].m_after = v180;
        output.m_master.m_before = v208;
        output.m_master.m_after = v213;
        output.m_sub = v206;
        return output;
    }

};
