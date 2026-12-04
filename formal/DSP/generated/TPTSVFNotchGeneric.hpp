#pragma once

// Generated from DSP.TPTSVF.Runtime.processNotch. Do not edit.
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
struct TPTSVFNotchGeneric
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
        Vector m_notch;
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
        m_output.m_notch = v12;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.notchMagnitudeSquared.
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
        const Vector v15 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) * input.m_a2);
        const Vector v16 = (v14 + v15);
        const Vector v17 = (input.m_k * input.m_a2);
        const Vector v18 = (v13 - v17);
        const Vector v19 = (v18 - v2);
        const Vector v20 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) * v19);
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

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVFNotchGeneric<Number, Size>, &TPTSVFNotchGeneric<Number, Size>::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
