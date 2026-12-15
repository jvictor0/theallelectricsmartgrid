#pragma once

#include "Filter.hpp"
#include "PolyXFaderClock.hpp"
#include "PolyXFaderCore.hpp"
#include "PolyXFaderMorph.hpp"
#include "PolyXFaderWaveform.hpp"
#include "TheoryOfTimeBase.hpp"
#include "Tuning.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <numeric>
#include <tuple>

using PolyXFaderClockInput = PolyXFaderClock::Output;

// Crossfades the shared Theory of Time loops for Size voices at once.
//
template <size_t Size>
struct PolyXFaderGeneric
{
    static_assert(Size == 1 || Size == 3 || Size == 4);
    using Vector = MultiChannelNumber<float, Size>;
    using DoubleVector = MultiChannelNumber<double, Size>;
    using Core = PolyXFaderCore<float, Size>;
    using Input = typename Core::Input;
    static constexpr float x_maxMappedMult = 16.0f;
    static constexpr size_t x_maxSize = std::tuple_size_v<decltype(Input::m_cycleRatio)>;
    static_assert(x_maxSize == TheoryOfTimeBase::x_numLoops);
    static constexpr double x_maxWaveCycles =
        Tuning::x_maxTempoHz * TheoryOfTimeBase::x_maxNominalCycleRatio / SampleTimer::x_sampleRate;

    static Input MakeInput()
    {
        Input input{};
        input.m_amplitude = Vector::Splat(1);
        input.m_externalWeights.fill(Vector::Splat(1));
        return input;
    }

    static PolyXFaderClockInput MakeClockInput(const TheoryOfTimeBase& time, PhaseDomain phaseDomain)
    {
        const auto& clock = time.GetPhaseClock(phaseDomain);
        PolyXFaderClock::Input input{clock.GetTransportPhase(), time.GetGlobalPeriodSamples(), x_maxWaveCycles, {}};
        for (size_t loop = 0; loop < x_maxSize; ++loop)
        {
            input.m_ratios[loop] = time.GetCycleRatio(loop);
        }

        PolyXFaderClock::State state{};
        return PolyXFaderClock::Process(state, input);
    }

    static Vector ComputePhase(const Input& input, const TheoryOfTimeBase& time, PhaseDomain phaseDomain, size_t loop)
    {
        const auto clock = MakeClockInput(time, phaseDomain);
        const double phase = clock.m_masterPhase * clock.m_cycleRatios[loop];
        const Vector mult = Vector::Min(input.m_mult, Vector::Splat(clock.m_waveMultLimits[loop]));
        Vector result;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            result[lane] = PolyXFaderWaveform::Evaluate(
                {input.m_phaseShift[lane], mult[lane], input.m_attackFrac[lane], input.m_shape[lane]}, phase);
        }

        return result;
    }

    static Vector Shape(const Vector& shape, const Vector& in)
    {
        Vector result;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            result[lane] = PolyXFaderMorph::Evaluate({shape[lane]}, in[lane]);
        }

        return result;
    }

    typename Core::State m_dsp{};
    Vector m_amplitude = Vector::Splat(1);
    Vector m_rawOutput;
    Vector m_output;

    PolyXFaderGeneric()
    {
        m_dsp.m_holdAlpha = OPLowPassFilterGeneric<float, 1>::AlphaFromNatFreq(
            static_cast<float>(SampleTimer::HzToCycPerSamp(500.0)))[0];
    }

    // Display metadata uses the weights from the most recently processed sample.
    //
    template<typename State>
    static DoubleVector ComputeLogicalPeriods(const State& state, const TheoryOfTimeBase& time)
    {
        int64_t commonCycleRatio[Size]{};
        for (size_t i = 0; i < state.m_size; ++i)
        {
            const int64_t cycleRatio = time.GetCycleRatio(i);
            for (size_t lane = 0; lane < Size; ++lane)
            {
                if (state.m_weights[i][lane] != 0)
                {
                    commonCycleRatio[lane] = std::gcd(commonCycleRatio[lane], cycleRatio);
                }
            }
        }

        DoubleVector periods;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            periods[lane] = commonCycleRatio[lane] > 0 ? 1.0 / commonCycleRatio[lane] : 1.0;
        }

        return periods;
    }

    DoubleVector ComputeLogicalPeriods(const TheoryOfTimeBase& time) const
    {
        return ComputeLogicalPeriods(m_dsp, time);
    }

    void Process(Input& input, const TheoryOfTimeBase& time, PhaseDomain phaseDomain)
    {
        Process(input, MakeClockInput(time, phaseDomain));
    }

    [[gnu::always_inline]] void Process(Input& input, const PolyXFaderClockInput& clock)
    {
        assert(input.m_size <= x_maxSize);
        if (input.m_size != 0)
        {
            input.m_masterPhase = clock.m_masterPhase;
            input.m_cycleRatio = clock.m_cycleRatios;
            input.m_minWaveMultLimit = clock.m_minWaveMultLimit;
            input.m_waveMultLimits = clock.m_waveMultLimits;
            m_amplitude = input.m_amplitude;
        }

        Core::Process(m_dsp, input);
        m_rawOutput = m_dsp.m_rawOutput;
        m_output = m_dsp.m_output;
    }
};

using PolyXFaderInternal = PolyXFaderGeneric<1>;
using TrioPolyXFader = PolyXFaderGeneric<3>;
