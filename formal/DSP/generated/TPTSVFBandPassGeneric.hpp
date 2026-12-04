#pragma once

// Generated from DSP.TPTSVF.Runtime.processBandPass. Do not edit.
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
struct TPTSVFBandPassGeneric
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
        Vector m_bandPass;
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
        m_output.m_bandPass = v2;
        const Vector v10 = (-m_state.m_ic2);
        const Vector v11 = Vector::FusedMultiplyAdd(v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v10);
        m_state.m_ic2 = v11;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.bandPassMagnitudeSquared.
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
        const Vector v14 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v2);
        const Vector v15 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * input.m_a2);
        const Vector v16 = (v14 + v15);
        const Vector v17 = (input.m_k * input.m_a2);
        const Vector v18 = (v13 - v17);
        const Vector v19 = (v18 - v2);
        const Vector v20 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * v19);
        const Vector v21 = (v16 + v20);
        PreparedResponse result{};
        result.m_dc = v4;
        result.m_nyquist = v6;
        result.m_middle = v13;
        result.m_imaginary = v21;
        return result;
    }

    static Vector MagnitudeSquaredPrepared(const PreparedResponse& snapshot, const Frequency& input)
    {
        const Vector v0 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v1 = (snapshot.m_dc * v0);
        const Vector v2 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v3 = (snapshot.m_nyquist * v2);
        const Vector v4 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v5 = (snapshot.m_imaginary * v4);
        const Vector v6 = (snapshot.m_imaginary * v4);
        const Vector v7 = (v5 * v6);
        const Vector v8 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v7);
        const Vector v9 = (snapshot.m_imaginary * v4);
        const Vector v10 = (snapshot.m_imaginary * v4);
        const Vector v11 = (v9 * v10);
        const Vector v12 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v11);
        const Vector v13 = (v1 - v3);
        const Vector v14 = (v1 - v3);
        const Vector v15 = (snapshot.m_middle * v4);
        const Vector v16 = (snapshot.m_middle * v4);
        const Vector v17 = (v15 * v16);
        const Vector v18 = Vector::FusedMultiplyAdd(v13, v14, v17);
        const Vector v19 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v12, v18, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v20 = (v8 / v19);
        return v20;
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

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVFBandPassGeneric<Number, Size>, &TPTSVFBandPassGeneric<Number, Size>::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
