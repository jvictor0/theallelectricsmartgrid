#pragma once

// Generated from DSP.VectorPhaseShaper.step. Do not edit.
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
struct VectorPhaseShaperStep
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        Vector m_frequency;
        Vector m_phaseMod;
        struct
        {
            Vector m_dKnob;
            Vector m_vKnob;
        } m_knobs;

        Vector m_scalePerFrequency;
        Vector m_harmonicLimit;
        Vector m_blend;
        struct
        {
            std::array<size_t, 25> m_components;
            std::array<size_t, 513> m_lookup;
        } m_bands;

    };

    struct Output
    {
        Vector m_sample;
    };

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v0 = (input.m_frequency * input.m_scalePerFrequency);
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v0);
        const Vector v2 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v1, v1, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v3 = state.m_controls.m_dKnob;
        const Vector v5 = state.m_controls.m_vKnob;
        const bool v7 = (input.m_knobs.m_dKnob != v3);
        const bool v8 = (v7 == true);
        [[maybe_unused]] Vector v26;
        if (v8)
        {
            const Vector v9 = (input.m_knobs.m_dKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v10 = Math4096::Cos2pi(v9);
            const Vector v11 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v10);
            const Vector v12 = (v11 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v13 = input.m_knobs.m_dKnob;
            state.m_controls.m_dKnob = v13;
            state.m_controls.m_d = v12;
            const bool v14 = (input.m_knobs.m_vKnob != v5);
            const bool v15 = (v14 == true);
            if (v15)
            {
                const Vector v16 = (input.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v17 = input.m_knobs.m_vKnob;
                state.m_controls.m_vKnob = v17;
                state.m_controls.m_v = v16;
            }
            else
            {
            }

            v26 = v12;
        }
        else
        {
            const Vector v19 = state.m_controls.m_d;
            const bool v22 = (input.m_knobs.m_vKnob != v5);
            const bool v23 = (v22 == true);
            if (v23)
            {
                const Vector v24 = (input.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v25 = input.m_knobs.m_vKnob;
                state.m_controls.m_vKnob = v25;
                state.m_controls.m_v = v24;
            }
            else
            {
            }

            v26 = v19;
        }

        const Vector v28 = state.m_controls.m_d;
        const Vector v30 = state.m_controls.m_v;
        const Vector v31 = state.m_clock.m_phase;
        const Vector v32 = (v31 + input.m_frequency);
        const Vector v33 = v32.Floor();
        const Vector v34 = (v32 - v33);
        const Vector v35 = Vector::IfLess(v32, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v36 = Vector::IfLess(v32, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v32, v34);
        state.m_clock.m_phase = v36;
        const bool v37 = (v35 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v38 = (v37 == true);
        WideVector v46;
        if (v38)
        {
            const WideVector v39 = v35.template Convert<double>();
            const WideVector v40 = v34.template Convert<double>();
            const WideVector v41 = (-v40);
            const WideVector v42 = input.m_frequency.template Convert<double>();
            const WideVector v43 = WideVector::IfLess(WideVector::Splat(0.0), v39, v41, WideVector::Splat(0.0));
            const WideVector v44 = WideVector::IfLess(WideVector::Splat(0.0), v39, v42, WideVector::Splat(1.0));
            const WideVector v45 = (v43 / v44);
            v46 = v45;
        }
        else
        {
            v46 = WideVector::Splat(0.0);
        }

        state.m_top.m_crossed = v35;
        state.m_top.m_offset = v46;
        state.m_dutyScale = v2;
        const Vector v47 = state.m_clock.m_phase;
        const Vector v48 = (v28 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v49 = (v48 * v2);
        const Vector v50 = (v49 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v51 = (v47 + input.m_phaseMod);
        const Vector v52 = v51.Floor();
        const Vector v53 = (v51 - v52);
        const Vector v54 = (v30 / v50);
        const Vector v55 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v30);
        const Vector v56 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v57 = (v55 / v56);
        const Vector v58 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v59 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v60 = Vector::IfLess(v58, v50, v59, v50);
        const Vector v61 = (v60 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v62 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v63 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v64 = Vector::IfLess(v62, v50, v63, v50);
        const Vector v65 = (v64 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v66 = (v50 - v65);
        const Vector v67 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v68 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v69 = Vector::IfLess(v67, v50, v68, v50);
        const Vector v70 = (v69 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v71 = (v50 + v70);
        const Vector v72 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v73 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v74 = Vector::IfLess(v72, v50, v73, v50);
        const Vector v75 = (v74 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v76 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v77 = (v54 * v53);
        const Vector v78 = (v53 - v50);
        const Vector v79 = (v57 * v78);
        const Vector v80 = (v30 + v79);
        const Vector v81 = (v53 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v82 = Vector::IfLess(v71, v53, v81, v53);
        const Vector v83 = (v82 - v50);
        const Vector v84 = Vector::IfLess(v61, v82, v83, v82);
        const Vector v85 = Vector::IfLess(v61, v82, v54, v57);
        const Vector v86 = (v57 - v54);
        const Vector v87 = (-v86);
        const Vector v88 = Vector::IfLess(v61, v82, v86, v87);
        const Vector v89 = Vector::IfLess(v61, v82, v30, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v90 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v91 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v92 = Vector::IfLess(v90, v50, v91, v50);
        const Vector v93 = (v92 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v94 = (v84 + v93);
        const Vector v95 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v96 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v97 = Vector::IfLess(v95, v50, v96, v50);
        const Vector v98 = (v97 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v99 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v100 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v101 = Vector::IfLess(v99, v50, v100, v50);
        const Vector v102 = (v101 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v103 = (v98 + v102);
        const Vector v104 = (v94 / v103);
        const Vector v105 = (v104 * v104);
        const Vector v106 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v107 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v50);
        const Vector v108 = Vector::IfLess(v106, v50, v107, v50);
        const Vector v109 = (v108 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v110 = (v104 * v109);
        const Vector v111 = (v105 * v110);
        const Vector v112 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v104);
        const Vector v113 = (v111 * v112);
        const Vector v114 = Vector::FusedMultiplyAdd(v85, v84, v89);
        const Vector v115 = Vector::FusedMultiplyAdd(v88, v113, v114);
        const Vector v116 = (v115 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v117 = Vector::IfLess(v71, v53, v116, v115);
        const Vector v118 = Vector::IfLess(v53, v76, v80, v117);
        const Vector v119 = Vector::IfLess(v71, v53, v118, v117);
        const Vector v120 = Vector::IfLess(v53, v66, v77, v119);
        const Vector v121 = Vector::IfLess(v61, v53, v120, v117);
        const Vector v122 = v121.Floor();
        const Vector v123 = (v121 - v122);
        const Vector v124 = Vector::IfLess(v123, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v123, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v125 = (v124 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v126 = v125.Floor();
        const Vector v127 = (v125 - v126);
        const MultiChannelNumber<std::uint32_t, Size> v128 = v126.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v129{};
        for (std::size_t v130 = 0; v130 < Size; ++v130)
        {
            const size_t v131 = (static_cast<size_t>(v128[v130]) % static_cast<size_t>(1024));
            v129[v130] = static_cast<std::uint32_t>(v131);
        }

        const Vector v132 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_frequency, input.m_frequency, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v133 = (input.m_harmonicLimit / v132);
        const Vector v134 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v133, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v133);
        const Vector v135 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_frequency, v134, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)));
        const Vector v136 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v135, v135, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v137 = Vector::IfLess(input.m_harmonicLimit, input.m_frequency, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x804000p-14f : 0x10080000000000p-43)), v136);
        const MultiChannelNumber<std::uint32_t, Size> v138 = v137.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v139{};
        MultiChannelNumber<std::uint32_t, Size> v140{};
        MultiChannelNumber<std::uint32_t, Size> v141{};
        MultiChannelNumber<std::uint32_t, Size> v142{};
        MultiChannelNumber<std::uint32_t, Size> v143{};
        for (std::size_t v144 = 0; v144 < Size; ++v144)
        {
            const bool v145 = (v138[v144] < 513);
            size_t v167;
            size_t v168;
            size_t v169;
            size_t v170;
            size_t v171;
            if (v145)
            {
                const bool v146 = (input.m_bands.m_lookup[v138[v144]] < 24);
                size_t v150;
                if (v146)
                {
                    const size_t v147 = (static_cast<size_t>(input.m_bands.m_lookup[v138[v144]]) + static_cast<size_t>(1));
                    const bool v148 = (input.m_bands.m_components[v147] <= v138[v144]);
                    size_t v149;
                    if (v148)
                    {
                        v149 = v147;
                    }
                    else
                    {
                        v149 = input.m_bands.m_lookup[v138[v144]];
                    }

                    v150 = v149;
                }
                else
                {
                    v150 = input.m_bands.m_lookup[v138[v144]];
                }

                const bool v151 = (v150 < 24);
                size_t v163;
                size_t v164;
                size_t v165;
                size_t v166;
                if (v151)
                {
                    const size_t v152 = (static_cast<size_t>(v150) + static_cast<size_t>(1));
                    const bool v153 = (input.m_bands.m_components[v150] <= v138[v144]);
                    size_t v159;
                    size_t v160;
                    size_t v161;
                    size_t v162;
                    if (v153)
                    {
                        const bool v154 = (v138[v144] < input.m_bands.m_components[v152]);
                        size_t v155;
                        size_t v156;
                        size_t v157;
                        size_t v158;
                        if (v154)
                        {
                            v155 = v152;
                            v156 = input.m_bands.m_components[v150];
                            v157 = input.m_bands.m_components[v152];
                            v158 = 1;
                        }
                        else
                        {
                            v155 = 25;
                            v156 = 0;
                            v157 = 1;
                            v158 = 0;
                        }

                        v159 = v155;
                        v160 = v156;
                        v161 = v157;
                        v162 = v158;
                    }
                    else
                    {
                        v159 = 25;
                        v160 = 0;
                        v161 = 1;
                        v162 = 0;
                    }

                    v163 = v159;
                    v164 = v160;
                    v165 = v161;
                    v166 = v162;
                }
                else
                {
                    v163 = 25;
                    v164 = 0;
                    v165 = 1;
                    v166 = 0;
                }

                v167 = v150;
                v168 = v163;
                v169 = v164;
                v170 = v165;
                v171 = v166;
            }
            else
            {
                v167 = 25;
                v168 = 25;
                v169 = 0;
                v170 = 1;
                v171 = 0;
            }

            v139[v144] = static_cast<std::uint32_t>(v167);
            v140[v144] = static_cast<std::uint32_t>(v168);
            v141[v144] = static_cast<std::uint32_t>(v169);
            v142[v144] = static_cast<std::uint32_t>(v170);
            v143[v144] = static_cast<std::uint32_t>(v171);
        }

        const Vector v172 = v141.template Convert<Number>();
        const Vector v173 = v142.template Convert<Number>();
        const Vector v174 = (v136 - v172);
        const Vector v175 = (v173 - v172);
        const Vector v176 = (v174 / v175);
        const Vector v177 = v143.template Convert<Number>();
        const Vector v178 = (v176 * v177);
        Vector v179{};
        Vector v180{};
        Vector v181{};
        Vector v182{};
        for (std::size_t v183 = 0; v183 < Size; ++v183)
        {
            const size_t v184 = (static_cast<size_t>(v129[v183]) + static_cast<size_t>(1));
            const size_t v185 = (static_cast<size_t>(v184) % static_cast<size_t>(1024));
            const Number v214 = state.m_banks.m_left[v183].m_levels[v139[v183]].m_table[v129[v183]][v183];
            const Number v216 = state.m_banks.m_left[v183].m_levels[v139[v183]].m_table[v185][v183];
            const Number v219 = state.m_banks.m_left[v183].m_levels[v140[v183]].m_table[v129[v183]][v183];
            const Number v221 = state.m_banks.m_left[v183].m_levels[v140[v183]].m_table[v185][v183];
            v179[v183] = v214;
            v180[v183] = v216;
            v181[v183] = v219;
            v182[v183] = v221;
        }

        const Vector v222 = (v180 - v179);
        const Vector v223 = Vector::FusedMultiplyAdd(v127, v222, v179);
        const Vector v224 = (v182 - v181);
        const Vector v225 = Vector::FusedMultiplyAdd(v127, v224, v181);
        const Vector v226 = (v225 - v223);
        const Vector v227 = Vector::FusedMultiplyAdd(v178, v226, v223);
        Vector v228{};
        Vector v229{};
        Vector v230{};
        Vector v231{};
        for (std::size_t v232 = 0; v232 < Size; ++v232)
        {
            const size_t v233 = (static_cast<size_t>(v129[v232]) + static_cast<size_t>(1));
            const size_t v234 = (static_cast<size_t>(v233) % static_cast<size_t>(1024));
            const Number v263 = state.m_banks.m_right[v232].m_levels[v139[v232]].m_table[v129[v232]][v232];
            const Number v265 = state.m_banks.m_right[v232].m_levels[v139[v232]].m_table[v234][v232];
            const Number v268 = state.m_banks.m_right[v232].m_levels[v140[v232]].m_table[v129[v232]][v232];
            const Number v270 = state.m_banks.m_right[v232].m_levels[v140[v232]].m_table[v234][v232];
            v228[v232] = v263;
            v229[v232] = v265;
            v230[v232] = v268;
            v231[v232] = v270;
        }

        const Vector v271 = (v229 - v228);
        const Vector v272 = Vector::FusedMultiplyAdd(v127, v271, v228);
        const Vector v273 = (v231 - v230);
        const Vector v274 = Vector::FusedMultiplyAdd(v127, v273, v230);
        const Vector v275 = (v274 - v272);
        const Vector v276 = Vector::FusedMultiplyAdd(v178, v275, v272);
        const Vector v277 = (v276 - v227);
        const Vector v278 = Vector::FusedMultiplyAdd(input.m_blend, v277, v227);
        const Vector v279 = (-v278);
        Output output;
        output.m_sample = v279;
        return output;
    }

};
