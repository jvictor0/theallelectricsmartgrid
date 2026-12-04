#pragma once

// Generated from DSP.OnePoleTPTHighPass.Runtime.processFloat. Do not edit.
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
struct OnePoleTPTHighPass
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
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
        const double v0 = (input.m_x - m_state.m_lowPass.m_s);
        const double v1 = std::fma(v0, m_state.m_lowPass.m_G, m_state.m_lowPass.m_s);
        const double v2 = std::fma(v0, m_state.m_lowPass.m_G, v1);
        m_state.m_lowPass.m_s = v2;
        const double v3 = (input.m_x - v1);
        m_output.m_x = v3;
    }

    // Response generated from DSP.OnePoleTPTHighPass.Runtime.highPassMagnitudeSquaredFloat.
    //

    using Frequency = ::ResponseFrequencyGeneric<double>;

    struct Snapshot
    {
        double m_G;
    };

    static double MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const double v0 = (snapshot.m_G * input.m_cosHalf);
        const double v1 = (1.0 - snapshot.m_G);
        const double v2 = (v1 * input.m_sinHalf);
        const double v3 = (v2 * v2);
        const double v4 = (v2 * v2);
        const bool v5 = (0.0 < v4);
        double v8;
        if (v5)
        {
            const double v6 = (v2 * v2);
            const double v7 = std::fma(v0, v0, v6);
            v8 = v7;
        }
        else
        {
            v8 = 1.0;
        }

        const double v9 = (v3 / v8);
        return v9;
    }

    // Coefficients generated from DSP.OnePoleTPTHighPass.Runtime.tuneCertifiedFloat.
    //

    struct LogicalSpec
    {
        double m_cutoff;
    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const double v0 = Math4096::TanPi(MultiChannelNumber<double, 1>::Splat(spec.m_cutoff))[0];
        const double v1 = (1.0 + v0);
        const double v2 = (v0 / v1);
        m_state.m_lowPass.m_G = v2;
    }

    // Snapshot generated from DSP.OnePoleTPTHighPass.Runtime.snapshotFloat.
    //

    Snapshot MakeSnapshot() const
    {
        Snapshot result{};
        result.m_G = m_state.m_lowPass.m_G;
        return result;
    }

    using NumberType = decltype(State{}.m_lowPass.m_G);
    static constexpr size_t x_numChannels = 1;

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<OnePoleTPTHighPass, &OnePoleTPTHighPass::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
