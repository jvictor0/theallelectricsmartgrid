#pragma once

// Generated from DSP.TPTLadder.Runtime.processFloat. Do not edit.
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
struct TPTLadder
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        double m_k;
        struct
        {
            double m_G;
            double m_s;
        } m_stage1;

        struct
        {
            double m_G;
            double m_s;
        } m_stage2;

        struct
        {
            double m_G;
            double m_s;
        } m_stage3;

        struct
        {
            double m_G;
            double m_s;
        } m_stage4;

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
        const double v0 = (0.0 - m_state.m_stage1.m_s);
        const double v1 = std::fma(v0, m_state.m_stage1.m_G, m_state.m_stage1.m_s);
        const double v2 = (v1 - m_state.m_stage2.m_s);
        const double v3 = std::fma(v2, m_state.m_stage2.m_G, m_state.m_stage2.m_s);
        const double v4 = (v3 - m_state.m_stage3.m_s);
        const double v5 = std::fma(v4, m_state.m_stage3.m_G, m_state.m_stage3.m_s);
        const double v6 = (v5 - m_state.m_stage4.m_s);
        const double v7 = std::fma(v6, m_state.m_stage4.m_G, m_state.m_stage4.m_s);
        const double v8 = (m_state.m_stage1.m_G * m_state.m_stage2.m_G);
        const double v9 = (v8 * m_state.m_stage3.m_G);
        const double v10 = (v9 * m_state.m_stage4.m_G);
        const double v11 = (-m_state.m_k);
        const double v12 = std::fma(v11, v7, input.m_x);
        const double v13 = std::fma(m_state.m_k, v10, 1.0);
        const double v14 = (v12 / v13);
        const double v15 = (v14 - m_state.m_stage1.m_s);
        const double v16 = std::fma(v15, m_state.m_stage1.m_G, m_state.m_stage1.m_s);
        const double v17 = std::fma(v15, m_state.m_stage1.m_G, v16);
        m_state.m_stage1.m_s = v17;
        const double v18 = (v16 - m_state.m_stage2.m_s);
        const double v19 = std::fma(v18, m_state.m_stage2.m_G, m_state.m_stage2.m_s);
        const double v20 = std::fma(v18, m_state.m_stage2.m_G, v19);
        m_state.m_stage2.m_s = v20;
        const double v21 = (v19 - m_state.m_stage3.m_s);
        const double v22 = std::fma(v21, m_state.m_stage3.m_G, m_state.m_stage3.m_s);
        const double v23 = std::fma(v21, m_state.m_stage3.m_G, v22);
        m_state.m_stage3.m_s = v23;
        const double v24 = (v22 - m_state.m_stage4.m_s);
        const double v25 = std::fma(v24, m_state.m_stage4.m_G, m_state.m_stage4.m_s);
        const double v26 = std::fma(v24, m_state.m_stage4.m_G, v25);
        m_state.m_stage4.m_s = v26;
        m_output.m_x = v25;
    }

    // Response generated from DSP.TPTLadder.Runtime.Snapshot.magnitudeSquaredFloat.
    //

    using Frequency = ::ResponseFrequencyGeneric<double>;

    struct Snapshot
    {
        double m_G1;
        double m_G2;
        double m_G3;
        double m_G4;
        double m_k;
    };

    static double MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const double v0 = (snapshot.m_G1 * input.m_cosHalf);
        const double v1 = (snapshot.m_G2 * input.m_cosHalf);
        const double v2 = (snapshot.m_G3 * input.m_cosHalf);
        const double v3 = (snapshot.m_G4 * input.m_cosHalf);
        const double v4 = (1.0 - snapshot.m_G1);
        const double v5 = (v4 * input.m_sinHalf);
        const double v6 = (1.0 - snapshot.m_G2);
        const double v7 = (v6 * input.m_sinHalf);
        const double v8 = (1.0 - snapshot.m_G3);
        const double v9 = (v8 * input.m_sinHalf);
        const double v10 = (1.0 - snapshot.m_G4);
        const double v11 = (v10 * input.m_sinHalf);
        const double v12 = (v5 * v7);
        const double v13 = (-v12);
        const double v14 = std::fma(v0, v1, v13);
        const double v15 = (v5 * v1);
        const double v16 = std::fma(v0, v7, v15);
        const double v17 = (v16 * v9);
        const double v18 = (-v17);
        const double v19 = std::fma(v14, v2, v18);
        const double v20 = (v16 * v2);
        const double v21 = std::fma(v14, v9, v20);
        const double v22 = (v0 * v1);
        const double v23 = (v22 * v2);
        const double v24 = (v23 * v3);
        const double v25 = (v21 * v11);
        const double v26 = (-v25);
        const double v27 = std::fma(v19, v3, v26);
        const double v28 = std::fma(snapshot.m_k, v24, v27);
        const double v29 = (v21 * v3);
        const double v30 = std::fma(v19, v11, v29);
        const double v31 = (v24 * v24);
        const double v32 = (v24 * v24);
        const bool v33 = (0.0 < v32);
        double v36;
        if (v33)
        {
            const double v34 = (v30 * v30);
            const double v35 = std::fma(v28, v28, v34);
            v36 = v35;
        }
        else
        {
            v36 = 1.0;
        }

        const double v37 = (v31 / v36);
        return v37;
    }

    // Coefficients generated from DSP.TPTLadder.Runtime.tuneCertifiedFloat.
    //

    struct LogicalSpec
    {
        double m_cutoff;
        double m_feedback;
    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const double v0 = Math4096::TanPi(MultiChannelNumber<double, 1>::Splat(spec.m_cutoff))[0];
        const double v1 = (1.0 + v0);
        const double v2 = (v0 / v1);
        const double v4 = Math4096::TanPi(MultiChannelNumber<double, 1>::Splat(spec.m_cutoff))[0];
        const double v5 = (1.0 + v4);
        const double v6 = (v4 / v5);
        const double v8 = Math4096::TanPi(MultiChannelNumber<double, 1>::Splat(spec.m_cutoff))[0];
        const double v9 = (1.0 + v8);
        const double v10 = (v8 / v9);
        const double v12 = Math4096::TanPi(MultiChannelNumber<double, 1>::Splat(spec.m_cutoff))[0];
        const double v13 = (1.0 + v12);
        const double v14 = (v12 / v13);
        const double v16 = spec.m_feedback;
        m_state.m_k = v16;
        m_state.m_stage1.m_G = v2;
        m_state.m_stage2.m_G = v6;
        m_state.m_stage3.m_G = v10;
        m_state.m_stage4.m_G = v14;
    }

    // Snapshot generated from DSP.TPTLadder.Runtime.snapshotFloat.
    //

    Snapshot MakeSnapshot() const
    {
        Snapshot result{};
        result.m_G1 = m_state.m_stage1.m_G;
        result.m_G2 = m_state.m_stage2.m_G;
        result.m_G3 = m_state.m_stage3.m_G;
        result.m_G4 = m_state.m_stage4.m_G;
        result.m_k = m_state.m_k;
        return result;
    }

    using NumberType = decltype(State{}.m_k);
    static constexpr size_t x_numChannels = 1;

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTLadder, &TPTLadder::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
