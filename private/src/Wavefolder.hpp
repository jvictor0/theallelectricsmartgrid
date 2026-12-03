#pragma once

#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"
#include "WavefolderDCAlpha.hpp"
#include "WavefolderFundamentals.hpp"
#include "WavefolderProcess.hpp"

#include <cassert>

inline const WavefolderFundamentals::State& SharedWavefolderFundamentals()
{
    static const auto table = []
    {
        WavefolderFundamentals::State prepared;
        WavefolderFundamentals::Process(prepared);
        return prepared;
    }();

    return table;
}

template <size_t Size>
struct WavefolderGeneric : WavefolderDCAlpha<float, Size>::State
{
    using Core = WavefolderProcess<float, Size>;
    using Vector = typename Core::Vector;
    using Table = WavefolderFundamentals::State;
    static constexpr size_t x_numShapes = 7;

    const Table* m_fundamentals;

    WavefolderGeneric()
        : m_fundamentals(&SharedWavefolderFundamentals())
    {
        using Prepare = WavefolderDCAlpha<float, Size>;
        Prepare::Process(*this, typename Prepare::Input{Vector::Splat(static_cast<float>(SampleTimer::x_samplePeriod))});
    }

    Vector Process(const Vector& input, const Vector& drive, const Vector& shape)
    {
        for (size_t i = 0; i < Size; ++i)
        {
            assert(-1.0f <= input[i] && input[i] <= 1.0f);
            assert(0.0f <= drive[i] && drive[i] <= 1.0f);
            assert(0.0f <= shape[i] && shape[i] <= 1.0f);
        }

        struct
        {
            WavefolderGeneric& m_core;
            const Table& m_table;
        } state{*this, *m_fundamentals};

        const Vector gain = PhaseUtils::ExpParamGeneric<float, Size>::Evaluate(0.125f, 6.0f, drive);
        return Core::Process(state, typename Core::Input{input, gain, drive, shape});
    }
};

using Wavefolder = WavefolderGeneric<1>;
using TrioWavefolder = WavefolderGeneric<3>;
