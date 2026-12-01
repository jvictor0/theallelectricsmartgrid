#pragma once

#include "MultiChannelNumber.hpp"
#include "SampledTransferFunction.hpp"
#include "TunedDecayCombAcceptFirst.hpp"
#include "TunedDecayCombInitialize.hpp"
#include "TunedDecayCombNeedsRetune.hpp"
#include "TunedDecayCombProcess.hpp"
#include "TunedDecayCombReset.hpp"
#include "TunedDecayCombResonance.hpp"
#include "TunedDecayCombResponseGeneric.hpp"
#include "TunedDecayCombSetParams.hpp"
#include "TunedDecayCombSnapshot.hpp"
#include "TunedDecayCombStartRetune.hpp"
#include "TunedDecayCombTuningGeneric.hpp"
#include <cassert>
#include <cstddef>

// H0(z) = L(z) / (1 - s z^-N A(z) L(z)).
// L is a two-pole low-pass with a unity peak at the played fundamental.
// Its variable Q tends to Butterworth as DAMP opens; excitation is filtered too.
// Integer delay and allpass A compensate L's phase at the played fundamental.
// Applying H0(z/r) to every memory sets an upper bound on all modal lifetimes.
//
struct TunedDecayCombBase
{
    static constexpr size_t x_maxDelaySamples = decltype(TunedDecayCombProcess<float, 1>::State::m_ring)::x_capacity;
    static constexpr double x_sqrt2 = 1.41421356237309504880;

    struct Coefficients
    {
        size_t m_delay = 100;
        double m_a = 0.0;
        double m_b = 1.0;
        double m_g = 0.01;
        double m_k = x_sqrt2;
        double m_gain = 1.0;
        double m_h = 1.0;
        double m_r = 0.9;
        double m_delayGain = 0.0;
        bool m_bypass = true;
        double m_sign = 0.0;
    };

    // Inputs are already clamped. Reserve one sample in the allpass after
    // compensating low-pass phase. At the highest negative pitches delta may
    // fall below 1; N stays >= 1.
    //
    static Coefficients ComputeCoefficients(double normalizedFrequency, double feedbackSign, double log2DecaySeconds, double dampOctaves, double sampleRate)
    {
        using Tuning = TunedDecayCombTuningGeneric<double, 1>;
        using Vector = Tuning::Vector;
        Tuning::Input input{Vector::Splat(normalizedFrequency), Vector::Splat(feedbackSign),
            Vector::Splat(log2DecaySeconds), Vector::Splat(dampOctaves), Vector::Splat(sampleRate)};
        const auto prepared = Tuning::Prepare(input);
        assert(prepared.m_delay[0] >= 1 && prepared.m_delay[0] <= x_maxDelaySamples);
        Coefficients c;
        c.m_delay = static_cast<size_t>(prepared.m_delay[0]);
        c.m_a = prepared.m_a[0];
        c.m_b = prepared.m_b[0];
        c.m_g = prepared.m_g[0];
        c.m_k = prepared.m_k[0];
        c.m_gain = prepared.m_gain[0];
        c.m_h = prepared.m_h[0];
        c.m_r = prepared.m_r[0];
        c.m_delayGain = prepared.m_delayGain[0];
        c.m_bypass = prepared.m_bypass[0] != 0;
        c.m_sign = prepared.m_sign[0];
        return c;
    }
};

// Channels share one crossfade schedule: any channel's parameter change starts
// a transition for all of them. An unchanged channel fades between two
// identical branches, so its output is unaffected.
//
template <size_t Size>
struct TunedDecayCombGeneric : TunedDecayCombBase
{
    using Vector = MultiChannelNumber<float, Size>;
    using DoubleVector = MultiChannelNumber<double, Size>;

    // m_bypass holds 1 for bypassed channels and 0 otherwise.
    //
    struct ChannelCoefficients
    {
        MultiChannelNumber<size_t, Size> m_delay;
        DoubleVector m_a;
        DoubleVector m_b;
        DoubleVector m_g;
        DoubleVector m_k;
        DoubleVector m_gain;
        DoubleVector m_h;
        DoubleVector m_r;
        DoubleVector m_delayGain;
        DoubleVector m_bypass;
        DoubleVector m_sign;

        ChannelCoefficients()
        {
            Coefficients c;
            for (size_t i = 0; i < Size; ++i)
            {
                Set(i, c);
            }
        }

        void Set(size_t channel, const Coefficients& c)
        {
            m_delay[channel] = c.m_delay;
            m_a[channel] = c.m_a;
            m_b[channel] = c.m_b;
            m_g[channel] = c.m_g;
            m_k[channel] = c.m_k;
            m_gain[channel] = c.m_gain;
            m_h[channel] = c.m_h;
            m_r[channel] = c.m_r;
            m_delayGain[channel] = c.m_delayGain;
            m_bypass[channel] = c.m_bypass ? 1.0 : 0.0;
            m_sign[channel] = c.m_sign;
        }

        Coefficients Get(size_t channel) const
        {
            Coefficients c;
            c.m_delay = m_delay[channel];
            c.m_a = m_a[channel];
            c.m_b = m_b[channel];
            c.m_g = m_g[channel];
            c.m_k = m_k[channel];
            c.m_gain = m_gain[channel];
            c.m_h = m_h[channel];
            c.m_r = m_r[channel];
            c.m_delayGain = m_delayGain[channel];
            c.m_bypass = m_bypass[channel] != 0.0;
            c.m_sign = m_sign[channel];
            return c;
        }

