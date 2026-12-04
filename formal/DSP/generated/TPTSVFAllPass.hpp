#pragma once

// Generated from DSP.TPTSVF.Runtime.processAllPassFloat. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "Math.hpp"
#include "MultiChannelNumber.hpp"

#include "ResponseFrequency.hpp"
#include "GeneratedFilterUI.hpp"
struct TPTSVFAllPass
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        double m_k;
        double m_a1;
        double m_a2;
        double m_a3;
        double m_ic1;
        double m_ic2;
    };

    struct Input
    {
        double m_x;
    };

    struct Output
    {
        double m_allPass;
    };

    State m_state;
    Output m_output;

    void Process(Input& input)
    {
        const double v0 = (input.m_x - m_state.m_ic2);
        const double v1 = (m_state.m_a1 * m_state.m_ic1);
        const double v2 = std::fma(m_state.m_a2, v0, v1);
        const double v3 = std::fma(m_state.m_a2, m_state.m_ic1, m_state.m_ic2);
        const double v4 = std::fma(m_state.m_a3, v0, v3);
        const double v8 = (-m_state.m_ic1);
        const double v9 = std::fma(v2, 0x10000000000000p-51, v8);
        m_state.m_ic1 = v9;
        const double v10 = (-m_state.m_ic2);
        const double v11 = std::fma(v4, 0x10000000000000p-51, v10);
        m_state.m_ic2 = v11;
        const double v13 = (-m_state.m_k);
        const double v14 = (v13 * 0x10000000000000p-51);
        const double v15 = std::fma(v14, v2, input.m_x);
        m_output.m_allPass = v15;
    }

    // Response generated from DSP.TPTSVF.Runtime.Snapshot.allPassMagnitudeSquaredFloat.
    //

    using Frequency = ::ResponseFrequencyGeneric<double>;

    struct Snapshot
    {
        double m_k;
        double m_a1;
        double m_a2;
        double m_a3;
    };

    static double MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const double v0 = (snapshot.m_a2 * snapshot.m_a2);
        const double v3 = (1.0 - snapshot.m_a1);
        const double v4 = std::fma(v3, snapshot.m_a3, v0);
        const double v14 = (input.m_cosHalf * input.m_cosHalf);
        const double v15 = (v4 * v14);
        const double v16 = (snapshot.m_a2 * snapshot.m_a2);
        const double v21 = (1.0 - snapshot.m_a3);
        const double v22 = std::fma(snapshot.m_a1, v21, v16);
        const double v30 = (input.m_sinHalf * input.m_sinHalf);
        const double v31 = (v22 * v30);
        const double v32 = (input.m_sinHalf * input.m_cosHalf);
        const double v33 = (v15 - v31);
        const double v34 = (v15 - v31);
        const double v35 = (snapshot.m_a2 * snapshot.m_a2);
        const double v36 = (-v35);
        const double v37 = std::fma(snapshot.m_a1, snapshot.m_a3, v36);
        const double v42 = (1.0 - snapshot.m_a1);
        const double v43 = (1.0 - snapshot.m_a3);
        const double v44 = (v42 * v43);
        const double v45 = (snapshot.m_a1 * snapshot.m_a3);
        const double v46 = (v44 + v45);
        const double v47 = (v35 + v35);
        const double v48 = (v46 - v47);
        const double v49 = (1.0 * v37);
        const double v50 = (-snapshot.m_k);
        const double v51 = (v50 * snapshot.m_a2);
        const double v52 = (v49 + v51);
        const double v53 = (snapshot.m_k * snapshot.m_a2);
        const double v54 = (v48 - v53);
        const double v55 = (v54 - v37);
        const double v56 = (1.0 * v55);
        const double v57 = (v52 + v56);
        const double v58 = (v57 * v32);
        const double v59 = (snapshot.m_a2 * snapshot.m_a2);
        const double v60 = (-v59);
        const double v61 = std::fma(snapshot.m_a1, snapshot.m_a3, v60);
        const double v66 = (1.0 - snapshot.m_a1);
        const double v67 = (1.0 - snapshot.m_a3);
        const double v68 = (v66 * v67);
        const double v69 = (snapshot.m_a1 * snapshot.m_a3);
        const double v70 = (v68 + v69);
        const double v71 = (v59 + v59);
        const double v72 = (v70 - v71);
        const double v73 = (1.0 * v61);
        const double v74 = (-snapshot.m_k);
        const double v75 = (v74 * snapshot.m_a2);
        const double v76 = (v73 + v75);
        const double v77 = (snapshot.m_k * snapshot.m_a2);
        const double v78 = (v72 - v77);
        const double v79 = (v78 - v61);
        const double v80 = (1.0 * v79);
        const double v81 = (v76 + v80);
        const double v82 = (v81 * v32);
        const double v83 = (v58 * v82);
        const double v84 = std::fma(v33, v34, v83);
        const double v85 = (v15 - v31);
        const double v86 = (v15 - v31);
        const double v87 = (snapshot.m_a2 * snapshot.m_a2);
        const double v88 = (-v87);
        const double v89 = std::fma(snapshot.m_a1, snapshot.m_a3, v88);
        const double v94 = (1.0 - snapshot.m_a1);
        const double v95 = (1.0 - snapshot.m_a3);
        const double v96 = (v94 * v95);
        const double v97 = (snapshot.m_a1 * snapshot.m_a3);
        const double v98 = (v96 + v97);
        const double v99 = (v87 + v87);
        const double v100 = (v98 - v99);
        const double v101 = (1.0 * v89);
        const double v102 = (-snapshot.m_k);
        const double v103 = (v102 * snapshot.m_a2);
        const double v104 = (v101 + v103);
        const double v105 = (snapshot.m_k * snapshot.m_a2);
        const double v106 = (v100 - v105);
        const double v107 = (v106 - v89);
        const double v108 = (1.0 * v107);
        const double v109 = (v104 + v108);
        const double v110 = (v109 * v32);
        const double v111 = (snapshot.m_a2 * snapshot.m_a2);
        const double v112 = (-v111);
        const double v113 = std::fma(snapshot.m_a1, snapshot.m_a3, v112);
        const double v118 = (1.0 - snapshot.m_a1);
        const double v119 = (1.0 - snapshot.m_a3);
        const double v120 = (v118 * v119);
        const double v121 = (snapshot.m_a1 * snapshot.m_a3);
        const double v122 = (v120 + v121);
        const double v123 = (v111 + v111);
        const double v124 = (v122 - v123);
        const double v125 = (1.0 * v113);
        const double v126 = (-snapshot.m_k);
        const double v127 = (v126 * snapshot.m_a2);
        const double v128 = (v125 + v127);
        const double v129 = (snapshot.m_k * snapshot.m_a2);
        const double v130 = (v124 - v129);
        const double v131 = (v130 - v113);
        const double v132 = (1.0 * v131);
        const double v133 = (v128 + v132);
        const double v134 = (v133 * v32);
        const double v135 = (v110 * v134);
        const double v136 = std::fma(v85, v86, v135);
        const bool v137 = (0.0 < v136);
        double v172;
        if (v137)
        {
            const double v138 = (v15 - v31);
            const double v139 = (v15 - v31);
            const double v140 = (snapshot.m_a2 * snapshot.m_a2);
            const double v147 = (1.0 - snapshot.m_a1);
            const double v148 = (1.0 - snapshot.m_a3);
            const double v149 = (v147 * v148);
            const double v150 = (snapshot.m_a1 * snapshot.m_a3);
            const double v151 = (v149 + v150);
            const double v152 = (v140 + v140);
            const double v153 = (v151 - v152);
            const double v154 = (v153 * v32);
            const double v155 = (snapshot.m_a2 * snapshot.m_a2);
            const double v162 = (1.0 - snapshot.m_a1);
            const double v163 = (1.0 - snapshot.m_a3);
            const double v164 = (v162 * v163);
            const double v165 = (snapshot.m_a1 * snapshot.m_a3);
            const double v166 = (v164 + v165);
            const double v167 = (v155 + v155);
            const double v168 = (v166 - v167);
            const double v169 = (v168 * v32);
            const double v170 = (v154 * v169);
            const double v171 = std::fma(v138, v139, v170);
            v172 = v171;
        }
        else
        {
            v172 = 1.0;
        }

        const double v173 = (v84 / v172);
        return v173;
    }

    // Coefficients generated from DSP.TPTSVF.Runtime.tuneCertifiedFloat.
    //

    struct LogicalSpec
    {
        double m_cutoff;
        double m_q;
    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const double v0 = Math4096::TanPi(MultiChannelNumber<double, 1>::Splat(spec.m_cutoff))[0];
        const double v1 = (1.0 / spec.m_q);
        const double v6 = (v0 + v1);
        const double v7 = std::fma(v0, v6, 1.0);
        const double v8 = (1.0 / v7);
        const double v10 = (v0 + v1);
        const double v11 = std::fma(v0, v10, 1.0);
        const double v12 = (1.0 / v11);
        const double v13 = (v0 * v12);
        const double v14 = (v0 + v1);
        const double v15 = std::fma(v0, v14, 1.0);
        const double v16 = (1.0 / v15);
        const double v17 = (v0 * v16);
        const double v18 = (v0 * v17);
        m_state.m_k = v1;
        m_state.m_a1 = v8;
        m_state.m_a2 = v13;
        m_state.m_a3 = v18;
    }

    // Snapshot generated from DSP.TPTSVF.Runtime.snapshotFloat.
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

    // Prepared coefficients generated from DSP.TPTSVF.Runtime.tunePreparedCertifiedFloat.
    //

    struct PreparedCoefficients
    {
        double m_g;
        double m_k;
    };

    void ComputeCoefficientsFromPrepared(const PreparedCoefficients& spec)
    {
        const double v4 = (spec.m_g + spec.m_k);
        const double v5 = std::fma(spec.m_g, v4, 1.0);
        const double v6 = (1.0 / v5);
        const double v8 = (spec.m_g + spec.m_k);
        const double v9 = std::fma(spec.m_g, v8, 1.0);
        const double v10 = (1.0 / v9);
        const double v11 = (spec.m_g * v10);
        const double v12 = (spec.m_g + spec.m_k);
        const double v13 = std::fma(spec.m_g, v12, 1.0);
        const double v14 = (1.0 / v13);
        const double v15 = (spec.m_g * v14);
        const double v16 = (spec.m_g * v15);
        const double v25 = spec.m_k;
        m_state.m_k = v25;
        m_state.m_a1 = v6;
        m_state.m_a2 = v11;
        m_state.m_a3 = v16;
    }

    using NumberType = decltype(State{}.m_k);
    static constexpr size_t x_numChannels = 1;

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTSVFAllPass, &TPTSVFAllPass::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
