#pragma once

// Generated from DSP.MorphingTPTSVF.Runtime.processFloat. Do not edit.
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
struct MorphingTPTSVF
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            double m_k;
            double m_a1;
            double m_a2;
            double m_a3;
            double m_ic1;
            double m_ic2;
        } m_svf;

        double m_cosine;
        double m_sine;
        double m_blend;
    };

    struct Input
    {
        double m_x;
    };

    struct Output
    {
        double m_x;
    };

    State m_state;
    Output m_output;

    void Process(Input& input)
    {
        const double v0 = (input.m_x - m_state.m_svf.m_ic2);
        const double v1 = (m_state.m_svf.m_a1 * m_state.m_svf.m_ic1);
        const double v2 = std::fma(m_state.m_svf.m_a2, v0, v1);
        const double v3 = std::fma(m_state.m_svf.m_a2, m_state.m_svf.m_ic1, m_state.m_svf.m_ic2);
        const double v4 = std::fma(m_state.m_svf.m_a3, v0, v3);
        const double v5 = (-m_state.m_svf.m_k);
        const double v6 = std::fma(v5, v2, input.m_x);
        const double v7 = (v6 - v4);
        const double v8 = (-m_state.m_svf.m_ic1);
        const double v9 = std::fma(v2, 0x10000000000000p-51, v8);
        m_state.m_svf.m_ic1 = v9;
        const double v10 = (-m_state.m_svf.m_ic2);
        const double v11 = std::fma(v4, 0x10000000000000p-51, v10);
        m_state.m_svf.m_ic2 = v11;
        const double v16 = (v4 * m_state.m_cosine);
        const double v17 = std::fma(v2, m_state.m_sine, v16);
        const double v18 = (v2 * m_state.m_cosine);
        const double v19 = std::fma(v7, m_state.m_sine, v18);
        const bool v20 = (0x10000000000000p-53 < m_state.m_blend);
        double v21;
        if (v20)
        {
            v21 = v19;
        }
        else
        {
            v21 = v17;
        }
        m_output.m_x = v21;

    }

    // Response generated from DSP.MorphingTPTSVF.Runtime.Snapshot.magnitudeSquaredFloat.
    //

    using Frequency = ::ResponseFrequencyGeneric<double>;

    struct Snapshot
    {
        struct
        {
            double m_k;
            double m_a1;
            double m_a2;
            double m_a3;
        } m_svf;

        double m_low;
        double m_band;
        double m_high;
    };

    static double MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const double v0 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const double v3 = (1.0 - snapshot.m_svf.m_a1);
        const double v4 = std::fma(v3, snapshot.m_svf.m_a3, v0);
        const double v14 = (input.m_cosHalf * input.m_cosHalf);
        const double v15 = (v4 * v14);
        const double v16 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const double v21 = (1.0 - snapshot.m_svf.m_a3);
        const double v22 = std::fma(snapshot.m_svf.m_a1, v21, v16);
        const double v30 = (input.m_sinHalf * input.m_sinHalf);
        const double v31 = (v22 * v30);
        const double v32 = (input.m_sinHalf * input.m_cosHalf);
        const double v33 = (snapshot.m_low * v15);
        const double v34 = (snapshot.m_high * v31);
        const double v35 = (v33 - v34);
        const double v36 = (snapshot.m_low * v15);
        const double v37 = (snapshot.m_high * v31);
        const double v38 = (v36 - v37);
        const double v39 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const double v40 = (-v39);
        const double v41 = std::fma(snapshot.m_svf.m_a1, snapshot.m_svf.m_a3, v40);
        const double v46 = (1.0 - snapshot.m_svf.m_a1);
        const double v47 = (1.0 - snapshot.m_svf.m_a3);
        const double v48 = (v46 * v47);
        const double v49 = (snapshot.m_svf.m_a1 * snapshot.m_svf.m_a3);
        const double v50 = (v48 + v49);
        const double v51 = (v39 + v39);
        const double v52 = (v50 - v51);
        const double v53 = (snapshot.m_low * v41);
        const double v54 = (snapshot.m_band * snapshot.m_svf.m_a2);
        const double v55 = (v53 + v54);
        const double v56 = (snapshot.m_svf.m_k * snapshot.m_svf.m_a2);
        const double v57 = (v52 - v56);
        const double v58 = (v57 - v41);
        const double v59 = (snapshot.m_high * v58);
        const double v60 = (v55 + v59);
        const double v61 = (v60 * v32);
        const double v62 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const double v63 = (-v62);
        const double v64 = std::fma(snapshot.m_svf.m_a1, snapshot.m_svf.m_a3, v63);
        const double v69 = (1.0 - snapshot.m_svf.m_a1);
        const double v70 = (1.0 - snapshot.m_svf.m_a3);
        const double v71 = (v69 * v70);
        const double v72 = (snapshot.m_svf.m_a1 * snapshot.m_svf.m_a3);
        const double v73 = (v71 + v72);
        const double v74 = (v62 + v62);
        const double v75 = (v73 - v74);
        const double v76 = (snapshot.m_low * v64);
        const double v77 = (snapshot.m_band * snapshot.m_svf.m_a2);
        const double v78 = (v76 + v77);
        const double v79 = (snapshot.m_svf.m_k * snapshot.m_svf.m_a2);
        const double v80 = (v75 - v79);
        const double v81 = (v80 - v64);
        const double v82 = (snapshot.m_high * v81);
        const double v83 = (v78 + v82);
        const double v84 = (v83 * v32);
        const double v85 = (v61 * v84);
        const double v86 = std::fma(v35, v38, v85);
        const double v87 = (snapshot.m_low * v15);
        const double v88 = (snapshot.m_high * v31);
        const double v89 = (v87 - v88);
        const double v90 = (snapshot.m_low * v15);
        const double v91 = (snapshot.m_high * v31);
        const double v92 = (v90 - v91);
        const double v93 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const double v94 = (-v93);
        const double v95 = std::fma(snapshot.m_svf.m_a1, snapshot.m_svf.m_a3, v94);
        const double v100 = (1.0 - snapshot.m_svf.m_a1);
        const double v101 = (1.0 - snapshot.m_svf.m_a3);
        const double v102 = (v100 * v101);
        const double v103 = (snapshot.m_svf.m_a1 * snapshot.m_svf.m_a3);
        const double v104 = (v102 + v103);
        const double v105 = (v93 + v93);
        const double v106 = (v104 - v105);
        const double v107 = (snapshot.m_low * v95);
        const double v108 = (snapshot.m_band * snapshot.m_svf.m_a2);
        const double v109 = (v107 + v108);
        const double v110 = (snapshot.m_svf.m_k * snapshot.m_svf.m_a2);
        const double v111 = (v106 - v110);
        const double v112 = (v111 - v95);
        const double v113 = (snapshot.m_high * v112);
        const double v114 = (v109 + v113);
        const double v115 = (v114 * v32);
        const double v116 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
        const double v117 = (-v116);
        const double v118 = std::fma(snapshot.m_svf.m_a1, snapshot.m_svf.m_a3, v117);
        const double v123 = (1.0 - snapshot.m_svf.m_a1);
        const double v124 = (1.0 - snapshot.m_svf.m_a3);
        const double v125 = (v123 * v124);
        const double v126 = (snapshot.m_svf.m_a1 * snapshot.m_svf.m_a3);
        const double v127 = (v125 + v126);
        const double v128 = (v116 + v116);
        const double v129 = (v127 - v128);
        const double v130 = (snapshot.m_low * v118);
        const double v131 = (snapshot.m_band * snapshot.m_svf.m_a2);
        const double v132 = (v130 + v131);
        const double v133 = (snapshot.m_svf.m_k * snapshot.m_svf.m_a2);
        const double v134 = (v129 - v133);
        const double v135 = (v134 - v118);
        const double v136 = (snapshot.m_high * v135);
        const double v137 = (v132 + v136);
        const double v138 = (v137 * v32);
        const double v139 = (v115 * v138);
        const double v140 = std::fma(v89, v92, v139);
        const bool v141 = (0.0 < v140);
        double v176;
        if (v141)
        {
            const double v142 = (v15 - v31);
            const double v143 = (v15 - v31);
            const double v144 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
            const double v151 = (1.0 - snapshot.m_svf.m_a1);
            const double v152 = (1.0 - snapshot.m_svf.m_a3);
            const double v153 = (v151 * v152);
            const double v154 = (snapshot.m_svf.m_a1 * snapshot.m_svf.m_a3);
            const double v155 = (v153 + v154);
            const double v156 = (v144 + v144);
            const double v157 = (v155 - v156);
            const double v158 = (v157 * v32);
            const double v159 = (snapshot.m_svf.m_a2 * snapshot.m_svf.m_a2);
            const double v166 = (1.0 - snapshot.m_svf.m_a1);
            const double v167 = (1.0 - snapshot.m_svf.m_a3);
            const double v168 = (v166 * v167);
            const double v169 = (snapshot.m_svf.m_a1 * snapshot.m_svf.m_a3);
            const double v170 = (v168 + v169);
            const double v171 = (v159 + v159);
            const double v172 = (v170 - v171);
            const double v173 = (v172 * v32);
            const double v174 = (v158 * v173);
            const double v175 = std::fma(v142, v143, v174);
            v176 = v175;
        }
        else
        {
            v176 = 1.0;
        }

        const double v177 = (v86 / v176);
        return v177;
    }

    // Coefficients generated from DSP.MorphingTPTSVF.Runtime.tuneFloat.
    //

    struct LogicalSpec
    {
        struct
        {
            double m_cutoff;
            double m_q;
        } m_svf;

        double m_blend;
    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const double v0 = Math4096::TanPi(MultiChannelNumber<double, 1>::Splat(spec.m_svf.m_cutoff))[0];
        const double v1 = (1.0 / spec.m_svf.m_q);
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
        const double v27 = (1.0 / 0x10000000000000p-51);
        const bool v28 = (v27 < spec.m_blend);
        double v32;
        if (v28)
        {
            const double v29 = (spec.m_blend - v27);
            const double v30 = (v29 / 0x10000000000000p-51);
            v32 = v30;
        }
        else
        {
            const double v31 = (spec.m_blend / 0x10000000000000p-51);
            v32 = v31;
        }

        const double v33 = Math4096::Cos2pi(MultiChannelNumber<double, 1>::Splat(v32))[0];
        const double v34 = Math4096::Sin2pi(MultiChannelNumber<double, 1>::Splat(v32))[0];
        const double v35 = spec.m_blend;
        m_state.m_svf.m_k = v1;
        m_state.m_svf.m_a1 = v8;
        m_state.m_svf.m_a2 = v13;
        m_state.m_svf.m_a3 = v18;
        m_state.m_cosine = v33;
        m_state.m_sine = v34;
        m_state.m_blend = v35;
    }

    // Snapshot generated from DSP.MorphingTPTSVF.Runtime.snapshotFloat.
    //

    Snapshot MakeSnapshot() const
    {
        const double v0 = (1.0 / 0x10000000000000p-51);
        const bool v1 = (v0 < m_state.m_blend);
        double v2;
        if (v1)
        {
            v2 = 0.0;
        }
        else
        {
            v2 = m_state.m_cosine;
        }

        const bool v3 = (v0 < m_state.m_blend);
        double v4;
        if (v3)
        {
            v4 = m_state.m_cosine;
        }
        else
        {
            v4 = m_state.m_sine;
        }

        const bool v5 = (v0 < m_state.m_blend);
        double v6;
        if (v5)
        {
            v6 = m_state.m_sine;
        }
        else
        {
            v6 = 0.0;
        }

        Snapshot result{};
        result.m_svf.m_k = m_state.m_svf.m_k;
        result.m_svf.m_a1 = m_state.m_svf.m_a1;
        result.m_svf.m_a2 = m_state.m_svf.m_a2;
        result.m_svf.m_a3 = m_state.m_svf.m_a3;
        result.m_low = v2;
        result.m_band = v4;
        result.m_high = v6;
        return result;
    }

    using NumberType = decltype(State{}.m_svf.m_k);
    static constexpr size_t x_numChannels = 1;

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<MorphingTPTSVF, &MorphingTPTSVF::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
