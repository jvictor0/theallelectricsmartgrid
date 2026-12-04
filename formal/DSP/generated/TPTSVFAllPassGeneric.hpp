#pragma once

// Generated from DSP.TPTSVF.Runtime.processAllPass. Do not edit.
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
struct TPTSVFAllPassGeneric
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
        const Vector v8 = (-m_state.m_ic1);
        const Vector v9 = Vector::FusedMultiplyAdd(v2, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v8);
        m_state.m_ic1 = v9;
        const Vector v10 = (-m_state.m_ic2);
        const Vector v11 = Vector::FusedMultiplyAdd(v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v10);
        m_state.m_ic2 = v11;
        const Vector v13 = (-m_state.m_k);
        const Vector v14 = (v13 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v15 = Vector::FusedMultiplyAdd(v14, v2, input.m_x);
        m_output.m_allPass = v15;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.allPassMagnitudeSquared.
    //

    using Frequency = ::ResponseFrequencyGeneric<Vector>;

    struct Snapshot
    {
        Vector m_k;
        Vector m_a1;
        Vector m_a2;
        Vector m_a3;
    };

    static Vector MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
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

    struct PreparedResponse
    {
        Vector m_dc;
        Vector m_nyquist;
        Vector m_middle;
        Vector m_imaginary;
    };

    static PreparedResponse PrepareResponse(const Snapshot& input)
    {
        const Vector v0 = (input.m_a2 * input.m_a2);
        const Vector v1 = (-v0);
        const Vector v2 = Vector::FusedMultiplyAdd(input.m_a1, input.m_a3, v1);
        const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_a1);
        const Vector v4 = Vector::FusedMultiplyAdd(v3, input.m_a3, v0);
        const Vector v5 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_a3);
        const Vector v6 = Vector::FusedMultiplyAdd(input.m_a1, v5, v0);
        const Vector v7 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_a1);
        const Vector v8 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_a3);
        const Vector v9 = (v7 * v8);
        const Vector v10 = (input.m_a1 * input.m_a3);
        const Vector v11 = (v9 + v10);
        const Vector v12 = (v0 + v0);
        const Vector v13 = (v11 - v12);
        const Vector v14 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v2);
        const Vector v15 = (-input.m_k);
        const Vector v16 = (v15 * input.m_a2);
        const Vector v17 = (v14 + v16);
        const Vector v18 = (input.m_k * input.m_a2);
        const Vector v19 = (v13 - v18);
        const Vector v20 = (v19 - v2);
        const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v20);
        const Vector v22 = (v17 + v21);
        PreparedResponse result{};
        result.m_dc = v4;
        result.m_nyquist = v6;
        result.m_middle = v13;
        result.m_imaginary = v22;
        return result;
    }

    static Vector MagnitudeSquaredPrepared(const PreparedResponse& snapshot, const Frequency& input)
    {
        const Vector v0 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v1 = (snapshot.m_dc * v0);
        const Vector v2 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v3 = (snapshot.m_nyquist * v2);
        const Vector v4 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v5 = (v1 - v3);
        const Vector v6 = (v1 - v3);
        const Vector v7 = (snapshot.m_imaginary * v4);
        const Vector v8 = (snapshot.m_imaginary * v4);
        const Vector v9 = (v7 * v8);
        const Vector v10 = Vector::FusedMultiplyAdd(v5, v6, v9);
        const Vector v11 = (v1 - v3);
        const Vector v12 = (v1 - v3);
        const Vector v13 = (snapshot.m_imaginary * v4);
        const Vector v14 = (snapshot.m_imaginary * v4);
        const Vector v15 = (v13 * v14);
        const Vector v16 = Vector::FusedMultiplyAdd(v11, v12, v15);
        const Vector v17 = (v1 - v3);
        const Vector v18 = (v1 - v3);
        const Vector v19 = (snapshot.m_middle * v4);
        const Vector v20 = (snapshot.m_middle * v4);
        const Vector v21 = (v19 * v20);
        const Vector v22 = Vector::FusedMultiplyAdd(v17, v18, v21);
        const Vector v23 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v16, v22, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v24 = (v10 / v23);
        return v24;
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

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVFAllPassGeneric<Number, Size>, &TPTSVFAllPassGeneric<Number, Size>::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
