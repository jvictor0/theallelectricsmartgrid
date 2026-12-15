#pragma once

// Generated from DSP.SourceMixer.runBank. Do not edit.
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
struct SourceMixerModule
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            struct m_sources_Element
            {
                struct
                {
                    struct
                    {
                        struct
                        {
                            Vector m_k;
                            Vector m_a1;
                            Vector m_a2;
                            Vector m_a3;
                            Vector m_ic1;
                            Vector m_ic2;
                        } m_highPass;

                        struct
                        {
                            Vector m_k;
                            Vector m_a1;
                            Vector m_a2;
                            Vector m_a3;
                            Vector m_ic1;
                            Vector m_ic2;
                        } m_lowPass;

                        struct
                        {
                            Vector m_previous;
                            Vector m_mapped;
                        } m_highQ;

                        struct
                        {
                            Vector m_previous;
                            Vector m_mapped;
                        } m_lowQ;

                        struct
                        {
                            Vector m_previous;
                            Vector m_mapped;
                        } m_gain;

                    } m_strip;

                    Vector m_minimum;
                    struct
                    {
                        Vector m_previous;
                        Vector m_mapped;
                    } m_highPass;

                    struct
                    {
                        Vector m_previous;
                        Vector m_mapped;
                    } m_lowPass;

                } m_state;

            };

            std::array<m_sources_Element, 4> m_sources;
        } m_processor;

    };

    template<typename EncoderReader>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            std::array<Vector, 4> m_samples;
        } m_live;

    };

    struct Output
    {
        struct
        {
            Vector m_preFilter;
            Vector m_postFilter;
        } m_first;

        struct
        {
            Vector m_preFilter;
            Vector m_postFilter;
        } m_second;

        struct
        {
            Vector m_preFilter;
            Vector m_postFilter;
        } m_third;

        struct
        {
            Vector m_preFilter;
            Vector m_postFilter;
        } m_fourth;

    };

    template<typename EncoderReader>
    static Output Process(State& state, [[maybe_unused]] const Input<EncoderReader>& input)
    {
        const size_t v0 = (static_cast<size_t>(9) * static_cast<size_t>(0));
        const size_t v1 = (static_cast<size_t>(423) + static_cast<size_t>(v0));
        const bool v2 = (state.m_processor.m_sources[0].m_state.m_highPass.m_previous != input.m_encoders.m_getValue[v1]);
        const bool v3 = (v2 == true);
        Vector v13;
        if (v3)
        {
            const size_t v4 = (static_cast<size_t>(9) * static_cast<size_t>(0));
            const size_t v5 = (static_cast<size_t>(423) + static_cast<size_t>(v4));
            const Vector v6 = (input.m_encoders.m_getValue[v5] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f73dap-20f : 0x13ee7b471b3a95p-49)));
            const Vector v7 = v6.Exp2();
            const Vector v8 = (v7 * state.m_processor.m_sources[0].m_state.m_minimum);
            const size_t v9 = (static_cast<size_t>(9) * static_cast<size_t>(0));
            const size_t v10 = (static_cast<size_t>(423) + static_cast<size_t>(v9));
            const Vector v11 = input.m_encoders.m_getValue[v10];
            state.m_processor.m_sources[0].m_state.m_highPass.m_previous = v11;
            state.m_processor.m_sources[0].m_state.m_highPass.m_mapped = v8;
            v13 = v8;
        }
        else
        {
            const Vector v12 = state.m_processor.m_sources[0].m_state.m_highPass.m_mapped;
            v13 = v12;
        }

        const size_t v14 = (static_cast<size_t>(9) * static_cast<size_t>(0));
        const size_t v15 = (static_cast<size_t>(426) + static_cast<size_t>(v14));
        const bool v16 = (state.m_processor.m_sources[0].m_state.m_lowPass.m_previous != input.m_encoders.m_getValue[v15]);
        const bool v17 = (v16 == true);
        Vector v27;
        if (v17)
        {
            const size_t v18 = (static_cast<size_t>(9) * static_cast<size_t>(0));
            const size_t v19 = (static_cast<size_t>(426) + static_cast<size_t>(v18));
            const Vector v20 = (input.m_encoders.m_getValue[v19] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f73dap-20f : 0x13ee7b471b3a95p-49)));
            const Vector v21 = v20.Exp2();
            const Vector v22 = (v21 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const size_t v23 = (static_cast<size_t>(9) * static_cast<size_t>(0));
            const size_t v24 = (static_cast<size_t>(426) + static_cast<size_t>(v23));
            const Vector v25 = input.m_encoders.m_getValue[v24];
            state.m_processor.m_sources[0].m_state.m_lowPass.m_previous = v25;
            state.m_processor.m_sources[0].m_state.m_lowPass.m_mapped = v22;
            v27 = v22;
        }
        else
        {
            const Vector v26 = state.m_processor.m_sources[0].m_state.m_lowPass.m_mapped;
            v27 = v26;
        }

        const size_t v28 = (static_cast<size_t>(9) * static_cast<size_t>(0));
        const size_t v29 = (static_cast<size_t>(429) + static_cast<size_t>(v28));
        const bool v30 = (state.m_processor.m_sources[0].m_state.m_strip.m_gain.m_previous != input.m_encoders.m_getValue[v29]);
        const bool v31 = (v30 == true);
        [[maybe_unused]] Vector v43;
        if (v31)
        {
            const size_t v32 = (static_cast<size_t>(9) * static_cast<size_t>(0));
            const size_t v33 = (static_cast<size_t>(429) + static_cast<size_t>(v32));
            const Vector v34 = (input.m_encoders.m_getValue[v33] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
            const Vector v35 = v34.Exp2();
            const Vector v36 = (v35 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v38 = (v36 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe00000p-21f : 0x1c000000000000p-50)));
            const size_t v39 = (static_cast<size_t>(9) * static_cast<size_t>(0));
            const size_t v40 = (static_cast<size_t>(429) + static_cast<size_t>(v39));
            const Vector v41 = input.m_encoders.m_getValue[v40];
            state.m_processor.m_sources[0].m_state.m_strip.m_gain.m_previous = v41;
            state.m_processor.m_sources[0].m_state.m_strip.m_gain.m_mapped = v38;
            v43 = v38;
        }
        else
        {
            const Vector v42 = state.m_processor.m_sources[0].m_state.m_strip.m_gain.m_mapped;
            v43 = v42;
        }

        const Vector v44 = Vector::IfLess(v13, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v13, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v45 = (v13 * v27);
        const Vector v46 = (v13 * v27);
        const Vector v47 = Vector::IfLess(v45, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v46, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const size_t v48 = (static_cast<size_t>(9) * static_cast<size_t>(1));
        const size_t v49 = (static_cast<size_t>(423) + static_cast<size_t>(v48));
        const bool v50 = (state.m_processor.m_sources[1].m_state.m_highPass.m_previous != input.m_encoders.m_getValue[v49]);
        const bool v51 = (v50 == true);
        Vector v61;
        if (v51)
        {
            const size_t v52 = (static_cast<size_t>(9) * static_cast<size_t>(1));
            const size_t v53 = (static_cast<size_t>(423) + static_cast<size_t>(v52));
            const Vector v54 = (input.m_encoders.m_getValue[v53] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f73dap-20f : 0x13ee7b471b3a95p-49)));
            const Vector v55 = v54.Exp2();
            const Vector v56 = (v55 * state.m_processor.m_sources[1].m_state.m_minimum);
            const size_t v57 = (static_cast<size_t>(9) * static_cast<size_t>(1));
            const size_t v58 = (static_cast<size_t>(423) + static_cast<size_t>(v57));
            const Vector v59 = input.m_encoders.m_getValue[v58];
            state.m_processor.m_sources[1].m_state.m_highPass.m_previous = v59;
            state.m_processor.m_sources[1].m_state.m_highPass.m_mapped = v56;
            v61 = v56;
        }
        else
        {
            const Vector v60 = state.m_processor.m_sources[1].m_state.m_highPass.m_mapped;
            v61 = v60;
        }

        const size_t v62 = (static_cast<size_t>(9) * static_cast<size_t>(1));
        const size_t v63 = (static_cast<size_t>(426) + static_cast<size_t>(v62));
        const bool v64 = (state.m_processor.m_sources[1].m_state.m_lowPass.m_previous != input.m_encoders.m_getValue[v63]);
        const bool v65 = (v64 == true);
        Vector v75;
        if (v65)
        {
            const size_t v66 = (static_cast<size_t>(9) * static_cast<size_t>(1));
            const size_t v67 = (static_cast<size_t>(426) + static_cast<size_t>(v66));
            const Vector v68 = (input.m_encoders.m_getValue[v67] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f73dap-20f : 0x13ee7b471b3a95p-49)));
            const Vector v69 = v68.Exp2();
            const Vector v70 = (v69 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const size_t v71 = (static_cast<size_t>(9) * static_cast<size_t>(1));
            const size_t v72 = (static_cast<size_t>(426) + static_cast<size_t>(v71));
            const Vector v73 = input.m_encoders.m_getValue[v72];
            state.m_processor.m_sources[1].m_state.m_lowPass.m_previous = v73;
            state.m_processor.m_sources[1].m_state.m_lowPass.m_mapped = v70;
            v75 = v70;
        }
        else
        {
            const Vector v74 = state.m_processor.m_sources[1].m_state.m_lowPass.m_mapped;
            v75 = v74;
        }

        const size_t v76 = (static_cast<size_t>(9) * static_cast<size_t>(1));
        const size_t v77 = (static_cast<size_t>(429) + static_cast<size_t>(v76));
        const bool v78 = (state.m_processor.m_sources[1].m_state.m_strip.m_gain.m_previous != input.m_encoders.m_getValue[v77]);
        const bool v79 = (v78 == true);
        [[maybe_unused]] Vector v91;
        if (v79)
        {
            const size_t v80 = (static_cast<size_t>(9) * static_cast<size_t>(1));
            const size_t v81 = (static_cast<size_t>(429) + static_cast<size_t>(v80));
            const Vector v82 = (input.m_encoders.m_getValue[v81] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
            const Vector v83 = v82.Exp2();
            const Vector v84 = (v83 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v86 = (v84 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe00000p-21f : 0x1c000000000000p-50)));
            const size_t v87 = (static_cast<size_t>(9) * static_cast<size_t>(1));
            const size_t v88 = (static_cast<size_t>(429) + static_cast<size_t>(v87));
            const Vector v89 = input.m_encoders.m_getValue[v88];
            state.m_processor.m_sources[1].m_state.m_strip.m_gain.m_previous = v89;
            state.m_processor.m_sources[1].m_state.m_strip.m_gain.m_mapped = v86;
            v91 = v86;
        }
        else
        {
            const Vector v90 = state.m_processor.m_sources[1].m_state.m_strip.m_gain.m_mapped;
            v91 = v90;
        }

        const Vector v92 = Vector::IfLess(v61, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v61, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v93 = (v61 * v75);
        const Vector v94 = (v61 * v75);
        const Vector v95 = Vector::IfLess(v93, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v94, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const size_t v96 = (static_cast<size_t>(9) * static_cast<size_t>(2));
        const size_t v97 = (static_cast<size_t>(423) + static_cast<size_t>(v96));
        const bool v98 = (state.m_processor.m_sources[2].m_state.m_highPass.m_previous != input.m_encoders.m_getValue[v97]);
        const bool v99 = (v98 == true);
        Vector v109;
        if (v99)
        {
            const size_t v100 = (static_cast<size_t>(9) * static_cast<size_t>(2));
            const size_t v101 = (static_cast<size_t>(423) + static_cast<size_t>(v100));
            const Vector v102 = (input.m_encoders.m_getValue[v101] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f73dap-20f : 0x13ee7b471b3a95p-49)));
            const Vector v103 = v102.Exp2();
            const Vector v104 = (v103 * state.m_processor.m_sources[2].m_state.m_minimum);
            const size_t v105 = (static_cast<size_t>(9) * static_cast<size_t>(2));
            const size_t v106 = (static_cast<size_t>(423) + static_cast<size_t>(v105));
            const Vector v107 = input.m_encoders.m_getValue[v106];
            state.m_processor.m_sources[2].m_state.m_highPass.m_previous = v107;
            state.m_processor.m_sources[2].m_state.m_highPass.m_mapped = v104;
            v109 = v104;
        }
        else
        {
            const Vector v108 = state.m_processor.m_sources[2].m_state.m_highPass.m_mapped;
            v109 = v108;
        }

        const size_t v110 = (static_cast<size_t>(9) * static_cast<size_t>(2));
        const size_t v111 = (static_cast<size_t>(426) + static_cast<size_t>(v110));
        const bool v112 = (state.m_processor.m_sources[2].m_state.m_lowPass.m_previous != input.m_encoders.m_getValue[v111]);
        const bool v113 = (v112 == true);
        Vector v123;
        if (v113)
        {
            const size_t v114 = (static_cast<size_t>(9) * static_cast<size_t>(2));
            const size_t v115 = (static_cast<size_t>(426) + static_cast<size_t>(v114));
            const Vector v116 = (input.m_encoders.m_getValue[v115] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f73dap-20f : 0x13ee7b471b3a95p-49)));
            const Vector v117 = v116.Exp2();
            const Vector v118 = (v117 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const size_t v119 = (static_cast<size_t>(9) * static_cast<size_t>(2));
            const size_t v120 = (static_cast<size_t>(426) + static_cast<size_t>(v119));
            const Vector v121 = input.m_encoders.m_getValue[v120];
            state.m_processor.m_sources[2].m_state.m_lowPass.m_previous = v121;
            state.m_processor.m_sources[2].m_state.m_lowPass.m_mapped = v118;
            v123 = v118;
        }
        else
        {
            const Vector v122 = state.m_processor.m_sources[2].m_state.m_lowPass.m_mapped;
            v123 = v122;
        }

        const size_t v124 = (static_cast<size_t>(9) * static_cast<size_t>(2));
        const size_t v125 = (static_cast<size_t>(429) + static_cast<size_t>(v124));
        const bool v126 = (state.m_processor.m_sources[2].m_state.m_strip.m_gain.m_previous != input.m_encoders.m_getValue[v125]);
        const bool v127 = (v126 == true);
        [[maybe_unused]] Vector v139;
        if (v127)
        {
            const size_t v128 = (static_cast<size_t>(9) * static_cast<size_t>(2));
            const size_t v129 = (static_cast<size_t>(429) + static_cast<size_t>(v128));
            const Vector v130 = (input.m_encoders.m_getValue[v129] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
            const Vector v131 = v130.Exp2();
            const Vector v132 = (v131 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v134 = (v132 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe00000p-21f : 0x1c000000000000p-50)));
            const size_t v135 = (static_cast<size_t>(9) * static_cast<size_t>(2));
            const size_t v136 = (static_cast<size_t>(429) + static_cast<size_t>(v135));
            const Vector v137 = input.m_encoders.m_getValue[v136];
            state.m_processor.m_sources[2].m_state.m_strip.m_gain.m_previous = v137;
            state.m_processor.m_sources[2].m_state.m_strip.m_gain.m_mapped = v134;
            v139 = v134;
        }
        else
        {
            const Vector v138 = state.m_processor.m_sources[2].m_state.m_strip.m_gain.m_mapped;
            v139 = v138;
        }

        const Vector v140 = Vector::IfLess(v109, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v109, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v141 = (v109 * v123);
        const Vector v142 = (v109 * v123);
        const Vector v143 = Vector::IfLess(v141, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v142, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const size_t v144 = (static_cast<size_t>(9) * static_cast<size_t>(3));
        const size_t v145 = (static_cast<size_t>(423) + static_cast<size_t>(v144));
        const bool v146 = (state.m_processor.m_sources[3].m_state.m_highPass.m_previous != input.m_encoders.m_getValue[v145]);
        const bool v147 = (v146 == true);
        Vector v157;
        if (v147)
        {
            const size_t v148 = (static_cast<size_t>(9) * static_cast<size_t>(3));
            const size_t v149 = (static_cast<size_t>(423) + static_cast<size_t>(v148));
            const Vector v150 = (input.m_encoders.m_getValue[v149] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f73dap-20f : 0x13ee7b471b3a95p-49)));
            const Vector v151 = v150.Exp2();
            const Vector v152 = (v151 * state.m_processor.m_sources[3].m_state.m_minimum);
            const size_t v153 = (static_cast<size_t>(9) * static_cast<size_t>(3));
            const size_t v154 = (static_cast<size_t>(423) + static_cast<size_t>(v153));
            const Vector v155 = input.m_encoders.m_getValue[v154];
            state.m_processor.m_sources[3].m_state.m_highPass.m_previous = v155;
            state.m_processor.m_sources[3].m_state.m_highPass.m_mapped = v152;
            v157 = v152;
        }
        else
        {
            const Vector v156 = state.m_processor.m_sources[3].m_state.m_highPass.m_mapped;
            v157 = v156;
        }

        const size_t v158 = (static_cast<size_t>(9) * static_cast<size_t>(3));
        const size_t v159 = (static_cast<size_t>(426) + static_cast<size_t>(v158));
        const bool v160 = (state.m_processor.m_sources[3].m_state.m_lowPass.m_previous != input.m_encoders.m_getValue[v159]);
        const bool v161 = (v160 == true);
        Vector v171;
        if (v161)
        {
            const size_t v162 = (static_cast<size_t>(9) * static_cast<size_t>(3));
            const size_t v163 = (static_cast<size_t>(426) + static_cast<size_t>(v162));
            const Vector v164 = (input.m_encoders.m_getValue[v163] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f73dap-20f : 0x13ee7b471b3a95p-49)));
            const Vector v165 = v164.Exp2();
            const Vector v166 = (v165 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const size_t v167 = (static_cast<size_t>(9) * static_cast<size_t>(3));
            const size_t v168 = (static_cast<size_t>(426) + static_cast<size_t>(v167));
            const Vector v169 = input.m_encoders.m_getValue[v168];
            state.m_processor.m_sources[3].m_state.m_lowPass.m_previous = v169;
            state.m_processor.m_sources[3].m_state.m_lowPass.m_mapped = v166;
            v171 = v166;
        }
        else
        {
            const Vector v170 = state.m_processor.m_sources[3].m_state.m_lowPass.m_mapped;
            v171 = v170;
        }

        const size_t v172 = (static_cast<size_t>(9) * static_cast<size_t>(3));
        const size_t v173 = (static_cast<size_t>(429) + static_cast<size_t>(v172));
        const bool v174 = (state.m_processor.m_sources[3].m_state.m_strip.m_gain.m_previous != input.m_encoders.m_getValue[v173]);
        const bool v175 = (v174 == true);
        [[maybe_unused]] Vector v187;
        if (v175)
        {
            const size_t v176 = (static_cast<size_t>(9) * static_cast<size_t>(3));
            const size_t v177 = (static_cast<size_t>(429) + static_cast<size_t>(v176));
            const Vector v178 = (input.m_encoders.m_getValue[v177] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
            const Vector v179 = v178.Exp2();
            const Vector v180 = (v179 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v182 = (v180 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe00000p-21f : 0x1c000000000000p-50)));
            const size_t v183 = (static_cast<size_t>(9) * static_cast<size_t>(3));
            const size_t v184 = (static_cast<size_t>(429) + static_cast<size_t>(v183));
            const Vector v185 = input.m_encoders.m_getValue[v184];
            state.m_processor.m_sources[3].m_state.m_strip.m_gain.m_previous = v185;
            state.m_processor.m_sources[3].m_state.m_strip.m_gain.m_mapped = v182;
            v187 = v182;
        }
        else
        {
            const Vector v186 = state.m_processor.m_sources[3].m_state.m_strip.m_gain.m_mapped;
            v187 = v186;
        }

        const Vector v188 = Vector::IfLess(v157, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v157, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v189 = (v157 * v171);
        const Vector v190 = (v157 * v171);
        const Vector v191 = Vector::IfLess(v189, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v190, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const bool v192 = (state.m_processor.m_sources[0].m_state.m_strip.m_highQ.m_previous != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v193 = (v192 == true);
        Vector v199;
        if (v193)
        {
            const Vector v195 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)).Exp2();
            const Vector v196 = (v195 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v197 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_processor.m_sources[0].m_state.m_strip.m_highQ.m_previous = v197;
            state.m_processor.m_sources[0].m_state.m_strip.m_highQ.m_mapped = v196;
            v199 = v196;
        }
        else
        {
            const Vector v198 = state.m_processor.m_sources[0].m_state.m_strip.m_highQ.m_mapped;
            v199 = v198;
        }

        const Vector v200 = Math4096::TanPi(v44);
        const Vector v201 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v199);
        const Vector v206 = (v200 + v201);
        const Vector v207 = Vector::FusedMultiplyAdd(v200, v206, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v208 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v207);
        const Vector v210 = (v200 + v201);
        const Vector v211 = Vector::FusedMultiplyAdd(v200, v210, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v212 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v211);
        const Vector v213 = (v200 * v212);
        const Vector v214 = (v200 + v201);
        const Vector v215 = Vector::FusedMultiplyAdd(v200, v214, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v216 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v215);
        const Vector v217 = (v200 * v216);
        const Vector v218 = (v200 * v217);
        state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_k = v201;
        state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_a1 = v208;
        state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_a2 = v213;
        state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_a3 = v218;
        const bool v227 = (state.m_processor.m_sources[0].m_state.m_strip.m_lowQ.m_previous != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v228 = (v227 == true);
        Vector v234;
        if (v228)
        {
            const Vector v230 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)).Exp2();
            const Vector v231 = (v230 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v232 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_processor.m_sources[0].m_state.m_strip.m_lowQ.m_previous = v232;
            state.m_processor.m_sources[0].m_state.m_strip.m_lowQ.m_mapped = v231;
            v234 = v231;
        }
        else
        {
            const Vector v233 = state.m_processor.m_sources[0].m_state.m_strip.m_lowQ.m_mapped;
            v234 = v233;
        }

        const Vector v235 = Math4096::TanPi(v47);
        const Vector v236 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v234);
        const Vector v241 = (v235 + v236);
        const Vector v242 = Vector::FusedMultiplyAdd(v235, v241, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v243 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v242);
        const Vector v245 = (v235 + v236);
        const Vector v246 = Vector::FusedMultiplyAdd(v235, v245, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v247 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v246);
        const Vector v248 = (v235 * v247);
        const Vector v249 = (v235 + v236);
        const Vector v250 = Vector::FusedMultiplyAdd(v235, v249, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v251 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v250);
        const Vector v252 = (v235 * v251);
        const Vector v253 = (v235 * v252);
        state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_k = v236;
        state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_a1 = v243;
        state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_a2 = v248;
        state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_a3 = v253;
        const bool v262 = (state.m_processor.m_sources[1].m_state.m_strip.m_highQ.m_previous != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v263 = (v262 == true);
        Vector v269;
        if (v263)
        {
            const Vector v265 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)).Exp2();
            const Vector v266 = (v265 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v267 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_processor.m_sources[1].m_state.m_strip.m_highQ.m_previous = v267;
            state.m_processor.m_sources[1].m_state.m_strip.m_highQ.m_mapped = v266;
            v269 = v266;
        }
        else
        {
            const Vector v268 = state.m_processor.m_sources[1].m_state.m_strip.m_highQ.m_mapped;
            v269 = v268;
        }

        const Vector v270 = Math4096::TanPi(v92);
        const Vector v271 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v269);
        const Vector v276 = (v270 + v271);
        const Vector v277 = Vector::FusedMultiplyAdd(v270, v276, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v278 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v277);
        const Vector v280 = (v270 + v271);
        const Vector v281 = Vector::FusedMultiplyAdd(v270, v280, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v282 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v281);
        const Vector v283 = (v270 * v282);
        const Vector v284 = (v270 + v271);
        const Vector v285 = Vector::FusedMultiplyAdd(v270, v284, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v286 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v285);
        const Vector v287 = (v270 * v286);
        const Vector v288 = (v270 * v287);
        state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_k = v271;
        state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_a1 = v278;
        state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_a2 = v283;
        state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_a3 = v288;
        const bool v297 = (state.m_processor.m_sources[1].m_state.m_strip.m_lowQ.m_previous != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v298 = (v297 == true);
        Vector v304;
        if (v298)
        {
            const Vector v300 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)).Exp2();
            const Vector v301 = (v300 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v302 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_processor.m_sources[1].m_state.m_strip.m_lowQ.m_previous = v302;
            state.m_processor.m_sources[1].m_state.m_strip.m_lowQ.m_mapped = v301;
            v304 = v301;
        }
        else
        {
            const Vector v303 = state.m_processor.m_sources[1].m_state.m_strip.m_lowQ.m_mapped;
            v304 = v303;
        }

        const Vector v305 = Math4096::TanPi(v95);
        const Vector v306 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v304);
        const Vector v311 = (v305 + v306);
        const Vector v312 = Vector::FusedMultiplyAdd(v305, v311, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v313 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v312);
        const Vector v315 = (v305 + v306);
        const Vector v316 = Vector::FusedMultiplyAdd(v305, v315, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v317 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v316);
        const Vector v318 = (v305 * v317);
        const Vector v319 = (v305 + v306);
        const Vector v320 = Vector::FusedMultiplyAdd(v305, v319, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v321 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v320);
        const Vector v322 = (v305 * v321);
        const Vector v323 = (v305 * v322);
        state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_k = v306;
        state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_a1 = v313;
        state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_a2 = v318;
        state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_a3 = v323;
        const bool v332 = (state.m_processor.m_sources[2].m_state.m_strip.m_highQ.m_previous != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v333 = (v332 == true);
        Vector v339;
        if (v333)
        {
            const Vector v335 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)).Exp2();
            const Vector v336 = (v335 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v337 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_processor.m_sources[2].m_state.m_strip.m_highQ.m_previous = v337;
            state.m_processor.m_sources[2].m_state.m_strip.m_highQ.m_mapped = v336;
            v339 = v336;
        }
        else
        {
            const Vector v338 = state.m_processor.m_sources[2].m_state.m_strip.m_highQ.m_mapped;
            v339 = v338;
        }

        const Vector v340 = Math4096::TanPi(v140);
        const Vector v341 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v339);
        const Vector v346 = (v340 + v341);
        const Vector v347 = Vector::FusedMultiplyAdd(v340, v346, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v348 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v347);
        const Vector v350 = (v340 + v341);
        const Vector v351 = Vector::FusedMultiplyAdd(v340, v350, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v352 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v351);
        const Vector v353 = (v340 * v352);
        const Vector v354 = (v340 + v341);
        const Vector v355 = Vector::FusedMultiplyAdd(v340, v354, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v356 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v355);
        const Vector v357 = (v340 * v356);
        const Vector v358 = (v340 * v357);
        state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_k = v341;
        state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_a1 = v348;
        state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_a2 = v353;
        state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_a3 = v358;
        const bool v367 = (state.m_processor.m_sources[2].m_state.m_strip.m_lowQ.m_previous != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v368 = (v367 == true);
        Vector v374;
        if (v368)
        {
            const Vector v370 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)).Exp2();
            const Vector v371 = (v370 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v372 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_processor.m_sources[2].m_state.m_strip.m_lowQ.m_previous = v372;
            state.m_processor.m_sources[2].m_state.m_strip.m_lowQ.m_mapped = v371;
            v374 = v371;
        }
        else
        {
            const Vector v373 = state.m_processor.m_sources[2].m_state.m_strip.m_lowQ.m_mapped;
            v374 = v373;
        }

        const Vector v375 = Math4096::TanPi(v143);
        const Vector v376 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v374);
        const Vector v381 = (v375 + v376);
        const Vector v382 = Vector::FusedMultiplyAdd(v375, v381, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v383 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v382);
        const Vector v385 = (v375 + v376);
        const Vector v386 = Vector::FusedMultiplyAdd(v375, v385, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v387 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v386);
        const Vector v388 = (v375 * v387);
        const Vector v389 = (v375 + v376);
        const Vector v390 = Vector::FusedMultiplyAdd(v375, v389, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v391 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v390);
        const Vector v392 = (v375 * v391);
        const Vector v393 = (v375 * v392);
        state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_k = v376;
        state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_a1 = v383;
        state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_a2 = v388;
        state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_a3 = v393;
        const bool v402 = (state.m_processor.m_sources[3].m_state.m_strip.m_highQ.m_previous != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v403 = (v402 == true);
        Vector v409;
        if (v403)
        {
            const Vector v405 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)).Exp2();
            const Vector v406 = (v405 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v407 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_processor.m_sources[3].m_state.m_strip.m_highQ.m_previous = v407;
            state.m_processor.m_sources[3].m_state.m_strip.m_highQ.m_mapped = v406;
            v409 = v406;
        }
        else
        {
            const Vector v408 = state.m_processor.m_sources[3].m_state.m_strip.m_highQ.m_mapped;
            v409 = v408;
        }

        const Vector v410 = Math4096::TanPi(v188);
        const Vector v411 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v409);
        const Vector v416 = (v410 + v411);
        const Vector v417 = Vector::FusedMultiplyAdd(v410, v416, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v418 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v417);
        const Vector v420 = (v410 + v411);
        const Vector v421 = Vector::FusedMultiplyAdd(v410, v420, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v422 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v421);
        const Vector v423 = (v410 * v422);
        const Vector v424 = (v410 + v411);
        const Vector v425 = Vector::FusedMultiplyAdd(v410, v424, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v426 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v425);
        const Vector v427 = (v410 * v426);
        const Vector v428 = (v410 * v427);
        state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_k = v411;
        state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_a1 = v418;
        state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_a2 = v423;
        state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_a3 = v428;
        const bool v437 = (state.m_processor.m_sources[3].m_state.m_strip.m_lowQ.m_previous != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v438 = (v437 == true);
        Vector v444;
        if (v438)
        {
            const Vector v440 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)).Exp2();
            const Vector v441 = (v440 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v442 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_processor.m_sources[3].m_state.m_strip.m_lowQ.m_previous = v442;
            state.m_processor.m_sources[3].m_state.m_strip.m_lowQ.m_mapped = v441;
            v444 = v441;
        }
        else
        {
            const Vector v443 = state.m_processor.m_sources[3].m_state.m_strip.m_lowQ.m_mapped;
            v444 = v443;
        }

        const Vector v445 = Math4096::TanPi(v191);
        const Vector v446 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v444);
        const Vector v451 = (v445 + v446);
        const Vector v452 = Vector::FusedMultiplyAdd(v445, v451, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v453 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v452);
        const Vector v455 = (v445 + v446);
        const Vector v456 = Vector::FusedMultiplyAdd(v445, v455, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v457 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v456);
        const Vector v458 = (v445 * v457);
        const Vector v459 = (v445 + v446);
        const Vector v460 = Vector::FusedMultiplyAdd(v445, v459, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v461 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v460);
        const Vector v462 = (v445 * v461);
        const Vector v463 = (v445 * v462);
        state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_k = v446;
        state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_a1 = v453;
        state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_a2 = v458;
        state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_a3 = v463;
        const Vector v472 = state.m_processor.m_sources[0].m_state.m_strip.m_gain.m_mapped;
        const Vector v473 = (input.m_live.m_samples[0] * v472);
        const Vector v474 = (v473 - state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_ic2);
        const Vector v475 = (state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_a1 * state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_ic1);
        const Vector v476 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_a2, v474, v475);
        const Vector v477 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_a2, state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_ic1, state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_ic2);
        const Vector v478 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_a3, v474, v477);
        const Vector v482 = (-state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_ic1);
        const Vector v483 = Vector::FusedMultiplyAdd(v476, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v482);
        const Vector v484 = (-state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_ic2);
        const Vector v485 = Vector::FusedMultiplyAdd(v478, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v484);
        state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_ic1 = v483;
        state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_ic2 = v485;
        const Vector v490 = (v478 - state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_ic2);
        const Vector v491 = (state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_a1 * state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_ic1);
        const Vector v492 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_a2, v490, v491);
        const Vector v493 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_a2, state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_ic1, state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_ic2);
        const Vector v494 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_a3, v490, v493);
        const Vector v495 = (-state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_k);
        const Vector v496 = Vector::FusedMultiplyAdd(v495, v492, v478);
        const Vector v497 = (v496 - v494);
        const Vector v498 = (-state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_ic1);
        const Vector v499 = Vector::FusedMultiplyAdd(v492, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v498);
        const Vector v500 = (-state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_ic2);
        const Vector v501 = Vector::FusedMultiplyAdd(v494, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v500);
        state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_ic1 = v499;
        state.m_processor.m_sources[0].m_state.m_strip.m_highPass.m_ic2 = v501;
        const Vector v506 = state.m_processor.m_sources[1].m_state.m_strip.m_gain.m_mapped;
        const Vector v507 = (input.m_live.m_samples[1] * v506);
        const Vector v508 = (v507 - state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_ic2);
        const Vector v509 = (state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_a1 * state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_ic1);
        const Vector v510 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_a2, v508, v509);
        const Vector v511 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_a2, state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_ic1, state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_ic2);
        const Vector v512 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_a3, v508, v511);
        const Vector v516 = (-state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_ic1);
        const Vector v517 = Vector::FusedMultiplyAdd(v510, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v516);
        const Vector v518 = (-state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_ic2);
        const Vector v519 = Vector::FusedMultiplyAdd(v512, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v518);
        state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_ic1 = v517;
        state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_ic2 = v519;
        const Vector v524 = (v512 - state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_ic2);
        const Vector v525 = (state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_a1 * state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_ic1);
        const Vector v526 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_a2, v524, v525);
        const Vector v527 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_a2, state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_ic1, state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_ic2);
        const Vector v528 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_a3, v524, v527);
        const Vector v529 = (-state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_k);
        const Vector v530 = Vector::FusedMultiplyAdd(v529, v526, v512);
        const Vector v531 = (v530 - v528);
        const Vector v532 = (-state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_ic1);
        const Vector v533 = Vector::FusedMultiplyAdd(v526, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v532);
        const Vector v534 = (-state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_ic2);
        const Vector v535 = Vector::FusedMultiplyAdd(v528, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v534);
        state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_ic1 = v533;
        state.m_processor.m_sources[1].m_state.m_strip.m_highPass.m_ic2 = v535;
        const Vector v540 = state.m_processor.m_sources[2].m_state.m_strip.m_gain.m_mapped;
        const Vector v541 = (input.m_live.m_samples[2] * v540);
        const Vector v542 = (v541 - state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_ic2);
        const Vector v543 = (state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_a1 * state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_ic1);
        const Vector v544 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_a2, v542, v543);
        const Vector v545 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_a2, state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_ic1, state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_ic2);
        const Vector v546 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_a3, v542, v545);
        const Vector v550 = (-state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_ic1);
        const Vector v551 = Vector::FusedMultiplyAdd(v544, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v550);
        const Vector v552 = (-state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_ic2);
        const Vector v553 = Vector::FusedMultiplyAdd(v546, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v552);
        state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_ic1 = v551;
        state.m_processor.m_sources[2].m_state.m_strip.m_lowPass.m_ic2 = v553;
        const Vector v558 = (v546 - state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_ic2);
        const Vector v559 = (state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_a1 * state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_ic1);
        const Vector v560 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_a2, v558, v559);
        const Vector v561 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_a2, state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_ic1, state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_ic2);
        const Vector v562 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_a3, v558, v561);
        const Vector v563 = (-state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_k);
        const Vector v564 = Vector::FusedMultiplyAdd(v563, v560, v546);
        const Vector v565 = (v564 - v562);
        const Vector v566 = (-state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_ic1);
        const Vector v567 = Vector::FusedMultiplyAdd(v560, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v566);
        const Vector v568 = (-state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_ic2);
        const Vector v569 = Vector::FusedMultiplyAdd(v562, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v568);
        state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_ic1 = v567;
        state.m_processor.m_sources[2].m_state.m_strip.m_highPass.m_ic2 = v569;
        const Vector v574 = state.m_processor.m_sources[3].m_state.m_strip.m_gain.m_mapped;
        const Vector v575 = (input.m_live.m_samples[3] * v574);
        const Vector v576 = (v575 - state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_ic2);
        const Vector v577 = (state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_a1 * state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_ic1);
        const Vector v578 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_a2, v576, v577);
        const Vector v579 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_a2, state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_ic1, state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_ic2);
        const Vector v580 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_a3, v576, v579);
        const Vector v584 = (-state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_ic1);
        const Vector v585 = Vector::FusedMultiplyAdd(v578, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v584);
        const Vector v586 = (-state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_ic2);
        const Vector v587 = Vector::FusedMultiplyAdd(v580, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v586);
        state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_ic1 = v585;
        state.m_processor.m_sources[3].m_state.m_strip.m_lowPass.m_ic2 = v587;
        const Vector v592 = (v580 - state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_ic2);
        const Vector v593 = (state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_a1 * state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_ic1);
        const Vector v594 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_a2, v592, v593);
        const Vector v595 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_a2, state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_ic1, state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_ic2);
        const Vector v596 = Vector::FusedMultiplyAdd(state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_a3, v592, v595);
        const Vector v597 = (-state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_k);
        const Vector v598 = Vector::FusedMultiplyAdd(v597, v594, v580);
        const Vector v599 = (v598 - v596);
        const Vector v600 = (-state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_ic1);
        const Vector v601 = Vector::FusedMultiplyAdd(v594, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v600);
        const Vector v602 = (-state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_ic2);
        const Vector v603 = Vector::FusedMultiplyAdd(v596, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v602);
        state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_ic1 = v601;
        state.m_processor.m_sources[3].m_state.m_strip.m_highPass.m_ic2 = v603;
        Output output;
        output.m_first.m_preFilter = v473;
        output.m_first.m_postFilter = v497;
        output.m_second.m_preFilter = v507;
        output.m_second.m_postFilter = v531;
        output.m_third.m_preFilter = v541;
        output.m_third.m_postFilter = v565;
        output.m_fourth.m_preFilter = v575;
        output.m_fourth.m_postFilter = v599;
        return output;
    }

};
