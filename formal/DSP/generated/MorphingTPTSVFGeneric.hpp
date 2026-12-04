#pragma once

// Generated from DSP.MorphingTPTSVF.Runtime.process. Do not edit.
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
struct MorphingTPTSVFGeneric
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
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

        Vector m_cosine;
        Vector m_sine;
        Vector m_blend;
    };

    struct Input
    {
        Vector m_x;
    };

    struct Output
    {
        Vector m_x;
    };

    State m_state;
    Output m_output;

    void Process(Input& input)
    {
        const Vector v0 = (input.m_x - m_state.m_svf.m_ic2);
        const Vector v1 = (m_state.m_svf.m_a1 * m_state.m_svf.m_ic1);
        const Vector v2 = Vector::FusedMultiplyAdd(m_state.m_svf.m_a2, v0, v1);
        const Vector v3 = Vector::FusedMultiplyAdd(m_state.m_svf.m_a2, m_state.m_svf.m_ic1, m_state.m_svf.m_ic2);
        const Vector v4 = Vector::FusedMultiplyAdd(m_state.m_svf.m_a3, v0, v3);
        const Vector v5 = (-m_state.m_svf.m_k);
        const Vector v6 = Vector::FusedMultiplyAdd(v5, v2, input.m_x);
        const Vector v7 = (v6 - v4);
        const Vector v8 = (-m_state.m_svf.m_ic1);
        const Vector v9 = Vector::FusedMultiplyAdd(v2, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v8);
        m_state.m_svf.m_ic1 = v9;
        const Vector v10 = (-m_state.m_svf.m_ic2);
        const Vector v11 = Vector::FusedMultiplyAdd(v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v10);
        m_state.m_svf.m_ic2 = v11;
        const Vector v16 = (v4 * m_state.m_cosine);
        const Vector v17 = Vector::FusedMultiplyAdd(v2, m_state.m_sine, v16);
        const Vector v18 = (v2 * m_state.m_cosine);
        const Vector v19 = Vector::FusedMultiplyAdd(v7, m_state.m_sine, v18);
        const Vector v20 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), m_state.m_blend, v19, v17);
        m_output.m_x = v20;
    }

    // Response generated from DSP.MorphingTPTSVF.Runtime.Snapshot.magnitudeSquared.
    //

    using Frequency = ::ResponseFrequencyGeneric<Vector>;

    struct Snapshot
    {
        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
        } m_svf;

        Vector m_low;
        Vector m_band;
        Vector m_high;
    };

    static Vector MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const Vector v0 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a1);
        const Vector v4 = Vector::FusedMultiplyAdd(v3, snapshot.m_svf.m_a3, v0);
        const Vector v14 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v15 = (v4 * v14);
        const Vector v16 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a3);
        const Vector v22 = Vector::FusedMultiplyAdd(snapshot.m_svf.m_a1, v21, v16);
        const Vector v30 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v31 = (v22 * v30);
        const Vector v32 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v33 = (snapshot.m_low * v15);
        const Vector v34 = (snapshot.m_high * v31);
        const Vector v35 = (v33 - v34);
        const Vector v36 = (snapshot.m_low * v15);
        const Vector v37 = (snapshot.m_high * v31);
        const Vector v38 = (v36 - v37);
        const Vector v39 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const Vector v40 = (-v39);
        const Vector v41 = Vector::FusedMultiplyAdd(snapshot.m_svf.m_a1, snapshot.m_svf.m_a3, v40);
        const Vector v46 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a1);
        const Vector v47 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a3);
        const Vector v48 = (v46 * v47);
        const Vector v49 = (snapshot.m_svf.m_a1 * snapshot.m_svf.m_a3);
        const Vector v50 = (v48 + v49);
        const Vector v51 = (v39 + v39);
        const Vector v52 = (v50 - v51);
        const Vector v53 = (snapshot.m_low * v41);
        const Vector v54 = (snapshot.m_band * snapshot.m_svf.m_a2);
        const Vector v55 = (v53 + v54);
        const Vector v56 = (snapshot.m_svf.m_k * snapshot.m_svf.m_a2);
        const Vector v57 = (v52 - v56);
        const Vector v58 = (v57 - v41);
        const Vector v59 = (snapshot.m_high * v58);
        const Vector v60 = (v55 + v59);
        const Vector v61 = (v60 * v32);
        const Vector v62 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const Vector v63 = (-v62);
        const Vector v64 = Vector::FusedMultiplyAdd(snapshot.m_svf.m_a1, snapshot.m_svf.m_a3, v63);
        const Vector v69 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a1);
        const Vector v70 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a3);
        const Vector v71 = (v69 * v70);
        const Vector v72 = (snapshot.m_svf.m_a1 * snapshot.m_svf.m_a3);
        const Vector v73 = (v71 + v72);
        const Vector v74 = (v62 + v62);
        const Vector v75 = (v73 - v74);
        const Vector v76 = (snapshot.m_low * v64);
        const Vector v77 = (snapshot.m_band * snapshot.m_svf.m_a2);
        const Vector v78 = (v76 + v77);
        const Vector v79 = (snapshot.m_svf.m_k * snapshot.m_svf.m_a2);
        const Vector v80 = (v75 - v79);
        const Vector v81 = (v80 - v64);
        const Vector v82 = (snapshot.m_high * v81);
        const Vector v83 = (v78 + v82);
        const Vector v84 = (v83 * v32);
        const Vector v85 = (v61 * v84);
        const Vector v86 = Vector::FusedMultiplyAdd(v35, v38, v85);
        const Vector v87 = (snapshot.m_low * v15);
        const Vector v88 = (snapshot.m_high * v31);
        const Vector v89 = (v87 - v88);
        const Vector v90 = (snapshot.m_low * v15);
        const Vector v91 = (snapshot.m_high * v31);
        const Vector v92 = (v90 - v91);
        const Vector v93 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const Vector v94 = (-v93);
        const Vector v95 = Vector::FusedMultiplyAdd(snapshot.m_svf.m_a1, snapshot.m_svf.m_a3, v94);
        const Vector v100 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a1);
        const Vector v101 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a3);
        const Vector v102 = (v100 * v101);
        const Vector v103 = (snapshot.m_svf.m_a1 * snapshot.m_svf.m_a3);
        const Vector v104 = (v102 + v103);
        const Vector v105 = (v93 + v93);
        const Vector v106 = (v104 - v105);
        const Vector v107 = (snapshot.m_low * v95);
        const Vector v108 = (snapshot.m_band * snapshot.m_svf.m_a2);
        const Vector v109 = (v107 + v108);
        const Vector v110 = (snapshot.m_svf.m_k * snapshot.m_svf.m_a2);
        const Vector v111 = (v106 - v110);
        const Vector v112 = (v111 - v95);
        const Vector v113 = (snapshot.m_high * v112);
        const Vector v114 = (v109 + v113);
        const Vector v115 = (v114 * v32);
        const Vector v116 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const Vector v117 = (-v116);
        const Vector v118 = Vector::FusedMultiplyAdd(snapshot.m_svf.m_a1, snapshot.m_svf.m_a3, v117);
        const Vector v123 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a1);
        const Vector v124 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a3);
        const Vector v125 = (v123 * v124);
        const Vector v126 = (snapshot.m_svf.m_a1 * snapshot.m_svf.m_a3);
        const Vector v127 = (v125 + v126);
        const Vector v128 = (v116 + v116);
        const Vector v129 = (v127 - v128);
        const Vector v130 = (snapshot.m_low * v118);
        const Vector v131 = (snapshot.m_band * snapshot.m_svf.m_a2);
        const Vector v132 = (v130 + v131);
        const Vector v133 = (snapshot.m_svf.m_k * snapshot.m_svf.m_a2);
        const Vector v134 = (v129 - v133);
        const Vector v135 = (v134 - v118);
        const Vector v136 = (snapshot.m_high * v135);
        const Vector v137 = (v132 + v136);
        const Vector v138 = (v137 * v32);
        const Vector v139 = (v115 * v138);
        const Vector v140 = Vector::FusedMultiplyAdd(v89, v92, v139);
        const Vector v141 = (v15 - v31);
        const Vector v142 = (v15 - v31);
        const Vector v143 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const Vector v150 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a1);
        const Vector v151 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a3);
        const Vector v152 = (v150 * v151);
        const Vector v153 = (snapshot.m_svf.m_a1 * snapshot.m_svf.m_a3);
        const Vector v154 = (v152 + v153);
        const Vector v155 = (v143 + v143);
        const Vector v156 = (v154 - v155);
        const Vector v157 = (v156 * v32);
        const Vector v158 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const Vector v165 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a1);
        const Vector v166 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_svf.m_a3);
        const Vector v167 = (v165 * v166);
        const Vector v168 = (snapshot.m_svf.m_a1 * snapshot.m_svf.m_a3);
        const Vector v169 = (v167 + v168);
        const Vector v170 = (v158 + v158);
        const Vector v171 = (v169 - v170);
        const Vector v172 = (v171 * v32);
        const Vector v173 = (v157 * v172);
        const Vector v174 = Vector::FusedMultiplyAdd(v141, v142, v173);
        const Vector v175 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v140, v174, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v176 = (v86 / v175);
        return v176;
    }

    struct PreparedResponse
    {
        struct
        {
            Vector m_dc;
            Vector m_nyquist;
            Vector m_middle;
            Vector m_imaginary;
        } m_svf;

        Vector m_low;
        Vector m_high;
    };

    static PreparedResponse PrepareResponse(const Snapshot& input)
    {
        const Vector v0 = (input.m_svf.m_a2 * input.m_svf.m_a2);
        const Vector v1 = (-v0);
        const Vector v2 = Vector::FusedMultiplyAdd(input.m_svf.m_a1, input.m_svf.m_a3, v1);
        const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_svf.m_a1);
        const Vector v4 = Vector::FusedMultiplyAdd(v3, input.m_svf.m_a3, v0);
        const Vector v5 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_svf.m_a3);
        const Vector v6 = Vector::FusedMultiplyAdd(input.m_svf.m_a1, v5, v0);
        const Vector v7 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_svf.m_a1);
        const Vector v8 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_svf.m_a3);
        const Vector v9 = (v7 * v8);
        const Vector v10 = (input.m_svf.m_a1 * input.m_svf.m_a3);
        const Vector v11 = (v9 + v10);
        const Vector v12 = (v0 + v0);
        const Vector v13 = (v11 - v12);
        const Vector v14 = (input.m_low * v2);
        const Vector v15 = (input.m_band * input.m_svf.m_a2);
        const Vector v16 = (v14 + v15);
        const Vector v17 = (input.m_svf.m_k * input.m_svf.m_a2);
        const Vector v18 = (v13 - v17);
        const Vector v19 = (v18 - v2);
        const Vector v20 = (input.m_high * v19);
        const Vector v21 = (v16 + v20);
        PreparedResponse result{};
        result.m_svf.m_dc = v4;
        result.m_svf.m_nyquist = v6;
        result.m_svf.m_middle = v13;
        result.m_svf.m_imaginary = v21;
        result.m_low = input.m_low;
        result.m_high = input.m_high;
        return result;
    }

    static Vector MagnitudeSquaredPrepared(const PreparedResponse& snapshot, const Frequency& input)
    {
        const Vector v0 = (input.m_cosHalf * input.m_cosHalf);
        const Vector v1 = (snapshot.m_svf.m_dc * v0);
        const Vector v2 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v3 = (snapshot.m_svf.m_nyquist * v2);
        const Vector v4 = (input.m_sinHalf * input.m_cosHalf);
        const Vector v5 = (snapshot.m_low * v1);
        const Vector v6 = (snapshot.m_high * v3);
        const Vector v7 = (v5 - v6);
        const Vector v8 = (snapshot.m_low * v1);
        const Vector v9 = (snapshot.m_high * v3);
        const Vector v10 = (v8 - v9);
        const Vector v11 = (snapshot.m_svf.m_imaginary * v4);
        const Vector v12 = (snapshot.m_svf.m_imaginary * v4);
        const Vector v13 = (v11 * v12);
        const Vector v14 = Vector::FusedMultiplyAdd(v7, v10, v13);
        const Vector v15 = (snapshot.m_low * v1);
        const Vector v16 = (snapshot.m_high * v3);
        const Vector v17 = (v15 - v16);
        const Vector v18 = (snapshot.m_low * v1);
        const Vector v19 = (snapshot.m_high * v3);
        const Vector v20 = (v18 - v19);
        const Vector v21 = (snapshot.m_svf.m_imaginary * v4);
        const Vector v22 = (snapshot.m_svf.m_imaginary * v4);
        const Vector v23 = (v21 * v22);
        const Vector v24 = Vector::FusedMultiplyAdd(v17, v20, v23);
        const Vector v25 = (v1 - v3);
        const Vector v26 = (v1 - v3);
        const Vector v27 = (snapshot.m_svf.m_middle * v4);
        const Vector v28 = (snapshot.m_svf.m_middle * v4);
        const Vector v29 = (v27 * v28);
        const Vector v30 = Vector::FusedMultiplyAdd(v25, v26, v29);
        const Vector v31 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v24, v30, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v32 = (v14 / v31);
        return v32;
    }

    // Coefficients generated from DSP.MorphingTPTSVF.Runtime.tuneCertified.
    //

    struct LogicalSpec
    {
        struct
        {
            Vector m_cutoff;
            Vector m_q;
        } m_svf;

        Vector m_blend;
    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const Vector v0 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v1 = (spec.m_blend - v0);
        const Vector v2 = (v1 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v3 = (spec.m_blend / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v4 = Vector::IfLess(v0, spec.m_blend, v2, v3);
        const Vector v5 = Math4096::TanPi(spec.m_svf.m_cutoff);
        const Vector v6 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / spec.m_svf.m_q);
        const Vector v11 = (v5 + v6);
        const Vector v12 = Vector::FusedMultiplyAdd(v5, v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v13 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v12);
        const Vector v15 = (v5 + v6);
        const Vector v16 = Vector::FusedMultiplyAdd(v5, v15, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v17 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v16);
        const Vector v18 = (v5 * v17);
        const Vector v19 = (v5 + v6);
        const Vector v20 = Vector::FusedMultiplyAdd(v5, v19, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v20);
        const Vector v22 = (v5 * v21);
        const Vector v23 = (v5 * v22);
        const Vector v32 = Math4096::Cos2pi(v4);
        const Vector v33 = Math4096::Sin2pi(v4);
        const Vector v34 = spec.m_blend;
        m_state.m_svf.m_k = v6;
        m_state.m_svf.m_a1 = v13;
        m_state.m_svf.m_a2 = v18;
        m_state.m_svf.m_a3 = v23;
        m_state.m_cosine = v32;
        m_state.m_sine = v33;
        m_state.m_blend = v34;
    }

    // Snapshot generated from DSP.MorphingTPTSVF.Runtime.snapshot.
    //

    Snapshot MakeSnapshot() const
    {
        const Vector v0 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v1 = Vector::IfLess(v0, m_state.m_blend, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), m_state.m_cosine);
        const Vector v2 = Vector::IfLess(v0, m_state.m_blend, m_state.m_cosine, m_state.m_sine);
        const Vector v3 = Vector::IfLess(v0, m_state.m_blend, m_state.m_sine, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        Snapshot result{};
        result.m_svf.m_k = m_state.m_svf.m_k;
        result.m_svf.m_a1 = m_state.m_svf.m_a1;
        result.m_svf.m_a2 = m_state.m_svf.m_a2;
        result.m_svf.m_a3 = m_state.m_svf.m_a3;
        result.m_low = v1;
        result.m_band = v2;
        result.m_high = v3;
        return result;
    }

    using NumberType = Number;
    static constexpr size_t x_numChannels = Size;

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<MorphingTPTSVFGeneric<Number, Size>, &MorphingTPTSVFGeneric<Number, Size>::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
