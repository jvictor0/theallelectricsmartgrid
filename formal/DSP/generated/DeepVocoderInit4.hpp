#pragma once

// Generated from SmartGridOne.DeepVocoder.init4. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "FourierStorage.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct DeepVocoderInit4
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Number m_attackMinimumHops;
        Number m_decayMinimumHops;
        Number m_initialFrequency;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const Number v0 = input.m_attackMinimumHops;
        const Number v1 = static_cast<Number>(std::is_same_v<Number, float> ? 0xd49a78p-21f : 0x1a934f0979a372p-50);
        const Number v2 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v3 = input.m_attackMinimumHops;
        const Number v4 = input.m_decayMinimumHops;
        const Number v5 = static_cast<Number>(std::is_same_v<Number, float> ? 0xdd053fp-21f : 0x1ba0a7eda4c113p-50);
        const Number v6 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v7 = input.m_decayMinimumHops;
        std::array<std::tuple<std::tuple<std::tuple<Number, Number>, std::tuple<Number, Number>, std::tuple<Number, Number>, std::tuple<Number, Number>>, Number, Number>, 9> v8;
        for (std::size_t v9 = 0; v9 < 9; ++v9)
        {
            std::get<0>(std::get<0>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<1>(std::get<0>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62);
            std::get<0>(std::get<1>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<1>(std::get<1>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56);
            std::get<0>(std::get<2>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<1>(std::get<2>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56);
            std::get<0>(std::get<3>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<1>(std::get<3>(std::get<0>(v8[v9]))) = static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-27f : 0x10000000000000p-56);
            std::get<1>(v8[v9]) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<2>(v8[v9]) = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
        }

        const bool v10 = false;
        const size_t v11 = 64;
        const Number v14 = input.m_initialFrequency;
        for (std::size_t v15 = 0; v15 < 9; ++v15)
        {
            state.m_processor.m_baseFrequencies[v15] = v14;
        }

        state.m_processor.m_tracking.m_up.m_range.m_minimum = v0;
        state.m_processor.m_tracking.m_up.m_range.m_logRatio = v1;
        state.m_processor.m_tracking.m_up.m_cache.m_previous = v2;
        state.m_processor.m_tracking.m_up.m_cache.m_mapped = v3;
        state.m_processor.m_tracking.m_down.m_range.m_minimum = v4;
        state.m_processor.m_tracking.m_down.m_range.m_logRatio = v5;
        state.m_processor.m_tracking.m_down.m_cache.m_previous = v6;
        state.m_processor.m_tracking.m_down.m_cache.m_mapped = v7;
        state.m_processor.m_voices = v8;
        state.m_processor.m_enabled = v10;
        state.m_processor.m_budget = v11;
        const size_t v16 = 0;
        const size_t v17 = 0;
        for (std::size_t v18 = 0; v18 < 4096; ++v18)
        {
            state.m_processor.m_stream.m_capture.m_history[v18] = 0.0f;
        }

        state.m_processor.m_stream.m_capture.m_clock.m_hostIndex = v16;
        state.m_processor.m_stream.m_capture.m_clock.m_subSample = v17;
        std::array<std::tuple<std::tuple<Number, Number, Number, Number, Number, Number>, size_t>, 9> v19;
        for (std::size_t v20 = 0; v20 < 9; ++v20)
        {
            std::get<0>(std::get<0>(v19[v20])) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<1>(std::get<0>(v19[v20])) = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            std::get<2>(std::get<0>(v19[v20])) = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            std::get<3>(std::get<0>(v19[v20])) = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            std::get<4>(std::get<0>(v19[v20])) = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            std::get<5>(std::get<0>(v19[v20])) = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            std::get<1>(v19[v20]) = 256;
        }

        state.m_processor.m_stream.m_vocoder.m_voices = v19;
        const size_t v21 = 0;
        state.m_processor.m_stream.m_vocoder.m_tracker.m_model.m_count = v21;
        const double v22 = static_cast<double>(0xcccccdp-27f);
        const double v23 = (0x1921fb54442d18p-51 * v22);
        const double v24 = std::tan(v23);
        const double v25 = (v24 * v24);
        const double v26 = (0x10000000000000p-56 * 0x1921fb54442d18p-51);
        const double v27 = std::cos(v26);
        const double v28 = (0x10000000000000p-51 * v27);
        const double v29 = (v28 * v24);
        const double v30 = (1.0 + v29);
        const double v31 = (v30 + v25);
        const double v32 = (v25 / v31);
        const float v33 = static_cast<float>(v32);
        const double v34 = static_cast<double>(0xcccccdp-27f);
        const double v35 = (0x1921fb54442d18p-51 * v34);
        const double v36 = std::tan(v35);
        const double v37 = (v36 * v36);
        const double v38 = (0x10000000000000p-56 * 0x1921fb54442d18p-51);
        const double v39 = std::cos(v38);
        const double v40 = (0x10000000000000p-51 * v39);
        const double v41 = (v40 * v36);
        const double v42 = (1.0 + v41);
        const double v43 = (v42 + v37);
        const double v44 = (1.0 - v37);
        const double v45 = (0x10000000000000p-51 * v44);
        const double v46 = (v45 / v43);
        const float v47 = static_cast<float>(v46);
        const double v48 = static_cast<double>(0xcccccdp-27f);
        const double v49 = (0x1921fb54442d18p-51 * v48);
        const double v50 = std::tan(v49);
        const double v51 = (v50 * v50);
        const double v52 = (0x10000000000000p-56 * 0x1921fb54442d18p-51);
        const double v53 = std::cos(v52);
        const double v54 = (0x10000000000000p-51 * v53);
        const double v55 = (v54 * v50);
        const double v56 = (1.0 + v55);
        const double v57 = (v56 + v51);
        const double v58 = (v55 - 1.0);
        const double v59 = (v58 - v51);
        const double v60 = (v59 / v57);
        const float v61 = static_cast<float>(v60);
        const double v62 = static_cast<double>(0xcccccdp-27f);
        const double v63 = (0x1921fb54442d18p-51 * v62);
        const double v64 = std::tan(v63);
        const double v65 = (v64 * v64);
        const double v66 = (0x18000000000000p-55 * 0x1921fb54442d18p-51);
        const double v67 = std::cos(v66);
        const double v68 = (0x10000000000000p-51 * v67);
        const double v69 = (v68 * v64);
        const double v70 = (1.0 + v69);
        const double v71 = (v70 + v65);
        const double v72 = (v65 / v71);
        const float v73 = static_cast<float>(v72);
        const double v74 = static_cast<double>(0xcccccdp-27f);
        const double v75 = (0x1921fb54442d18p-51 * v74);
        const double v76 = std::tan(v75);
        const double v77 = (v76 * v76);
        const double v78 = (0x18000000000000p-55 * 0x1921fb54442d18p-51);
        const double v79 = std::cos(v78);
        const double v80 = (0x10000000000000p-51 * v79);
        const double v81 = (v80 * v76);
        const double v82 = (1.0 + v81);
        const double v83 = (v82 + v77);
        const double v84 = (1.0 - v77);
        const double v85 = (0x10000000000000p-51 * v84);
        const double v86 = (v85 / v83);
        const float v87 = static_cast<float>(v86);
        const double v88 = static_cast<double>(0xcccccdp-27f);
        const double v89 = (0x1921fb54442d18p-51 * v88);
        const double v90 = std::tan(v89);
        const double v91 = (v90 * v90);
        const double v92 = (0x18000000000000p-55 * 0x1921fb54442d18p-51);
        const double v93 = std::cos(v92);
        const double v94 = (0x10000000000000p-51 * v93);
        const double v95 = (v94 * v90);
        const double v96 = (1.0 + v95);
        const double v97 = (v96 + v91);
        const double v98 = (v95 - 1.0);
        const double v99 = (v98 - v91);
        const double v100 = (v99 / v97);
        const float v101 = static_cast<float>(v100);
        const double v102 = static_cast<double>(0xcccccdp-27f);
        const double v103 = (0x1921fb54442d18p-51 * v102);
        const double v104 = std::tan(v103);
        const double v105 = (v104 * v104);
        const double v106 = (0x14000000000000p-54 * 0x1921fb54442d18p-51);
        const double v107 = std::cos(v106);
        const double v108 = (0x10000000000000p-51 * v107);
        const double v109 = (v108 * v104);
        const double v110 = (1.0 + v109);
        const double v111 = (v110 + v105);
        const double v112 = (v105 / v111);
        const float v113 = static_cast<float>(v112);
        const double v114 = static_cast<double>(0xcccccdp-27f);
        const double v115 = (0x1921fb54442d18p-51 * v114);
        const double v116 = std::tan(v115);
        const double v117 = (v116 * v116);
        const double v118 = (0x14000000000000p-54 * 0x1921fb54442d18p-51);
        const double v119 = std::cos(v118);
        const double v120 = (0x10000000000000p-51 * v119);
        const double v121 = (v120 * v116);
        const double v122 = (1.0 + v121);
        const double v123 = (v122 + v117);
        const double v124 = (1.0 - v117);
        const double v125 = (0x10000000000000p-51 * v124);
        const double v126 = (v125 / v123);
        const float v127 = static_cast<float>(v126);
        const double v128 = static_cast<double>(0xcccccdp-27f);
        const double v129 = (0x1921fb54442d18p-51 * v128);
        const double v130 = std::tan(v129);
        const double v131 = (v130 * v130);
        const double v132 = (0x14000000000000p-54 * 0x1921fb54442d18p-51);
        const double v133 = std::cos(v132);
        const double v134 = (0x10000000000000p-51 * v133);
        const double v135 = (v134 * v130);
        const double v136 = (1.0 + v135);
        const double v137 = (v136 + v131);
        const double v138 = (v135 - 1.0);
        const double v139 = (v138 - v131);
        const double v140 = (v139 / v137);
        const float v141 = static_cast<float>(v140);
        const double v142 = static_cast<double>(0xcccccdp-27f);
        const double v143 = (0x1921fb54442d18p-51 * v142);
        const double v144 = std::tan(v143);
        const double v145 = (v144 * v144);
        const double v146 = (0x1c000000000000p-54 * 0x1921fb54442d18p-51);
        const double v147 = std::cos(v146);
        const double v148 = (0x10000000000000p-51 * v147);
        const double v149 = (v148 * v144);
        const double v150 = (1.0 + v149);
        const double v151 = (v150 + v145);
        const double v152 = (v145 / v151);
        const float v153 = static_cast<float>(v152);
        const double v154 = static_cast<double>(0xcccccdp-27f);
        const double v155 = (0x1921fb54442d18p-51 * v154);
        const double v156 = std::tan(v155);
        const double v157 = (v156 * v156);
        const double v158 = (0x1c000000000000p-54 * 0x1921fb54442d18p-51);
        const double v159 = std::cos(v158);
        const double v160 = (0x10000000000000p-51 * v159);
        const double v161 = (v160 * v156);
        const double v162 = (1.0 + v161);
        const double v163 = (v162 + v157);
        const double v164 = (1.0 - v157);
        const double v165 = (0x10000000000000p-51 * v164);
        const double v166 = (v165 / v163);
        const float v167 = static_cast<float>(v166);
        const double v168 = static_cast<double>(0xcccccdp-27f);
        const double v169 = (0x1921fb54442d18p-51 * v168);
        const double v170 = std::tan(v169);
        const double v171 = (v170 * v170);
        const double v172 = (0x1c000000000000p-54 * 0x1921fb54442d18p-51);
        const double v173 = std::cos(v172);
        const double v174 = (0x10000000000000p-51 * v173);
        const double v175 = (v174 * v170);
        const double v176 = (1.0 + v175);
        const double v177 = (v176 + v171);
        const double v178 = (v175 - 1.0);
        const double v179 = (v178 - v171);
        const double v180 = (v179 / v177);
        const float v181 = static_cast<float>(v180);
        const float v182 = 0.0f;
        const float v183 = 0.0f;
        const float v184 = 0.0f;
        const float v185 = 0.0f;
        const float v186 = 0.0f;
        const float v187 = 0.0f;
        const float v188 = 0.0f;
        const float v189 = 0.0f;
        state.m_processor.m_decimator.m_first.m_first.m_coefficients.m_gain = v33;
        state.m_processor.m_decimator.m_first.m_first.m_coefficients.m_feedback1 = v47;
        state.m_processor.m_decimator.m_first.m_first.m_coefficients.m_feedback2 = v61;
        state.m_processor.m_decimator.m_first.m_first.m_delay1 = v182;
        state.m_processor.m_decimator.m_first.m_first.m_delay2 = v183;
        state.m_processor.m_decimator.m_first.m_second.m_coefficients.m_gain = v73;
        state.m_processor.m_decimator.m_first.m_second.m_coefficients.m_feedback1 = v87;
        state.m_processor.m_decimator.m_first.m_second.m_coefficients.m_feedback2 = v101;
        state.m_processor.m_decimator.m_first.m_second.m_delay1 = v184;
        state.m_processor.m_decimator.m_first.m_second.m_delay2 = v185;
        state.m_processor.m_decimator.m_second.m_first.m_coefficients.m_gain = v113;
        state.m_processor.m_decimator.m_second.m_first.m_coefficients.m_feedback1 = v127;
        state.m_processor.m_decimator.m_second.m_first.m_coefficients.m_feedback2 = v141;
        state.m_processor.m_decimator.m_second.m_first.m_delay1 = v186;
        state.m_processor.m_decimator.m_second.m_first.m_delay2 = v187;
        state.m_processor.m_decimator.m_second.m_second.m_coefficients.m_gain = v153;
        state.m_processor.m_decimator.m_second.m_second.m_coefficients.m_feedback1 = v167;
        state.m_processor.m_decimator.m_second.m_second.m_coefficients.m_feedback2 = v181;
        state.m_processor.m_decimator.m_second.m_second.m_delay1 = v188;
        state.m_processor.m_decimator.m_second.m_second.m_delay2 = v189;
    }

};
