#pragma once

// Generated from DSP.TPTBaseWidth.Runtime.processFloat. Do not edit.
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
struct TPTBaseWidth
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            struct
            {
                double m_G;
                double m_s;
            } m_lowPass;

        } m_highPass;

        struct
        {
            double m_G;
            double m_s;
        } m_lowPass;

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
        const double v0 = (input.m_x - m_state.m_highPass.m_lowPass.m_s);
        const double v1 = std::fma(v0, m_state.m_highPass.m_lowPass.m_G, m_state.m_highPass.m_lowPass.m_s);
        const double v2 = std::fma(v0, m_state.m_highPass.m_lowPass.m_G, v1);
        m_state.m_highPass.m_lowPass.m_s = v2;
        const double v3 = (input.m_x - v1);
        const double v4 = (v3 - m_state.m_lowPass.m_s);
        const double v5 = std::fma(v4, m_state.m_lowPass.m_G, m_state.m_lowPass.m_s);
        const double v6 = std::fma(v4, m_state.m_lowPass.m_G, v5);
        m_state.m_lowPass.m_s = v6;
        m_output.m_x = v5;
    }

    // Response generated from DSP.TPTBaseWidth.Runtime.Snapshot.magnitudeSquaredFloat.
    //

    using Frequency = ::ResponseFrequencyGeneric<double>;

    struct Snapshot
    {
        struct
        {
            double m_G;
        } m_highPass;

        struct
        {
            double m_G;
        } m_lowPass;

    };

    static double MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const double v0 = (snapshot.m_highPass.m_G * input.m_cosHalf);
        const double v1 = (1.0 - snapshot.m_highPass.m_G);
        const double v2 = (v1 * input.m_sinHalf);
        const double v3 = (snapshot.m_lowPass.m_G * input.m_cosHalf);
        const double v4 = (1.0 - snapshot.m_lowPass.m_G);
        const double v5 = (v4 * input.m_sinHalf);
        const double v6 = (v2 * v2);
        const double v7 = (v2 * v2);
        const bool v8 = (0.0 < v7);
        double v11;
        if (v8)
        {
            const double v9 = (v2 * v2);
            const double v10 = std::fma(v0, v0, v9);
            v11 = v10;
        }
        else
        {
            v11 = 1.0;
        }

        const double v12 = (v6 / v11);
        const double v13 = (v3 * v3);
        const double v14 = (v3 * v3);
        const bool v15 = (0.0 < v14);
        double v18;
        if (v15)
        {
            const double v16 = (v5 * v5);
            const double v17 = std::fma(v3, v3, v16);
            v18 = v17;
        }
        else
        {
            v18 = 1.0;
        }

        const double v19 = (v13 / v18);
        const double v20 = (v12 * v19);
        return v20;
    }

    // Coefficients generated from DSP.TPTBaseWidth.Runtime.tuneCertifiedFloat.
    //

    struct LogicalSpec
    {
        struct
        {
            double m_cutoff;
        } m_highPass;

        struct
        {
            double m_cutoff;
        } m_lowPass;

    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const double v0 = Math4096::TanPi(MultiChannelNumber<double, 1>::Splat(spec.m_highPass.m_cutoff))[0];
        const double v1 = (1.0 + v0);
        const double v2 = (v0 / v1);
        const double v4 = Math4096::TanPi(MultiChannelNumber<double, 1>::Splat(spec.m_lowPass.m_cutoff))[0];
        const double v5 = (1.0 + v4);
        const double v6 = (v4 / v5);
        m_state.m_highPass.m_lowPass.m_G = v2;
        m_state.m_lowPass.m_G = v6;
    }

    // Snapshot generated from DSP.TPTBaseWidth.Runtime.snapshotFloat.
    //

    Snapshot MakeSnapshot() const
    {
        Snapshot result{};
        result.m_highPass.m_G = m_state.m_highPass.m_lowPass.m_G;
        result.m_lowPass.m_G = m_state.m_lowPass.m_G;
        return result;
    }

    using NumberType = decltype(State{}.m_highPass.m_lowPass.m_G);
    static constexpr size_t x_numChannels = 1;

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTBaseWidth, &TPTBaseWidth::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
