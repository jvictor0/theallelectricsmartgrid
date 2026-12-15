#pragma once

// Generated from SmartGridOne.PolyXFader.process. Do not edit.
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
struct PolyXFaderModuleControls
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            struct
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
            } m_core;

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
            } m_spec;

        } m_processor;

        struct
        {
            Vector m_previous;
            Vector m_mapped;
        } m_mapping;

        Vector m_amplitude;
    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            size_t m_trio;
            bool m_second;
            struct
            {
                size_t m_size;
                struct
                {
                    const Borrowed1& m_value;
                } m_clock;

                struct
                {
                    struct
                    {
                        const Borrowed2& m_value;
                    } m_externalWeights;

                    Vector m_trig;
                } m_signal;

            } m_processor;

        } m_live;

    };

    struct Output
    {
        Vector m_raw;
        Vector m_sample;
    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    [[gnu::always_inline]] static Output Process(State& state, [[maybe_unused]] const Input<EncoderReader, Borrowed1, Borrowed2>& input)
    {
        Vector v0{};
        for (std::size_t v1 = 0; v1 < Size; ++v1)
        {
            const Number v2 = static_cast<Number>(v1);
            const Number v3 = static_cast<Number>(Size);
            const Number v4 = (v2 / v3);
            v0[v1] = v4;
        }

        const bool v5 = (Size == 4);
        bool v6;
        if (v5)
        {
            v6 = true;
        }
        else
        {
            v6 = false;
        }

        const bool v7 = (v6 == true);
        size_t v14;
        if (v7)
        {
            const bool v8 = (input.m_live.m_second == true);
            size_t v9;
            if (v8)
            {
                v9 = 351;
            }
            else
            {
                v9 = 327;
            }

            v14 = v9;
        }
        else
        {
            const bool v10 = (input.m_live.m_second == true);
            size_t v13;
            if (v10)
            {
                const size_t v11 = (static_cast<size_t>(186) + static_cast<size_t>(input.m_live.m_trio));
                v13 = v11;
            }
            else
            {
                const size_t v12 = (static_cast<size_t>(162) + static_cast<size_t>(input.m_live.m_trio));
                v13 = v12;
            }

            v14 = v13;
        }

        const bool v15 = (state.m_mapping.m_previous != input.m_encoders.m_getValue[v14]);
        const bool v16 = (v15 == true);
        Vector v42;
        if (v16)
        {
            const bool v17 = (Size == 4);
            bool v18;
            if (v17)
            {
                v18 = true;
            }
            else
            {
                v18 = false;
            }

            const bool v19 = (v18 == true);
            size_t v26;
            if (v19)
            {
                const bool v20 = (input.m_live.m_second == true);
                size_t v21;
                if (v20)
                {
                    v21 = 351;
                }
                else
                {
                    v21 = 327;
                }

                v26 = v21;
            }
            else
            {
                const bool v22 = (input.m_live.m_second == true);
                size_t v25;
                if (v22)
                {
                    const size_t v23 = (static_cast<size_t>(186) + static_cast<size_t>(input.m_live.m_trio));
                    v25 = v23;
                }
                else
                {
                    const size_t v24 = (static_cast<size_t>(162) + static_cast<size_t>(input.m_live.m_trio));
                    v25 = v24;
                }

                v26 = v25;
            }

            const Vector v27 = (input.m_encoders.m_getValue[v26] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
            const Vector v28 = v27.Exp2();
            const Vector v29 = (v28 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const bool v30 = (Size == 4);
            bool v31;
            if (v30)
            {
                v31 = true;
            }
            else
            {
                v31 = false;
            }

            const bool v32 = (v31 == true);
            size_t v39;
            if (v32)
            {
                const bool v33 = (input.m_live.m_second == true);
                size_t v34;
                if (v33)
                {
                    v34 = 351;
                }
                else
                {
                    v34 = 327;
                }

                v39 = v34;
            }
            else
            {
                const bool v35 = (input.m_live.m_second == true);
                size_t v38;
                if (v35)
                {
                    const size_t v36 = (static_cast<size_t>(186) + static_cast<size_t>(input.m_live.m_trio));
                    v38 = v36;
                }
                else
                {
                    const size_t v37 = (static_cast<size_t>(162) + static_cast<size_t>(input.m_live.m_trio));
                    v38 = v37;
                }

                v39 = v38;
            }

            const Vector v40 = input.m_encoders.m_getValue[v39];
            state.m_mapping.m_previous = v40;
            state.m_mapping.m_mapped = v29;
            v42 = v29;
        }
        else
        {
            const Vector v41 = state.m_mapping.m_mapped;
            v42 = v41;
        }

        const bool v43 = (Size == 4);
        bool v44;
        if (v43)
        {
            v44 = true;
        }
        else
        {
            v44 = false;
        }

        const bool v45 = (v44 == true);
        size_t v52;
        if (v45)
        {
            const bool v46 = (input.m_live.m_second == true);
            size_t v47;
            if (v46)
            {
                v47 = 348;
            }
            else
            {
                v47 = 324;
            }

            v52 = v47;
        }
        else
        {
            const bool v48 = (input.m_live.m_second == true);
            size_t v51;
            if (v48)
            {
                const size_t v49 = (static_cast<size_t>(183) + static_cast<size_t>(input.m_live.m_trio));
                v51 = v49;
            }
            else
            {
                const size_t v50 = (static_cast<size_t>(159) + static_cast<size_t>(input.m_live.m_trio));
                v51 = v50;
            }

            v52 = v51;
        }

        const bool v53 = (Size == 4);
        bool v54;
        if (v53)
        {
            v54 = true;
        }
        else
        {
            v54 = false;
        }

        const bool v55 = (v54 == true);
        size_t v62;
        if (v55)
        {
            const bool v56 = (input.m_live.m_second == true);
            size_t v57;
            if (v56)
            {
                v57 = 354;
            }
            else
            {
                v57 = 330;
            }

            v62 = v57;
        }
        else
        {
            const bool v58 = (input.m_live.m_second == true);
            size_t v61;
            if (v58)
            {
                const size_t v59 = (static_cast<size_t>(189) + static_cast<size_t>(input.m_live.m_trio));
                v61 = v59;
            }
            else
            {
                const size_t v60 = (static_cast<size_t>(165) + static_cast<size_t>(input.m_live.m_trio));
                v61 = v60;
            }

            v62 = v61;
        }

        const bool v63 = (Size == 4);
        bool v64;
        if (v63)
        {
            v64 = true;
        }
        else
        {
            v64 = false;
        }

        const bool v65 = (v64 == true);
        size_t v72;
        if (v65)
        {
            const bool v66 = (input.m_live.m_second == true);
            size_t v67;
            if (v66)
            {
                v67 = 357;
            }
            else
            {
                v67 = 333;
            }

            v72 = v67;
        }
        else
        {
            const bool v68 = (input.m_live.m_second == true);
            size_t v71;
            if (v68)
            {
                const size_t v69 = (static_cast<size_t>(192) + static_cast<size_t>(input.m_live.m_trio));
                v71 = v69;
            }
            else
            {
                const size_t v70 = (static_cast<size_t>(168) + static_cast<size_t>(input.m_live.m_trio));
                v71 = v70;
            }

            v72 = v71;
        }

        const bool v73 = (Size == 4);
        bool v74;
        if (v73)
        {
            v74 = true;
        }
        else
        {
            v74 = false;
        }

        const bool v75 = (v74 == true);
        size_t v82;
        if (v75)
        {
            const bool v76 = (input.m_live.m_second == true);
            size_t v77;
            if (v76)
            {
                v77 = 360;
            }
            else
            {
                v77 = 336;
            }

            v82 = v77;
        }
        else
        {
            const bool v78 = (input.m_live.m_second == true);
            size_t v81;
            if (v78)
            {
                const size_t v79 = (static_cast<size_t>(195) + static_cast<size_t>(input.m_live.m_trio));
                v81 = v79;
            }
            else
            {
                const size_t v80 = (static_cast<size_t>(171) + static_cast<size_t>(input.m_live.m_trio));
                v81 = v80;
            }

            v82 = v81;
        }

        const Vector v83 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v82]);
        const bool v84 = (Size == 4);
        bool v85;
        if (v84)
        {
            v85 = true;
        }
        else
        {
            v85 = false;
        }

        const bool v86 = (v85 == true);
        size_t v93;
        if (v86)
        {
            const bool v87 = (input.m_live.m_second == true);
            size_t v88;
            if (v87)
            {
                v88 = 363;
            }
            else
            {
                v88 = 339;
            }

            v93 = v88;
        }
        else
        {
            const bool v89 = (input.m_live.m_second == true);
            size_t v92;
            if (v89)
            {
                const size_t v90 = (static_cast<size_t>(198) + static_cast<size_t>(input.m_live.m_trio));
                v92 = v90;
            }
            else
            {
                const size_t v91 = (static_cast<size_t>(174) + static_cast<size_t>(input.m_live.m_trio));
                v92 = v91;
            }

            v93 = v92;
        }

        const bool v94 = (Size == 4);
        bool v95;
        if (v94)
        {
            v95 = true;
        }
        else
        {
            v95 = false;
        }

        const bool v96 = (v95 == true);
        size_t v103;
        if (v96)
        {
            const bool v97 = (input.m_live.m_second == true);
            size_t v98;
            if (v97)
            {
                v98 = 366;
            }
            else
            {
                v98 = 342;
            }

            v103 = v98;
        }
        else
        {
            const bool v99 = (input.m_live.m_second == true);
            size_t v102;
            if (v99)
            {
                const size_t v100 = (static_cast<size_t>(201) + static_cast<size_t>(input.m_live.m_trio));
                v102 = v100;
            }
            else
            {
                const size_t v101 = (static_cast<size_t>(177) + static_cast<size_t>(input.m_live.m_trio));
                v102 = v101;
            }

            v103 = v102;
        }

        const bool v104 = (Size == 4);
        bool v105;
        if (v104)
        {
            v105 = true;
        }
        else
        {
            v105 = false;
        }

        const bool v106 = (v105 == true);
        size_t v113;
        if (v106)
        {
            const bool v107 = (input.m_live.m_second == true);
            size_t v108;
            if (v107)
            {
                v108 = 369;
            }
            else
            {
                v108 = 345;
            }

            v113 = v108;
        }
        else
        {
            const bool v109 = (input.m_live.m_second == true);
            size_t v112;
            if (v109)
            {
                const size_t v110 = (static_cast<size_t>(204) + static_cast<size_t>(input.m_live.m_trio));
                v112 = v110;
            }
            else
            {
                const size_t v111 = (static_cast<size_t>(180) + static_cast<size_t>(input.m_live.m_trio));
                v112 = v111;
            }

            v113 = v112;
        }

        const bool v114 = (input.m_live.m_processor.m_size == 0);
        bool v115;
        if (v114)
        {
            v115 = true;
        }
        else
        {
            v115 = false;
        }

        const bool v116 = !v115;
        const bool v117 = (v116 == true);
        if (v117)
        {
            const Vector v118 = input.m_encoders.m_getValue[v72];
            state.m_amplitude = v118;
        }
        else
        {
        }

        const Vector v119 = (input.m_encoders.m_getValue[v103] * v0);
        const Vector v120 = input.m_encoders.m_getValue[v52];
        const Vector v121 = input.m_encoders.m_getValue[v62];
        const Vector v122 = input.m_encoders.m_getValue[v72];
        const Vector v123 = input.m_encoders.m_getValue[v93];
        const Vector v124 = input.m_encoders.m_getValue[v113];
        state.m_processor.m_spec.m_attackFrac = v120;
        state.m_processor.m_spec.m_mult = v42;
        state.m_processor.m_spec.m_shape = v121;
        state.m_processor.m_spec.m_amplitude = v122;
        state.m_processor.m_spec.m_center = v83;
        state.m_processor.m_spec.m_slope = v123;
        state.m_processor.m_spec.m_phaseShift = v119;
        state.m_processor.m_spec.m_shFade = v124;
        const size_t v125 = state.m_processor.m_core.m_size;
        const Vector v126 = state.m_processor.m_core.m_slope;
        const Vector v127 = state.m_processor.m_core.m_center;
        const bool v136 = (input.m_live.m_processor.m_size == v125);
        const bool v137 = !v136;
        bool v139;
        if (v137)
        {
            v139 = true;
        }
        else
        {
            const bool v138 = (input.m_encoders.m_getValue[v93] != v126);
            v139 = v138;
        }

        bool v141;
        if (v139)
        {
            v141 = true;
        }
        else
        {
            const bool v140 = (v83 != v127);
            v141 = v140;
        }

        const bool v142 = (v141 == true);
        if (v142)
        {
            const Vector v143 = Vector::Splat(static_cast<Number>(input.m_live.m_processor.m_size));
            const Vector v144 = (v83 * v143);
            const Vector v145 = (input.m_encoders.m_getValue[v93] * v143);
            const Vector v146 = Vector::IfLess(v145, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v145);
            const Vector v147 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v146);
            const Vector v148 = Vector::IfLess(v145, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v147);
            const size_t v149 = input.m_live.m_processor.m_size;
            [[maybe_unused]] Vector loop_v150;
            loop_v150 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            for (std::size_t v151 = 0; v151 < v149; ++v151)
            {
                const Vector v152 = Vector::Splat(static_cast<Number>(v151));
                const Vector v153 = (v152 - v144);
                const Vector v154 = v153.Abs();
                const Vector v155 = (v154 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v156 = (v154 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v157 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v155, v156, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v158 = (v157 * v148);
                const Vector v159 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v158);
                const Vector v160 = (v154 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v161 = (v154 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                const Vector v162 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v160, v161, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v163 = (v162 * v148);
                const Vector v164 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v163);
                const Vector v165 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v159, v164, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const bool v166 = (v151 == 0);
                const bool v167 = (v166 == true);
                Vector v169;
                if (v167)
                {
                    const Vector v168 = Vector::IfLess(v144, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v165);
                    v169 = v168;
                }
                else
                {
                    v169 = v165;
                }

                const size_t v170 = (static_cast<size_t>(input.m_live.m_processor.m_size) - static_cast<size_t>(1));
                const bool v171 = (v151 == v170);
                const bool v172 = (v171 == true);
                Vector v176;
                if (v172)
                {
                    const Vector v173 = Vector::Splat(static_cast<Number>(input.m_live.m_processor.m_size));
                    const Vector v174 = (v173 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
                    const Vector v175 = Vector::IfLess(v144, v174, v169, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                    v176 = v175;
                }
                else
                {
                    v176 = v169;
                }

                state.m_processor.m_core.m_weights[v151] = v176;
                const Vector v177 = (loop_v150 + v176);
                loop_v150 = v177;
            }

            const size_t v178 = input.m_live.m_processor.m_size;
            const Vector v179 = input.m_encoders.m_getValue[v93];
            const Vector v180 = loop_v150;
            state.m_processor.m_core.m_size = v178;
            state.m_processor.m_core.m_slope = v179;
            state.m_processor.m_core.m_center = v83;
            state.m_processor.m_core.m_totalWeight = v180;
        }
        else
        {
        }

        const Vector v181 = state.m_processor.m_spec.m_attackFrac;
        const Vector v182 = state.m_processor.m_spec.m_mult;
        const Vector v183 = state.m_processor.m_spec.m_shape;
        const Vector v184 = state.m_processor.m_spec.m_amplitude;
        const Vector v187 = state.m_processor.m_spec.m_phaseShift;
        const Vector v188 = state.m_processor.m_spec.m_shFade;
        const bool v189 = (input.m_live.m_processor.m_size == 0);
        const bool v190 = !v189;
        const bool v191 = (v190 == true);
        if (v191)
        {
            const Vector v192 = Vector::Splat(input.m_live.m_processor.m_clock.m_value.m_minWaveMultLimit);
            const Vector v193 = Vector::Splat(input.m_live.m_processor.m_clock.m_value.m_minWaveMultLimit);
            const Vector v194 = Vector::IfLess(v182, v192, v182, v193);
            const bool v195 = (v194 != v182);
            const bool v196 = (v195 == true);
            if (v196)
            {
                const Vector v197 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v181, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v181);
                const Vector v198 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v181, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v181);
                const Vector v199 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)), v197, v198, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)));
                const WideVector v200 = v187.template Convert<double>();
                const Vector v201 = v182.Floor();
                const Vector v202 = (v182 - v201);
                const Vector v203 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v202, v202, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v204 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v203);
                const Vector v205 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v206 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v207 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v205, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v206);
                const Vector v208 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v209 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v210 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v208, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v209);
                const Vector v211 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v207, v210, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v212 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v213 = (v212 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v214 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v215 = (v214 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v216 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v213, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v215);
                const Vector v217 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v218 = (v217 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v219 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v220 = (v219 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v221 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v218, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v220);
                const Vector v222 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v216, v221, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v223 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v211);
                const Vector v224 = (v211 - v222);
                const Vector v225 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v199);
                const Vector v226 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v199);
                const Vector v227 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v226);
                const bool v228 = (v222 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const size_t v229 = input.m_live.m_processor.m_size;
                [[maybe_unused]] Vector loop_v230;
                loop_v230 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                for (std::size_t v231 = 0; v231 < v229; ++v231)
                {
                    const Vector v243 = state.m_processor.m_core.m_weights[v231];
                    const bool v244 = (v243 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                    const bool v245 = !v244;
                    const bool v246 = (v245 == true);
                    Vector v298;
                    if (v246)
                    {
                        v298 = loop_v230;
                    }
                    else
                    {
                        const Vector v247 = Vector::Splat(input.m_live.m_processor.m_clock.m_value.m_waveMultLimits[v231]);
                        const Vector v248 = Vector::Splat(input.m_live.m_processor.m_clock.m_value.m_waveMultLimits[v231]);
                        const Vector v249 = Vector::IfLess(v182, v247, v182, v248);
                        const bool v250 = (v249 != v182);
                        const bool v251 = (v250 == true);
                        Vector v256;
                        Vector v257;
                        Vector v258;
                        Vector v259;
                        if (v251)
                        {
                            const Vector v252 = v249.Floor();
                            const Vector v253 = (v249 - v252);
                            const Vector v254 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v253, v253, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                            const Vector v255 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v254);
                            v256 = v249;
                            v257 = v252;
                            v258 = v253;
                            v259 = v255;
                        }
                        else
                        {
                            v256 = v182;
                            v257 = v201;
                            v258 = v202;
                            v259 = v204;
                        }

                        const double v260 = (input.m_live.m_processor.m_clock.m_value.m_masterPhase * input.m_live.m_processor.m_clock.m_value.m_cycleRatios[v231]);
                        const WideVector v261 = WideVector::Splat(v260);
                        const WideVector v262 = (v261 + v200);
                        const WideVector v263 = (v262 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v264 = (v261 + v200);
                        const WideVector v265 = (v264 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v266 = v265.Floor();
                        const WideVector v267 = (v263 - v266);
                        const Vector v268 = v267.template Convert<Number>();
                        const Vector v269 = (v268 * v256);
                        const Vector v270 = (v269 - v257);
                        const Vector v271 = (v270 * v259);
                        const Vector v272 = v269.Floor();
                        const Vector v273 = (v269 - v272);
                        const Vector v274 = Vector::IfLess(v257, v269, v271, v273);
                        const Vector v275 = Vector::IfLess(v257, v269, v258, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                        const Vector v276 = (v274 * v225);
                        const Vector v277 = (v274 - v199);
                        const Vector v278 = (v277 * v227);
                        const Vector v279 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v278);
                        const Vector v280 = Vector::IfLess(v199, v274, v279, v276);
                        const Vector v281 = Math4096::CosPiUnit(v280);
                        const Vector v282 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v281);
                        const Vector v283 = (v282 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                        const bool v284 = (v228 == true);
                        Vector v288;
                        if (v284)
                        {
                            const Vector v285 = Math4096::SatNegCosPiUnit(v280);
                            const Vector v286 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v285);
                            const Vector v287 = (v286 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            v288 = v287;
                        }
                        else
                        {
                            v288 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        }

                        const Vector v289 = (v280 * v223);
                        const Vector v290 = (v283 * v224);
                        const Vector v291 = (v289 + v290);
                        const Vector v292 = (v288 * v222);
                        const Vector v293 = (v291 + v292);
                        const Vector v294 = (v275 * v293);
                        state.m_processor.m_core.m_values[v231] = v294;
                        const Vector v295 = (v294 * v243);
                        const Vector v296 = (v295 * input.m_live.m_processor.m_signal.m_externalWeights.m_value[v231]);
                        const Vector v297 = (loop_v230 + v296);
                        v298 = v297;
                    }

                    loop_v230 = v298;
                }

                const Vector v302 = state.m_processor.m_core.m_totalWeight;
                const Vector v310 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v302, v302, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v311 = (loop_v230 / v310);
                const Number v318 = state.m_processor.m_core.m_holdAlpha;
                const Vector v319 = state.m_processor.m_core.m_heldValue;
                const Vector v320 = state.m_processor.m_core.m_heldOutput;
                const Vector v323 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_live.m_processor.m_signal.m_trig, v311, v319);
                const Vector v324 = Vector::Splat(v318);
                const Vector v325 = Vector::Splat(v318);
                const Vector v326 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v325);
                const Vector v327 = (v326 * v320);
                const Vector v328 = Vector::FusedMultiplyAdd(v324, v323, v327);
                const Vector v329 = (v328 * v188);
                const Vector v330 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v188);
                const Vector v331 = (v311 * v330);
                const Vector v332 = (v329 + v331);
                const Vector v333 = (v332 * v184);
                const Vector v334 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v184);
                const Vector v335 = (v334 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v336 = (v333 + v335);
                state.m_processor.m_core.m_heldValue = v323;
                state.m_processor.m_core.m_heldOutput = v328;
                state.m_processor.m_core.m_rawOutput = v332;
                state.m_processor.m_core.m_output = v336;
            }
            else
            {
                const Vector v337 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v181, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v181);
                const Vector v338 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v181, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffbe77p-24f : 0x1ff7ced916872bp-53)), v181);
                const Vector v339 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)), v337, v338, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)));
                const WideVector v340 = v187.template Convert<double>();
                const Vector v341 = v182.Floor();
                const Vector v342 = (v182 - v341);
                const Vector v343 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v342, v342, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v344 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v343);
                const Vector v345 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v346 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v347 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v345, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v346);
                const Vector v348 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v349 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v350 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v348, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v349);
                const Vector v351 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v347, v350, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v352 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v353 = (v352 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v354 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v355 = (v354 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v356 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v353, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v355);
                const Vector v357 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v358 = (v357 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v359 = (v183 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v360 = (v359 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v361 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v358, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v360);
                const Vector v362 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v356, v361, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const Vector v363 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v351);
                const Vector v364 = (v351 - v362);
                const Vector v365 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v339);
                const Vector v366 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v339);
                const Vector v367 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v366);
                const bool v368 = (v362 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                const size_t v369 = input.m_live.m_processor.m_size;
                [[maybe_unused]] Vector loop_v370;
                loop_v370 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                for (std::size_t v371 = 0; v371 < v369; ++v371)
                {
                    const Vector v383 = state.m_processor.m_core.m_weights[v371];
                    const bool v384 = (v383 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
                    const bool v385 = !v384;
                    const bool v386 = (v385 == true);
                    Vector v425;
                    if (v386)
                    {
                        v425 = loop_v370;
                    }
                    else
                    {
                        const double v387 = (input.m_live.m_processor.m_clock.m_value.m_masterPhase * input.m_live.m_processor.m_clock.m_value.m_cycleRatios[v371]);
                        const WideVector v388 = WideVector::Splat(v387);
                        const WideVector v389 = (v388 + v340);
                        const WideVector v390 = (v389 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v391 = (v388 + v340);
                        const WideVector v392 = (v391 + WideVector::Splat(0x18000000000000p-53));
                        const WideVector v393 = v392.Floor();
                        const WideVector v394 = (v390 - v393);
                        const Vector v395 = v394.template Convert<Number>();
                        const Vector v396 = (v395 * v182);
                        const Vector v397 = (v396 - v341);
                        const Vector v398 = (v397 * v344);
                        const Vector v399 = v396.Floor();
                        const Vector v400 = (v396 - v399);
                        const Vector v401 = Vector::IfLess(v341, v396, v398, v400);
                        const Vector v402 = Vector::IfLess(v341, v396, v342, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                        const Vector v403 = (v401 * v365);
                        const Vector v404 = (v401 - v339);
                        const Vector v405 = (v404 * v367);
                        const Vector v406 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v405);
                        const Vector v407 = Vector::IfLess(v339, v401, v406, v403);
                        const Vector v408 = Math4096::CosPiUnit(v407);
                        const Vector v409 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v408);
                        const Vector v410 = (v409 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                        const bool v411 = (v368 == true);
                        Vector v415;
                        if (v411)
                        {
                            const Vector v412 = Math4096::SatNegCosPiUnit(v407);
                            const Vector v413 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v412);
                            const Vector v414 = (v413 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            v415 = v414;
                        }
                        else
                        {
                            v415 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        }

                        const Vector v416 = (v407 * v363);
                        const Vector v417 = (v410 * v364);
                        const Vector v418 = (v416 + v417);
                        const Vector v419 = (v415 * v362);
                        const Vector v420 = (v418 + v419);
                        const Vector v421 = (v402 * v420);
                        state.m_processor.m_core.m_values[v371] = v421;
                        const Vector v422 = (v421 * v383);
                        const Vector v423 = (v422 * input.m_live.m_processor.m_signal.m_externalWeights.m_value[v371]);
                        const Vector v424 = (loop_v370 + v423);
                        v425 = v424;
                    }

                    loop_v370 = v425;
                }

                const Vector v429 = state.m_processor.m_core.m_totalWeight;
                const Vector v437 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v429, v429, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v438 = (loop_v370 / v437);
                const Number v445 = state.m_processor.m_core.m_holdAlpha;
                const Vector v446 = state.m_processor.m_core.m_heldValue;
                const Vector v447 = state.m_processor.m_core.m_heldOutput;
                const Vector v450 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_live.m_processor.m_signal.m_trig, v438, v446);
                const Vector v451 = Vector::Splat(v445);
                const Vector v452 = Vector::Splat(v445);
                const Vector v453 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v452);
                const Vector v454 = (v453 * v447);
                const Vector v455 = Vector::FusedMultiplyAdd(v451, v450, v454);
                const Vector v456 = (v455 * v188);
                const Vector v457 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v188);
                const Vector v458 = (v438 * v457);
                const Vector v459 = (v456 + v458);
                const Vector v460 = (v459 * v184);
                const Vector v461 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v184);
                const Vector v462 = (v461 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v463 = (v460 + v462);
                state.m_processor.m_core.m_heldValue = v450;
                state.m_processor.m_core.m_heldOutput = v455;
                state.m_processor.m_core.m_rawOutput = v459;
                state.m_processor.m_core.m_output = v463;
            }

        }
        else
        {
        }

        const Vector v473 = state.m_processor.m_core.m_rawOutput;
        const Vector v474 = state.m_processor.m_core.m_output;
        Output output;
        output.m_raw = v473;
        output.m_sample = v474;
        return output;
    }

};
