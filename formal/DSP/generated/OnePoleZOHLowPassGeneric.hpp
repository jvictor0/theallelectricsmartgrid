#pragma once

// Generated from DSP.OnePoleZOHLowPass.step. Do not edit.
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
struct OnePoleZOHLowPassGeneric
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        Vector m_alpha;
        Vector m_y;
    };

    struct Input
    {
        Vector m_x;
    };

    State m_state;

    void Process(Input& input)
    {
        const Vector v0 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - m_state.m_alpha);
        const Vector v1 = (v0 * m_state.m_y);
        const Vector v2 = Vector::FusedMultiplyAdd(m_state.m_alpha, input.m_x, v1);
        m_state.m_y = v2;
    }

    // Response generated from DSP.OnePoleZOHLowPass.Snapshot.magnitudeSquared.
    //

    using Frequency = ::ResponseFrequencyGeneric<Vector>;

    struct Snapshot
    {
        Vector m_alpha;
    };

    static Vector MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const Vector v0 = (snapshot.m_alpha * snapshot.m_alpha);
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_alpha);
        const Vector v2 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)) * v1);
        const Vector v3 = (input.m_sinHalf * input.m_sinHalf);
        const Vector v4 = Vector::FusedMultiplyAdd(v2, v3, v0);
        const Vector v5 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), snapshot.m_alpha, v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v6 = (v0 / v5);
        return v6;
    }

    // Coefficients generated from DSP.OnePoleZOHLowPass.computeCoefficients.
    //

    struct LogicalSpec
    {
        Vector m_cutoff;
    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const Vector v0 = (-(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xC90FDBp-21f : 0x1921FB54442D18p-50)) * spec.m_cutoff));
        const Vector v1 = v0.Exp();
        const Vector v2 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1);
        m_state.m_alpha = v2;
    }

    // Snapshot generated from DSP.OnePoleZOHLowPass.snapshot.
    //

    Snapshot MakeSnapshot() const
    {
        Snapshot result{};
        result.m_alpha = m_state.m_alpha;
        return result;
    }

    using NumberType = Number;
    static constexpr size_t x_numChannels = Size;

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<OnePoleZOHLowPassGeneric<Number, Size>, &OnePoleZOHLowPassGeneric<Number, Size>::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
