#pragma once

// Generated from SmartGridOne.PartialMachine.init4. Do not edit.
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
struct PartialMachineInit4
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        std::uint64_t m_seed;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const Vector v0 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v1 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v4 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v5 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v6 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v7 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v8 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v9 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v10 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v11 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v12 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_knobs.m_parameterLinearFrequency = v0;
        state.m_knobs.m_attack = v1;
        state.m_knobs.m_decay = v2;
        state.m_knobs.m_portamento = v3;
        state.m_knobs.m_density = v4;
        state.m_knobs.m_bwBaseFrequency = v5;
        state.m_knobs.m_bwWidth = v6;
        state.m_knobs.m_bassCutoff = v7;
        state.m_knobs.m_azimuthFactor = v8;
        state.m_knobs.m_reductionFeedback = v9;
        state.m_knobs.m_unison = v10;
        state.m_knobs.m_pitchShiftDepth = v11;
        state.m_knobs.m_pitchShift = v12;
        std::array<float, 4> v13;
        for (std::size_t v14 = 0; v14 < 4; ++v14)
        {
            v13[v14] = 0.0f;
        }

        std::array<float, 4> v15;
        for (std::size_t v16 = 0; v16 < 4; ++v16)
        {
            v15[v16] = 1.0f;
        }

        std::array<float, 4> v17;
        for (std::size_t v18 = 0; v18 < 4; ++v18)
        {
            const float v19 = (1.0f / 0x960000p-13f);
            v17[v18] = v19;
        }

        const float v20 = 0x83126fp-33f;
        const size_t v21 = 64;
        const double v22 = 0.0;
        const Vector v24 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v25 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-27f : 0x1999999999999ap-56));
        const Vector v26 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v27 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa3d70ap-30f : 0x147ae147ae147bp-59));
        const Vector v28 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v29 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa3d70ap-30f : 0x147ae147ae147bp-59));
        const Vector v30 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v31 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa3d70ap-30f : 0x147ae147ae147bp-59));
        const Vector v32 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v33 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xda740ep-34f : 0x1b4e81b4e81b4fp-63));
        const Vector v34 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v35 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-34f : 0x10000000000000p-63));
        const Vector v36 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v37 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v38 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v39 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-34f : 0x10000000000000p-63));
        const Vector v40 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v41 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57));
        const Vector v42 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v43 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        state.m_processor.m_spec.m_model.m_extraction.m_threshold = v20;
        state.m_processor.m_spec.m_model.m_tracking.m_budget = v21;
        state.m_processor.m_spec.m_model.m_tracking.m_linearFrequency = v13;
        state.m_processor.m_spec.m_model.m_tracking.m_attack = v15;
        state.m_processor.m_spec.m_model.m_tracking.m_decay = v15;
        state.m_processor.m_spec.m_model.m_tracking.m_portamento = v15;
        state.m_processor.m_spec.m_model.m_tracking.m_density = v17;
        state.m_processor.m_spec.m_synthesis.m_controls.m_base = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_width = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_volume = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_bassCutoff = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_azimuthFactor = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_feedback = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_unison = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_pitchDepth = v15;
        state.m_processor.m_spec.m_synthesis.m_controls.m_pitch = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_azimuthOffset = v22;
        state.m_processor.m_spec.m_synthesis.m_linearFrequency = v13;
        state.m_processor.m_mapping.m_frequency.m_previous = v24;
        state.m_processor.m_mapping.m_frequency.m_mapped = v25;
        state.m_processor.m_mapping.m_attack.m_previous = v26;
        state.m_processor.m_mapping.m_attack.m_mapped = v27;
        state.m_processor.m_mapping.m_decay.m_previous = v28;
        state.m_processor.m_mapping.m_decay.m_mapped = v29;
        state.m_processor.m_mapping.m_portamento.m_previous = v30;
        state.m_processor.m_mapping.m_portamento.m_mapped = v31;
        state.m_processor.m_mapping.m_density.m_previous = v32;
        state.m_processor.m_mapping.m_density.m_mapped = v33;
        state.m_processor.m_mapping.m_bwBase.m_previous = v34;
        state.m_processor.m_mapping.m_bwBase.m_mapped = v35;
        state.m_processor.m_mapping.m_bwWidth.m_previous = v36;
        state.m_processor.m_mapping.m_bwWidth.m_mapped = v37;
        state.m_processor.m_mapping.m_bassCutoff.m_previous = v38;
        state.m_processor.m_mapping.m_bassCutoff.m_mapped = v39;
        state.m_processor.m_mapping.m_azimuth.m_previous = v40;
        state.m_processor.m_mapping.m_azimuth.m_mapped = v41;
        state.m_processor.m_mapping.m_pitchDepth.m_previous = v42;
        state.m_processor.m_mapping.m_pitchDepth.m_mapped = v43;
        const size_t v44 = 0;
        const size_t v45 = 0;
        for (std::size_t v46 = 0; v46 < 4096; ++v46)
        {
            state.m_processor.m_core.m_stream.m_capture.m_history[v46] = 0.0f;
        }

        state.m_processor.m_core.m_stream.m_capture.m_clock.m_hostIndex = v44;
        state.m_processor.m_core.m_stream.m_capture.m_clock.m_subSample = v45;
        const size_t v47 = 0;
        state.m_processor.m_core.m_stream.m_ola.m_index = v47;
        const std::uint64_t v48 = input.m_seed;
        state.m_processor.m_core.m_stream.m_machine.m_residualSeed = v48;
        const size_t v49 = 0;
        std::array<float, 2048> v50;
        for (std::size_t v51 = 0; v51 < 2048; ++v51)
        {
            v50[v51] = 0.0f;
        }

        state.m_processor.m_core.m_stream.m_machine.m_model.m_count = v49;
        state.m_processor.m_core.m_stream.m_machine.m_model.m_residual = v50;
        const double v52 = static_cast<double>(0xcccccdp-27f);
        const double v53 = (0x1921fb54442d18p-51 * v52);
        const double v54 = std::tan(v53);
        const double v55 = (v54 * v54);
        const double v56 = (0x10000000000000p-56 * 0x1921fb54442d18p-51);
        const double v57 = std::cos(v56);
        const double v58 = (0x10000000000000p-51 * v57);
        const double v59 = (v58 * v54);
        const double v60 = (1.0 + v59);
        const double v61 = (v60 + v55);
        const double v62 = (v55 / v61);
        const float v63 = static_cast<float>(v62);
        const double v64 = static_cast<double>(0xcccccdp-27f);
        const double v65 = (0x1921fb54442d18p-51 * v64);
        const double v66 = std::tan(v65);
        const double v67 = (v66 * v66);
        const double v68 = (0x10000000000000p-56 * 0x1921fb54442d18p-51);
        const double v69 = std::cos(v68);
        const double v70 = (0x10000000000000p-51 * v69);
        const double v71 = (v70 * v66);
        const double v72 = (1.0 + v71);
        const double v73 = (v72 + v67);
        const double v74 = (1.0 - v67);
        const double v75 = (0x10000000000000p-51 * v74);
        const double v76 = (v75 / v73);
        const float v77 = static_cast<float>(v76);
        const double v78 = static_cast<double>(0xcccccdp-27f);
        const double v79 = (0x1921fb54442d18p-51 * v78);
        const double v80 = std::tan(v79);
        const double v81 = (v80 * v80);
        const double v82 = (0x10000000000000p-56 * 0x1921fb54442d18p-51);
        const double v83 = std::cos(v82);
        const double v84 = (0x10000000000000p-51 * v83);
        const double v85 = (v84 * v80);
        const double v86 = (1.0 + v85);
        const double v87 = (v86 + v81);
        const double v88 = (v85 - 1.0);
        const double v89 = (v88 - v81);
        const double v90 = (v89 / v87);
        const float v91 = static_cast<float>(v90);
        const double v92 = static_cast<double>(0xcccccdp-27f);
        const double v93 = (0x1921fb54442d18p-51 * v92);
        const double v94 = std::tan(v93);
        const double v95 = (v94 * v94);
        const double v96 = (0x18000000000000p-55 * 0x1921fb54442d18p-51);
        const double v97 = std::cos(v96);
        const double v98 = (0x10000000000000p-51 * v97);
        const double v99 = (v98 * v94);
        const double v100 = (1.0 + v99);
        const double v101 = (v100 + v95);
        const double v102 = (v95 / v101);
        const float v103 = static_cast<float>(v102);
        const double v104 = static_cast<double>(0xcccccdp-27f);
        const double v105 = (0x1921fb54442d18p-51 * v104);
        const double v106 = std::tan(v105);
        const double v107 = (v106 * v106);
        const double v108 = (0x18000000000000p-55 * 0x1921fb54442d18p-51);
        const double v109 = std::cos(v108);
        const double v110 = (0x10000000000000p-51 * v109);
        const double v111 = (v110 * v106);
        const double v112 = (1.0 + v111);
        const double v113 = (v112 + v107);
        const double v114 = (1.0 - v107);
        const double v115 = (0x10000000000000p-51 * v114);
        const double v116 = (v115 / v113);
        const float v117 = static_cast<float>(v116);
        const double v118 = static_cast<double>(0xcccccdp-27f);
        const double v119 = (0x1921fb54442d18p-51 * v118);
        const double v120 = std::tan(v119);
        const double v121 = (v120 * v120);
        const double v122 = (0x18000000000000p-55 * 0x1921fb54442d18p-51);
        const double v123 = std::cos(v122);
        const double v124 = (0x10000000000000p-51 * v123);
        const double v125 = (v124 * v120);
        const double v126 = (1.0 + v125);
        const double v127 = (v126 + v121);
        const double v128 = (v125 - 1.0);
        const double v129 = (v128 - v121);
        const double v130 = (v129 / v127);
        const float v131 = static_cast<float>(v130);
        const double v132 = static_cast<double>(0xcccccdp-27f);
        const double v133 = (0x1921fb54442d18p-51 * v132);
        const double v134 = std::tan(v133);
        const double v135 = (v134 * v134);
        const double v136 = (0x14000000000000p-54 * 0x1921fb54442d18p-51);
        const double v137 = std::cos(v136);
        const double v138 = (0x10000000000000p-51 * v137);
        const double v139 = (v138 * v134);
        const double v140 = (1.0 + v139);
        const double v141 = (v140 + v135);
        const double v142 = (v135 / v141);
        const float v143 = static_cast<float>(v142);
        const double v144 = static_cast<double>(0xcccccdp-27f);
        const double v145 = (0x1921fb54442d18p-51 * v144);
        const double v146 = std::tan(v145);
        const double v147 = (v146 * v146);
        const double v148 = (0x14000000000000p-54 * 0x1921fb54442d18p-51);
        const double v149 = std::cos(v148);
        const double v150 = (0x10000000000000p-51 * v149);
        const double v151 = (v150 * v146);
        const double v152 = (1.0 + v151);
        const double v153 = (v152 + v147);
        const double v154 = (1.0 - v147);
        const double v155 = (0x10000000000000p-51 * v154);
        const double v156 = (v155 / v153);
        const float v157 = static_cast<float>(v156);
        const double v158 = static_cast<double>(0xcccccdp-27f);
        const double v159 = (0x1921fb54442d18p-51 * v158);
        const double v160 = std::tan(v159);
        const double v161 = (v160 * v160);
        const double v162 = (0x14000000000000p-54 * 0x1921fb54442d18p-51);
        const double v163 = std::cos(v162);
        const double v164 = (0x10000000000000p-51 * v163);
        const double v165 = (v164 * v160);
        const double v166 = (1.0 + v165);
        const double v167 = (v166 + v161);
        const double v168 = (v165 - 1.0);
        const double v169 = (v168 - v161);
        const double v170 = (v169 / v167);
        const float v171 = static_cast<float>(v170);
        const double v172 = static_cast<double>(0xcccccdp-27f);
        const double v173 = (0x1921fb54442d18p-51 * v172);
        const double v174 = std::tan(v173);
        const double v175 = (v174 * v174);
        const double v176 = (0x1c000000000000p-54 * 0x1921fb54442d18p-51);
        const double v177 = std::cos(v176);
        const double v178 = (0x10000000000000p-51 * v177);
        const double v179 = (v178 * v174);
        const double v180 = (1.0 + v179);
        const double v181 = (v180 + v175);
        const double v182 = (v175 / v181);
        const float v183 = static_cast<float>(v182);
        const double v184 = static_cast<double>(0xcccccdp-27f);
        const double v185 = (0x1921fb54442d18p-51 * v184);
        const double v186 = std::tan(v185);
        const double v187 = (v186 * v186);
        const double v188 = (0x1c000000000000p-54 * 0x1921fb54442d18p-51);
        const double v189 = std::cos(v188);
        const double v190 = (0x10000000000000p-51 * v189);
        const double v191 = (v190 * v186);
        const double v192 = (1.0 + v191);
        const double v193 = (v192 + v187);
        const double v194 = (1.0 - v187);
        const double v195 = (0x10000000000000p-51 * v194);
        const double v196 = (v195 / v193);
        const float v197 = static_cast<float>(v196);
        const double v198 = static_cast<double>(0xcccccdp-27f);
        const double v199 = (0x1921fb54442d18p-51 * v198);
        const double v200 = std::tan(v199);
        const double v201 = (v200 * v200);
        const double v202 = (0x1c000000000000p-54 * 0x1921fb54442d18p-51);
        const double v203 = std::cos(v202);
        const double v204 = (0x10000000000000p-51 * v203);
        const double v205 = (v204 * v200);
        const double v206 = (1.0 + v205);
        const double v207 = (v206 + v201);
        const double v208 = (v205 - 1.0);
        const double v209 = (v208 - v201);
        const double v210 = (v209 / v207);
        const float v211 = static_cast<float>(v210);
        const float v212 = 0.0f;
        const float v213 = 0.0f;
        const float v214 = 0.0f;
        const float v215 = 0.0f;
        const float v216 = 0.0f;
        const float v217 = 0.0f;
        const float v218 = 0.0f;
        const float v219 = 0.0f;
        state.m_processor.m_core.m_decimator.m_first.m_first.m_coefficients.m_gain = v63;
        state.m_processor.m_core.m_decimator.m_first.m_first.m_coefficients.m_feedback1 = v77;
        state.m_processor.m_core.m_decimator.m_first.m_first.m_coefficients.m_feedback2 = v91;
        state.m_processor.m_core.m_decimator.m_first.m_first.m_delay1 = v212;
        state.m_processor.m_core.m_decimator.m_first.m_first.m_delay2 = v213;
        state.m_processor.m_core.m_decimator.m_first.m_second.m_coefficients.m_gain = v103;
        state.m_processor.m_core.m_decimator.m_first.m_second.m_coefficients.m_feedback1 = v117;
        state.m_processor.m_core.m_decimator.m_first.m_second.m_coefficients.m_feedback2 = v131;
        state.m_processor.m_core.m_decimator.m_first.m_second.m_delay1 = v214;
        state.m_processor.m_core.m_decimator.m_first.m_second.m_delay2 = v215;
        state.m_processor.m_core.m_decimator.m_second.m_first.m_coefficients.m_gain = v143;
        state.m_processor.m_core.m_decimator.m_second.m_first.m_coefficients.m_feedback1 = v157;
        state.m_processor.m_core.m_decimator.m_second.m_first.m_coefficients.m_feedback2 = v171;
        state.m_processor.m_core.m_decimator.m_second.m_first.m_delay1 = v216;
        state.m_processor.m_core.m_decimator.m_second.m_first.m_delay2 = v217;
        state.m_processor.m_core.m_decimator.m_second.m_second.m_coefficients.m_gain = v183;
        state.m_processor.m_core.m_decimator.m_second.m_second.m_coefficients.m_feedback1 = v197;
        state.m_processor.m_core.m_decimator.m_second.m_second.m_coefficients.m_feedback2 = v211;
        state.m_processor.m_core.m_decimator.m_second.m_second.m_delay1 = v218;
        state.m_processor.m_core.m_decimator.m_second.m_second.m_delay2 = v219;
    }

};
