#pragma once

#include "RandomSeed.hpp"
#include "QuadReverbDampingSnapshot.hpp"
#include "SquiggleBoyQuadReverbEverySample.hpp"
#include "SquiggleBoyQuadReverbEverySample64.hpp"
#include "SquiggleBoyQuadReverbFramed.hpp"
#include "SquiggleBoyQuadReverbFramed64.hpp"
#include "SquiggleBoyQuadReverbInitEverySample.hpp"
#include "SquiggleBoyQuadReverbInitEverySample64.hpp"
#include "SquiggleBoyQuadReverbInitFramed.hpp"
#include "SquiggleBoyQuadReverbInitFramed64.hpp"
#include "SquiggleBoyQuadReverbTuning.hpp"
#include "TPTBaseWidthGeneric.hpp"
#include <cassert>
#include <type_traits>

template<typename Number, bool Framed = true>
struct SquiggleBoyQuadReverb
{
    using Vector = MultiChannelNumber<Number, 4>;
    using ProcessKernel = std::conditional_t<std::is_same_v<Number, float>,
        std::conditional_t<Framed, SquiggleBoyQuadReverbFramed<Number, 4>, SquiggleBoyQuadReverbEverySample<Number, 4>>,
        std::conditional_t<Framed, SquiggleBoyQuadReverbFramed64<Number, 4>, SquiggleBoyQuadReverbEverySample64<Number, 4>>>;
    using Initialize = std::conditional_t<std::is_same_v<Number, float>,
        std::conditional_t<Framed, SquiggleBoyQuadReverbInitFramed<Number, 4>, SquiggleBoyQuadReverbInitEverySample<Number, 4>>,
        std::conditional_t<Framed, SquiggleBoyQuadReverbInitFramed64<Number, 4>, SquiggleBoyQuadReverbInitEverySample64<Number, 4>>>;
    using Tune = SquiggleBoyQuadReverbTuning<Number, 4>;
    using State = typename ProcessKernel::State;
    using LogicalSpec = typename Tune::Input;
    using DampingFilter = TPTBaseWidthGeneric<Number, 4>;
    using DampingUIState = typename DampingFilter::UIState;

    static constexpr size_t x_delayCapacity = decltype(State::m_delay)::x_capacity;

    State m_state{};

    explicit SquiggleBoyQuadReverb(const LogicalSpec& spec)
        : SquiggleBoyQuadReverb(spec, NextRandomSeed())
    {
    }

    SquiggleBoyQuadReverb(const LogicalSpec& spec, uint64_t seedBase)
    {
        CheckSpec(spec);
        Initialize::Process(m_state, typename Initialize::Input{
            {spec.m_delaySamples, spec.m_feedback, spec.m_dampingBase, spec.m_dampingWidth,
                spec.m_saturatorGain},
            seedBase});
    }

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        CheckSpec(spec);
        Tune::Process(m_state, spec);
    }

    Vector Process(const Vector& input)
    {
        return ProcessKernel::Process(m_state, typename ProcessKernel::Input{input});
    }

    typename DampingFilter::Snapshot MakeDampingSnapshot() const
    {
        const auto snapshot = QuadReverbDampingSnapshot<Number, 4>::Process(m_state);
        return {{snapshot.m_highPass.m_G}, {snapshot.m_lowPass.m_G}};
    }

    static void CheckSpec([[maybe_unused]] const LogicalSpec& spec)
    {
        CheckDelaySamples(spec.m_delaySamples);
    }

    static void CheckDelaySamples([[maybe_unused]] const Vector& delaySamples)
    {
#ifndef NDEBUG
        for (size_t lane = 0; lane < Vector::x_numChannels; ++lane)
        {
            assert(delaySamples[lane] > 0);
        }
#endif
    }
};
