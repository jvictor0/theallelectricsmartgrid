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
        WideVector m_mixOutput;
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
        double m_phaseTravel;
        double m_maxSlewCycles;
        size_t m_slewDoublings;
        double m_slewStepScale;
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
        const bool v12 = (input.m_size == v0);
        const bool v13 = !v12;
        bool v15;
        if (v13)
        {
            v15 = true;
        }
        else
        {
            const bool v14 = (input.m_slope != v1);
            v15 = v14;
        }

        bool v17;
        if (v15)
        {
            v17 = true;
        }
        else
        {
            const bool v16 = (input.m_center != v2);
            v17 = v16;
        }

        const bool v18 = (v17 == true);
        if (v18)
        {
            const Vector v19 = Vector::Splat(static_cast<Number>(input.m_size));
            const Vector v20 = (input.m_center * v19);
            const Vector v21 = (input.m_slope * v19);
            const Vector v22 = Vector::IfLess(v21, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v21);
            const Vector v23 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v22);
            const Vector v24 = Vector::IfLess(v21, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v23);
            const size_t v25 = input.m_size;
            [[maybe_unused]] Vector loop_v26;
            loop_v26 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            for (std::size_t v27 = 0; v27 < v25; ++v27)
            {
                const Vector v28 = Vector::Splat(static_cast<Number>(v27));
                const Vector v29 = (v28 - v20);
                const Vector v30 = v29.Abs();
                const Vector v31 = (v30 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v32 = (v30 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v33 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v31, v32, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v34 = (v33 * v24);
                const Vector v35 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v34);
                const Vector v36 = (v30 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v37 = (v30 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v38 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v36, v37, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v39 = (v38 * v24);
                const Vector v40 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v39);
                const Vector v41 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v35, v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const bool v42 = (v27 == 0);
                const bool v43 = (v42 == true);
                Vector v45;
                if (v43)
                {
                    const Vector v44 = Vector::IfLess(v20, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v41);
                    v45 = v44;
                }
                else
                {
                    v45 = v41;
                }

                const size_t v46 = (static_cast<size_t>(input.m_size) - static_cast<size_t>(1));
                const bool v47 = (v27 == v46);
                const bool v48 = (v47 == true);
                Vector v52;
                if (v48)
                {
                    const Vector v49 = Vector::Splat(static_cast<Number>(input.m_size));
                    const Vector v50 = (v49 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                    const Vector v51 = Vector::IfLess(v20, v50, v45, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                    v52 = v51;
                }
                else
                {
                    v52 = v45;
                }

                state.m_weights[v27] = v52;
                const Vector v53 = (loop_v26 + v52);
                loop_v26 = v53;
            }

            const size_t v54 = input.m_size;
            const Vector v55 = input.m_slope;
            const Vector v56 = input.m_center;
            const Vector v57 = loop_v26;
            state.m_size = v54;
            state.m_slope = v55;
            state.m_center = v56;
            state.m_totalWeight = v57;
        }
        else
        {
        }

        const bool v58 = (input.m_size == 0);
        const bool v59 = !v58;
        const bool v60 = (v59 == true);
        if (v60)
        {
            const Vector v61 = Vector::Splat(input.m_minWaveMultLimit);
            const Vector v62 = Vector::Splat(input.m_minWaveMultLimit);
            const Vector v63 = Vector::IfLess(input.m_mult, v61, input.m_mult, v62);
            const bool v64 = (v63 != input.m_mult);
            const bool v65 = (v64 == true);
            if (v65)
            {
                const Vector v66 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac);
                const Vector v67 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac);
                const Vector v68 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)), v66, v67, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)));
                const WideVector v69 = input.m_phaseShift.template Convert<double>();
                const Vector v70 = input.m_mult.Floor();
                const Vector v71 = (input.m_mult - v70);
                const Vector v72 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v71, v71, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v73 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v72);
                const Vector v74 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v75 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v76 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v74, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v75);
                const Vector v77 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v78 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v79 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v77, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v78);
                const Vector v80 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v76, v79, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v81 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v82 = (v81 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v83 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v84 = (v83 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v85 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v82, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v84);
                const Vector v86 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v87 = (v86 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v88 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v89 = (v88 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v90 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v87, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v89);
                const Vector v91 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v85, v90, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v92 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v80);
                const Vector v93 = (v80 - v91);
                const Vector v94 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v68);
                const Vector v95 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v68);
                const Vector v96 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v95);
                const bool v97 = (v91 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const size_t v98 = input.m_size;
                struct loop_v99_Type
                {
                    Vector m_signal;
                    WideVector m_maxSpeed;
                };

                [[maybe_unused]] loop_v99_Type loop_v99;
                loop_v99.m_signal = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                loop_v99.m_maxSpeed = WideVector::Splat(0.0);
                for (std::size_t v100 = 0; v100 < v98; ++v100)
                {
                    const Vector v113 = state.m_weights[v100];
                    const bool v114 = (v113 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                    const bool v115 = !v114;
                    const bool v116 = (v115 == true);
                    Vector v174;
                    WideVector v175;
                    if (v116)
                    {
                        v174 = loop_v99.m_signal;
                        v175 = loop_v99.m_maxSpeed;
                    }
                    else
                    {
                        const Vector v117 = Vector::Splat(input.m_waveMultLimits[v100]);
                        const Vector v118 = Vector::Splat(input.m_waveMultLimits[v100]);
                        const Vector v119 = Vector::IfLess(input.m_mult, v117, input.m_mult, v118);
                        const bool v120 = (v119 != input.m_mult);
                        const bool v121 = (v120 == true);
                        Vector v126;
                        Vector v127;
                        Vector v128;
                        Vector v129;
                        if (v121)
                        {
                            const Vector v122 = v119.Floor();
                            const Vector v123 = (v119 - v122);
                            const Vector v124 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v123, v123, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                            const Vector v125 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v124);
                            v126 = v119;
                            v127 = v122;
                            v128 = v123;
                            v129 = v125;
                        }
                        else
                        {
                            v126 = input.m_mult;
                            v127 = v70;
                            v128 = v71;
                            v129 = v73;
                        }

                        const double v130 = (input.m_masterPhase * input.m_cycleRatio[v100]);
                        const WideVector v131 = WideVector::Splat(v130);
                        const WideVector v132 = (v131 + v69);
                        const WideVector v133 = (v132 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v134 = (v131 + v69);
                        const WideVector v135 = (v134 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v136 = v135.Floor();
                        const WideVector v137 = (v133 - v136);
                        const Vector v138 = v137.template Convert<Number>();
                        const Vector v139 = (v138 * v126);
                        const Vector v140 = (v139 - v127);
                        const Vector v141 = (v140 * v129);
                        const Vector v142 = v139.Floor();
                        const Vector v143 = (v139 - v142);
                        const Vector v144 = Vector::IfLess(v127, v139, v141, v143);
                        const Vector v145 = Vector::IfLess(v127, v139, v128, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                        const Vector v146 = (v144 * v94);
                        const Vector v147 = (v144 - v68);
                        const Vector v148 = (v147 * v96);
                        const Vector v149 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v148);
                        const Vector v150 = Vector::IfLess(v68, v144, v149, v146);
                        const Vector v151 = Math4096::CosPiUnit(v150);
                        const Vector v152 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v151);
                        const Vector v153 = (v152 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                        const bool v154 = (v97 == true);
                        Vector v158;
                        if (v154)
                        {
                            const Vector v155 = Math4096::SatNegCosPiUnit(v150);
                            const Vector v156 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v155);
                            const Vector v157 = (v156 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            v158 = v157;
                        }
                        else
                        {
                            v158 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        }

                        const Vector v159 = (v150 * v92);
                        const Vector v160 = (v153 * v93);
                        const Vector v161 = (v159 + v160);
                        const Vector v162 = (v158 * v91);
                        const Vector v163 = (v161 + v162);
                        const Vector v164 = (v145 * v163);
                        const WideVector v165 = WideVector::Splat(input.m_cycleRatio[v100]);
                        const WideVector v166 = v119.template Convert<double>();
                        const WideVector v167 = (v165 * v166);
                        state.m_values[v100] = v164;
                        const Vector v168 = (v164 * v113);
                        const Vector v169 = (v168 * input.m_externalWeights[v100]);
                        const Vector v170 = (loop_v99.m_signal + v169);
                        const WideVector v171 = v113.template Convert<double>();
                        const WideVector v172 = WideVector::IfLess(loop_v99.m_maxSpeed, v167, v167, loop_v99.m_maxSpeed);
                        const WideVector v173 = WideVector::IfLess(WideVector::Splat(0.0), v171, v172, loop_v99.m_maxSpeed);
                        v174 = v170;
                        v175 = v173;
                    }

                    loop_v99.m_signal = v174;
                    loop_v99.m_maxSpeed = v175;
                }

                const Vector v179 = state.m_totalWeight;
                const Vector v188 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v179, v179, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v189 = (loop_v99.m_signal / v188);
                const WideVector v196 = state.m_mixOutput;
                const Number v197 = state.m_holdAlpha;
                const Vector v198 = state.m_heldValue;
                const Vector v199 = state.m_heldOutput;
                const WideVector v202 = (WideVector::Splat(0x10000000000000p-49) * loop_v99.m_maxSpeed);
                const WideVector v203 = WideVector::Splat(input.m_phaseTravel);
                const WideVector v204 = (v202 * v203);
                const WideVector v205 = WideVector::Splat(input.m_maxSlewCycles);
                const WideVector v206 = (WideVector::Splat(0x10000000000000p-49) * loop_v99.m_maxSpeed);
                const WideVector v207 = WideVector::Splat(input.m_phaseTravel);
                const WideVector v208 = (v206 * v207);
                const WideVector v209 = WideVector::Splat(input.m_maxSlewCycles);
                const WideVector v210 = WideVector::IfLess(v204, v205, v208, v209);
                const WideVector v211 = WideVector::Splat(input.m_slewStepScale);
                const WideVector v212 = (v210 * v211);
                const Vector v213 = v212.template Convert<Number>();
                const Vector v216 = (v213 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
                const Vector v218 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xb60b61p-33f : -0x16c16c16c16c17p-62)), v216, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x888889p-30f : 0x11111111111111p-59)));
                const Vector v219 = (v213 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
                const Vector v222 = Vector::FusedMultiplyAdd(v218, v219, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xaaaaabp-28f : -0x15555555555555p-57)));
                const Vector v223 = (v213 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
                const Vector v225 = Vector::FusedMultiplyAdd(v222, v223, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
                const Vector v226 = (v213 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
                const Vector v229 = Vector::FusedMultiplyAdd(v225, v226, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-24f : -0x10000000000000p-53)));
                const Vector v230 = (v213 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
                const Vector v231 = (v213 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
                const Vector v232 = Vector::FusedMultiplyAdd(v229, v231, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v233 = (v230 * v232);
                const size_t v234 = input.m_slewDoublings;
                [[maybe_unused]] Vector loop_v235;
                loop_v235 = v233;
                for (std::size_t v236 = 0; v236 < v234; ++v236)
                {
                    const Vector v237 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - loop_v235);
                    const Vector v238 = (loop_v235 * v237);
                    loop_v235 = v238;
                }

                const WideVector v239 = loop_v235.template Convert<double>();
                const WideVector v240 = v189.template Convert<double>();
                const WideVector v241 = (WideVector::Splat(1.0) - v239);
                const WideVector v242 = (v241 * v196);
                const WideVector v243 = WideVector::FusedMultiplyAdd(v239, v240, v242);
                const Vector v244 = v243.template Convert<Number>();
                const Vector v245 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_trig, v244, v198);
                const Vector v246 = Vector::Splat(v197);
                const Vector v247 = Vector::Splat(v197);
                const Vector v248 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v247);
                const Vector v249 = (v248 * v199);
                const Vector v250 = Vector::FusedMultiplyAdd(v246, v245, v249);
                const Vector v251 = (v250 * input.m_shFade);
                const Vector v252 = v243.template Convert<Number>();
                const Vector v253 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_shFade);
                const Vector v254 = (v252 * v253);
                const Vector v255 = (v251 + v254);
                const Vector v256 = (v255 * input.m_amplitude);
                const Vector v257 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_amplitude);
                const Vector v258 = (v257 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v259 = (v256 + v258);
                state.m_mixOutput = v243;
                state.m_heldValue = v245;
                state.m_heldOutput = v250;
                state.m_rawOutput = v255;
                state.m_output = v259;
            }
            else
            {
                const Vector v260 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac);
                const Vector v261 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), input.m_attackFrac);
                const Vector v262 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)), v260, v261, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)));
                const WideVector v263 = input.m_phaseShift.template Convert<double>();
                const Vector v264 = input.m_mult.Floor();
                const Vector v265 = (input.m_mult - v264);
                const Vector v266 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v265, v265, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v267 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v266);
                const Vector v268 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v269 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v270 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v268, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v269);
                const Vector v271 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v272 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v273 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v271, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v272);
                const Vector v274 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v270, v273, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v275 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v276 = (v275 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v277 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v278 = (v277 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v279 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v276, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v278);
                const Vector v280 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v281 = (v280 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v282 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v283 = (v282 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v284 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v281, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v283);
                const Vector v285 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v279, v284, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v286 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v274);
                const Vector v287 = (v274 - v285);
                const Vector v288 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v262);
                const Vector v289 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v262);
                const Vector v290 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v289);
                const bool v291 = (v285 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const size_t v292 = input.m_size;
                struct loop_v293_Type
                {
                    Vector m_signal;
                    WideVector m_maxSpeed;
                };

                [[maybe_unused]] loop_v293_Type loop_v293;
                loop_v293.m_signal = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                loop_v293.m_maxSpeed = WideVector::Splat(0.0);
                for (std::size_t v294 = 0; v294 < v292; ++v294)
                {
                    const Vector v307 = state.m_weights[v294];
                    const bool v308 = (v307 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                    const bool v309 = !v308;
                    const bool v310 = (v309 == true);
                    Vector v353;
                    WideVector v354;
                    if (v310)
                    {
                        v353 = loop_v293.m_signal;
                        v354 = loop_v293.m_maxSpeed;
                    }
                    else
                    {
                        const double v311 = (input.m_masterPhase * input.m_cycleRatio[v294]);
                        const WideVector v312 = WideVector::Splat(v311);
                        const WideVector v313 = (v312 + v263);
                        const WideVector v314 = (v313 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v315 = (v312 + v263);
                        const WideVector v316 = (v315 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v317 = v316.Floor();
                        const WideVector v318 = (v314 - v317);
                        const Vector v319 = v318.template Convert<Number>();
                        const Vector v320 = (v319 * input.m_mult);
                        const Vector v321 = (v320 - v264);
                        const Vector v322 = (v321 * v267);
                        const Vector v323 = v320.Floor();
                        const Vector v324 = (v320 - v323);
                        const Vector v325 = Vector::IfLess(v264, v320, v322, v324);
                        const Vector v326 = Vector::IfLess(v264, v320, v265, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                        const Vector v327 = (v325 * v288);
                        const Vector v328 = (v325 - v262);
                        const Vector v329 = (v328 * v290);
                        const Vector v330 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v329);
                        const Vector v331 = Vector::IfLess(v262, v325, v330, v327);
                        const Vector v332 = Math4096::CosPiUnit(v331);
                        const Vector v333 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v332);
                        const Vector v334 = (v333 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                        const bool v335 = (v291 == true);
                        Vector v339;
                        if (v335)
                        {
                            const Vector v336 = Math4096::SatNegCosPiUnit(v331);
                            const Vector v337 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v336);
                            const Vector v338 = (v337 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            v339 = v338;
                        }
                        else
                        {
                            v339 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        }

                        const Vector v340 = (v331 * v286);
                        const Vector v341 = (v334 * v287);
                        const Vector v342 = (v340 + v341);
                        const Vector v343 = (v339 * v285);
                        const Vector v344 = (v342 + v343);
                        const Vector v345 = (v326 * v344);
                        const WideVector v346 = WideVector::Splat(input.m_cycleRatio[v294]);
                        state.m_values[v294] = v345;
                        const Vector v347 = (v345 * v307);
                        const Vector v348 = (v347 * input.m_externalWeights[v294]);
                        const Vector v349 = (loop_v293.m_signal + v348);
                        const WideVector v350 = v307.template Convert<double>();
                        const WideVector v351 = WideVector::IfLess(loop_v293.m_maxSpeed, v346, v346, loop_v293.m_maxSpeed);
                        const WideVector v352 = WideVector::IfLess(WideVector::Splat(0.0), v350, v351, loop_v293.m_maxSpeed);
                        v353 = v349;
                        v354 = v352;
                    }

                    loop_v293.m_signal = v353;
                    loop_v293.m_maxSpeed = v354;
                }

                const Vector v358 = state.m_totalWeight;
                const Vector v367 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v358, v358, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const WideVector v368 = input.m_mult.template Convert<double>();
                const WideVector v369 = (loop_v293.m_maxSpeed * v368);
                const Vector v370 = (loop_v293.m_signal / v367);
                const WideVector v377 = state.m_mixOutput;
                const Number v378 = state.m_holdAlpha;
                const Vector v379 = state.m_heldValue;
                const Vector v380 = state.m_heldOutput;
                const WideVector v383 = (WideVector::Splat(0x10000000000000p-49) * v369);
                const WideVector v384 = WideVector::Splat(input.m_phaseTravel);
                const WideVector v385 = (v383 * v384);
                const WideVector v386 = WideVector::Splat(input.m_maxSlewCycles);
                const WideVector v387 = (WideVector::Splat(0x10000000000000p-49) * v369);
                const WideVector v388 = WideVector::Splat(input.m_phaseTravel);
                const WideVector v389 = (v387 * v388);
                const WideVector v390 = WideVector::Splat(input.m_maxSlewCycles);
                const WideVector v391 = WideVector::IfLess(v385, v386, v389, v390);
                const WideVector v392 = WideVector::Splat(input.m_slewStepScale);
                const WideVector v393 = (v391 * v392);
                const Vector v394 = v393.template Convert<Number>();
                const Vector v397 = (v394 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
                const Vector v399 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xb60b61p-33f : -0x16c16c16c16c17p-62)), v397, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x888889p-30f : 0x11111111111111p-59)));
                const Vector v400 = (v394 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
                const Vector v403 = Vector::FusedMultiplyAdd(v399, v400, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xaaaaabp-28f : -0x15555555555555p-57)));
                const Vector v404 = (v394 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
                const Vector v406 = Vector::FusedMultiplyAdd(v403, v404, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
                const Vector v407 = (v394 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
                const Vector v410 = Vector::FusedMultiplyAdd(v406, v407, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-24f : -0x10000000000000p-53)));
                const Vector v411 = (v394 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
                const Vector v412 = (v394 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
                const Vector v413 = Vector::FusedMultiplyAdd(v410, v412, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v414 = (v411 * v413);
                const size_t v415 = input.m_slewDoublings;
                [[maybe_unused]] Vector loop_v416;
                loop_v416 = v414;
                for (std::size_t v417 = 0; v417 < v415; ++v417)
                {
                    const Vector v418 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - loop_v416);
                    const Vector v419 = (loop_v416 * v418);
                    loop_v416 = v419;
                }

                const WideVector v420 = loop_v416.template Convert<double>();
                const WideVector v421 = v370.template Convert<double>();
                const WideVector v422 = (WideVector::Splat(1.0) - v420);
                const WideVector v423 = (v422 * v377);
                const WideVector v424 = WideVector::FusedMultiplyAdd(v420, v421, v423);
                const Vector v425 = v424.template Convert<Number>();
                const Vector v426 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_trig, v425, v379);
                const Vector v427 = Vector::Splat(v378);
                const Vector v428 = Vector::Splat(v378);
                const Vector v429 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v428);
                const Vector v430 = (v429 * v380);
                const Vector v431 = Vector::FusedMultiplyAdd(v427, v426, v430);
                const Vector v432 = (v431 * input.m_shFade);
                const Vector v433 = v424.template Convert<Number>();
                const Vector v434 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_shFade);
                const Vector v435 = (v433 * v434);
                const Vector v436 = (v432 + v435);
                const Vector v437 = (v436 * input.m_amplitude);
                const Vector v438 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_amplitude);
                const Vector v439 = (v438 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v440 = (v437 + v439);
                state.m_mixOutput = v424;
                state.m_heldValue = v426;
                state.m_heldOutput = v431;
                state.m_rawOutput = v436;
                state.m_output = v440;
            }

        }
        else
        {
        }

    }

};
