#pragma once

// Generated from DSP.TPTBaseWidth.Runtime.process. Do not edit.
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
struct TPTBaseWidthGeneric
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            struct
            {
                Vector m_G;
                Vector m_s;
            } m_lowPass;

        } m_highPass;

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
        const Vector v0 = (input.m_x - m_state.m_highPass.m_lowPass.m_s);
        const Vector v1 = Vector::FusedMultiplyAdd(v0, m_state.m_highPass.m_lowPass.m_G, m_state.m_highPass.m_lowPass.m_s);
        const Vector v2 = Vector::FusedMultiplyAdd(v0, m_state.m_highPass.m_lowPass.m_G, v1);
        m_state.m_highPass.m_lowPass.m_s = v2;
        const Vector v3 = (input.m_x - v1);
        const Vector v4 = (v3 - m_state.m_lowPass.m_s);
        const Vector v5 = Vector::FusedMultiplyAdd(v4, m_state.m_lowPass.m_G, m_state.m_lowPass.m_s);
        const Vector v6 = Vector::FusedMultiplyAdd(v4, m_state.m_lowPass.m_G, v5);
        m_state.m_lowPass.m_s = v6;
        m_output.m_x = v5;
    }

    // Response generated from DSP.TPTBaseWidth.Runtime.Snapshot.magnitudeSquared.
    //

    using Frequency = ::ResponseFrequencyGeneric<Vector>;

    struct Snapshot
    {
        struct
        {
            Vector m_G;
        } m_highPass;

        struct
        {
            Vector m_G;
        } m_lowPass;

    };

    static Vector MagnitudeSquared(const Snapshot& snapshot, const Frequency& input)
    {
        const Vector v0 = (snapshot.m_highPass.m_G * input.m_cosHalf);
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_highPass.m_G);
        const Vector v2 = (v1 * input.m_sinHalf);
        const Vector v3 = (snapshot.m_lowPass.m_G * input.m_cosHalf);
        const Vector v4 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - snapshot.m_lowPass.m_G);
        const Vector v5 = (v4 * input.m_sinHalf);
        const Vector v6 = (v2 * v2);
        const Vector v7 = (v2 * v2);
        const Vector v8 = (v2 * v2);
        const Vector v9 = Vector::FusedMultiplyAdd(v0, v0, v8);
        const Vector v10 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v7, v9, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v11 = (v6 / v10);
        const Vector v12 = (v3 * v3);
        const Vector v13 = (v3 * v3);
        const Vector v14 = (v5 * v5);
        const Vector v15 = Vector::FusedMultiplyAdd(v3, v3, v14);
        const Vector v16 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v13, v15, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v17 = (v12 / v16);
        const Vector v18 = (v11 * v17);
        return v18;
    }

    struct PreparedResponse
    {
        Vector m_highG;
        Vector m_highComplement;
        Vector m_lowG;
        Vector m_lowComplement;
    };

    static PreparedResponse PrepareResponse(const Snapshot& input)
    {
        const Vector v0 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_highPass.m_G);
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_lowPass.m_G);
        PreparedResponse result{};
        result.m_highG = input.m_highPass.m_G;
        result.m_highComplement = v0;
        result.m_lowG = input.m_lowPass.m_G;
        result.m_lowComplement = v1;
        return result;
    }

    static Vector MagnitudeSquaredPrepared(const PreparedResponse& snapshot, const Frequency& input)
    {
        const Vector v0 = (snapshot.m_highG * input.m_cosHalf);
        const Vector v1 = (snapshot.m_highComplement * input.m_sinHalf);
        const Vector v2 = (snapshot.m_lowG * input.m_cosHalf);
        const Vector v3 = (snapshot.m_lowComplement * input.m_sinHalf);
        const Vector v4 = (v1 * v1);
        const Vector v5 = (v1 * v1);
        const Vector v6 = (v1 * v1);
        const Vector v7 = Vector::FusedMultiplyAdd(v0, v0, v6);
        const Vector v8 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v5, v7, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v9 = (v4 / v8);
        const Vector v10 = (v2 * v2);
        const Vector v11 = (v2 * v2);
        const Vector v12 = (v3 * v3);
        const Vector v13 = Vector::FusedMultiplyAdd(v2, v2, v12);
        const Vector v14 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v11, v13, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v15 = (v10 / v14);
        const Vector v16 = (v9 * v15);
        return v16;
    }

    // Coefficients generated from DSP.TPTBaseWidth.Runtime.tuneCertified.
    //

    struct LogicalSpec
    {
        struct
        {
            Vector m_cutoff;
        } m_highPass;

        struct
        {
            Vector m_cutoff;
        } m_lowPass;

    };

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        const Vector v0 = Math4096::TanPi(spec.m_highPass.m_cutoff);
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v0);
        const Vector v2 = (v0 / v1);
        const Vector v4 = Math4096::TanPi(spec.m_lowPass.m_cutoff);
        const Vector v5 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v4);
        const Vector v6 = (v4 / v5);
        m_state.m_highPass.m_lowPass.m_G = v2;
        m_state.m_lowPass.m_G = v6;
    }

    // Snapshot generated from DSP.TPTBaseWidth.Runtime.snapshot.
    //

    Snapshot MakeSnapshot() const
    {
        Snapshot result{};
        result.m_highPass.m_G = m_state.m_highPass.m_lowPass.m_G;
        result.m_lowPass.m_G = m_state.m_lowPass.m_G;
        return result;
    }

    using NumberType = Number;
    static constexpr size_t x_numChannels = Size;

    using UIState = TransferFunctionGeneric<GeneratedResponseSnapshot<TPTBaseWidthGeneric<Number, Size>, &TPTBaseWidthGeneric<Number, Size>::MagnitudeSquared>>;

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

};
