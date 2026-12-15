#pragma once

// Generated from SmartGridOne.PolyXFader.prepared. Do not edit.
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
struct PolyXFaderModulePrepared
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Borrowed0, typename Borrowed1>
    struct Input
    {
        struct
        {
            size_t m_size;
            struct
            {
                const Borrowed0& m_value;
            } m_clock;

            struct
            {
                struct
                {
                    const Borrowed1& m_value;
                } m_externalWeights;

                Vector m_trig;
            } m_signal;

        } m_processor;

        struct
        {
            Vector m_attackFrac;
            Vector m_mult;
            Vector m_shape;
            Vector m_amplitude;
            Vector m_center;
            Vector m_slope;
            Vector m_phaseShift;
            Vector m_shFade;
        } m_controls;

    };

    struct Output
    {
        Vector m_raw;
        Vector m_sample;
    };

    template<typename State, typename Borrowed0, typename Borrowed1>
    static Output Process(State& state, [[maybe_unused]] const Input<Borrowed0, Borrowed1>& input)
    {
        const bool v0 = (input.m_processor.m_size == 0);
        bool v1;
        if (v0)
        {
            v1 = true;
        }
        else
        {
            v1 = false;
        }

        const bool v2 = !v1;
        const bool v3 = (v2 == true);
        if (v3)
        {
            const Vector v4 = input.m_controls.m_amplitude;
            state.m_amplitude = v4;
        }
        else
        {
        }

        const Vector v5 = input.m_controls.m_attackFrac;
        const Vector v6 = input.m_controls.m_mult;
        const Vector v7 = input.m_controls.m_shape;
        const Vector v8 = input.m_controls.m_amplitude;
        const Vector v9 = input.m_controls.m_center;
        const Vector v10 = input.m_controls.m_slope;
        const Vector v11 = input.m_controls.m_phaseShift;
        const Vector v12 = input.m_controls.m_shFade;
        state.m_processor.m_spec.m_attackFrac = v5;
        state.m_processor.m_spec.m_mult = v6;
        state.m_processor.m_spec.m_shape = v7;
        state.m_processor.m_spec.m_amplitude = v8;
        state.m_processor.m_spec.m_center = v9;
        state.m_processor.m_spec.m_slope = v10;
        state.m_processor.m_spec.m_phaseShift = v11;
        state.m_processor.m_spec.m_shFade = v12;
        const size_t v13 = state.m_processor.m_core.m_size;
        const Vector v14 = state.m_processor.m_core.m_slope;
        const Vector v15 = state.m_processor.m_core.m_center;
        const bool v24 = (input.m_processor.m_size == v13);
        const bool v25 = !v24;
        bool v27;
        if (v25)
        {
            v27 = true;
        }
        else
        {
            const bool v26 = (input.m_controls.m_slope != v14);
            v27 = v26;
        }

        bool v29;
        if (v27)
        {
            v29 = true;
        }
        else
        {
            const bool v28 = (input.m_controls.m_center != v15);
            v29 = v28;
        }

        const bool v30 = (v29 == true);
        if (v30)
        {
            const Vector v31 = Vector::Splat(static_cast<Number>(input.m_processor.m_size));
            const Vector v32 = (input.m_controls.m_center * v31);
            const Vector v33 = (input.m_controls.m_slope * v31);
            const Vector v34 = Vector::IfLess(v33, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v33);
            const Vector v35 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v34);
            const Vector v36 = Vector::IfLess(v33, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v35);
            const size_t v37 = input.m_processor.m_size;
            [[maybe_unused]] Vector loop_v38;
            loop_v38 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            for (std::size_t v39 = 0; v39 < v37; ++v39)
            {
                const Vector v40 = Vector::Splat(static_cast<Number>(v39));
                const Vector v41 = (v40 - v32);
                const Vector v42 = v41.Abs();
                const Vector v43 = (v42 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v44 = (v42 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v45 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v43, v44, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v46 = (v45 * v36);
                const Vector v47 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v46);
                const Vector v48 = (v42 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v49 = (v42 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v50 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v48, v49, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v51 = (v50 * v36);
                const Vector v52 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v51);
                const Vector v53 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v47, v52, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const bool v54 = (v39 == 0);
                const bool v55 = (v54 == true);
                Vector v57;
                if (v55)
                {
                    const Vector v56 = Vector::IfLess(v32, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v53);
                    v57 = v56;
                }
                else
                {
                    v57 = v53;
                }

                const size_t v58 = (static_cast<size_t>(input.m_processor.m_size) - static_cast<size_t>(1));
                const bool v59 = (v39 == v58);
                const bool v60 = (v59 == true);
                Vector v64;
                if (v60)
                {
                    const Vector v61 = Vector::Splat(static_cast<Number>(input.m_processor.m_size));
                    const Vector v62 = (v61 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                    const Vector v63 = Vector::IfLess(v32, v62, v57, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                    v64 = v63;
                }
                else
                {
                    v64 = v57;
                }

                state.m_processor.m_core.m_weights[v39] = v64;
                const Vector v65 = (loop_v38 + v64);
                loop_v38 = v65;
            }

            const size_t v66 = input.m_processor.m_size;
            const Vector v67 = input.m_controls.m_slope;
            const Vector v68 = input.m_controls.m_center;
            const Vector v69 = loop_v38;
            state.m_processor.m_core.m_size = v66;
            state.m_processor.m_core.m_slope = v67;
            state.m_processor.m_core.m_center = v68;
            state.m_processor.m_core.m_totalWeight = v69;
        }
        else
        {
        }

        const Vector v70 = state.m_processor.m_spec.m_attackFrac;
        const Vector v71 = state.m_processor.m_spec.m_mult;
        const Vector v72 = state.m_processor.m_spec.m_shape;
        const Vector v73 = state.m_processor.m_spec.m_amplitude;
        const Vector v76 = state.m_processor.m_spec.m_phaseShift;
        const Vector v77 = state.m_processor.m_spec.m_shFade;
        const bool v78 = (input.m_processor.m_size == 0);
        const bool v79 = !v78;
        const bool v80 = (v79 == true);
        if (v80)
        {
            const Vector v81 = Vector::Splat(input.m_processor.m_clock.m_value.m_minWaveMultLimit);
            const Vector v82 = Vector::Splat(input.m_processor.m_clock.m_value.m_minWaveMultLimit);
            const Vector v83 = Vector::IfLess(v71, v81, v71, v82);
            const bool v84 = (v83 != v71);
            const bool v85 = (v84 == true);
            if (v85)
            {
                const Vector v86 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v70, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v70);
                const Vector v87 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v70, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v70);
                const Vector v88 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)), v86, v87, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)));
                const WideVector v89 = v76.template Convert<double>();
                const Vector v90 = v71.Floor();
                const Vector v91 = (v71 - v90);
                const Vector v92 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v91, v91, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v93 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v92);
                const Vector v94 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v95 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v96 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v94, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v95);
                const Vector v97 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v98 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v99 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v97, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v98);
                const Vector v100 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v96, v99, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v101 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v102 = (v101 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v103 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v104 = (v103 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v105 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v102, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v104);
                const Vector v106 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v107 = (v106 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v108 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v109 = (v108 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v110 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v107, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v109);
                const Vector v111 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v105, v110, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v112 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v100);
                const Vector v113 = (v100 - v111);
                const Vector v114 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v88);
                const Vector v115 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v88);
                const Vector v116 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v115);
                const bool v117 = (v111 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const size_t v118 = input.m_processor.m_size;
                [[maybe_unused]] Vector loop_v119;
                loop_v119 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                for (std::size_t v120 = 0; v120 < v118; ++v120)
                {
                    const Vector v132 = state.m_processor.m_core.m_weights[v120];
                    const bool v133 = (v132 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                    const bool v134 = !v133;
                    const bool v135 = (v134 == true);
                    Vector v187;
                    if (v135)
                    {
                        v187 = loop_v119;
                    }
                    else
                    {
                        const Vector v136 = Vector::Splat(input.m_processor.m_clock.m_value.m_waveMultLimits[v120]);
                        const Vector v137 = Vector::Splat(input.m_processor.m_clock.m_value.m_waveMultLimits[v120]);
                        const Vector v138 = Vector::IfLess(v71, v136, v71, v137);
                        const bool v139 = (v138 != v71);
                        const bool v140 = (v139 == true);
                        Vector v145;
                        Vector v146;
                        Vector v147;
                        Vector v148;
                        if (v140)
                        {
                            const Vector v141 = v138.Floor();
                            const Vector v142 = (v138 - v141);
                            const Vector v143 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v142, v142, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                            const Vector v144 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v143);
                            v145 = v138;
                            v146 = v141;
                            v147 = v142;
                            v148 = v144;
                        }
                        else
                        {
                            v145 = v71;
                            v146 = v90;
                            v147 = v91;
                            v148 = v93;
                        }

                        const double v149 = (input.m_processor.m_clock.m_value.m_masterPhase * input.m_processor.m_clock.m_value.m_cycleRatios[v120]);
                        const WideVector v150 = WideVector::Splat(v149);
                        const WideVector v151 = (v150 + v89);
                        const WideVector v152 = (v151 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v153 = (v150 + v89);
                        const WideVector v154 = (v153 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v155 = v154.Floor();
                        const WideVector v156 = (v152 - v155);
                        const Vector v157 = v156.template Convert<Number>();
                        const Vector v158 = (v157 * v145);
                        const Vector v159 = (v158 - v146);
                        const Vector v160 = (v159 * v148);
                        const Vector v161 = v158.Floor();
                        const Vector v162 = (v158 - v161);
                        const Vector v163 = Vector::IfLess(v146, v158, v160, v162);
                        const Vector v164 = Vector::IfLess(v146, v158, v147, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                        const Vector v165 = (v163 * v114);
                        const Vector v166 = (v163 - v88);
                        const Vector v167 = (v166 * v116);
                        const Vector v168 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v167);
                        const Vector v169 = Vector::IfLess(v88, v163, v168, v165);
                        const Vector v170 = Math4096::CosPiUnit(v169);
                        const Vector v171 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v170);
                        const Vector v172 = (v171 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                        const bool v173 = (v117 == true);
                        Vector v177;
                        if (v173)
                        {
                            const Vector v174 = Math4096::SatNegCosPiUnit(v169);
                            const Vector v175 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v174);
                            const Vector v176 = (v175 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            v177 = v176;
                        }
                        else
                        {
                            v177 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        }

                        const Vector v178 = (v169 * v112);
                        const Vector v179 = (v172 * v113);
                        const Vector v180 = (v178 + v179);
                        const Vector v181 = (v177 * v111);
                        const Vector v182 = (v180 + v181);
                        const Vector v183 = (v164 * v182);
                        state.m_processor.m_core.m_values[v120] = v183;
                        const Vector v184 = (v183 * v132);
                        const Vector v185 = (v184 * input.m_processor.m_signal.m_externalWeights.m_value[v120]);
                        const Vector v186 = (loop_v119 + v185);
                        v187 = v186;
                    }

                    loop_v119 = v187;
                }

                const Vector v191 = state.m_processor.m_core.m_totalWeight;
                const Vector v199 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v191, v191, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v200 = (loop_v119 / v199);
                const Number v207 = state.m_processor.m_core.m_holdAlpha;
                const Vector v208 = state.m_processor.m_core.m_heldValue;
                const Vector v209 = state.m_processor.m_core.m_heldOutput;
                const Vector v212 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_processor.m_signal.m_trig, v200, v208);
                const Vector v213 = Vector::Splat(v207);
                const Vector v214 = Vector::Splat(v207);
                const Vector v215 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v214);
                const Vector v216 = (v215 * v209);
                const Vector v217 = Vector::FusedMultiplyAdd(v213, v212, v216);
                const Vector v218 = (v217 * v77);
                const Vector v219 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v77);
                const Vector v220 = (v200 * v219);
                const Vector v221 = (v218 + v220);
                const Vector v222 = (v221 * v73);
                const Vector v223 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v73);
                const Vector v224 = (v223 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v225 = (v222 + v224);
                state.m_processor.m_core.m_heldValue = v212;
                state.m_processor.m_core.m_heldOutput = v217;
                state.m_processor.m_core.m_rawOutput = v221;
                state.m_processor.m_core.m_output = v225;
            }
            else
            {
                const Vector v226 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v70, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v70);
                const Vector v227 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v70, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v70);
                const Vector v228 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)), v226, v227, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)));
                const WideVector v229 = v76.template Convert<double>();
                const Vector v230 = v71.Floor();
                const Vector v231 = (v71 - v230);
                const Vector v232 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v231, v231, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v233 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v232);
                const Vector v234 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v235 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v236 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v234, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v235);
                const Vector v237 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v238 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v239 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v237, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v238);
                const Vector v240 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v236, v239, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v241 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v242 = (v241 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v243 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v244 = (v243 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v245 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v242, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v244);
                const Vector v246 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v247 = (v246 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v248 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v249 = (v248 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v250 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v247, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v249);
                const Vector v251 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v245, v250, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v252 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v240);
                const Vector v253 = (v240 - v251);
                const Vector v254 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v228);
                const Vector v255 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v228);
                const Vector v256 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v255);
                const bool v257 = (v251 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const size_t v258 = input.m_processor.m_size;
                [[maybe_unused]] Vector loop_v259;
                loop_v259 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                for (std::size_t v260 = 0; v260 < v258; ++v260)
                {
                    const Vector v272 = state.m_processor.m_core.m_weights[v260];
                    const bool v273 = (v272 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                    const bool v274 = !v273;
                    const bool v275 = (v274 == true);
                    Vector v314;
                    if (v275)
                    {
                        v314 = loop_v259;
                    }
                    else
                    {
                        const double v276 = (input.m_processor.m_clock.m_value.m_masterPhase * input.m_processor.m_clock.m_value.m_cycleRatios[v260]);
                        const WideVector v277 = WideVector::Splat(v276);
                        const WideVector v278 = (v277 + v229);
                        const WideVector v279 = (v278 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v280 = (v277 + v229);
                        const WideVector v281 = (v280 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v282 = v281.Floor();
                        const WideVector v283 = (v279 - v282);
                        const Vector v284 = v283.template Convert<Number>();
                        const Vector v285 = (v284 * v71);
                        const Vector v286 = (v285 - v230);
                        const Vector v287 = (v286 * v233);
                        const Vector v288 = v285.Floor();
                        const Vector v289 = (v285 - v288);
                        const Vector v290 = Vector::IfLess(v230, v285, v287, v289);
                        const Vector v291 = Vector::IfLess(v230, v285, v231, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                        const Vector v292 = (v290 * v254);
                        const Vector v293 = (v290 - v228);
                        const Vector v294 = (v293 * v256);
                        const Vector v295 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v294);
                        const Vector v296 = Vector::IfLess(v228, v290, v295, v292);
                        const Vector v297 = Math4096::CosPiUnit(v296);
                        const Vector v298 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v297);
                        const Vector v299 = (v298 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                        const bool v300 = (v257 == true);
                        Vector v304;
                        if (v300)
                        {
                            const Vector v301 = Math4096::SatNegCosPiUnit(v296);
                            const Vector v302 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v301);
                            const Vector v303 = (v302 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            v304 = v303;
                        }
                        else
                        {
                            v304 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        }

                        const Vector v305 = (v296 * v252);
                        const Vector v306 = (v299 * v253);
                        const Vector v307 = (v305 + v306);
                        const Vector v308 = (v304 * v251);
                        const Vector v309 = (v307 + v308);
                        const Vector v310 = (v291 * v309);
                        state.m_processor.m_core.m_values[v260] = v310;
                        const Vector v311 = (v310 * v272);
                        const Vector v312 = (v311 * input.m_processor.m_signal.m_externalWeights.m_value[v260]);
                        const Vector v313 = (loop_v259 + v312);
                        v314 = v313;
                    }

                    loop_v259 = v314;
                }

                const Vector v318 = state.m_processor.m_core.m_totalWeight;
                const Vector v326 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v318, v318, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v327 = (loop_v259 / v326);
                const Number v334 = state.m_processor.m_core.m_holdAlpha;
                const Vector v335 = state.m_processor.m_core.m_heldValue;
                const Vector v336 = state.m_processor.m_core.m_heldOutput;
                const Vector v339 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_processor.m_signal.m_trig, v327, v335);
                const Vector v340 = Vector::Splat(v334);
                const Vector v341 = Vector::Splat(v334);
                const Vector v342 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v341);
                const Vector v343 = (v342 * v336);
                const Vector v344 = Vector::FusedMultiplyAdd(v340, v339, v343);
                const Vector v345 = (v344 * v77);
                const Vector v346 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v77);
                const Vector v347 = (v327 * v346);
                const Vector v348 = (v345 + v347);
                const Vector v349 = (v348 * v73);
                const Vector v350 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v73);
                const Vector v351 = (v350 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v352 = (v349 + v351);
                state.m_processor.m_core.m_heldValue = v339;
                state.m_processor.m_core.m_heldOutput = v344;
                state.m_processor.m_core.m_rawOutput = v348;
                state.m_processor.m_core.m_output = v352;
            }

        }
        else
        {
        }

        const Vector v362 = state.m_processor.m_core.m_rawOutput;
        const Vector v363 = state.m_processor.m_core.m_output;
        Output output;
        output.m_raw = v362;
        output.m_sample = v363;
        return output;
    }

};
