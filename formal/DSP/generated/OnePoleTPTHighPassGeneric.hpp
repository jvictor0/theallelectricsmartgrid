#pragma once

// Generated from DSP.OnePoleTPTHighPass.Runtime.process. Do not edit.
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
struct OnePoleTPTHighPassGeneric
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            Vector m_G;
            Vector m_s;
        } m_lowPass;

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
        const Vector v0 = (input.m_x - m_state.m_lowPass.m_s);
        const Vector v1 = Vector::FusedMultiplyAdd(v0, m_state.m_lowPass.m_G, m_state.m_lowPass.m_s);
        const Vector v2 = Vector::FusedMultiplyAdd(v0, m_state.m_lowPass.m_G, v1);
        m_state.m_lowPass.m_s = v2;
        const Vector v3 = (input.m_x - v1);
        m_output.m_x = v3;
    }

    // Response generated from DSP.OnePoleTPTHighPass.Runtime.highPassMagnitudeSquared.
    //

    using Frequency = ::ResponseFrequencyGeneric<Vector>;

    struct Snapshot
    {
        Vector m_G;
    };

    static Vector MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const Vector v0 = (snapshot.m_G * input.m_cosHalf);
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_G);
        const Vector v2 = (v1 * input.m_sinHalf);
        const Vector v3 = (v2 * v2);
        const Vector v4 = (v2 * v2);
        const Vector v5 = (v2 * v2);
        const Vector v6 = Vector::FusedMultiplyAdd(v0, v0, v5);
        const Vector v7 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v4, v6, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v8 = (v3 / v7);
        return v8;
    }

    // Coefficients generated from DSP.OnePoleTPTHighPass.Runtime.tuneCertified.
    //

    struct LogicalSpec
    {
        Vector m_cutoff;
    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const Vector v0 = Math4096::TanPi(spec.m_cutoff);
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v0);
        const Vector v2 = (v0 / v1);
        m_state.m_lowPass.m_G = v2;
    }

    // Snapshot generated from DSP.OnePoleTPTHighPass.Runtime.snapshot.
    //

    Snapshot MakeSnapshot() const
    {
        Snapshot result{};
        result.m_G = m_state.m_lowPass.m_G;
        return result;
    }

    using NumberType = Number;
    static constexpr size_t x_numChannels = Size;

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<OnePoleTPTHighPassGeneric<Number, Size>, &OnePoleTPTHighPassGeneric<Number, Size>::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
