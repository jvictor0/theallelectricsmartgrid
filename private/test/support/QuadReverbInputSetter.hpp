#pragma once

#include "QuadReverb.hpp"
#include "ReverbTargets.hpp"
#include <memory>

struct QuadReverbInputSetter
{
    using Targets = ReverbTargets<float, 4>;
    using MappingState = decltype(QuadReverb::Module::State::m_mapping);

    static MappingState InitialMapping()
    {
        auto module = std::make_unique<QuadReverb::Module::State>();
        QuadReverb::Initialize::Process(*module, QuadReverb::Initialize::Input{SampleTimer::x_oversample == 1, 0});
        return module->m_mapping;
    }

    MappingState m_state = InitialMapping();

    struct Input
    {
        QuadFloat m_reverbTimeKnob;
        QuadFloat m_delayOffsetKnob;
        QuadFloat m_feedbackKnob;
        QuadFloat m_dampingBaseKnob;
        QuadFloat m_dampingWidthKnob;
        QuadFloat m_saturatorGainKnob;

        Input()
            : m_reverbTimeKnob()
            , m_delayOffsetKnob(QuadFloat::Splat(0.5f))
            , m_feedbackKnob()
            , m_dampingBaseKnob()
            , m_dampingWidthKnob()
            , m_saturatorGainKnob()
        {
        }
    };

    QuadReverb::LogicalSpec Process(const Input& input)
    {
        const auto targets = Targets::Process(m_state, Targets::Input{
            input.m_reverbTimeKnob, input.m_delayOffsetKnob, input.m_feedbackKnob,
                input.m_dampingBaseKnob, input.m_dampingWidthKnob, input.m_saturatorGainKnob});
        return {targets.m_delaySamples, targets.m_feedback, targets.m_dampingBase, targets.m_dampingWidth,
            targets.m_saturatorGain};
    }

};
