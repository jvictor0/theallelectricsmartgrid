#pragma once

// Generated from SmartGridOne.Delay.init4. Do not edit.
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

#include "FourierStorage.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct QuadDelayModuleInit4
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        double m_emptyFirstSample;
        double m_emptyLatestSample;
        std::uint64_t m_seed;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        static_assert(Size == 4);
        Vector v0{};
        for (std::size_t v1 = 0; v1 < 4; ++v1)
        {
            const float v2 = static_cast<float>(v1);
            const float v3 = (0xa00000p-21f * v2);
            const float v4 = (0xa00000p-18f + v3);
            const float v5 = (v4 / 0x960000p-13f);
            const float v6 = MultiChannelNumber<float, 1>::Splat(v5).Exp2()[0];
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v0[v1] = v6;
        }

        const Vector v7 = v0.Log2();
        state.m_unisonLog2Base = v7;
        const double v8 = (0x17700000000000p-37 * 0x10000000000000p-50);
        const double v9 = (1.0 / v8);
        const double v10 = (v9 * 0x1921fb54442d18p-50);
        const double v11 = (-v10);
        const double v12 = (v11 * 0x171547652b82fep-52);
        const double v13 = MultiChannelNumber<double, 1>::Splat(v12).Exp2()[0];
        const double v14 = (1.0 - v13);
        for (std::size_t v15 = 0; v15 < 4; ++v15)
        {
            state.m_rotation.m_phases[v15] = 0.0;
        }

        state.m_rotation.m_alpha = v14;
        const float v16 = (-1.0f);
        const Vector v17 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v18 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v19 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v20 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        for (std::size_t v21 = 0; v21 < 4; ++v21)
        {
            state.m_processor.m_spec.m_mapped.m_rotation[v21] = 0.0f;
        }

        state.m_processor.m_spec.m_mapped.m_relativeWrite = v16;
        state.m_processor.m_spec.m_mapped.m_base = v17;
        state.m_processor.m_spec.m_mapped.m_width = v18;
        state.m_processor.m_spec.m_mapped.m_feedback = v19;
        state.m_processor.m_spec.m_mapped.m_phaseModulation = v20;
        const Vector v22 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v23 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v24 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v25 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        for (std::size_t v26 = 0; v26 < 4; ++v26)
        {
            std::get<0>(state.m_processor.m_core.m_grain.m_shift[v26]) = 1;
            std::get<1>(state.m_processor.m_core.m_grain.m_shift[v26]) = 1;
        }

        state.m_processor.m_core.m_grain.m_shiftFade = v22;
        state.m_processor.m_core.m_grain.m_unisonDetune = v23;
        state.m_processor.m_core.m_grain.m_unisonGain = v24;
        state.m_processor.m_core.m_grain.m_slew = v25;
        for (std::size_t v27 = 0; v27 < 4; ++v27)
        {
            state.m_processor.m_core.m_heads.m_loopSelector[v27] = 5;
        }

        std::array<float, 4> v28;
        for (std::size_t v29 = 0; v29 < 4; ++v29)
        {
            const float v30 = (-1.0f);
            v28[v29] = v30;
        }

        std::array<double, 4> v31;
        for (std::size_t v32 = 0; v32 < 4; ++v32)
        {
            v31[v32] = 1.0;
        }

        for (std::size_t v33 = 0; v33 < 4; ++v33)
        {
            state.m_processor.m_core.m_headOutput.m_readPhase[v33] = 0.0;
        }

        state.m_processor.m_core.m_headOutput.m_relativeReadPosition = v28;
        state.m_processor.m_core.m_headOutput.m_loopPeriod = v31;
        static_assert(Size == 4);
        Vector v34{};
        for (std::size_t v35 = 0; v35 < 4; ++v35)
        {
            const double v36 = static_cast<double>(0xcccccdp-25f);
            const double v37 = (v36 / 0x10000000000000p-50);
            const double v38 = (0x1921fb54442d18p-51 * v37);
            const double v39 = std::tan(v38);
            const double v40 = (v39 * v39);
            const double v41 = (0x10000000000000p-56 * 0x1921fb54442d18p-51);
            const double v42 = std::cos(v41);
            const double v43 = (0x10000000000000p-51 * v42);
            const double v44 = (v43 * v39);
            const double v45 = (1.0 + v44);
            const double v46 = (v45 + v40);
            const double v47 = (v40 / v46);
            const float v48 = static_cast<float>(v47);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v34[v35] = v48;
        }

        static_assert(Size == 4);
        Vector v49{};
        for (std::size_t v50 = 0; v50 < 4; ++v50)
        {
            const double v51 = static_cast<double>(0xcccccdp-25f);
            const double v52 = (v51 / 0x10000000000000p-50);
            const double v53 = (0x1921fb54442d18p-51 * v52);
            const double v54 = std::tan(v53);
            const double v55 = (v54 * v54);
            const double v56 = (0x10000000000000p-56 * 0x1921fb54442d18p-51);
            const double v57 = std::cos(v56);
            const double v58 = (0x10000000000000p-51 * v57);
            const double v59 = (v58 * v54);
            const double v60 = (1.0 + v59);
            const double v61 = (v60 + v55);
            const double v62 = (1.0 - v55);
            const double v63 = (0x10000000000000p-51 * v62);
            const double v64 = (v63 / v61);
            const float v65 = static_cast<float>(v64);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v49[v50] = v65;
        }

        static_assert(Size == 4);
        Vector v66{};
        for (std::size_t v67 = 0; v67 < 4; ++v67)
        {
            const double v68 = static_cast<double>(0xcccccdp-25f);
            const double v69 = (v68 / 0x10000000000000p-50);
            const double v70 = (0x1921fb54442d18p-51 * v69);
            const double v71 = std::tan(v70);
            const double v72 = (v71 * v71);
            const double v73 = (0x10000000000000p-56 * 0x1921fb54442d18p-51);
            const double v74 = std::cos(v73);
            const double v75 = (0x10000000000000p-51 * v74);
            const double v76 = (v75 * v71);
            const double v77 = (1.0 + v76);
            const double v78 = (v77 + v72);
            const double v79 = (v76 - 1.0);
            const double v80 = (v79 - v72);
            const double v81 = (v80 / v78);
            const float v82 = static_cast<float>(v81);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v66[v67] = v82;
        }

        static_assert(Size == 4);
        Vector v83{};
        for (std::size_t v84 = 0; v84 < 4; ++v84)
        {
            const double v85 = static_cast<double>(0xcccccdp-25f);
            const double v86 = (v85 / 0x10000000000000p-50);
            const double v87 = (0x1921fb54442d18p-51 * v86);
            const double v88 = std::tan(v87);
            const double v89 = (v88 * v88);
            const double v90 = (0x18000000000000p-55 * 0x1921fb54442d18p-51);
            const double v91 = std::cos(v90);
            const double v92 = (0x10000000000000p-51 * v91);
            const double v93 = (v92 * v88);
            const double v94 = (1.0 + v93);
            const double v95 = (v94 + v89);
            const double v96 = (v89 / v95);
            const float v97 = static_cast<float>(v96);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v83[v84] = v97;
        }

        static_assert(Size == 4);
        Vector v98{};
        for (std::size_t v99 = 0; v99 < 4; ++v99)
        {
            const double v100 = static_cast<double>(0xcccccdp-25f);
            const double v101 = (v100 / 0x10000000000000p-50);
            const double v102 = (0x1921fb54442d18p-51 * v101);
            const double v103 = std::tan(v102);
            const double v104 = (v103 * v103);
            const double v105 = (0x18000000000000p-55 * 0x1921fb54442d18p-51);
            const double v106 = std::cos(v105);
            const double v107 = (0x10000000000000p-51 * v106);
            const double v108 = (v107 * v103);
            const double v109 = (1.0 + v108);
            const double v110 = (v109 + v104);
            const double v111 = (1.0 - v104);
            const double v112 = (0x10000000000000p-51 * v111);
            const double v113 = (v112 / v110);
            const float v114 = static_cast<float>(v113);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v98[v99] = v114;
        }

        static_assert(Size == 4);
        Vector v115{};
        for (std::size_t v116 = 0; v116 < 4; ++v116)
        {
            const double v117 = static_cast<double>(0xcccccdp-25f);
            const double v118 = (v117 / 0x10000000000000p-50);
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
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v115[v116] = v131;
        }

        static_assert(Size == 4);
        Vector v132{};
        for (std::size_t v133 = 0; v133 < 4; ++v133)
        {
            const double v134 = static_cast<double>(0xcccccdp-25f);
            const double v135 = (v134 / 0x10000000000000p-50);
            const double v136 = (0x1921fb54442d18p-51 * v135);
            const double v137 = std::tan(v136);
            const double v138 = (v137 * v137);
            const double v139 = (0x14000000000000p-54 * 0x1921fb54442d18p-51);
            const double v140 = std::cos(v139);
            const double v141 = (0x10000000000000p-51 * v140);
            const double v142 = (v141 * v137);
            const double v143 = (1.0 + v142);
            const double v144 = (v143 + v138);
            const double v145 = (v138 / v144);
            const float v146 = static_cast<float>(v145);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v132[v133] = v146;
        }

        static_assert(Size == 4);
        Vector v147{};
        for (std::size_t v148 = 0; v148 < 4; ++v148)
        {
            const double v149 = static_cast<double>(0xcccccdp-25f);
            const double v150 = (v149 / 0x10000000000000p-50);
            const double v151 = (0x1921fb54442d18p-51 * v150);
            const double v152 = std::tan(v151);
            const double v153 = (v152 * v152);
            const double v154 = (0x14000000000000p-54 * 0x1921fb54442d18p-51);
            const double v155 = std::cos(v154);
            const double v156 = (0x10000000000000p-51 * v155);
            const double v157 = (v156 * v152);
            const double v158 = (1.0 + v157);
            const double v159 = (v158 + v153);
            const double v160 = (1.0 - v153);
            const double v161 = (0x10000000000000p-51 * v160);
            const double v162 = (v161 / v159);
            const float v163 = static_cast<float>(v162);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v147[v148] = v163;
        }

        static_assert(Size == 4);
        Vector v164{};
        for (std::size_t v165 = 0; v165 < 4; ++v165)
        {
            const double v166 = static_cast<double>(0xcccccdp-25f);
            const double v167 = (v166 / 0x10000000000000p-50);
            const double v168 = (0x1921fb54442d18p-51 * v167);
            const double v169 = std::tan(v168);
            const double v170 = (v169 * v169);
            const double v171 = (0x14000000000000p-54 * 0x1921fb54442d18p-51);
            const double v172 = std::cos(v171);
            const double v173 = (0x10000000000000p-51 * v172);
            const double v174 = (v173 * v169);
            const double v175 = (1.0 + v174);
            const double v176 = (v175 + v170);
            const double v177 = (v174 - 1.0);
            const double v178 = (v177 - v170);
            const double v179 = (v178 / v176);
            const float v180 = static_cast<float>(v179);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v164[v165] = v180;
        }

        static_assert(Size == 4);
        Vector v181{};
        for (std::size_t v182 = 0; v182 < 4; ++v182)
        {
            const double v183 = static_cast<double>(0xcccccdp-25f);
            const double v184 = (v183 / 0x10000000000000p-50);
            const double v185 = (0x1921fb54442d18p-51 * v184);
            const double v186 = std::tan(v185);
            const double v187 = (v186 * v186);
            const double v188 = (0x1c000000000000p-54 * 0x1921fb54442d18p-51);
            const double v189 = std::cos(v188);
            const double v190 = (0x10000000000000p-51 * v189);
            const double v191 = (v190 * v186);
            const double v192 = (1.0 + v191);
            const double v193 = (v192 + v187);
            const double v194 = (v187 / v193);
            const float v195 = static_cast<float>(v194);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v181[v182] = v195;
        }

        static_assert(Size == 4);
        Vector v196{};
        for (std::size_t v197 = 0; v197 < 4; ++v197)
        {
            const double v198 = static_cast<double>(0xcccccdp-25f);
            const double v199 = (v198 / 0x10000000000000p-50);
            const double v200 = (0x1921fb54442d18p-51 * v199);
            const double v201 = std::tan(v200);
            const double v202 = (v201 * v201);
            const double v203 = (0x1c000000000000p-54 * 0x1921fb54442d18p-51);
            const double v204 = std::cos(v203);
            const double v205 = (0x10000000000000p-51 * v204);
            const double v206 = (v205 * v201);
            const double v207 = (1.0 + v206);
            const double v208 = (v207 + v202);
            const double v209 = (1.0 - v202);
            const double v210 = (0x10000000000000p-51 * v209);
            const double v211 = (v210 / v208);
            const float v212 = static_cast<float>(v211);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v196[v197] = v212;
        }

        static_assert(Size == 4);
        Vector v213{};
        for (std::size_t v214 = 0; v214 < 4; ++v214)
        {
            const double v215 = static_cast<double>(0xcccccdp-25f);
            const double v216 = (v215 / 0x10000000000000p-50);
            const double v217 = (0x1921fb54442d18p-51 * v216);
            const double v218 = std::tan(v217);
            const double v219 = (v218 * v218);
            const double v220 = (0x1c000000000000p-54 * 0x1921fb54442d18p-51);
            const double v221 = std::cos(v220);
            const double v222 = (0x10000000000000p-51 * v221);
            const double v223 = (v222 * v218);
            const double v224 = (1.0 + v223);
            const double v225 = (v224 + v219);
            const double v226 = (v223 - 1.0);
            const double v227 = (v226 - v219);
            const double v228 = (v227 / v225);
            const float v229 = static_cast<float>(v228);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v213[v214] = v229;
        }

        const Vector v230 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v231 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v232 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v233 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v234 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v235 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v236 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v237 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const size_t v238 = 0;
        const Vector v239 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_first.m_coefficients.m_gain = v34;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_first.m_coefficients.m_feedback1 = v49;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_first.m_coefficients.m_feedback2 = v66;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_first.m_delay1 = v230;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_first.m_delay2 = v231;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_second.m_coefficients.m_gain = v83;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_second.m_coefficients.m_feedback1 = v98;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_second.m_coefficients.m_feedback2 = v115;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_second.m_delay1 = v232;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_first.m_second.m_delay2 = v233;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_first.m_coefficients.m_gain = v132;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_first.m_coefficients.m_feedback1 = v147;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_first.m_coefficients.m_feedback2 = v164;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_first.m_delay1 = v234;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_first.m_delay2 = v235;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_second.m_coefficients.m_gain = v181;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_second.m_coefficients.m_feedback1 = v196;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_second.m_coefficients.m_feedback2 = v213;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_second.m_delay1 = v236;
        state.m_processor.m_core.m_audio.m_writer.m_decimator.m_second.m_second.m_delay2 = v237;
        state.m_processor.m_core.m_audio.m_writer.m_subSample = v238;
        state.m_processor.m_core.m_audio.m_writer.m_envelope = v239;
        const double v240 = input.m_emptyFirstSample;
        const double v241 = input.m_emptyLatestSample;
        state.m_processor.m_core.m_audio.m_writer.m_tape.m_firstSampleTime = v240;
        state.m_processor.m_core.m_audio.m_writer.m_tape.m_latestSampleTime = v241;
        const size_t v242 = 0;
        state.m_processor.m_core.m_audio.m_playback.m_ola.m_index = v242;
        const size_t v243 = 0;
        state.m_processor.m_core.m_audio.m_playback.m_clock.m_remaining = v243;
        std::array<std::uint64_t, 4> v244;
        for (std::size_t v245 = 0; v245 < 4; ++v245)
        {
            const bool v246 = (v245 == 0);
            bool v247;
            if (v246)
            {
                v247 = true;
            }
            else
            {
                v247 = false;
            }

            const bool v248 = (v247 == true);
            std::uint64_t v260;
            if (v248)
            {
                v260 = input.m_seed;
            }
            else
            {
                const bool v249 = (v245 == 1);
                bool v250;
                if (v249)
                {
                    v250 = true;
                }
                else
                {
                    v250 = false;
                }

                const bool v251 = (v250 == true);
                std::uint64_t v259;
                if (v251)
                {
                    const std::uint64_t v252 = (input.m_seed + static_cast<std::uint64_t>(1ULL));
                    v259 = v252;
                }
                else
                {
                    const bool v253 = (v245 == 2);
                    bool v254;
                    if (v253)
                    {
                        v254 = true;
                    }
                    else
                    {
                        v254 = false;
                    }

                    const bool v255 = (v254 == true);
                    std::uint64_t v258;
                    if (v255)
                    {
                        const std::uint64_t v256 = (input.m_seed + static_cast<std::uint64_t>(2ULL));
                        v258 = v256;
                    }
                    else
                    {
                        const std::uint64_t v257 = (input.m_seed + static_cast<std::uint64_t>(3ULL));
                        v258 = v257;
                    }

                    v259 = v258;
                }

                v260 = v259;
            }

            v244[v245] = v260;
        }

        std::array<std::array<float, 4>, 2048> v261;
        for (std::size_t v262 = 0; v262 < 2048; ++v262)
        {
            std::array<float, 4> v263;
            for (std::size_t v264 = 0; v264 < 4; ++v264)
            {
                v263[v264] = 0.0f;
            }

            v261[v262] = v263;
        }

        std::array<float, 4> v265;
        for (std::size_t v266 = 0; v266 < 4; ++v266)
        {
            v265[v266] = 0.0f;
        }

        state.m_processor.m_core.m_resynth.m_synthesisMagnitude = v261;
        state.m_processor.m_core.m_resynth.m_rng = v244;
        state.m_processor.m_core.m_resynth.m_slew = v265;
        std::array<std::uint8_t, 2048> v267;
        for (std::size_t v268 = 0; v268 < 2048; ++v268)
        {
            const std::uint8_t v269 = static_cast<std::uint8_t>(0u);
            v267[v268] = v269;
        }

        std::array<std::tuple<std::int16_t, std::int16_t, double, bool>, 2048> v270;
        for (std::size_t v271 = 0; v271 < 2048; ++v271)
        {
            const std::int16_t v272 = static_cast<std::int16_t>(0);
            const std::int16_t v273 = static_cast<std::int16_t>(0);
            std::get<0>(v270[v271]) = v272;
            std::get<1>(v270[v271]) = v273;
            std::get<2>(v270[v271]) = 0.0;
            std::get<3>(v270[v271]) = false;
        }

        std::array<std::uint16_t, 2048> v274;
        for (std::size_t v275 = 0; v275 < 2048; ++v275)
        {
            const std::uint16_t v276 = static_cast<std::uint16_t>(0);
            v274[v275] = v276;
        }

        std::array<std::tuple<std::array<std::uint8_t, 2048>, std::array<std::tuple<std::int16_t, std::int16_t, double, bool>, 2048>, std::array<std::uint16_t, 2048>, size_t>, 4> v277;
        for (std::size_t v278 = 0; v278 < 4; ++v278)
        {
            std::get<0>(v277[v278]) = v267;
            std::get<1>(v277[v278]) = v270;
            std::get<2>(v277[v278]) = v274;
            std::get<3>(v277[v278]) = 0;
        }

        state.m_processor.m_core.m_resynth.m_graph = v277;
        struct loop_v279_Type
        {
        };

        [[maybe_unused]] loop_v279_Type loop_v279;
        for (std::size_t v280 = 0; v280 < 4; ++v280)
        {
            struct loop_v281_Type
            {
            };

            [[maybe_unused]] loop_v281_Type loop_v281;
            for (std::size_t v282 = 0; v282 < 2048; ++v282)
            {
                const float v283 = 0.0f;
                const float v284 = 0.0f;
                const float v285 = 0.0f;
                const double v286 = 0.0;
                const float v287 = 0.0f;
                state.m_processor.m_core.m_resynth.m_analysisMagnitude[v282][v280] = v287;
                state.m_processor.m_core.m_resynth.m_previousMagnitude[v282][v280] = v283;
                state.m_processor.m_core.m_resynth.m_analysisPhase[v282][v280] = v284;
                state.m_processor.m_core.m_resynth.m_previousPhase[v282][v280] = v285;
                state.m_processor.m_core.m_resynth.m_omega[v282][v280] = v286;
            }

            struct loop_v288_Type
            {
            };

            [[maybe_unused]] loop_v288_Type loop_v288;
            for (std::size_t v289 = 0; v289 < 3; ++v289)
            {
                struct loop_v290_Type
                {
                };

                [[maybe_unused]] loop_v290_Type loop_v290;
                for (std::size_t v291 = 0; v291 < 2048; ++v291)
                {
                    const double v292 = 0.0;
                    state.m_processor.m_core.m_resynth.m_oscillatorPhase[v289][v291][v280] = v292;
                }

            }

            struct loop_v293_Type
            {
            };

            [[maybe_unused]] loop_v293_Type loop_v293;
            for (std::size_t v294 = 0; v294 < 2048; ++v294)
            {
                const std::uint8_t v295 = static_cast<std::uint8_t>(0u);
                std::get<0>(state.m_processor.m_core.m_resynth.m_graph[v280])[v294] = v295;
            }

            const size_t v296 = 0;
            std::get<3>(state.m_processor.m_core.m_resynth.m_graph[v280]) = v296;
        }

    }

};
