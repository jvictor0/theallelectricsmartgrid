#pragma once

// Generated from DSP.MultibandSaturator.Runtime.process4Band. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "Math.hpp"

#include "ResponseFrequency.hpp"
#include "GeneratedFilterUI.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct MultibandSaturator4BandCoreGeneric
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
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
                } m_first;

                struct
                {
                    Vector m_k;
                    Vector m_a1;
                    Vector m_a2;
                    Vector m_a3;
                    Vector m_ic1;
                    Vector m_ic2;
                } m_second;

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
                    } m_svf;

                    struct
                    {
                    } m_low;

                    struct
                    {
                    } m_high;

                } m_lowPhase;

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
                    } m_svf;

                    struct
                    {
                    } m_low;

                    struct
                    {
                    } m_high;

                } m_highPhase;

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
                    } m_first;

                    struct
                    {
                        Vector m_k;
                        Vector m_a1;
                        Vector m_a2;
                        Vector m_a3;
                        Vector m_ic1;
                        Vector m_ic2;
                    } m_second;

                    struct
                    {
                    } m_lowPhase;

                    struct
                    {
                    } m_highPhase;

                    struct
                    {
                    } m_low;

                    struct
                    {
                    } m_high;

                } m_low;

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
                    } m_first;

                    struct
                    {
                        Vector m_k;
                        Vector m_a1;
                        Vector m_a2;
                        Vector m_a3;
                        Vector m_ic1;
                        Vector m_ic2;
                    } m_second;

                    struct
                    {
                    } m_lowPhase;

                    struct
                    {
                    } m_highPhase;

                    struct
                    {
                    } m_low;

                    struct
                    {
                    } m_high;

                } m_high;

            } m_tree;

        } m_splitter;

        std::array<Vector, 4> m_bandGain;
        Vector m_masterGain;
    };

    struct Input
    {
        Vector m_x;
        bool m_monoBass;
    };

    struct Output
    {
        struct m_bands_Element
        {
            Vector m_before;
            Vector m_after;
        };

        std::array<m_bands_Element, 4> m_bands;
        struct
        {
            Vector m_before;
            Vector m_after;
        } m_master;

        Vector m_sub;
    };

    State m_state;
    Output m_output;

    void Process(Input& input)
    {
        const Vector v0 = (input.m_x - m_state.m_splitter.m_tree.m_first.m_ic2);
        const Vector v1 = (m_state.m_splitter.m_tree.m_first.m_a1 * m_state.m_splitter.m_tree.m_first.m_ic1);
        const Vector v2 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_first.m_a2, v0, v1);
        const Vector v3 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_first.m_a2, m_state.m_splitter.m_tree.m_first.m_ic1, m_state.m_splitter.m_tree.m_first.m_ic2);
        const Vector v4 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_first.m_a3, v0, v3);
        const Vector v8 = (-m_state.m_splitter.m_tree.m_first.m_ic1);
        const Vector v9 = Vector::FusedMultiplyAdd(v2, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v8);
        m_state.m_splitter.m_tree.m_first.m_ic1 = v9;
        const Vector v10 = (-m_state.m_splitter.m_tree.m_first.m_ic2);
        const Vector v11 = Vector::FusedMultiplyAdd(v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v10);
        m_state.m_splitter.m_tree.m_first.m_ic2 = v11;
        const Vector v13 = (-m_state.m_splitter.m_tree.m_first.m_k);
        const Vector v14 = (v13 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v15 = Vector::FusedMultiplyAdd(v14, v2, input.m_x);
        const Vector v16 = (v4 - m_state.m_splitter.m_tree.m_second.m_ic2);
        const Vector v17 = (m_state.m_splitter.m_tree.m_second.m_a1 * m_state.m_splitter.m_tree.m_second.m_ic1);
        const Vector v18 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_second.m_a2, v16, v17);
        const Vector v19 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_second.m_a2, m_state.m_splitter.m_tree.m_second.m_ic1, m_state.m_splitter.m_tree.m_second.m_ic2);
        const Vector v20 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_second.m_a3, v16, v19);
        const Vector v24 = (-m_state.m_splitter.m_tree.m_second.m_ic1);
        const Vector v25 = Vector::FusedMultiplyAdd(v18, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v24);
        m_state.m_splitter.m_tree.m_second.m_ic1 = v25;
        const Vector v26 = (-m_state.m_splitter.m_tree.m_second.m_ic2);
        const Vector v27 = Vector::FusedMultiplyAdd(v20, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v26);
        m_state.m_splitter.m_tree.m_second.m_ic2 = v27;
        const Vector v32 = (v20 - m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2);
        const Vector v33 = (m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a1 * m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1);
        const Vector v34 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2, v32, v33);
        const Vector v35 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2, m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1, m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2);
        const Vector v36 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a3, v32, v35);
        const Vector v40 = (-m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1);
        const Vector v41 = Vector::FusedMultiplyAdd(v34, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v40);
        m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1 = v41;
        const Vector v42 = (-m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2);
        const Vector v43 = Vector::FusedMultiplyAdd(v36, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v42);
        m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2 = v43;
        const Vector v45 = (-m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_k);
        const Vector v46 = (v45 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v47 = Vector::FusedMultiplyAdd(v46, v34, v20);
        const Vector v48 = (v15 - v20);
        const Vector v49 = (v48 - m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2);
        const Vector v50 = (m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a1 * m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1);
        const Vector v51 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2, v49, v50);
        const Vector v52 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2, m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1, m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2);
        const Vector v53 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a3, v49, v52);
        const Vector v58 = (-m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1);
        const Vector v59 = Vector::FusedMultiplyAdd(v51, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v58);
        m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1 = v59;
        const Vector v60 = (-m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2);
        const Vector v61 = Vector::FusedMultiplyAdd(v53, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v60);
        m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2 = v61;
        const Vector v63 = (-m_state.m_splitter.m_tree.m_highPhase.m_svf.m_k);
        const Vector v64 = (v63 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v65 = (v15 - v20);
        const Vector v66 = Vector::FusedMultiplyAdd(v64, v51, v65);
        const Vector v67 = (v47 - m_state.m_splitter.m_tree.m_low.m_first.m_ic2);
        const Vector v68 = (m_state.m_splitter.m_tree.m_low.m_first.m_a1 * m_state.m_splitter.m_tree.m_low.m_first.m_ic1);
        const Vector v69 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_low.m_first.m_a2, v67, v68);
        const Vector v70 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_low.m_first.m_a2, m_state.m_splitter.m_tree.m_low.m_first.m_ic1, m_state.m_splitter.m_tree.m_low.m_first.m_ic2);
        const Vector v71 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_low.m_first.m_a3, v67, v70);
        const Vector v75 = (-m_state.m_splitter.m_tree.m_low.m_first.m_ic1);
        const Vector v76 = Vector::FusedMultiplyAdd(v69, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v75);
        m_state.m_splitter.m_tree.m_low.m_first.m_ic1 = v76;
        const Vector v77 = (-m_state.m_splitter.m_tree.m_low.m_first.m_ic2);
        const Vector v78 = Vector::FusedMultiplyAdd(v71, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v77);
        m_state.m_splitter.m_tree.m_low.m_first.m_ic2 = v78;
        const Vector v80 = (-m_state.m_splitter.m_tree.m_low.m_first.m_k);
        const Vector v81 = (v80 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v82 = Vector::FusedMultiplyAdd(v81, v69, v47);
        const Vector v83 = (v71 - m_state.m_splitter.m_tree.m_low.m_second.m_ic2);
        const Vector v84 = (m_state.m_splitter.m_tree.m_low.m_second.m_a1 * m_state.m_splitter.m_tree.m_low.m_second.m_ic1);
        const Vector v85 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_low.m_second.m_a2, v83, v84);
        const Vector v86 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_low.m_second.m_a2, m_state.m_splitter.m_tree.m_low.m_second.m_ic1, m_state.m_splitter.m_tree.m_low.m_second.m_ic2);
        const Vector v87 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_low.m_second.m_a3, v83, v86);
        const Vector v91 = (-m_state.m_splitter.m_tree.m_low.m_second.m_ic1);
        const Vector v92 = Vector::FusedMultiplyAdd(v85, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v91);
        m_state.m_splitter.m_tree.m_low.m_second.m_ic1 = v92;
        const Vector v93 = (-m_state.m_splitter.m_tree.m_low.m_second.m_ic2);
        const Vector v94 = Vector::FusedMultiplyAdd(v87, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v93);
        m_state.m_splitter.m_tree.m_low.m_second.m_ic2 = v94;
        const Vector v99 = (v82 - v87);
        const Vector v100 = (v66 - m_state.m_splitter.m_tree.m_high.m_first.m_ic2);
        const Vector v101 = (m_state.m_splitter.m_tree.m_high.m_first.m_a1 * m_state.m_splitter.m_tree.m_high.m_first.m_ic1);
        const Vector v102 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_high.m_first.m_a2, v100, v101);
        const Vector v103 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_high.m_first.m_a2, m_state.m_splitter.m_tree.m_high.m_first.m_ic1, m_state.m_splitter.m_tree.m_high.m_first.m_ic2);
        const Vector v104 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_high.m_first.m_a3, v100, v103);
        const Vector v108 = (-m_state.m_splitter.m_tree.m_high.m_first.m_ic1);
        const Vector v109 = Vector::FusedMultiplyAdd(v102, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v108);
        m_state.m_splitter.m_tree.m_high.m_first.m_ic1 = v109;
        const Vector v110 = (-m_state.m_splitter.m_tree.m_high.m_first.m_ic2);
        const Vector v111 = Vector::FusedMultiplyAdd(v104, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v110);
        m_state.m_splitter.m_tree.m_high.m_first.m_ic2 = v111;
        const Vector v113 = (-m_state.m_splitter.m_tree.m_high.m_first.m_k);
        const Vector v114 = (v113 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v115 = Vector::FusedMultiplyAdd(v114, v102, v66);
        const Vector v116 = (v104 - m_state.m_splitter.m_tree.m_high.m_second.m_ic2);
        const Vector v117 = (m_state.m_splitter.m_tree.m_high.m_second.m_a1 * m_state.m_splitter.m_tree.m_high.m_second.m_ic1);
        const Vector v118 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_high.m_second.m_a2, v116, v117);
        const Vector v119 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_high.m_second.m_a2, m_state.m_splitter.m_tree.m_high.m_second.m_ic1, m_state.m_splitter.m_tree.m_high.m_second.m_ic2);
        const Vector v120 = Vector::FusedMultiplyAdd(m_state.m_splitter.m_tree.m_high.m_second.m_a3, v116, v119);
        const Vector v124 = (-m_state.m_splitter.m_tree.m_high.m_second.m_ic1);
        const Vector v125 = Vector::FusedMultiplyAdd(v118, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v124);
        m_state.m_splitter.m_tree.m_high.m_second.m_ic1 = v125;
        const Vector v126 = (-m_state.m_splitter.m_tree.m_high.m_second.m_ic2);
        const Vector v127 = Vector::FusedMultiplyAdd(v120, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v126);
        m_state.m_splitter.m_tree.m_high.m_second.m_ic2 = v127;
        const Vector v132 = (v115 - v120);
        const bool v133 = (input.m_monoBass == true);
        Vector v135;
        if (v133)
        {
            const Vector v134 = v87.MeanBroadcast();
            v135 = v134;
        }
        else
        {
            v135 = v87;
        }

        const Vector v136 = (v135 * m_state.m_bandGain[0]);
        const Vector v137 = (v136 * v136);
        const Vector v138 = (v136 * (v137 + Vector::Splat(27)));
        const Vector v139 = Vector::FusedMultiplyAdd(v136 * Vector::Splat(9), v136, Vector::Splat(27));
        m_output.m_bands[0].m_before = v136;
        const Vector v140 = (v138 / v139);
        const Vector v141 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v140));
        const Vector v142 = (v99 * m_state.m_bandGain[1]);
        const Vector v143 = (v142 * v142);
        const Vector v144 = (v142 * (v143 + Vector::Splat(27)));
        const Vector v145 = Vector::FusedMultiplyAdd(v142 * Vector::Splat(9), v142, Vector::Splat(27));
        m_output.m_bands[1].m_before = v142;
        const Vector v146 = (v144 / v145);
        const Vector v147 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v146));
        const Vector v148 = (v120 * m_state.m_bandGain[2]);
        const Vector v149 = (v148 * v148);
        const Vector v150 = (v148 * (v149 + Vector::Splat(27)));
        const Vector v151 = Vector::FusedMultiplyAdd(v148 * Vector::Splat(9), v148, Vector::Splat(27));
        m_output.m_bands[2].m_before = v148;
        const Vector v152 = (v150 / v151);
        const Vector v153 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v152));
        const Vector v154 = (v132 * m_state.m_bandGain[3]);
        const Vector v155 = (v154 * v154);
        const Vector v156 = (v154 * (v155 + Vector::Splat(27)));
        const Vector v157 = Vector::FusedMultiplyAdd(v154 * Vector::Splat(9), v154, Vector::Splat(27));
        m_output.m_bands[3].m_before = v154;
        const Vector v158 = (v156 / v157);
        const Vector v159 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v158));
        const bool v160 = (input.m_monoBass == true);
        Vector v161;
        if (v160)
        {
            v161 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }
        else
        {
            v161 = v141;
        }

        const Vector v162 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) + v161);
        const Vector v163 = (v162 + v147);
        m_output.m_bands[1].m_after = v147;
        const Vector v164 = (v163 + v153);
        m_output.m_bands[2].m_after = v153;
        const Vector v165 = (v164 + v159);
        m_output.m_bands[3].m_after = v159;
        const bool v166 = (input.m_monoBass == true);
        Vector v167;
        if (v166)
        {
            v167 = v141;
        }
        else
        {
            v167 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }
        m_output.m_bands[0].m_after = v141;

        const Vector v168 = (v165 + v167);
        m_output.m_sub = v167;
        const Vector v169 = (v168 * m_state.m_masterGain);
        const Vector v170 = (v169 * v169);
        const Vector v171 = (v169 * (v170 + Vector::Splat(27)));
        const Vector v172 = Vector::FusedMultiplyAdd(v169 * Vector::Splat(9), v169, Vector::Splat(27));
        m_output.m_master.m_before = v169;
        const Vector v173 = (v171 / v172);
        const Vector v174 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v173));
        m_output.m_master.m_after = v174;
    }

    template<size_t Width>
    struct Preparation
    {
        using Vector = MultiChannelNumber<Number, Width>;

        struct Prepared
        {
            struct
            {
                Vector m_g;
                Vector m_k;
            } m_snapshot;

            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
        };

        static Prepared Prepare(const Vector& input)
        {
            const Vector v1 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
            const Vector v2 = Math4096::TanPi(input);
            const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1);
            const Vector v4 = (v2 + v3);
            const Vector v5 = Vector::FusedMultiplyAdd(v2, v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v6 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v5);
            const Vector v7 = (v2 * v6);
            const Vector v8 = (v2 * v7);
            Prepared result{};
            result.m_snapshot.m_g = v2;
            result.m_snapshot.m_k = v3;
            result.m_a1 = v6;
            result.m_a2 = v7;
            result.m_a3 = v8;
            return result;
        }

    };

    // Response generated from DSP.MultibandSaturator.Runtime.magnitudeSquared.
    //

    using Frequency = ::ResponseFrequencyGeneric<Vector>;

    struct Snapshot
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
                } m_value;

                struct
                {
                    struct
                    {
                        Vector m_k;
                        Vector m_a1;
                        Vector m_a2;
                        Vector m_a3;
                    } m_value;

                    struct
                    {
                    } m_low;

                    struct
                    {
                    } m_high;

                } m_low;

                struct
                {
                    struct
                    {
                        Vector m_k;
                        Vector m_a1;
                        Vector m_a2;
                        Vector m_a3;
                    } m_value;

                    struct
                    {
                    } m_low;

                    struct
                    {
                    } m_high;

                } m_high;

            } m_tree;

        } m_splitter;

        std::array<Vector, 4> m_bandGain;
        Vector m_masterGain;
    };

    static Vector MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const Vector v0 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v1 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v2 = (v0 * v0);
        const Vector v3 = (v1 * v1);
        const Vector v4 = (snapshot.m_splitter.m_tree.m_low.m_value.m_a3 * snapshot.m_splitter.m_tree.m_low.m_value.m_a3);
        const Vector v5 = (v4 * v3);
        const Vector v6 = (snapshot.m_splitter.m_tree.m_low.m_value.m_a1 * snapshot.m_splitter.m_tree.m_low.m_value.m_a1);
        const Vector v7 = (v6 * v2);
        const Vector v8 = (v5 + v7);
        const Vector v9 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v8, v8, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v10 = (snapshot.m_splitter.m_tree.m_low.m_value.m_a3 * snapshot.m_splitter.m_tree.m_low.m_value.m_a3);
        const Vector v11 = (v10 * v3);
        const Vector v12 = (v11 / v9);
        const Vector v13 = (snapshot.m_splitter.m_tree.m_low.m_value.m_a1 * snapshot.m_splitter.m_tree.m_low.m_value.m_a1);
        const Vector v14 = (v13 * v2);
        const Vector v15 = (v14 / v9);
        const Vector v16 = (snapshot.m_splitter.m_tree.m_value.m_a3 * snapshot.m_splitter.m_tree.m_value.m_a3);
        const Vector v17 = (v16 * v3);
        const Vector v18 = (snapshot.m_splitter.m_tree.m_value.m_a1 * snapshot.m_splitter.m_tree.m_value.m_a1);
        const Vector v19 = (v18 * v2);
        const Vector v20 = (v17 + v19);
        const Vector v21 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v20, v20, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v22 = (snapshot.m_splitter.m_tree.m_value.m_a3 * snapshot.m_splitter.m_tree.m_value.m_a3);
        const Vector v23 = (v22 * v3);
        const Vector v24 = (v23 / v21);
        const Vector v25 = (snapshot.m_splitter.m_tree.m_value.m_a1 * snapshot.m_splitter.m_tree.m_value.m_a1);
        const Vector v26 = (v25 * v2);
        const Vector v27 = (v26 / v21);
        const Vector v28 = (snapshot.m_splitter.m_tree.m_high.m_value.m_a3 * snapshot.m_splitter.m_tree.m_high.m_value.m_a3);
        const Vector v29 = (v28 * v3);
        const Vector v30 = (snapshot.m_splitter.m_tree.m_high.m_value.m_a1 * snapshot.m_splitter.m_tree.m_high.m_value.m_a1);
        const Vector v31 = (v30 * v2);
        const Vector v32 = (v29 + v31);
        const Vector v33 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v32, v32, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v34 = (snapshot.m_splitter.m_tree.m_high.m_value.m_a3 * snapshot.m_splitter.m_tree.m_high.m_value.m_a3);
        const Vector v35 = (v34 * v3);
        const Vector v36 = (v35 / v33);
        const Vector v37 = (snapshot.m_splitter.m_tree.m_high.m_value.m_a1 * snapshot.m_splitter.m_tree.m_high.m_value.m_a1);
        const Vector v38 = (v37 * v2);
        const Vector v39 = (v38 / v33);
        const Vector v40 = (v12 * v24);
        const Vector v41 = (snapshot.m_bandGain[0] * v40);
        const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) + v41);
        const Vector v43 = (v15 * v24);
        const Vector v44 = (snapshot.m_bandGain[1] * v43);
        const Vector v45 = (v42 + v44);
        const Vector v46 = (v36 * v27);
        const Vector v47 = (snapshot.m_bandGain[2] * v46);
        const Vector v48 = (v45 + v47);
        const Vector v49 = (v39 * v27);
        const Vector v50 = (snapshot.m_bandGain[3] * v49);
        const Vector v51 = (v48 + v50);
        const Vector v52 = (snapshot.m_masterGain * v51);
        const Vector v53 = (v52 * v52);
        return v53;
    }

    struct PreparedResponse
    {
        struct
        {
            Vector m_low;
            Vector m_high;
        } m_low;

        struct
        {
            Vector m_low;
            Vector m_high;
        } m_middle;

        struct
        {
            Vector m_low;
            Vector m_high;
        } m_high;

        std::array<Vector, 4> m_bandGain;
        Vector m_masterGain;
    };

    static PreparedResponse PrepareResponse(const Snapshot& input)
    {
        const Vector v0 = (input.m_splitter.m_tree.m_low.m_value.m_a3 * input.m_splitter.m_tree.m_low.m_value.m_a3);
        const Vector v1 = (input.m_splitter.m_tree.m_low.m_value.m_a1 * input.m_splitter.m_tree.m_low.m_value.m_a1);
        const Vector v2 = (input.m_splitter.m_tree.m_value.m_a3 * input.m_splitter.m_tree.m_value.m_a3);
        const Vector v3 = (input.m_splitter.m_tree.m_value.m_a1 * input.m_splitter.m_tree.m_value.m_a1);
        const Vector v4 = (input.m_splitter.m_tree.m_high.m_value.m_a3 * input.m_splitter.m_tree.m_high.m_value.m_a3);
        const Vector v5 = (input.m_splitter.m_tree.m_high.m_value.m_a1 * input.m_splitter.m_tree.m_high.m_value.m_a1);
        PreparedResponse result{};
        result.m_low.m_low = v0;
        result.m_low.m_high = v1;
        result.m_middle.m_low = v2;
        result.m_middle.m_high = v3;
        result.m_high.m_low = v4;
        result.m_high.m_high = v5;
        result.m_bandGain[0] = input.m_bandGain[0];
        result.m_bandGain[1] = input.m_bandGain[1];
        result.m_bandGain[2] = input.m_bandGain[2];
        result.m_bandGain[3] = input.m_bandGain[3];
        result.m_masterGain = input.m_masterGain;
        return result;
    }

    static Vector MagnitudeSquaredPrepared(const PreparedResponse& snapshot, const Frequency& input)
    {
        const Vector v0 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v1 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v2 = (v0 * v0);
        const Vector v3 = (v1 * v1);
        const Vector v4 = (snapshot.m_low.m_low * v3);
        const Vector v5 = (snapshot.m_low.m_high * v2);
        const Vector v6 = (v4 + v5);
        const Vector v7 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v6, v6, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v8 = (snapshot.m_low.m_low * v3);
        const Vector v9 = (v8 / v7);
        const Vector v10 = (snapshot.m_low.m_high * v2);
        const Vector v11 = (v10 / v7);
        const Vector v12 = (snapshot.m_middle.m_low * v3);
        const Vector v13 = (snapshot.m_middle.m_high * v2);
        const Vector v14 = (v12 + v13);
        const Vector v15 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v14, v14, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v16 = (snapshot.m_middle.m_low * v3);
        const Vector v17 = (v16 / v15);
        const Vector v18 = (snapshot.m_middle.m_high * v2);
        const Vector v19 = (v18 / v15);
        const Vector v20 = (snapshot.m_high.m_low * v3);
        const Vector v21 = (snapshot.m_high.m_high * v2);
        const Vector v22 = (v20 + v21);
        const Vector v23 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v22, v22, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v24 = (snapshot.m_high.m_low * v3);
        const Vector v25 = (v24 / v23);
        const Vector v26 = (snapshot.m_high.m_high * v2);
        const Vector v27 = (v26 / v23);
        const Vector v28 = (v9 * v17);
        const Vector v29 = (snapshot.m_bandGain[0] * v28);
        const Vector v30 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) + v29);
        const Vector v31 = (v11 * v17);
        const Vector v32 = (snapshot.m_bandGain[1] * v31);
        const Vector v33 = (v30 + v32);
        const Vector v34 = (v25 * v19);
        const Vector v35 = (snapshot.m_bandGain[2] * v34);
        const Vector v36 = (v33 + v35);
        const Vector v37 = (v27 * v19);
        const Vector v38 = (snapshot.m_bandGain[3] * v37);
        const Vector v39 = (v36 + v38);
        const Vector v40 = (snapshot.m_masterGain * v39);
        const Vector v41 = (v40 * v40);
        return v41;
    }

    // Coefficients generated from DSP.MultibandSaturator.Runtime.tuneCertified4Band.
    //

    struct LogicalSpec
    {
        struct
        {
            struct
            {
                Vector m_value;
                struct
                {
                    Vector m_value;
                    struct
                    {
                    } m_low;

                    struct
                    {
                    } m_high;

                } m_low;

                struct
                {
                    Vector m_value;
                    struct
                    {
                    } m_low;

                    struct
                    {
                    } m_high;

                } m_high;

            } m_tree;

        } m_splitter;

        std::array<Vector, 4> m_bandGain;
        Vector m_masterGain;
    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const Vector v1 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1);
        const Vector v10 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v11 = Math4096::TanPi(spec.m_splitter.m_tree.m_value);
        const Vector v12 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v10);
        const Vector v13 = (v11 + v12);
        const Vector v14 = Vector::FusedMultiplyAdd(v11, v13, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v15 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v14);
        const Vector v19 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v20 = Math4096::TanPi(spec.m_splitter.m_tree.m_value);
        const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v19);
        const Vector v22 = (v20 + v21);
        const Vector v23 = Vector::FusedMultiplyAdd(v20, v22, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v24 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v23);
        const Vector v25 = (v20 * v24);
        const Vector v28 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v29 = Math4096::TanPi(spec.m_splitter.m_tree.m_value);
        const Vector v30 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v28);
        const Vector v31 = (v29 + v30);
        const Vector v32 = Vector::FusedMultiplyAdd(v29, v31, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v33 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v32);
        const Vector v34 = (v29 * v33);
        const Vector v35 = (v29 * v34);
        const Vector v37 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v39 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v37);
        const Vector v46 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v47 = Math4096::TanPi(spec.m_splitter.m_tree.m_value);
        const Vector v48 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v46);
        const Vector v49 = (v47 + v48);
        const Vector v50 = Vector::FusedMultiplyAdd(v47, v49, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v51 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v50);
        const Vector v55 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v56 = Math4096::TanPi(spec.m_splitter.m_tree.m_value);
        const Vector v57 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v55);
        const Vector v58 = (v56 + v57);
        const Vector v59 = Vector::FusedMultiplyAdd(v56, v58, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v60 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v59);
        const Vector v61 = (v56 * v60);
        const Vector v64 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v65 = Math4096::TanPi(spec.m_splitter.m_tree.m_value);
        const Vector v66 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v64);
        const Vector v67 = (v65 + v66);
        const Vector v68 = Vector::FusedMultiplyAdd(v65, v67, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v69 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v68);
        const Vector v70 = (v65 * v69);
        const Vector v71 = (v65 * v70);
        const Vector v73 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v75 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v73);
        const Vector v82 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v83 = Math4096::TanPi(spec.m_splitter.m_tree.m_high.m_value);
        const Vector v84 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v82);
        const Vector v85 = (v83 + v84);
        const Vector v86 = Vector::FusedMultiplyAdd(v83, v85, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v87 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v86);
        const Vector v91 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v92 = Math4096::TanPi(spec.m_splitter.m_tree.m_high.m_value);
        const Vector v93 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v91);
        const Vector v94 = (v92 + v93);
        const Vector v95 = Vector::FusedMultiplyAdd(v92, v94, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v96 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v95);
        const Vector v97 = (v92 * v96);
        const Vector v100 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v101 = Math4096::TanPi(spec.m_splitter.m_tree.m_high.m_value);
        const Vector v102 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v100);
        const Vector v103 = (v101 + v102);
        const Vector v104 = Vector::FusedMultiplyAdd(v101, v103, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v105 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v104);
        const Vector v106 = (v101 * v105);
        const Vector v107 = (v101 * v106);
        const Vector v109 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v111 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v109);
        const Vector v118 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v119 = Math4096::TanPi(spec.m_splitter.m_tree.m_low.m_value);
        const Vector v120 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v118);
        const Vector v121 = (v119 + v120);
        const Vector v122 = Vector::FusedMultiplyAdd(v119, v121, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v123 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v122);
        const Vector v127 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v128 = Math4096::TanPi(spec.m_splitter.m_tree.m_low.m_value);
        const Vector v129 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v127);
        const Vector v130 = (v128 + v129);
        const Vector v131 = Vector::FusedMultiplyAdd(v128, v130, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v132 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v131);
        const Vector v133 = (v128 * v132);
        const Vector v136 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v137 = Math4096::TanPi(spec.m_splitter.m_tree.m_low.m_value);
        const Vector v138 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v136);
        const Vector v139 = (v137 + v138);
        const Vector v140 = Vector::FusedMultiplyAdd(v137, v139, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v141 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v140);
        const Vector v142 = (v137 * v141);
        const Vector v143 = (v137 * v142);
        const Vector v145 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v147 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v145);
        const Vector v154 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v155 = Math4096::TanPi(spec.m_splitter.m_tree.m_low.m_value);
        const Vector v156 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v154);
        const Vector v157 = (v155 + v156);
        const Vector v158 = Vector::FusedMultiplyAdd(v155, v157, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v159 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v158);
        const Vector v163 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v164 = Math4096::TanPi(spec.m_splitter.m_tree.m_low.m_value);
        const Vector v165 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v163);
        const Vector v166 = (v164 + v165);
        const Vector v167 = Vector::FusedMultiplyAdd(v164, v166, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v168 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v167);
        const Vector v169 = (v164 * v168);
        const Vector v172 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v173 = Math4096::TanPi(spec.m_splitter.m_tree.m_low.m_value);
        const Vector v174 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v172);
        const Vector v175 = (v173 + v174);
        const Vector v176 = Vector::FusedMultiplyAdd(v173, v175, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v177 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v176);
        const Vector v178 = (v173 * v177);
        const Vector v179 = (v173 * v178);
        const Vector v181 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v183 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v181);
        const Vector v190 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v191 = Math4096::TanPi(spec.m_splitter.m_tree.m_low.m_value);
        const Vector v192 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v190);
        const Vector v193 = (v191 + v192);
        const Vector v194 = Vector::FusedMultiplyAdd(v191, v193, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v195 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v194);
        const Vector v199 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v200 = Math4096::TanPi(spec.m_splitter.m_tree.m_low.m_value);
        const Vector v201 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v199);
        const Vector v202 = (v200 + v201);
        const Vector v203 = Vector::FusedMultiplyAdd(v200, v202, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v204 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v203);
        const Vector v205 = (v200 * v204);
        const Vector v208 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v209 = Math4096::TanPi(spec.m_splitter.m_tree.m_low.m_value);
        const Vector v210 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v208);
        const Vector v211 = (v209 + v210);
        const Vector v212 = Vector::FusedMultiplyAdd(v209, v211, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v213 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v212);
        const Vector v214 = (v209 * v213);
        const Vector v215 = (v209 * v214);
        const Vector v217 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v219 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v217);
        const Vector v226 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v227 = Math4096::TanPi(spec.m_splitter.m_tree.m_high.m_value);
        const Vector v228 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v226);
        const Vector v229 = (v227 + v228);
        const Vector v230 = Vector::FusedMultiplyAdd(v227, v229, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v231 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v230);
        const Vector v235 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v236 = Math4096::TanPi(spec.m_splitter.m_tree.m_high.m_value);
        const Vector v237 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v235);
        const Vector v238 = (v236 + v237);
        const Vector v239 = Vector::FusedMultiplyAdd(v236, v238, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v240 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v239);
        const Vector v241 = (v236 * v240);
        const Vector v244 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v245 = Math4096::TanPi(spec.m_splitter.m_tree.m_high.m_value);
        const Vector v246 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v244);
        const Vector v247 = (v245 + v246);
        const Vector v248 = Vector::FusedMultiplyAdd(v245, v247, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v249 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v248);
        const Vector v250 = (v245 * v249);
        const Vector v251 = (v245 * v250);
        const Vector v253 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v255 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v253);
        const Vector v262 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v263 = Math4096::TanPi(spec.m_splitter.m_tree.m_high.m_value);
        const Vector v264 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v262);
        const Vector v265 = (v263 + v264);
        const Vector v266 = Vector::FusedMultiplyAdd(v263, v265, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v267 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v266);
        const Vector v271 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v272 = Math4096::TanPi(spec.m_splitter.m_tree.m_high.m_value);
        const Vector v273 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v271);
        const Vector v274 = (v272 + v273);
        const Vector v275 = Vector::FusedMultiplyAdd(v272, v274, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v276 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v275);
        const Vector v277 = (v272 * v276);
        const Vector v280 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
        const Vector v281 = Math4096::TanPi(spec.m_splitter.m_tree.m_high.m_value);
        const Vector v282 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v280);
        const Vector v283 = (v281 + v282);
        const Vector v284 = Vector::FusedMultiplyAdd(v281, v283, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v285 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v284);
        const Vector v286 = (v281 * v285);
        const Vector v287 = (v281 * v286);
        const Vector v288 = spec.m_bandGain[0];
        const Vector v289 = spec.m_bandGain[1];
        const Vector v290 = spec.m_bandGain[2];
        const Vector v291 = spec.m_bandGain[3];
        const Vector v292 = spec.m_masterGain;
        m_state.m_splitter.m_tree.m_first.m_k = v3;
        m_state.m_splitter.m_tree.m_first.m_a1 = v15;
        m_state.m_splitter.m_tree.m_first.m_a2 = v25;
        m_state.m_splitter.m_tree.m_first.m_a3 = v35;
        m_state.m_splitter.m_tree.m_second.m_k = v39;
        m_state.m_splitter.m_tree.m_second.m_a1 = v51;
        m_state.m_splitter.m_tree.m_second.m_a2 = v61;
        m_state.m_splitter.m_tree.m_second.m_a3 = v71;
        m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_k = v75;
        m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a1 = v87;
        m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2 = v97;
        m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a3 = v107;
        m_state.m_splitter.m_tree.m_highPhase.m_svf.m_k = v111;
        m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a1 = v123;
        m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2 = v133;
        m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a3 = v143;
        m_state.m_splitter.m_tree.m_low.m_first.m_k = v147;
        m_state.m_splitter.m_tree.m_low.m_first.m_a1 = v159;
        m_state.m_splitter.m_tree.m_low.m_first.m_a2 = v169;
        m_state.m_splitter.m_tree.m_low.m_first.m_a3 = v179;
        m_state.m_splitter.m_tree.m_low.m_second.m_k = v183;
        m_state.m_splitter.m_tree.m_low.m_second.m_a1 = v195;
        m_state.m_splitter.m_tree.m_low.m_second.m_a2 = v205;
        m_state.m_splitter.m_tree.m_low.m_second.m_a3 = v215;
        m_state.m_splitter.m_tree.m_high.m_first.m_k = v219;
        m_state.m_splitter.m_tree.m_high.m_first.m_a1 = v231;
        m_state.m_splitter.m_tree.m_high.m_first.m_a2 = v241;
        m_state.m_splitter.m_tree.m_high.m_first.m_a3 = v251;
        m_state.m_splitter.m_tree.m_high.m_second.m_k = v255;
        m_state.m_splitter.m_tree.m_high.m_second.m_a1 = v267;
        m_state.m_splitter.m_tree.m_high.m_second.m_a2 = v277;
        m_state.m_splitter.m_tree.m_high.m_second.m_a3 = v287;
        m_state.m_bandGain[0] = v288;
        m_state.m_bandGain[1] = v289;
        m_state.m_bandGain[2] = v290;
        m_state.m_bandGain[3] = v291;
        m_state.m_masterGain = v292;
    }

    // Snapshot generated from DSP.MultibandSaturator.Runtime.snapshot.
    //

    Snapshot MakeSnapshot() const
    {
        Snapshot result{};
        result.m_splitter.m_tree.m_value.m_k = m_state.m_splitter.m_tree.m_first.m_k;
        result.m_splitter.m_tree.m_value.m_a1 = m_state.m_splitter.m_tree.m_first.m_a1;
        result.m_splitter.m_tree.m_value.m_a2 = m_state.m_splitter.m_tree.m_first.m_a2;
        result.m_splitter.m_tree.m_value.m_a3 = m_state.m_splitter.m_tree.m_first.m_a3;
        result.m_splitter.m_tree.m_low.m_value.m_k = m_state.m_splitter.m_tree.m_low.m_first.m_k;
        result.m_splitter.m_tree.m_low.m_value.m_a1 = m_state.m_splitter.m_tree.m_low.m_first.m_a1;
        result.m_splitter.m_tree.m_low.m_value.m_a2 = m_state.m_splitter.m_tree.m_low.m_first.m_a2;
        result.m_splitter.m_tree.m_low.m_value.m_a3 = m_state.m_splitter.m_tree.m_low.m_first.m_a3;
        result.m_splitter.m_tree.m_high.m_value.m_k = m_state.m_splitter.m_tree.m_high.m_first.m_k;
        result.m_splitter.m_tree.m_high.m_value.m_a1 = m_state.m_splitter.m_tree.m_high.m_first.m_a1;
        result.m_splitter.m_tree.m_high.m_value.m_a2 = m_state.m_splitter.m_tree.m_high.m_first.m_a2;
        result.m_splitter.m_tree.m_high.m_value.m_a3 = m_state.m_splitter.m_tree.m_high.m_first.m_a3;
        result.m_bandGain[0] = m_state.m_bandGain[0];
        result.m_bandGain[1] = m_state.m_bandGain[1];
        result.m_bandGain[2] = m_state.m_bandGain[2];
        result.m_bandGain[3] = m_state.m_bandGain[3];
        result.m_masterGain = m_state.m_masterGain;
        return result;
    }

    struct PreparedSpec
    {
        struct
        {
            struct
            {
                struct
                {
                    struct
                    {
                        Vector m_g;
                        Vector m_k;
                    } m_snapshot;

                    Vector m_a1;
                    Vector m_a2;
                    Vector m_a3;
                } m_value;

                struct
                {
                    struct
                    {
                        struct
                        {
                            Vector m_g;
                            Vector m_k;
                        } m_snapshot;

                        Vector m_a1;
                        Vector m_a2;
                        Vector m_a3;
                    } m_value;

                    struct
                    {
                    } m_low;

                    struct
                    {
                    } m_high;

                } m_low;

                struct
                {
                    struct
                    {
                        struct
                        {
                            Vector m_g;
                            Vector m_k;
                        } m_snapshot;

                        Vector m_a1;
                        Vector m_a2;
                        Vector m_a3;
                    } m_value;

                    struct
                    {
                    } m_low;

                    struct
                    {
                    } m_high;

                } m_high;

            } m_tree;

        } m_splitter;

        std::array<Vector, 4> m_bandGain;
        Vector m_masterGain;
    };

    [[gnu::always_inline]]
    void InstallPrepared(PreparedSpec spec)
    {
        const Vector v0 = spec.m_splitter.m_tree.m_value.m_snapshot.m_k;
        const Vector v1 = spec.m_splitter.m_tree.m_value.m_a1;
        const Vector v2 = spec.m_splitter.m_tree.m_value.m_a2;
        const Vector v3 = spec.m_splitter.m_tree.m_value.m_a3;
        const Vector v4 = spec.m_splitter.m_tree.m_value.m_snapshot.m_k;
        const Vector v5 = spec.m_splitter.m_tree.m_value.m_a1;
        const Vector v6 = spec.m_splitter.m_tree.m_value.m_a2;
        const Vector v7 = spec.m_splitter.m_tree.m_value.m_a3;
        const Vector v8 = spec.m_splitter.m_tree.m_high.m_value.m_snapshot.m_k;
        const Vector v9 = spec.m_splitter.m_tree.m_high.m_value.m_a1;
        const Vector v10 = spec.m_splitter.m_tree.m_high.m_value.m_a2;
        const Vector v11 = spec.m_splitter.m_tree.m_high.m_value.m_a3;
        const Vector v12 = spec.m_splitter.m_tree.m_low.m_value.m_snapshot.m_k;
        const Vector v13 = spec.m_splitter.m_tree.m_low.m_value.m_a1;
        const Vector v14 = spec.m_splitter.m_tree.m_low.m_value.m_a2;
        const Vector v15 = spec.m_splitter.m_tree.m_low.m_value.m_a3;
        const Vector v16 = spec.m_splitter.m_tree.m_low.m_value.m_snapshot.m_k;
        const Vector v17 = spec.m_splitter.m_tree.m_low.m_value.m_a1;
        const Vector v18 = spec.m_splitter.m_tree.m_low.m_value.m_a2;
        const Vector v19 = spec.m_splitter.m_tree.m_low.m_value.m_a3;
        const Vector v20 = spec.m_splitter.m_tree.m_low.m_value.m_snapshot.m_k;
        const Vector v21 = spec.m_splitter.m_tree.m_low.m_value.m_a1;
        const Vector v22 = spec.m_splitter.m_tree.m_low.m_value.m_a2;
        const Vector v23 = spec.m_splitter.m_tree.m_low.m_value.m_a3;
        const Vector v24 = spec.m_splitter.m_tree.m_high.m_value.m_snapshot.m_k;
        const Vector v25 = spec.m_splitter.m_tree.m_high.m_value.m_a1;
        const Vector v26 = spec.m_splitter.m_tree.m_high.m_value.m_a2;
        const Vector v27 = spec.m_splitter.m_tree.m_high.m_value.m_a3;
        const Vector v28 = spec.m_splitter.m_tree.m_high.m_value.m_snapshot.m_k;
        const Vector v29 = spec.m_splitter.m_tree.m_high.m_value.m_a1;
        const Vector v30 = spec.m_splitter.m_tree.m_high.m_value.m_a2;
        const Vector v31 = spec.m_splitter.m_tree.m_high.m_value.m_a3;
        const Vector v32 = spec.m_bandGain[0];
        const Vector v33 = spec.m_bandGain[1];
        const Vector v34 = spec.m_bandGain[2];
        const Vector v35 = spec.m_bandGain[3];
        const Vector v36 = spec.m_masterGain;
        m_state.m_splitter.m_tree.m_first.m_k = v0;
        m_state.m_splitter.m_tree.m_first.m_a1 = v1;
        m_state.m_splitter.m_tree.m_first.m_a2 = v2;
        m_state.m_splitter.m_tree.m_first.m_a3 = v3;
        m_state.m_splitter.m_tree.m_second.m_k = v4;
        m_state.m_splitter.m_tree.m_second.m_a1 = v5;
        m_state.m_splitter.m_tree.m_second.m_a2 = v6;
        m_state.m_splitter.m_tree.m_second.m_a3 = v7;
        m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_k = v8;
        m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a1 = v9;
        m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2 = v10;
        m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a3 = v11;
        m_state.m_splitter.m_tree.m_highPhase.m_svf.m_k = v12;
        m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a1 = v13;
        m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2 = v14;
        m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a3 = v15;
        m_state.m_splitter.m_tree.m_low.m_first.m_k = v16;
        m_state.m_splitter.m_tree.m_low.m_first.m_a1 = v17;
        m_state.m_splitter.m_tree.m_low.m_first.m_a2 = v18;
        m_state.m_splitter.m_tree.m_low.m_first.m_a3 = v19;
        m_state.m_splitter.m_tree.m_low.m_second.m_k = v20;
        m_state.m_splitter.m_tree.m_low.m_second.m_a1 = v21;
        m_state.m_splitter.m_tree.m_low.m_second.m_a2 = v22;
        m_state.m_splitter.m_tree.m_low.m_second.m_a3 = v23;
        m_state.m_splitter.m_tree.m_high.m_first.m_k = v24;
        m_state.m_splitter.m_tree.m_high.m_first.m_a1 = v25;
        m_state.m_splitter.m_tree.m_high.m_first.m_a2 = v26;
        m_state.m_splitter.m_tree.m_high.m_first.m_a3 = v27;
        m_state.m_splitter.m_tree.m_high.m_second.m_k = v28;
        m_state.m_splitter.m_tree.m_high.m_second.m_a1 = v29;
        m_state.m_splitter.m_tree.m_high.m_second.m_a2 = v30;
        m_state.m_splitter.m_tree.m_high.m_second.m_a3 = v31;
        m_state.m_bandGain[0] = v32;
        m_state.m_bandGain[1] = v33;
        m_state.m_bandGain[2] = v34;
        m_state.m_bandGain[3] = v35;
        m_state.m_masterGain = v36;
    }

    // Reset generated from DSP.MultibandSaturator.Runtime.reset4Band.
    //

    void Reset()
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
        const Vector v13 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v14 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v15 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        m_state.m_splitter.m_tree.m_first.m_ic1 = v0;
        m_state.m_splitter.m_tree.m_first.m_ic2 = v1;
        m_state.m_splitter.m_tree.m_second.m_ic1 = v2;
        m_state.m_splitter.m_tree.m_second.m_ic2 = v3;
        m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1 = v4;
        m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2 = v5;
        m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1 = v6;
        m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2 = v7;
        m_state.m_splitter.m_tree.m_low.m_first.m_ic1 = v8;
        m_state.m_splitter.m_tree.m_low.m_first.m_ic2 = v9;
        m_state.m_splitter.m_tree.m_low.m_second.m_ic1 = v10;
        m_state.m_splitter.m_tree.m_low.m_second.m_ic2 = v11;
        m_state.m_splitter.m_tree.m_high.m_first.m_ic1 = v12;
        m_state.m_splitter.m_tree.m_high.m_first.m_ic2 = v13;
        m_state.m_splitter.m_tree.m_high.m_second.m_ic1 = v14;
        m_state.m_splitter.m_tree.m_high.m_second.m_ic2 = v15;
    }

    using NumberType = Number;
    static constexpr size_t x_numChannels = Size;

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<MultibandSaturator4BandCoreGeneric<Number, Size>, &MultibandSaturator4BandCoreGeneric<Number, Size>::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
