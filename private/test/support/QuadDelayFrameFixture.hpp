#pragma once

#include "QuadDelayModule1.hpp"
#include "QuadDelayModule4.hpp"
#include <type_traits>

// Exercise the frame processor with exactly the storage owned by the delay.
//
template<size_t Rate>
struct QuadDelayFrameFixture
{
    static_assert(Rate == 1 || Rate == 4);
    using Module = std::conditional_t<Rate == 1, QuadDelayModule1<float, 4>, QuadDelayModule4<float, 4>>;
    using Frame = std::conditional_t<Rate == 1, QuadDelayFrame1, QuadDelayFrame4>;
    using State = decltype(Module::State::m_processor.m_core.m_resynth);
    using Spectrum = decltype(State::m_transform.m_analysis);
    using Buffer = decltype(State::m_transform.m_current);

    State m_state{};
    typename Frame::Input m_input{};

    explicit QuadDelayFrameFixture(uint64_t seed)
    {
        for (size_t lane = 0; lane < 4; ++lane)
        {
            m_state.m_rng[lane] = seed + lane;
        }
    }

    bool Process()
    {
        return Frame::Process(m_state, m_input);
    }
};
