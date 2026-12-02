#pragma once

#include "BitRateReducerProcess.hpp"
#include "BitRateReducerSetAmount.hpp"
#include "MultiChannelNumber.hpp"
#include "SampleRateReducerCoreGeneric.hpp"

template <size_t Size>
struct BitRateReducerGeneric : BitRateReducerSetAmount<float, Size>::State
{
    using Tuning = BitRateReducerSetAmount<float, Size>;
    using State = typename Tuning::State;
    using Vector = MultiChannelNumber<float, Size>;

    BitRateReducerGeneric()
        : State{}
    {
    }

    void SetAmount(const Vector& amount)
    {
        Tuning::Process(*this, typename Tuning::Input{amount});
    }

    Vector Process(const Vector& input) const
    {
        return BitRateReducerProcess<float, Size>::Process(*this, input);
    }
};

using BitRateReducer = BitRateReducerGeneric<1>;
using TrioBitRateReducer = BitRateReducerGeneric<3>;

template <size_t Size>
struct SampleRateReducerGeneric : SampleRateReducerCoreGeneric<float, Size>::State
{
    using Core = SampleRateReducerCoreGeneric<float, Size>;
    using Vector = typename Core::Vector;

    Vector m_freq;

    void SetFreq(const Vector& freq)
    {
        m_freq = freq;
    }

    Vector Process(const Vector& input)
    {
        return Core::Process(*this, typename Core::Input{m_freq, input});
    }
};

using SampleRateReducer = SampleRateReducerGeneric<1>;
using TrioSampleRateReducer = SampleRateReducerGeneric<3>;