        template<typename Generated>
        void CopyFrom(const Generated& source)
        {
            m_delay = source.m_delay.template Convert<size_t>();
            m_a = source.m_a;
            m_b = source.m_b;
            m_r = source.m_r;
            m_delayGain = source.m_delayGain;
            m_g = source.m_g;
            m_k = source.m_k;
            m_h = source.m_h;
            m_gain = source.m_gain;
            m_sign = source.m_sign;
            m_bypass = source.m_bypass;
        }

        template<typename Generated>
        void CopyTo(Generated& destination) const
        {
            destination.m_delay = m_delay.template Convert<double>();
            destination.m_a = m_a;
            destination.m_b = m_b;
            destination.m_r = m_r;
            destination.m_delayGain = m_delayGain;
            destination.m_g = m_g;
            destination.m_k = m_k;
            destination.m_h = m_h;
            destination.m_gain = m_gain;
            destination.m_sign = m_sign;
            destination.m_bypass = m_bypass;
        }
    };

    struct Snapshot : VectorResponseSnapshot<Size>
    {
        using Base = VectorResponseSnapshot<Size>;
        using typename Base::ComplexVector;
        using typename Base::Frequency;
        using typename Base::ResponseVector;
        ChannelCoefficients m_branch[2];
        double m_mix = 0;

        struct Fraction
        {
            ComplexVector m_numerator;
            ComplexVector m_denominator;
        };

        Fraction Evaluate(const Frequency& frequency) const
        {
            using Response = TunedDecayCombResponseGeneric<double, Size>;
            Response response{};
            m_branch[0].CopyTo(response.m_state.m_first);
            m_branch[1].CopyTo(response.m_state.m_second);
            response.m_state.m_mix = DoubleVector::Splat(m_mix);
            typename Response::Input input{frequency.m_cyclesPerSample, frequency.m_sinHalf, frequency.m_cosHalf,
                {frequency.m_zInverse.m_real, frequency.m_zInverse.m_imag}};
            response.Process(input);
            const auto& result = response.m_output;
            return {{result.m_numerator.m_real, result.m_numerator.m_imag},
                {result.m_denominator.m_real, result.m_denominator.m_imag}};
        }

        ComplexVector ComplexResponses(const Frequency& frequency) const override
        {
            auto response = Evaluate(frequency);
            return response.m_numerator / response.m_denominator;
        }

        ResponseVector MagnitudeSquaredResponses(const Frequency& frequency) const override
        {
            auto response = Evaluate(frequency);
            return (response.m_numerator.Norm() / response.m_denominator.Norm()).template Convert<float>();
        }
    };

    using UIState = TransferFunctionGeneric<Snapshot>;

    using Kernel = TunedDecayCombProcess<float, Size>;
    typename Kernel::State m_state{};

    TunedDecayCombGeneric()
    {
        TunedDecayCombInitialize<float, Size>::Process(m_state);
    }

    template<typename State>
    static DoubleVector GetTargetResonanceFrequency(const State& state)
    {
        return TunedDecayCombResonance<float, Size>::Process(state);
    }

    DoubleVector GetTargetResonanceFrequency() const
    {
        return GetTargetResonanceFrequency(m_state);
    }

    template<typename State>
    static void SetParams(State& state, const DoubleVector& normalizedFrequency,
        const DoubleVector& decay, const DoubleVector& damp, double sampleRate)
    {
        if (TunedDecayCombSetParams<float, Size>::Process(state, normalizedFrequency, decay, damp, sampleRate))
        {
            TunedDecayCombAcceptFirst<float, Size>::Process(state);
        }
    }

    void SetParams(const DoubleVector& normalizedFrequency, const DoubleVector& decay,
        const DoubleVector& damp, double sampleRate)
    {
        SetParams(m_state, normalizedFrequency, decay, damp, sampleRate);
    }

    Vector Process(const Vector& input)
    {
        PrepareFrame(m_state);
        return Kernel::Process(m_state, input);
    }

    template<typename State>
    static void PrepareFrame(State& state)
    {
        if (TunedDecayCombNeedsRetune<float, Size>::Process(state))
        {
            TunedDecayCombStartRetune<float, Size>::Process(state);
        }
    }

    void Reset()
    {
        TunedDecayCombReset<float, Size>::Process(m_state);
    }

    template<typename State>
    static Snapshot MakeSnapshot(const State& state)
    {
        const auto coefficients = TunedDecayCombSnapshot<float, Size>::Process(state);
        Snapshot snapshot;
        snapshot.m_branch[0].CopyFrom(coefficients.m_first);
        snapshot.m_branch[1].CopyFrom(coefficients.m_second);
        snapshot.m_mix = coefficients.m_mix[0];
        return snapshot;
    }

    Snapshot MakeSnapshot() const
    {
        return MakeSnapshot(m_state);
    }

    void PopulateUIState(UIState* state, size_t channel) const
    {
        state->m_history.Push(MakeSnapshot());
    }

    void PopulateUIState(UIState* state) const
    {
        static_assert(Size == 1, "PopulateUIState without a channel requires one channel");
        PopulateUIState(state, 0);
    }
};

using TunedDecayComb = TunedDecayCombGeneric<1>;
using StereoTunedDecayComb = TunedDecayCombGeneric<2>;
using TrioTunedDecayComb = TunedDecayCombGeneric<3>;
using QuadTunedDecayComb = TunedDecayCombGeneric<4>;
