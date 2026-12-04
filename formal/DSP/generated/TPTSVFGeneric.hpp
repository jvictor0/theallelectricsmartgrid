#pragma once

// Generated from DSP.TPTSVF.Runtime.process. Do not edit.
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
struct TPTSVFGeneric
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        Vector m_k;
        Vector m_a1;
        Vector m_a2;
        Vector m_a3;
        Vector m_ic1;
        Vector m_ic2;
    };

    struct Input
    {
        Vector m_x;
    };

    struct Output
    {
        Vector m_lowPass;
        Vector m_bandPass;
        Vector m_highPass;
        Vector m_notch;
        Vector m_allPass;
    };

    State m_state;
    Output m_output;

    void Process(Input& input)
    {
        const Vector v0 = (input.m_x - m_state.m_ic2);
        const Vector v1 = (m_state.m_a1 * m_state.m_ic1);
        const Vector v2 = Vector::FusedMultiplyAdd(m_state.m_a2, v0, v1);
        const Vector v3 = Vector::FusedMultiplyAdd(m_state.m_a2, m_state.m_ic1, m_state.m_ic2);
        const Vector v4 = Vector::FusedMultiplyAdd(m_state.m_a3, v0, v3);
        const Vector v5 = (-m_state.m_k);
        const Vector v6 = Vector::FusedMultiplyAdd(v5, v2, input.m_x);
        const Vector v7 = (v6 - v4);
        const Vector v8 = (-m_state.m_ic1);
        const Vector v9 = Vector::FusedMultiplyAdd(v2, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v8);
        m_state.m_ic1 = v9;
        const Vector v10 = (-m_state.m_ic2);
        const Vector v11 = Vector::FusedMultiplyAdd(v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v10);
        m_state.m_ic2 = v11;
        const Vector v12 = (v4 + v7);
        m_output.m_lowPass = v4;
        m_output.m_highPass = v7;
        m_output.m_notch = v12;
        const Vector v13 = (-m_state.m_k);
        const Vector v14 = (v13 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v15 = Vector::FusedMultiplyAdd(v14, v2, input.m_x);
        m_output.m_bandPass = v2;
        m_output.m_allPass = v15;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.lowPassMagnitudeSquared.
    //

    using Frequency = ::ResponseFrequencyGeneric<Vector>;

    struct Snapshot
    {
        Vector m_k;
        Vector m_a1;
        Vector m_a2;
        Vector m_a3;
    };

    static Vector LowPassMagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const Vector v0 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v4 = Vector::FusedMultiplyAdd(v3, snapshot.m_a3, v0);
        const Vector v14 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v15 = (v4 * v14);
        const Vector v16 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v22 = Vector::FusedMultiplyAdd(snapshot.m_a1, v21, v16);
        const Vector v30 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v31 = (v22 * v30);
        const Vector v32 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v33 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v34 = (-v33);
        const Vector v35 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v34);
        const Vector v40 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v41 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v42 = (v40 * v41);
        const Vector v43 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v44 = (v42 + v43);
        const Vector v45 = (v33 + v33);
        const Vector v46 = (v44 - v45);
        const Vector v47 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v35);
        const Vector v48 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_a2);
        const Vector v49 = (v47 + v48);
        const Vector v50 = (snapshot.m_k * snapshot.m_a2);
        const Vector v51 = (v46 - v50);
        const Vector v52 = (v51 - v35);
        const Vector v53 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v52);
        const Vector v54 = (v49 + v53);
        const Vector v55 = (v54 * v32);
        const Vector v56 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v57 = (-v56);
        const Vector v58 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v57);
        const Vector v63 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v64 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v65 = (v63 * v64);
        const Vector v66 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v67 = (v65 + v66);
        const Vector v68 = (v56 + v56);
        const Vector v69 = (v67 - v68);
        const Vector v70 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v58);
        const Vector v71 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_a2);
        const Vector v72 = (v70 + v71);
        const Vector v73 = (snapshot.m_k * snapshot.m_a2);
        const Vector v74 = (v69 - v73);
        const Vector v75 = (v74 - v58);
        const Vector v76 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v75);
        const Vector v77 = (v72 + v76);
        const Vector v78 = (v77 * v32);
        const Vector v79 = (v55 * v78);
        const Vector v80 = Vector::FusedMultiplyAdd(v15, v15, v79);
        const Vector v81 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v82 = (-v81);
        const Vector v83 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v82);
        const Vector v88 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v89 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v90 = (v88 * v89);
        const Vector v91 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v92 = (v90 + v91);
        const Vector v93 = (v81 + v81);
        const Vector v94 = (v92 - v93);
        const Vector v95 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v83);
        const Vector v96 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_a2);
        const Vector v97 = (v95 + v96);
        const Vector v98 = (snapshot.m_k * snapshot.m_a2);
        const Vector v99 = (v94 - v98);
        const Vector v100 = (v99 - v83);
        const Vector v101 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v100);
        const Vector v102 = (v97 + v101);
        const Vector v103 = (v102 * v32);
        const Vector v104 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v105 = (-v104);
        const Vector v106 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v105);
        const Vector v111 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v112 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v113 = (v111 * v112);
        const Vector v114 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v115 = (v113 + v114);
        const Vector v116 = (v104 + v104);
        const Vector v117 = (v115 - v116);
        const Vector v118 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v106);
        const Vector v119 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_a2);
        const Vector v120 = (v118 + v119);
        const Vector v121 = (snapshot.m_k * snapshot.m_a2);
        const Vector v122 = (v117 - v121);
        const Vector v123 = (v122 - v106);
        const Vector v124 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v123);
        const Vector v125 = (v120 + v124);
        const Vector v126 = (v125 * v32);
        const Vector v127 = (v103 * v126);
        const Vector v128 = Vector::FusedMultiplyAdd(v15, v15, v127);
        const Vector v129 = (v15 - v31);
        const Vector v130 = (v15 - v31);
        const Vector v131 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v138 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v139 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v140 = (v138 * v139);
        const Vector v141 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v142 = (v140 + v141);
        const Vector v143 = (v131 + v131);
        const Vector v144 = (v142 - v143);
        const Vector v145 = (v144 * v32);
        const Vector v146 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v153 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v154 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v155 = (v153 * v154);
        const Vector v156 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v157 = (v155 + v156);
        const Vector v158 = (v146 + v146);
        const Vector v159 = (v157 - v158);
        const Vector v160 = (v159 * v32);
        const Vector v161 = (v145 * v160);
        const Vector v162 = Vector::FusedMultiplyAdd(v129, v130, v161);
        const Vector v163 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v128, v162, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v164 = (v80 / v163);
        return v164;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.bandPassMagnitudeSquared.
    //

    static Vector BandPassMagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const Vector v0 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v4 = Vector::FusedMultiplyAdd(v3, snapshot.m_a3, v0);
        const Vector v14 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v15 = (v4 * v14);
        const Vector v16 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v22 = Vector::FusedMultiplyAdd(snapshot.m_a1, v21, v16);
        const Vector v30 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v31 = (v22 * v30);
        const Vector v32 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v33 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v34 = (-v33);
        const Vector v35 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v34);
        const Vector v40 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v41 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v42 = (v40 * v41);
        const Vector v43 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v44 = (v42 + v43);
        const Vector v45 = (v33 + v33);
        const Vector v46 = (v44 - v45);
        const Vector v47 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v35);
        const Vector v48 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * snapshot.m_a2);
        const Vector v49 = (v47 + v48);
        const Vector v50 = (snapshot.m_k * snapshot.m_a2);
        const Vector v51 = (v46 - v50);
        const Vector v52 = (v51 - v35);
        const Vector v53 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v52);
        const Vector v54 = (v49 + v53);
        const Vector v55 = (v54 * v32);
        const Vector v56 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v57 = (-v56);
        const Vector v58 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v57);
        const Vector v63 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v64 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v65 = (v63 * v64);
        const Vector v66 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v67 = (v65 + v66);
        const Vector v68 = (v56 + v56);
        const Vector v69 = (v67 - v68);
        const Vector v70 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v58);
        const Vector v71 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * snapshot.m_a2);
        const Vector v72 = (v70 + v71);
        const Vector v73 = (snapshot.m_k * snapshot.m_a2);
        const Vector v74 = (v69 - v73);
        const Vector v75 = (v74 - v58);
        const Vector v76 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v75);
        const Vector v77 = (v72 + v76);
        const Vector v78 = (v77 * v32);
        const Vector v79 = (v55 * v78);
        const Vector v80 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v79);
        const Vector v81 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v82 = (-v81);
        const Vector v83 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v82);
        const Vector v88 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v89 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v90 = (v88 * v89);
        const Vector v91 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v92 = (v90 + v91);
        const Vector v93 = (v81 + v81);
        const Vector v94 = (v92 - v93);
        const Vector v95 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v83);
        const Vector v96 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * snapshot.m_a2);
        const Vector v97 = (v95 + v96);
        const Vector v98 = (snapshot.m_k * snapshot.m_a2);
        const Vector v99 = (v94 - v98);
        const Vector v100 = (v99 - v83);
        const Vector v101 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v100);
        const Vector v102 = (v97 + v101);
        const Vector v103 = (v102 * v32);
        const Vector v104 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v105 = (-v104);
        const Vector v106 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v105);
        const Vector v111 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v112 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v113 = (v111 * v112);
        const Vector v114 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v115 = (v113 + v114);
        const Vector v116 = (v104 + v104);
        const Vector v117 = (v115 - v116);
        const Vector v118 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v106);
        const Vector v119 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * snapshot.m_a2);
        const Vector v120 = (v118 + v119);
        const Vector v121 = (snapshot.m_k * snapshot.m_a2);
        const Vector v122 = (v117 - v121);
        const Vector v123 = (v122 - v106);
        const Vector v124 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v123);
        const Vector v125 = (v120 + v124);
        const Vector v126 = (v125 * v32);
        const Vector v127 = (v103 * v126);
        const Vector v128 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v127);
        const Vector v129 = (v15 - v31);
        const Vector v130 = (v15 - v31);
        const Vector v131 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v138 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v139 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v140 = (v138 * v139);
        const Vector v141 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v142 = (v140 + v141);
        const Vector v143 = (v131 + v131);
        const Vector v144 = (v142 - v143);
        const Vector v145 = (v144 * v32);
        const Vector v146 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v153 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v154 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v155 = (v153 * v154);
        const Vector v156 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v157 = (v155 + v156);
        const Vector v158 = (v146 + v146);
        const Vector v159 = (v157 - v158);
        const Vector v160 = (v159 * v32);
        const Vector v161 = (v145 * v160);
        const Vector v162 = Vector::FusedMultiplyAdd(v129, v130, v161);
        const Vector v163 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v128, v162, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v164 = (v80 / v163);
        return v164;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.highPassMagnitudeSquared.
    //

    static Vector HighPassMagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const Vector v0 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v4 = Vector::FusedMultiplyAdd(v3, snapshot.m_a3, v0);
        const Vector v14 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v15 = (v4 * v14);
        const Vector v16 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v22 = Vector::FusedMultiplyAdd(snapshot.m_a1, v21, v16);
        const Vector v30 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v31 = (v22 * v30);
        const Vector v32 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v33 = (-v31);
        const Vector v34 = (-v31);
        const Vector v35 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v36 = (-v35);
        const Vector v37 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v36);
        const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v43 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v44 = (v42 * v43);
        const Vector v45 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v46 = (v44 + v45);
        const Vector v47 = (v35 + v35);
        const Vector v48 = (v46 - v47);
        const Vector v49 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v37);
        const Vector v50 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_a2);
        const Vector v51 = (v49 + v50);
        const Vector v52 = (snapshot.m_k * snapshot.m_a2);
        const Vector v53 = (v48 - v52);
        const Vector v54 = (v53 - v37);
        const Vector v55 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v54);
        const Vector v56 = (v51 + v55);
        const Vector v57 = (v56 * v32);
        const Vector v58 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v59 = (-v58);
        const Vector v60 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v59);
        const Vector v65 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v66 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v67 = (v65 * v66);
        const Vector v68 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v69 = (v67 + v68);
        const Vector v70 = (v58 + v58);
        const Vector v71 = (v69 - v70);
        const Vector v72 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v60);
        const Vector v73 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_a2);
        const Vector v74 = (v72 + v73);
        const Vector v75 = (snapshot.m_k * snapshot.m_a2);
        const Vector v76 = (v71 - v75);
        const Vector v77 = (v76 - v60);
        const Vector v78 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v77);
        const Vector v79 = (v74 + v78);
        const Vector v80 = (v79 * v32);
        const Vector v81 = (v57 * v80);
        const Vector v82 = Vector::FusedMultiplyAdd(v33, v34, v81);
        const Vector v83 = (-v31);
        const Vector v84 = (-v31);
        const Vector v85 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v86 = (-v85);
        const Vector v87 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v86);
        const Vector v92 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v93 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v94 = (v92 * v93);
        const Vector v95 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v96 = (v94 + v95);
        const Vector v97 = (v85 + v85);
        const Vector v98 = (v96 - v97);
        const Vector v99 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v87);
        const Vector v100 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_a2);
        const Vector v101 = (v99 + v100);
        const Vector v102 = (snapshot.m_k * snapshot.m_a2);
        const Vector v103 = (v98 - v102);
        const Vector v104 = (v103 - v87);
        const Vector v105 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v104);
        const Vector v106 = (v101 + v105);
        const Vector v107 = (v106 * v32);
        const Vector v108 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v109 = (-v108);
        const Vector v110 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v109);
        const Vector v115 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v116 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v117 = (v115 * v116);
        const Vector v118 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v119 = (v117 + v118);
        const Vector v120 = (v108 + v108);
        const Vector v121 = (v119 - v120);
        const Vector v122 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v110);
        const Vector v123 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_a2);
        const Vector v124 = (v122 + v123);
        const Vector v125 = (snapshot.m_k * snapshot.m_a2);
        const Vector v126 = (v121 - v125);
        const Vector v127 = (v126 - v110);
        const Vector v128 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v127);
        const Vector v129 = (v124 + v128);
        const Vector v130 = (v129 * v32);
        const Vector v131 = (v107 * v130);
        const Vector v132 = Vector::FusedMultiplyAdd(v83, v84, v131);
        const Vector v133 = (v15 - v31);
        const Vector v134 = (v15 - v31);
        const Vector v135 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v142 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v143 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v144 = (v142 * v143);
        const Vector v145 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v146 = (v144 + v145);
        const Vector v147 = (v135 + v135);
        const Vector v148 = (v146 - v147);
        const Vector v149 = (v148 * v32);
        const Vector v150 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v157 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v158 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v159 = (v157 * v158);
        const Vector v160 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v161 = (v159 + v160);
        const Vector v162 = (v150 + v150);
        const Vector v163 = (v161 - v162);
        const Vector v164 = (v163 * v32);
        const Vector v165 = (v149 * v164);
        const Vector v166 = Vector::FusedMultiplyAdd(v133, v134, v165);
        const Vector v167 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v132, v166, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v168 = (v82 / v167);
        return v168;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.notchMagnitudeSquared.
    //

    static Vector NotchMagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const Vector v0 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v4 = Vector::FusedMultiplyAdd(v3, snapshot.m_a3, v0);
        const Vector v14 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v15 = (v4 * v14);
        const Vector v16 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v22 = Vector::FusedMultiplyAdd(snapshot.m_a1, v21, v16);
        const Vector v30 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v31 = (v22 * v30);
        const Vector v32 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v33 = (v15 - v31);
        const Vector v34 = (v15 - v31);
        const Vector v35 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v36 = (-v35);
        const Vector v37 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v36);
        const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v43 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v44 = (v42 * v43);
        const Vector v45 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v46 = (v44 + v45);
        const Vector v47 = (v35 + v35);
        const Vector v48 = (v46 - v47);
        const Vector v49 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v37);
        const Vector v50 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_a2);
        const Vector v51 = (v49 + v50);
        const Vector v52 = (snapshot.m_k * snapshot.m_a2);
        const Vector v53 = (v48 - v52);
        const Vector v54 = (v53 - v37);
        const Vector v55 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v54);
        const Vector v56 = (v51 + v55);
        const Vector v57 = (v56 * v32);
        const Vector v58 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v59 = (-v58);
        const Vector v60 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v59);
        const Vector v65 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v66 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v67 = (v65 * v66);
        const Vector v68 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v69 = (v67 + v68);
        const Vector v70 = (v58 + v58);
        const Vector v71 = (v69 - v70);
        const Vector v72 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v60);
        const Vector v73 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_a2);
        const Vector v74 = (v72 + v73);
        const Vector v75 = (snapshot.m_k * snapshot.m_a2);
        const Vector v76 = (v71 - v75);
        const Vector v77 = (v76 - v60);
        const Vector v78 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v77);
        const Vector v79 = (v74 + v78);
        const Vector v80 = (v79 * v32);
        const Vector v81 = (v57 * v80);
        const Vector v82 = Vector::FusedMultiplyAdd(v33, v34, v81);
        const Vector v83 = (v15 - v31);
        const Vector v84 = (v15 - v31);
        const Vector v85 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v86 = (-v85);
        const Vector v87 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v86);
        const Vector v92 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v93 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v94 = (v92 * v93);
        const Vector v95 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v96 = (v94 + v95);
        const Vector v97 = (v85 + v85);
        const Vector v98 = (v96 - v97);
        const Vector v99 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v87);
        const Vector v100 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_a2);
        const Vector v101 = (v99 + v100);
        const Vector v102 = (snapshot.m_k * snapshot.m_a2);
        const Vector v103 = (v98 - v102);
        const Vector v104 = (v103 - v87);
        const Vector v105 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v104);
        const Vector v106 = (v101 + v105);
        const Vector v107 = (v106 * v32);
        const Vector v108 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v109 = (-v108);
        const Vector v110 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v109);
        const Vector v115 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v116 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v117 = (v115 * v116);
        const Vector v118 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v119 = (v117 + v118);
        const Vector v120 = (v108 + v108);
        const Vector v121 = (v119 - v120);
        const Vector v122 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v110);
        const Vector v123 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * snapshot.m_a2);
        const Vector v124 = (v122 + v123);
        const Vector v125 = (snapshot.m_k * snapshot.m_a2);
        const Vector v126 = (v121 - v125);
        const Vector v127 = (v126 - v110);
        const Vector v128 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v127);
        const Vector v129 = (v124 + v128);
        const Vector v130 = (v129 * v32);
        const Vector v131 = (v107 * v130);
        const Vector v132 = Vector::FusedMultiplyAdd(v83, v84, v131);
        const Vector v133 = (v15 - v31);
        const Vector v134 = (v15 - v31);
        const Vector v135 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v142 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v143 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v144 = (v142 * v143);
        const Vector v145 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v146 = (v144 + v145);
        const Vector v147 = (v135 + v135);
        const Vector v148 = (v146 - v147);
        const Vector v149 = (v148 * v32);
        const Vector v150 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v157 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v158 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v159 = (v157 * v158);
        const Vector v160 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v161 = (v159 + v160);
        const Vector v162 = (v150 + v150);
        const Vector v163 = (v161 - v162);
        const Vector v164 = (v163 * v32);
        const Vector v165 = (v149 * v164);
        const Vector v166 = Vector::FusedMultiplyAdd(v133, v134, v165);
        const Vector v167 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v132, v166, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v168 = (v82 / v167);
        return v168;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.allPassMagnitudeSquared.
    //

    static Vector AllPassMagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const Vector v0 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v4 = Vector::FusedMultiplyAdd(v3, snapshot.m_a3, v0);
        const Vector v14 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v15 = (v4 * v14);
        const Vector v16 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v22 = Vector::FusedMultiplyAdd(snapshot.m_a1, v21, v16);
        const Vector v30 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v31 = (v22 * v30);
        const Vector v32 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v33 = (v15 - v31);
        const Vector v34 = (v15 - v31);
        const Vector v35 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v36 = (-v35);
        const Vector v37 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v36);
        const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v43 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v44 = (v42 * v43);
        const Vector v45 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v46 = (v44 + v45);
        const Vector v47 = (v35 + v35);
        const Vector v48 = (v46 - v47);
        const Vector v49 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v37);
        const Vector v50 = (-snapshot.m_k);
        const Vector v51 = (v50 * snapshot.m_a2);
        const Vector v52 = (v49 + v51);
        const Vector v53 = (snapshot.m_k * snapshot.m_a2);
        const Vector v54 = (v48 - v53);
        const Vector v55 = (v54 - v37);
        const Vector v56 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v55);
        const Vector v57 = (v52 + v56);
        const Vector v58 = (v57 * v32);
        const Vector v59 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v60 = (-v59);
        const Vector v61 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v60);
        const Vector v66 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v67 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v68 = (v66 * v67);
        const Vector v69 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v70 = (v68 + v69);
        const Vector v71 = (v59 + v59);
        const Vector v72 = (v70 - v71);
        const Vector v73 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v61);
        const Vector v74 = (-snapshot.m_k);
        const Vector v75 = (v74 * snapshot.m_a2);
        const Vector v76 = (v73 + v75);
        const Vector v77 = (snapshot.m_k * snapshot.m_a2);
        const Vector v78 = (v72 - v77);
        const Vector v79 = (v78 - v61);
        const Vector v80 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v79);
        const Vector v81 = (v76 + v80);
        const Vector v82 = (v81 * v32);
        const Vector v83 = (v58 * v82);
        const Vector v84 = Vector::FusedMultiplyAdd(v33, v34, v83);
        const Vector v85 = (v15 - v31);
        const Vector v86 = (v15 - v31);
        const Vector v87 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v88 = (-v87);
        const Vector v89 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v88);
        const Vector v94 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v95 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v96 = (v94 * v95);
        const Vector v97 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v98 = (v96 + v97);
        const Vector v99 = (v87 + v87);
        const Vector v100 = (v98 - v99);
        const Vector v101 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v89);
        const Vector v102 = (-snapshot.m_k);
        const Vector v103 = (v102 * snapshot.m_a2);
        const Vector v104 = (v101 + v103);
        const Vector v105 = (snapshot.m_k * snapshot.m_a2);
        const Vector v106 = (v100 - v105);
        const Vector v107 = (v106 - v89);
        const Vector v108 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v107);
        const Vector v109 = (v104 + v108);
        const Vector v110 = (v109 * v32);
        const Vector v111 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v112 = (-v111);
        const Vector v113 = Vector::FusedMultiplyAdd(snapshot.m_a1, snapshot.m_a3, v112);
        const Vector v118 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v119 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v120 = (v118 * v119);
        const Vector v121 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v122 = (v120 + v121);
        const Vector v123 = (v111 + v111);
        const Vector v124 = (v122 - v123);
        const Vector v125 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v113);
        const Vector v126 = (-snapshot.m_k);
        const Vector v127 = (v126 * snapshot.m_a2);
        const Vector v128 = (v125 + v127);
        const Vector v129 = (snapshot.m_k * snapshot.m_a2);
        const Vector v130 = (v124 - v129);
        const Vector v131 = (v130 - v113);
        const Vector v132 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v131);
        const Vector v133 = (v128 + v132);
        const Vector v134 = (v133 * v32);
        const Vector v135 = (v110 * v134);
        const Vector v136 = Vector::FusedMultiplyAdd(v85, v86, v135);
        const Vector v137 = (v15 - v31);
        const Vector v138 = (v15 - v31);
        const Vector v139 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v146 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v147 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v148 = (v146 * v147);
        const Vector v149 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v150 = (v148 + v149);
        const Vector v151 = (v139 + v139);
        const Vector v152 = (v150 - v151);
        const Vector v153 = (v152 * v32);
        const Vector v154 = (snapshot.m_a2 * snapshot.m_a2);
        const Vector v161 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a1);
        const Vector v162 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_a3);
        const Vector v163 = (v161 * v162);
        const Vector v164 = (snapshot.m_a1 * snapshot.m_a3);
        const Vector v165 = (v163 + v164);
        const Vector v166 = (v154 + v154);
        const Vector v167 = (v165 - v166);
        const Vector v168 = (v167 * v32);
        const Vector v169 = (v153 * v168);
        const Vector v170 = Vector::FusedMultiplyAdd(v137, v138, v169);
        const Vector v171 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v136, v170, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v172 = (v84 / v171);
        return v172;
    }

    // Coefficients generated from DSP.TPTSVF.Runtime.tuneCertified.
    //

    struct LogicalSpec
    {
        Vector m_cutoff;
        Vector m_q;
    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const Vector v0 = Math4096::TanPi(spec.m_cutoff);
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / spec.m_q);
        const Vector v6 = (v0 + v1);
        const Vector v7 = Vector::FusedMultiplyAdd(v0, v6, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v8 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v7);
        const Vector v10 = (v0 + v1);
        const Vector v11 = Vector::FusedMultiplyAdd(v0, v10, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v12 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v11);
        const Vector v13 = (v0 * v12);
        const Vector v14 = (v0 + v1);
        const Vector v15 = Vector::FusedMultiplyAdd(v0, v14, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v16 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v15);
        const Vector v17 = (v0 * v16);
        const Vector v18 = (v0 * v17);
        m_state.m_k = v1;
        m_state.m_a1 = v8;
        m_state.m_a2 = v13;
        m_state.m_a3 = v18;
    }

    // Snapshot generated from DSP.TPTSVF.Runtime.snapshot.
    //

    Snapshot MakeSnapshot() const
    {
        Snapshot result{};
        result.m_k = m_state.m_k;
        result.m_a1 = m_state.m_a1;
        result.m_a2 = m_state.m_a2;
        result.m_a3 = m_state.m_a3;
        return result;
    }

    // Prepared coefficients generated from DSP.TPTSVF.Runtime.tunePreparedCertified.
    //

    struct PreparedCoefficients
    {
        Vector m_g;
        Vector m_k;
    };

    void ComputeCoefficientsFromPrepared(const PreparedCoefficients& spec)
    {
        const Vector v4 = (spec.m_g + spec.m_k);
        const Vector v5 = Vector::FusedMultiplyAdd(spec.m_g, v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v6 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v5);
        const Vector v8 = (spec.m_g + spec.m_k);
        const Vector v9 = Vector::FusedMultiplyAdd(spec.m_g, v8, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v10 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v9);
        const Vector v11 = (spec.m_g * v10);
        const Vector v12 = (spec.m_g + spec.m_k);
        const Vector v13 = Vector::FusedMultiplyAdd(spec.m_g, v12, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v14 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v13);
        const Vector v15 = (spec.m_g * v14);
        const Vector v16 = (spec.m_g * v15);
        const Vector v25 = spec.m_k;
        m_state.m_k = v25;
        m_state.m_a1 = v6;
        m_state.m_a2 = v11;
        m_state.m_a3 = v16;
    }

    using NumberType = Number;
    static constexpr size_t x_numChannels = Size;

    using LowPassUIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVFGeneric<Number, Size>, &TPTSVFGeneric<Number, Size>::LowPassMagnitudeSquared>>;

    using BandPassUIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVFGeneric<Number, Size>, &TPTSVFGeneric<Number, Size>::BandPassMagnitudeSquared>>;

    using HighPassUIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVFGeneric<Number, Size>, &TPTSVFGeneric<Number, Size>::HighPassMagnitudeSquared>>;

    using NotchUIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVFGeneric<Number, Size>, &TPTSVFGeneric<Number, Size>::NotchMagnitudeSquared>>;

    using AllPassUIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVFGeneric<Number, Size>, &TPTSVFGeneric<Number, Size>::AllPassMagnitudeSquared>>;

};
