#pragma once

// Generated from DSP.PolyXFader.process. Do not edit.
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
struct PolyXFaderCore
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        size_t m_size;
        Vector m_slope;
        Vector m_center;
        Vector m_totalWeight;
        std::array<Vector, 6> m_weights;
        std::array<Vector, 6> m_values;
        Number m_holdAlpha;
        Vector m_heldValue;
        Vector m_heldOutput;
        Vector m_rawOutput;
        Vector m_output;
    };

    struct Input
    {
        size_t m_size;
        double m_masterPhase;
        std::array<double, 6> m_cycleRatio;
        Vector m_phaseShift;
        Vector m_mult;
        Number m_minWaveMultLimit;
        std::array<Number, 6> m_waveMultLimits;
        Vector m_attackFrac;
        Vector m_shape;
        Vector m_slope;
        Vector m_center;
        std::array<Vector, 6> m_externalWeights;
        Vector m_trig;
        Vector m_shFade;
        Vector m_amplitude;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const size_t v0 = state.m_size;
        const Vector v1 = state.m_slope;
        const Vector v2 = state.m_center;
        const bool v11 = (input.m_size == v0);
        const bool v12 = !v11;
        bool v14;
        if (v12)
        {
            v14 = true;
        }
        else
        {
            const bool v13 = (input.m_slope != v1);
            v14 = v13;
        }

        bool v16;
        if (v14)
        {
            v16 = true;
        }
        else
        {
            const bool v15 = (input.m_center != v2);
            v16 = v15;
        }

        const bool v17 = (v16 == true);
        if (v17)
        {
            const Vector v18 = Vector::Splat(static_cast<Number>(input.m_size));
            const Vector v19 = (input.m_center * v18);
            const Vector v20 = (input.m_slope * v18);
            const Vector v21 = Vector::IfLess(v20, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v20);
            const Vector v22 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v21);
            const Vector v23 = Vector::IfLess(v20, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v22);
            const size_t v24 = input.m_size;
            [[maybe_unused]] Vector loop_v25;
            loop_v25 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            for (std::size_t v26 = 0; v26 < v24; ++v26)
            {
                const Vector v27 = Vector::Splat(static_cast<Number>(v26));
                const Vector v28 = (v27 - v19);
                const Vector v29 = v28.Abs();
                const Vector v30 = (v29 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v31 = (v29 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v32 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v30, v31, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v33 = (v32 * v23);
                const Vector v34 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v33);
                const Vector v35 = (v29 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v36 = (v29 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v37 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v35, v36, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v38 = (v37 * v23);
                const Vector v39 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v38);
                const Vector v40 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v34, v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const bool v41 = (v26 == 0);
                const bool v42 = (v41 == true);
                Vector v44;
                if (v42)
                {
                    const Vector v43 = Vector::IfLess(v19, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v40);
                    v44 = v43;
                }
                else
                {
                    v44 = v40;
                }

                const size_t v45 = (static_cast<size_t>(input.m_size) - static_cast<size_t>(1));
                const bool v46 = (v26 == v45);
                const bool v47 = (v46 == true);
                Vector v51;
                if (v47)
                {
                    const Vector v48 = Vector::Splat(static_cast<Number>(input.m_size));
                    const Vector v49 = (v48 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                    const Vector v50 = Vector::IfLess(v19, v49, v44, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                    v51 = v50;
                }
                else
                {
                    v51 = v44;
                }

                state.m_weights[v26] = v51;
                const Vector v52 = (loop_v25 + v51);
                loop_v25 = v52;
            }

            const size_t v53 = input.m_size;
            const Vector v54 = input.m_slope;
            const Vector v55 = input.m_center;
            const Vector v56 = loop_v25;
            state.m_size = v53;
            state.m_slope = v54;
            state.m_center = v55;
            state.m_totalWeight = v56;
        }
        else
        {
        }

        const bool v57 = (input.m_size == 0);
        const bool v58 = !v57;
        const bool v59 = (v58 == true);
        if (v59)
        {
            const Vector v60 = Vector::Splat(input.m_minWaveMultLimit);
            const Vector v61 = Vector::Splat(input.m_minWaveMultLimit);
            const Vector v62 = Vector::IfLess(input.m_mult, v60, input.m_mult, v61);
            const bool v63 = (v62 != input.m_mult);
            const bool v64 = (v63 == true);
            if (v64)
            {
                const Vector v65 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac);
                const Vector v66 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac);
                const Vector v67 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)), v65, v66, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)));
                const WideVector v68 = input.m_phaseShift.template Convert<double>();
                const Vector v69 = input.m_mult.Floor();
                const Vector v70 = (input.m_mult - v69);
                const Vector v71 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v70, v70, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v72 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v71);
                const Vector v73 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v74 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v75 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v73, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v74);
                const Vector v76 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v77 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v78 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v76, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v77);
                const Vector v79 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v75, v78, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v80 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v81 = (v80 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v82 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v83 = (v82 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v84 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v81, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v83);
                const Vector v85 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v86 = (v85 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v87 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v88 = (v87 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v89 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v86, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v88);
                const Vector v90 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v84, v89, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v91 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v79);
                const Vector v92 = (v79 - v90);
                const Vector v93 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v67);
                const Vector v94 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v67);
                const Vector v95 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v94);
                const bool v96 = (v90 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const size_t v97 = input.m_size;
                [[maybe_unused]] Vector loop_v98;
                loop_v98 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                for (std::size_t v99 = 0; v99 < v97; ++v99)
                {
                    const Vector v111 = state.m_weights[v99];
                    const bool v112 = (v111 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                    const bool v113 = !v112;
                    const bool v114 = (v113 == true);
                    Vector v166;
                    if (v114)
                    {
                        v166 = loop_v98;
                    }
                    else
                    {
                        const Vector v115 = Vector::Splat(input.m_waveMultLimits[v99]);
                        const Vector v116 = Vector::Splat(input.m_waveMultLimits[v99]);
                        const Vector v117 = Vector::IfLess(input.m_mult, v115, input.m_mult, v116);
                        const bool v118 = (v117 != input.m_mult);
                        const bool v119 = (v118 == true);
                        Vector v124;
                        Vector v125;
                        Vector v126;
                        Vector v127;
                        if (v119)
                        {
                            const Vector v120 = v117.Floor();
                            const Vector v121 = (v117 - v120);
                            const Vector v122 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v121, v121, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                            const Vector v123 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v122);
                            v124 = v117;
                            v125 = v120;
                            v126 = v121;
                            v127 = v123;
                        }
                        else
                        {
                            v124 = input.m_mult;
                            v125 = v69;
                            v126 = v70;
                            v127 = v72;
                        }

                        const double v128 = (input.m_masterPhase * input.m_cycleRatio[v99]);
                        const WideVector v129 = WideVector::Splat(v128);
                        const WideVector v130 = (v129 + v68);
                        const WideVector v131 = (v130 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v132 = (v129 + v68);
                        const WideVector v133 = (v132 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v134 = v133.Floor();
                        const WideVector v135 = (v131 - v134);
                        const Vector v136 = v135.template Convert<Number>();
                        const Vector v137 = (v136 * v124);
                        const Vector v138 = (v137 - v125);
                        const Vector v139 = (v138 * v127);
                        const Vector v140 = v137.Floor();
                        const Vector v141 = (v137 - v140);
                        const Vector v142 = Vector::IfLess(v125, v137, v139, v141);
                        const Vector v143 = Vector::IfLess(v125, v137, v126, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                        const Vector v144 = (v142 * v93);
                        const Vector v145 = (v142 - v67);
                        const Vector v146 = (v145 * v95);
                        const Vector v147 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v146);
                        const Vector v148 = Vector::IfLess(v67, v142, v147, v144);
                        const Vector v149 = Math4096::CosPiUnit(v148);
                        const Vector v150 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v149);
                        const Vector v151 = (v150 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                        const bool v152 = (v96 == true);
                        Vector v156;
                        if (v152)
                        {
                            const Vector v153 = Math4096::SatNegCosPiUnit(v148);
                            const Vector v154 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v153);
                            const Vector v155 = (v154 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            v156 = v155;
                        }
                        else
                        {
                            v156 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        }

                        const Vector v157 = (v148 * v91);
                        const Vector v158 = (v151 * v92);
                        const Vector v159 = (v157 + v158);
                        const Vector v160 = (v156 * v90);
                        const Vector v161 = (v159 + v160);
                        const Vector v162 = (v143 * v161);
                        state.m_values[v99] = v162;
                        const Vector v163 = (v162 * v111);
                        const Vector v164 = (v163 * input.m_externalWeights[v99]);
                        const Vector v165 = (loop_v98 + v164);
                        v166 = v165;
                    }

                    loop_v98 = v166;
                }

                const Vector v170 = state.m_totalWeight;
                const Vector v178 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v170, v170, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v179 = (loop_v98 / v178);
                const Number v186 = state.m_holdAlpha;
                const Vector v187 = state.m_heldValue;
                const Vector v188 = state.m_heldOutput;
                const Vector v191 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_trig, v179, v187);
                const Vector v192 = Vector::Splat(v186);
                const Vector v193 = Vector::Splat(v186);
                const Vector v194 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v193);
                const Vector v195 = (v194 * v188);
                const Vector v196 = Vector::FusedMultiplyAdd(v192, v191, v195);
                const Vector v197 = (v196 * input.m_shFade);
                const Vector v198 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_shFade);
                const Vector v199 = (v179 * v198);
                const Vector v200 = (v197 + v199);
                const Vector v201 = (v200 * input.m_amplitude);
                const Vector v202 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_amplitude);
                const Vector v203 = (v202 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v204 = (v201 + v203);
                state.m_heldValue = v191;
                state.m_heldOutput = v196;
                state.m_rawOutput = v200;
                state.m_output = v204;
            }
            else
            {
                const Vector v205 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac);
                const Vector v206 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac);
                const Vector v207 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)), v205, v206, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)));
                const WideVector v208 = input.m_phaseShift.template Convert<double>();
                const Vector v209 = input.m_mult.Floor();
                const Vector v210 = (input.m_mult - v209);
                const Vector v211 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v210, v210, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v212 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v211);
                const Vector v213 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v214 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v215 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v213, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v214);
                const Vector v216 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v217 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v218 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v216, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v217);
                const Vector v219 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v215, v218, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v220 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v221 = (v220 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v222 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v223 = (v222 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v224 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v221, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v223);
                const Vector v225 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v226 = (v225 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v227 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v228 = (v227 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v229 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v226, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v228);
                const Vector v230 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v224, v229, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v231 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v219);
                const Vector v232 = (v219 - v230);
                const Vector v233 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v207);
                const Vector v234 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v207);
                const Vector v235 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v234);
                const bool v236 = (v230 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const size_t v237 = input.m_size;
                [[maybe_unused]] Vector loop_v238;
                loop_v238 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                for (std::size_t v239 = 0; v239 < v237; ++v239)
                {
                    const Vector v251 = state.m_weights[v239];
                    const bool v252 = (v251 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                    const bool v253 = !v252;
                    const bool v254 = (v253 == true);
                    Vector v293;
                    if (v254)
                    {
                        v293 = loop_v238;
                    }
                    else
                    {
                        const double v255 = (input.m_masterPhase * input.m_cycleRatio[v239]);
                        const WideVector v256 = WideVector::Splat(v255);
                        const WideVector v257 = (v256 + v208);
                        const WideVector v258 = (v257 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v259 = (v256 + v208);
                        const WideVector v260 = (v259 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v261 = v260.Floor();
                        const WideVector v262 = (v258 - v261);
                        const Vector v263 = v262.template Convert<Number>();
                        const Vector v264 = (v263 * input.m_mult);
                        const Vector v265 = (v264 - v209);
                        const Vector v266 = (v265 * v212);
                        const Vector v267 = v264.Floor();
                        const Vector v268 = (v264 - v267);
                        const Vector v269 = Vector::IfLess(v209, v264, v266, v268);
                        const Vector v270 = Vector::IfLess(v209, v264, v210, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                        const Vector v271 = (v269 * v233);
                        const Vector v272 = (v269 - v207);
                        const Vector v273 = (v272 * v235);
                        const Vector v274 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v273);
                        const Vector v275 = Vector::IfLess(v207, v269, v274, v271);
                        const Vector v276 = Math4096::CosPiUnit(v275);
                        const Vector v277 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v276);
                        const Vector v278 = (v277 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                        const bool v279 = (v236 == true);
                        Vector v283;
                        if (v279)
                        {
                            const Vector v280 = Math4096::SatNegCosPiUnit(v275);
                            const Vector v281 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v280);
                            const Vector v282 = (v281 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            v283 = v282;
                        }
                        else
                        {
                            v283 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        }

                        const Vector v284 = (v275 * v231);
                        const Vector v285 = (v278 * v232);
                        const Vector v286 = (v284 + v285);
                        const Vector v287 = (v283 * v230);
                        const Vector v288 = (v286 + v287);
                        const Vector v289 = (v270 * v288);
                        state.m_values[v239] = v289;
                        const Vector v290 = (v289 * v251);
                        const Vector v291 = (v290 * input.m_externalWeights[v239]);
                        const Vector v292 = (loop_v238 + v291);
                        v293 = v292;
                    }

                    loop_v238 = v293;
                }

                const Vector v297 = state.m_totalWeight;
                const Vector v305 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v297, v297, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v306 = (loop_v238 / v305);
                const Number v313 = state.m_holdAlpha;
                const Vector v314 = state.m_heldValue;
                const Vector v315 = state.m_heldOutput;
                const Vector v318 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_trig, v306, v314);
                const Vector v319 = Vector::Splat(v313);
                const Vector v320 = Vector::Splat(v313);
                const Vector v321 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v320);
                const Vector v322 = (v321 * v315);
                const Vector v323 = Vector::FusedMultiplyAdd(v319, v318, v322);
                const Vector v324 = (v323 * input.m_shFade);
                const Vector v325 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_shFade);
                const Vector v326 = (v306 * v325);
                const Vector v327 = (v324 + v326);
                const Vector v328 = (v327 * input.m_amplitude);
                const Vector v329 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_amplitude);
                const Vector v330 = (v329 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v331 = (v328 + v330);
                state.m_heldValue = v318;
                state.m_heldOutput = v323;
                state.m_rawOutput = v327;
                state.m_output = v331;
            }

        }
        else
        {
        }

    }

};
