#pragma once

// Generated from DSP.DualWaveShapingVCO.step. Do not edit.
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
struct DualWaveShapingVCOStep
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            struct
            {
                Vector m_dKnob;
                Vector m_vKnob;
            } m_knobs;

            Vector m_harmonics;
            Vector m_crossModIndex;
            Vector m_blend;
        } m_first;

        struct
        {
            struct
            {
                Vector m_dKnob;
                Vector m_vKnob;
            } m_knobs;

            Vector m_harmonics;
            Vector m_crossModIndex;
            Vector m_blend;
        } m_second;

        Vector m_baseFreq;
        Vector m_offsetFreqFactor;
        Vector m_detune;
        Vector m_fade;
        Vector m_bitCrushAmount;
        Vector m_maxFreq;
        Vector m_scalePerFrequency;
        struct
        {
            std::array<size_t, 25> m_components;
            std::array<size_t, 513> m_lookup;
        } m_bands;

    };

    struct Output
    {
        Vector m_sample;
        Vector m_firstModulation;
        Vector m_secondModulation;
    };

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v8 = state.m_first.m_sample;
        const Vector v19 = state.m_second.m_sample;
        const Vector v22 = (input.m_baseFreq * input.m_detune);
        const Vector v23 = (input.m_baseFreq * input.m_offsetFreqFactor);
        const Vector v24 = (v23 / input.m_detune);
        const Vector v25 = (v22 * input.m_scalePerFrequency);
        const Vector v26 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v25);
        const Vector v27 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v26, v26, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v28 = state.m_first.m_core.m_controls.m_dKnob;
        const Vector v30 = state.m_first.m_core.m_controls.m_vKnob;
        const bool v32 = (input.m_first.m_knobs.m_dKnob != v28);
        const bool v33 = (v32 == true);
        Vector v51;
        if (v33)
        {
            const Vector v34 = (input.m_first.m_knobs.m_dKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v35 = Math4096::Cos2pi(v34);
            const Vector v36 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v35);
            const Vector v37 = (v36 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v38 = input.m_first.m_knobs.m_dKnob;
            state.m_first.m_core.m_controls.m_dKnob = v38;
            state.m_first.m_core.m_controls.m_d = v37;
            const bool v39 = (input.m_first.m_knobs.m_vKnob != v30);
            const bool v40 = (v39 == true);
            if (v40)
            {
                const Vector v41 = (input.m_first.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v42 = input.m_first.m_knobs.m_vKnob;
                state.m_first.m_core.m_controls.m_vKnob = v42;
                state.m_first.m_core.m_controls.m_v = v41;
            }
            else
            {
            }

            v51 = v37;
        }
        else
        {
            const Vector v44 = state.m_first.m_core.m_controls.m_d;
            const bool v47 = (input.m_first.m_knobs.m_vKnob != v30);
            const bool v48 = (v47 == true);
            if (v48)
            {
                const Vector v49 = (input.m_first.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v50 = input.m_first.m_knobs.m_vKnob;
                state.m_first.m_core.m_controls.m_vKnob = v50;
                state.m_first.m_core.m_controls.m_v = v49;
            }
            else
            {
            }

            v51 = v44;
        }

        const Vector v55 = state.m_first.m_core.m_controls.m_v;
        const Vector v56 = state.m_first.m_core.m_clock.m_phase;
        const Vector v57 = (v56 + v22);
        const Vector v58 = v57.Floor();
        const Vector v59 = (v57 - v58);
        const Vector v60 = Vector::IfLess(v57, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v61 = Vector::IfLess(v57, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v57, v59);
        state.m_first.m_core.m_clock.m_phase = v61;
        const bool v62 = (v60 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v63 = (v62 == true);
        WideVector v71;
        if (v63)
        {
            const WideVector v64 = v60.template Convert<double>();
            const WideVector v65 = v59.template Convert<double>();
            const WideVector v66 = (-v65);
            const WideVector v67 = v22.template Convert<double>();
            const WideVector v68 = WideVector::IfLess(WideVector::Splat(0.0), v64, v66, WideVector::Splat(0.0));
            const WideVector v69 = WideVector::IfLess(WideVector::Splat(0.0), v64, v67, WideVector::Splat(1.0));
            const WideVector v70 = (v68 / v69);
            v71 = v70;
        }
        else
        {
            v71 = WideVector::Splat(0.0);
        }

        state.m_first.m_core.m_top.m_crossed = v60;
        state.m_first.m_core.m_top.m_offset = v71;
        state.m_first.m_core.m_dutyScale = v27;
        const Vector v72 = state.m_first.m_core.m_clock.m_phase;
        const Vector v73 = (v51 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v74 = (v73 * v27);
        const Vector v75 = (v74 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v76 = (input.m_first.m_crossModIndex * v19);
        const Vector v77 = (v72 + v76);
        const Vector v78 = v77.Floor();
        const Vector v79 = (v77 - v78);
        const Vector v80 = (v55 / v75);
        const Vector v81 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v55);
        const Vector v82 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v83 = (v81 / v82);
        const Vector v84 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v85 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v86 = Vector::IfLess(v84, v75, v85, v75);
        const Vector v87 = (v86 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v88 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v89 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v90 = Vector::IfLess(v88, v75, v89, v75);
        const Vector v91 = (v90 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v92 = (v75 - v91);
        const Vector v93 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v94 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v95 = Vector::IfLess(v93, v75, v94, v75);
        const Vector v96 = (v95 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v97 = (v75 + v96);
        const Vector v98 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v99 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v100 = Vector::IfLess(v98, v75, v99, v75);
        const Vector v101 = (v100 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v102 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v101);
        const Vector v103 = (v80 * v79);
        const Vector v104 = (v79 - v75);
        const Vector v105 = (v83 * v104);
        const Vector v106 = (v55 + v105);
        const Vector v107 = (v79 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v108 = Vector::IfLess(v97, v79, v107, v79);
        const Vector v109 = (v108 - v75);
        const Vector v110 = Vector::IfLess(v87, v108, v109, v108);
        const Vector v111 = Vector::IfLess(v87, v108, v80, v83);
        const Vector v112 = (v83 - v80);
        const Vector v113 = (-v112);
        const Vector v114 = Vector::IfLess(v87, v108, v112, v113);
        const Vector v115 = Vector::IfLess(v87, v108, v55, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v116 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v117 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v118 = Vector::IfLess(v116, v75, v117, v75);
        const Vector v119 = (v118 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v120 = (v110 + v119);
        const Vector v121 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v122 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v123 = Vector::IfLess(v121, v75, v122, v75);
        const Vector v124 = (v123 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v125 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v126 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v127 = Vector::IfLess(v125, v75, v126, v75);
        const Vector v128 = (v127 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v129 = (v124 + v128);
        const Vector v130 = (v120 / v129);
        const Vector v131 = (v130 * v130);
        const Vector v132 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v133 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v134 = Vector::IfLess(v132, v75, v133, v75);
        const Vector v135 = (v134 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v136 = (v130 * v135);
        const Vector v137 = (v131 * v136);
        const Vector v138 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v130);
        const Vector v139 = (v137 * v138);
        const Vector v140 = Vector::FusedMultiplyAdd(v111, v110, v115);
        const Vector v141 = Vector::FusedMultiplyAdd(v114, v139, v140);
        const Vector v142 = (v141 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v143 = Vector::IfLess(v97, v79, v142, v141);
        const Vector v144 = Vector::IfLess(v79, v102, v106, v143);
        const Vector v145 = Vector::IfLess(v97, v79, v144, v143);
        const Vector v146 = Vector::IfLess(v79, v92, v103, v145);
        const Vector v147 = Vector::IfLess(v87, v79, v146, v143);
        const Vector v148 = v147.Floor();
        const Vector v149 = (v147 - v148);
        const Vector v150 = Vector::IfLess(v149, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v149, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v151 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v22, v22, input.m_maxFreq);
        const Vector v152 = (input.m_maxFreq / v151);
        const Vector v153 = v152.Log2();
        const Vector v154 = (input.m_first.m_harmonics * v153);
        const Vector v155 = v154.Exp2();
        const Vector v156 = (v155 * v22);
        const Vector v157 = (v150 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v158 = v157.Floor();
        const Vector v159 = (v157 - v158);
        const MultiChannelNumber<std::uint32_t, Size> v160 = v158.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v161{};
        for (std::size_t v162 = 0; v162 < Size; ++v162)
        {
            const size_t v163 = (static_cast<size_t>(v160[v162]) % static_cast<size_t>(1024));
            v161[v162] = static_cast<std::uint32_t>(v163);
        }

        const Vector v164 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v22, v22, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v165 = (v156 / v164);
        const Vector v166 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v165, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v165);
        const Vector v167 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v22, v166, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)));
        const Vector v168 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v167, v167, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v169 = Vector::IfLess(v156, v22, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x804000p-14f : 0x10080000000000p-43)), v168);
        const MultiChannelNumber<std::uint32_t, Size> v170 = v169.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v171{};
        MultiChannelNumber<std::uint32_t, Size> v172{};
        MultiChannelNumber<std::uint32_t, Size> v173{};
        MultiChannelNumber<std::uint32_t, Size> v174{};
        MultiChannelNumber<std::uint32_t, Size> v175{};
        for (std::size_t v176 = 0; v176 < Size; ++v176)
        {
            const bool v177 = (v170[v176] < 513);
            size_t v199;
            size_t v200;
            size_t v201;
            size_t v202;
            size_t v203;
            if (v177)
            {
                const bool v178 = (input.m_bands.m_lookup[v170[v176]] < 24);
                size_t v182;
                if (v178)
                {
                    const size_t v179 = (static_cast<size_t>(input.m_bands.m_lookup[v170[v176]]) + static_cast<size_t>(1));
                    const bool v180 = (input.m_bands.m_components[v179] <= v170[v176]);
                    size_t v181;
                    if (v180)
                    {
                        v181 = v179;
                    }
                    else
                    {
                        v181 = input.m_bands.m_lookup[v170[v176]];
                    }

                    v182 = v181;
                }
                else
                {
                    v182 = input.m_bands.m_lookup[v170[v176]];
                }

                const bool v183 = (v182 < 24);
                size_t v195;
                size_t v196;
                size_t v197;
                size_t v198;
                if (v183)
                {
                    const size_t v184 = (static_cast<size_t>(v182) + static_cast<size_t>(1));
                    const bool v185 = (input.m_bands.m_components[v182] <= v170[v176]);
                    size_t v191;
                    size_t v192;
                    size_t v193;
                    size_t v194;
                    if (v185)
                    {
                        const bool v186 = (v170[v176] < input.m_bands.m_components[v184]);
                        size_t v187;
                        size_t v188;
                        size_t v189;
                        size_t v190;
                        if (v186)
                        {
                            v187 = v184;
                            v188 = input.m_bands.m_components[v182];
                            v189 = input.m_bands.m_components[v184];
                            v190 = 1;
                        }
                        else
                        {
                            v187 = 25;
                            v188 = 0;
                            v189 = 1;
                            v190 = 0;
                        }

                        v191 = v187;
                        v192 = v188;
                        v193 = v189;
                        v194 = v190;
                    }
                    else
                    {
                        v191 = 25;
                        v192 = 0;
                        v193 = 1;
                        v194 = 0;
                    }

                    v195 = v191;
                    v196 = v192;
                    v197 = v193;
                    v198 = v194;
                }
                else
                {
                    v195 = 25;
                    v196 = 0;
                    v197 = 1;
                    v198 = 0;
                }

                v199 = v182;
                v200 = v195;
                v201 = v196;
                v202 = v197;
                v203 = v198;
            }
            else
            {
                v199 = 25;
                v200 = 25;
                v201 = 0;
                v202 = 1;
                v203 = 0;
            }

            v171[v176] = static_cast<std::uint32_t>(v199);
            v172[v176] = static_cast<std::uint32_t>(v200);
            v173[v176] = static_cast<std::uint32_t>(v201);
            v174[v176] = static_cast<std::uint32_t>(v202);
            v175[v176] = static_cast<std::uint32_t>(v203);
        }

        const Vector v204 = v173.template Convert<Number>();
        const Vector v205 = v174.template Convert<Number>();
        const Vector v206 = (v168 - v204);
        const Vector v207 = (v205 - v204);
        const Vector v208 = (v206 / v207);
        const Vector v209 = v175.template Convert<Number>();
        const Vector v210 = (v208 * v209);
        Vector v211{};
        Vector v212{};
        Vector v213{};
        Vector v214{};
        for (std::size_t v215 = 0; v215 < Size; ++v215)
        {
            const size_t v216 = (static_cast<size_t>(v161[v215]) + static_cast<size_t>(1));
            const size_t v217 = (static_cast<size_t>(v216) % static_cast<size_t>(1024));
            const Number v246 = state.m_first.m_core.m_banks.m_left[v215].m_levels[v171[v215]].m_table[v161[v215]][v215];
            const Number v248 = state.m_first.m_core.m_banks.m_left[v215].m_levels[v171[v215]].m_table[v217][v215];
            const Number v251 = state.m_first.m_core.m_banks.m_left[v215].m_levels[v172[v215]].m_table[v161[v215]][v215];
            const Number v253 = state.m_first.m_core.m_banks.m_left[v215].m_levels[v172[v215]].m_table[v217][v215];
            v211[v215] = v246;
            v212[v215] = v248;
            v213[v215] = v251;
            v214[v215] = v253;
        }

        const Vector v254 = (v212 - v211);
        const Vector v255 = Vector::FusedMultiplyAdd(v159, v254, v211);
        const Vector v256 = (v214 - v213);
        const Vector v257 = Vector::FusedMultiplyAdd(v159, v256, v213);
        const Vector v258 = (v257 - v255);
        const Vector v259 = Vector::FusedMultiplyAdd(v210, v258, v255);
        Vector v260{};
        Vector v261{};
        Vector v262{};
        Vector v263{};
        for (std::size_t v264 = 0; v264 < Size; ++v264)
        {
            const size_t v265 = (static_cast<size_t>(v161[v264]) + static_cast<size_t>(1));
            const size_t v266 = (static_cast<size_t>(v265) % static_cast<size_t>(1024));
            const Number v295 = state.m_first.m_core.m_banks.m_right[v264].m_levels[v171[v264]].m_table[v161[v264]][v264];
            const Number v297 = state.m_first.m_core.m_banks.m_right[v264].m_levels[v171[v264]].m_table[v266][v264];
            const Number v300 = state.m_first.m_core.m_banks.m_right[v264].m_levels[v172[v264]].m_table[v161[v264]][v264];
            const Number v302 = state.m_first.m_core.m_banks.m_right[v264].m_levels[v172[v264]].m_table[v266][v264];
            v260[v264] = v295;
            v261[v264] = v297;
            v262[v264] = v300;
            v263[v264] = v302;
        }

        const Vector v303 = (v261 - v260);
        const Vector v304 = Vector::FusedMultiplyAdd(v159, v303, v260);
        const Vector v305 = (v263 - v262);
        const Vector v306 = Vector::FusedMultiplyAdd(v159, v305, v262);
        const Vector v307 = (v306 - v304);
        const Vector v308 = Vector::FusedMultiplyAdd(v210, v307, v304);
        const Vector v309 = (v308 - v259);
        const Vector v310 = Vector::FusedMultiplyAdd(input.m_first.m_blend, v309, v259);
        const Vector v311 = (-v310);
        const Vector v312 = (input.m_first.m_crossModIndex * v19);
        state.m_first.m_sample = v311;
        state.m_first.m_frequency = v22;
        state.m_first.m_phaseMod = v312;
        const Vector v313 = (v24 * input.m_scalePerFrequency);
        const Vector v314 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v313);
        const Vector v315 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v314, v314, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v316 = state.m_second.m_core.m_controls.m_dKnob;
        const Vector v318 = state.m_second.m_core.m_controls.m_vKnob;
        const bool v320 = (input.m_second.m_knobs.m_dKnob != v316);
        const bool v321 = (v320 == true);
        Vector v339;
        if (v321)
        {
            const Vector v322 = (input.m_second.m_knobs.m_dKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v323 = Math4096::Cos2pi(v322);
            const Vector v324 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v323);
            const Vector v325 = (v324 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v326 = input.m_second.m_knobs.m_dKnob;
            state.m_second.m_core.m_controls.m_dKnob = v326;
            state.m_second.m_core.m_controls.m_d = v325;
            const bool v327 = (input.m_second.m_knobs.m_vKnob != v318);
            const bool v328 = (v327 == true);
            if (v328)
            {
                const Vector v329 = (input.m_second.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v330 = input.m_second.m_knobs.m_vKnob;
                state.m_second.m_core.m_controls.m_vKnob = v330;
                state.m_second.m_core.m_controls.m_v = v329;
            }
            else
            {
            }

            v339 = v325;
        }
        else
        {
            const Vector v332 = state.m_second.m_core.m_controls.m_d;
            const bool v335 = (input.m_second.m_knobs.m_vKnob != v318);
            const bool v336 = (v335 == true);
            if (v336)
            {
                const Vector v337 = (input.m_second.m_knobs.m_vKnob * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v338 = input.m_second.m_knobs.m_vKnob;
                state.m_second.m_core.m_controls.m_vKnob = v338;
                state.m_second.m_core.m_controls.m_v = v337;
            }
            else
            {
            }

            v339 = v332;
        }

        const Vector v343 = state.m_second.m_core.m_controls.m_v;
        const Vector v344 = state.m_second.m_core.m_clock.m_phase;
        const Vector v345 = (v344 + v24);
        const Vector v346 = v345.Floor();
        const Vector v347 = (v345 - v346);
        const Vector v348 = Vector::IfLess(v345, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v349 = Vector::IfLess(v345, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v345, v347);
        state.m_second.m_core.m_clock.m_phase = v349;
        const bool v350 = (v348 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v351 = (v350 == true);
        WideVector v359;
        if (v351)
        {
            const WideVector v352 = v348.template Convert<double>();
            const WideVector v353 = v347.template Convert<double>();
            const WideVector v354 = (-v353);
            const WideVector v355 = v24.template Convert<double>();
            const WideVector v356 = WideVector::IfLess(WideVector::Splat(0.0), v352, v354, WideVector::Splat(0.0));
            const WideVector v357 = WideVector::IfLess(WideVector::Splat(0.0), v352, v355, WideVector::Splat(1.0));
            const WideVector v358 = (v356 / v357);
            v359 = v358;
        }
        else
        {
            v359 = WideVector::Splat(0.0);
        }

        state.m_second.m_core.m_top.m_crossed = v348;
        state.m_second.m_core.m_top.m_offset = v359;
        state.m_second.m_core.m_dutyScale = v315;
        const Vector v360 = state.m_second.m_core.m_clock.m_phase;
        const Vector v361 = (v339 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v362 = (v361 * v315);
        const Vector v363 = (v362 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v364 = (v8 * input.m_second.m_crossModIndex);
        const Vector v365 = (v360 + v364);
        const Vector v366 = v365.Floor();
        const Vector v367 = (v365 - v366);
        const Vector v368 = (v343 / v363);
        const Vector v369 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v343);
        const Vector v370 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v371 = (v369 / v370);
        const Vector v372 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v373 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v374 = Vector::IfLess(v372, v363, v373, v363);
        const Vector v375 = (v374 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v376 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v377 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v378 = Vector::IfLess(v376, v363, v377, v363);
        const Vector v379 = (v378 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v380 = (v363 - v379);
        const Vector v381 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v382 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v383 = Vector::IfLess(v381, v363, v382, v363);
        const Vector v384 = (v383 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v385 = (v363 + v384);
        const Vector v386 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v387 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v388 = Vector::IfLess(v386, v363, v387, v363);
        const Vector v389 = (v388 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v390 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v389);
        const Vector v391 = (v368 * v367);
        const Vector v392 = (v367 - v363);
        const Vector v393 = (v371 * v392);
        const Vector v394 = (v343 + v393);
        const Vector v395 = (v367 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v396 = Vector::IfLess(v385, v367, v395, v367);
        const Vector v397 = (v396 - v363);
        const Vector v398 = Vector::IfLess(v375, v396, v397, v396);
        const Vector v399 = Vector::IfLess(v375, v396, v368, v371);
        const Vector v400 = (v371 - v368);
        const Vector v401 = (-v400);
        const Vector v402 = Vector::IfLess(v375, v396, v400, v401);
        const Vector v403 = Vector::IfLess(v375, v396, v343, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v404 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v405 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v406 = Vector::IfLess(v404, v363, v405, v363);
        const Vector v407 = (v406 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v408 = (v398 + v407);
        const Vector v409 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v410 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v411 = Vector::IfLess(v409, v363, v410, v363);
        const Vector v412 = (v411 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v413 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v414 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v415 = Vector::IfLess(v413, v363, v414, v363);
        const Vector v416 = (v415 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v417 = (v412 + v416);
        const Vector v418 = (v408 / v417);
        const Vector v419 = (v418 * v418);
        const Vector v420 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v421 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v363);
        const Vector v422 = Vector::IfLess(v420, v363, v421, v363);
        const Vector v423 = (v422 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v424 = (v418 * v423);
        const Vector v425 = (v419 * v424);
        const Vector v426 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v418);
        const Vector v427 = (v425 * v426);
        const Vector v428 = Vector::FusedMultiplyAdd(v399, v398, v403);
        const Vector v429 = Vector::FusedMultiplyAdd(v402, v427, v428);
        const Vector v430 = (v429 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v431 = Vector::IfLess(v385, v367, v430, v429);
        const Vector v432 = Vector::IfLess(v367, v390, v394, v431);
        const Vector v433 = Vector::IfLess(v385, v367, v432, v431);
        const Vector v434 = Vector::IfLess(v367, v380, v391, v433);
        const Vector v435 = Vector::IfLess(v375, v367, v434, v431);
        const Vector v436 = v435.Floor();
        const Vector v437 = (v435 - v436);
        const Vector v438 = Vector::IfLess(v437, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v437, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v439 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v24, v24, input.m_maxFreq);
        const Vector v440 = (input.m_maxFreq / v439);
        const Vector v441 = v440.Log2();
        const Vector v442 = (input.m_second.m_harmonics * v441);
        const Vector v443 = v442.Exp2();
        const Vector v444 = (v443 * v24);
        const Vector v445 = (v438 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-13f : 0x10000000000000p-42)));
        const Vector v446 = v445.Floor();
        const Vector v447 = (v445 - v446);
        const MultiChannelNumber<std::uint32_t, Size> v448 = v446.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v449{};
        for (std::size_t v450 = 0; v450 < Size; ++v450)
        {
            const size_t v451 = (static_cast<size_t>(v448[v450]) % static_cast<size_t>(1024));
            v449[v450] = static_cast<std::uint32_t>(v451);
        }

        const Vector v452 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v24, v24, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v453 = (v444 / v452);
        const Vector v454 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v453, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)), v453);
        const Vector v455 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v24, v454, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-14f : 0x10000000000000p-43)));
        const Vector v456 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v455, v455, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v457 = Vector::IfLess(v444, v24, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x804000p-14f : 0x10080000000000p-43)), v456);
        const MultiChannelNumber<std::uint32_t, Size> v458 = v457.template Convert<std::uint32_t>();
        MultiChannelNumber<std::uint32_t, Size> v459{};
        MultiChannelNumber<std::uint32_t, Size> v460{};
        MultiChannelNumber<std::uint32_t, Size> v461{};
        MultiChannelNumber<std::uint32_t, Size> v462{};
        MultiChannelNumber<std::uint32_t, Size> v463{};
        for (std::size_t v464 = 0; v464 < Size; ++v464)
        {
            const bool v465 = (v458[v464] < 513);
            size_t v487;
            size_t v488;
            size_t v489;
            size_t v490;
            size_t v491;
            if (v465)
            {
                const bool v466 = (input.m_bands.m_lookup[v458[v464]] < 24);
                size_t v470;
                if (v466)
                {
                    const size_t v467 = (static_cast<size_t>(input.m_bands.m_lookup[v458[v464]]) + static_cast<size_t>(1));
                    const bool v468 = (input.m_bands.m_components[v467] <= v458[v464]);
                    size_t v469;
                    if (v468)
                    {
                        v469 = v467;
                    }
                    else
                    {
                        v469 = input.m_bands.m_lookup[v458[v464]];
                    }

                    v470 = v469;
                }
                else
                {
                    v470 = input.m_bands.m_lookup[v458[v464]];
                }

                const bool v471 = (v470 < 24);
                size_t v483;
                size_t v484;
                size_t v485;
                size_t v486;
                if (v471)
                {
                    const size_t v472 = (static_cast<size_t>(v470) + static_cast<size_t>(1));
                    const bool v473 = (input.m_bands.m_components[v470] <= v458[v464]);
                    size_t v479;
                    size_t v480;
                    size_t v481;
                    size_t v482;
                    if (v473)
                    {
                        const bool v474 = (v458[v464] < input.m_bands.m_components[v472]);
                        size_t v475;
                        size_t v476;
                        size_t v477;
                        size_t v478;
                        if (v474)
                        {
                            v475 = v472;
                            v476 = input.m_bands.m_components[v470];
                            v477 = input.m_bands.m_components[v472];
                            v478 = 1;
                        }
                        else
                        {
                            v475 = 25;
                            v476 = 0;
                            v477 = 1;
                            v478 = 0;
                        }

                        v479 = v475;
                        v480 = v476;
                        v481 = v477;
                        v482 = v478;
                    }
                    else
                    {
                        v479 = 25;
                        v480 = 0;
                        v481 = 1;
                        v482 = 0;
                    }

                    v483 = v479;
                    v484 = v480;
                    v485 = v481;
                    v486 = v482;
                }
                else
                {
                    v483 = 25;
                    v484 = 0;
                    v485 = 1;
                    v486 = 0;
                }

                v487 = v470;
                v488 = v483;
                v489 = v484;
                v490 = v485;
                v491 = v486;
            }
            else
            {
                v487 = 25;
                v488 = 25;
                v489 = 0;
                v490 = 1;
                v491 = 0;
            }

            v459[v464] = static_cast<std::uint32_t>(v487);
            v460[v464] = static_cast<std::uint32_t>(v488);
            v461[v464] = static_cast<std::uint32_t>(v489);
            v462[v464] = static_cast<std::uint32_t>(v490);
            v463[v464] = static_cast<std::uint32_t>(v491);
        }

        const Vector v492 = v461.template Convert<Number>();
        const Vector v493 = v462.template Convert<Number>();
        const Vector v494 = (v456 - v492);
        const Vector v495 = (v493 - v492);
        const Vector v496 = (v494 / v495);
        const Vector v497 = v463.template Convert<Number>();
        const Vector v498 = (v496 * v497);
        Vector v499{};
        Vector v500{};
        Vector v501{};
        Vector v502{};
        for (std::size_t v503 = 0; v503 < Size; ++v503)
        {
            const size_t v504 = (static_cast<size_t>(v449[v503]) + static_cast<size_t>(1));
            const size_t v505 = (static_cast<size_t>(v504) % static_cast<size_t>(1024));
            const Number v534 = state.m_second.m_core.m_banks.m_left[v503].m_levels[v459[v503]].m_table[v449[v503]][v503];
            const Number v536 = state.m_second.m_core.m_banks.m_left[v503].m_levels[v459[v503]].m_table[v505][v503];
            const Number v539 = state.m_second.m_core.m_banks.m_left[v503].m_levels[v460[v503]].m_table[v449[v503]][v503];
            const Number v541 = state.m_second.m_core.m_banks.m_left[v503].m_levels[v460[v503]].m_table[v505][v503];
            v499[v503] = v534;
            v500[v503] = v536;
            v501[v503] = v539;
            v502[v503] = v541;
        }

        const Vector v542 = (v500 - v499);
        const Vector v543 = Vector::FusedMultiplyAdd(v447, v542, v499);
        const Vector v544 = (v502 - v501);
        const Vector v545 = Vector::FusedMultiplyAdd(v447, v544, v501);
        const Vector v546 = (v545 - v543);
        const Vector v547 = Vector::FusedMultiplyAdd(v498, v546, v543);
        Vector v548{};
        Vector v549{};
        Vector v550{};
        Vector v551{};
        for (std::size_t v552 = 0; v552 < Size; ++v552)
        {
            const size_t v553 = (static_cast<size_t>(v449[v552]) + static_cast<size_t>(1));
            const size_t v554 = (static_cast<size_t>(v553) % static_cast<size_t>(1024));
            const Number v583 = state.m_second.m_core.m_banks.m_right[v552].m_levels[v459[v552]].m_table[v449[v552]][v552];
            const Number v585 = state.m_second.m_core.m_banks.m_right[v552].m_levels[v459[v552]].m_table[v554][v552];
            const Number v588 = state.m_second.m_core.m_banks.m_right[v552].m_levels[v460[v552]].m_table[v449[v552]][v552];
            const Number v590 = state.m_second.m_core.m_banks.m_right[v552].m_levels[v460[v552]].m_table[v554][v552];
            v548[v552] = v583;
            v549[v552] = v585;
            v550[v552] = v588;
            v551[v552] = v590;
        }

        const Vector v591 = (v549 - v548);
        const Vector v592 = Vector::FusedMultiplyAdd(v447, v591, v548);
        const Vector v593 = (v551 - v550);
        const Vector v594 = Vector::FusedMultiplyAdd(v447, v593, v550);
        const Vector v595 = (v594 - v592);
        const Vector v596 = Vector::FusedMultiplyAdd(v498, v595, v592);
        const Vector v597 = (v596 - v547);
        const Vector v598 = Vector::FusedMultiplyAdd(input.m_second.m_blend, v597, v547);
        const Vector v599 = (-v598);
        const Vector v600 = (v8 * input.m_second.m_crossModIndex);
        state.m_second.m_sample = v599;
        state.m_second.m_frequency = v24;
        state.m_second.m_phaseMod = v600;
        const Vector v601 = (input.m_fade * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v602 = Math4096::Cos2pi(v601);
        const Vector v603 = (v311 * v602);
        const Vector v604 = (v601 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-24f : 0x18000000000000p-53)));
        const Vector v605 = Math4096::Cos2pi(v604);
        const Vector v606 = (v599 * v605);
        const Vector v607 = (v603 + v606);
        const Vector v608 = state.m_reducer.m_amount;
        const bool v610 = (input.m_bitCrushAmount != v608);
        const bool v611 = (v610 == true);
        if (v611)
        {
            const Vector v612 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_bitCrushAmount);
            const Vector v613 = (v612 * v612);
            const Vector v614 = (v613 * v612);
            const Vector v615 = v612.Sqrt();
            const Vector v616 = (v614 * v615);
            const Vector v617 = (v616 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x880000p-19f : 0x11000000000000p-48)));
            const Vector v618 = (v617 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v619 = (-v618);
            const Vector v620 = v619.Exp2();
            const Vector v621 = input.m_bitCrushAmount;
            state.m_reducer.m_amount = v621;
            state.m_reducer.m_steps = v620;
        }
        else
        {
        }

        const Vector v622 = state.m_reducer.m_amount;
        const Vector v623 = state.m_reducer.m_steps;
        const Vector v624 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v622, v623, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v625 = (v607 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v626 = (v625 / v624);
        const Vector v627 = v626.Abs();
        const Vector v628 = v627.Floor();
        const Vector v629 = (v627 - v628);
        const Vector v630 = (v628 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v631 = Vector::IfLess(v629, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v628, v630);
        const Vector v632 = (v607 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v633 = (v632 / v624);
        const Vector v634 = (-v631);
        const Vector v635 = Vector::IfLess(v633, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v634, v631);
        const Vector v636 = (v635 * v624);
        const Vector v637 = (v636 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v638 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v622, v637, v607);
        const Vector v639 = (v311 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v640 = (v639 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v641 = (v599 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v642 = (v641 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        Output output;
        output.m_sample = v638;
        output.m_firstModulation = v640;
        output.m_secondModulation = v642;
        return output;
    }

};
