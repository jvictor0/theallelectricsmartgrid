#pragma once

#include "EffectEncoderFixture.hpp"
#include "PartialMachine.hpp"

struct PartialMachineFixture : EffectEncoderFixture
{
    PartialMachine m_machine;

    PartialMachineFixture()
    {
        Knob(Param::PartialMachineBWBase) = {};
        Knob(Param::PartialMachineBWWidth) = QuadFloat::Splat(1.0f);
        Knob(Param::PartialMachineBassCutoff) = {};
        Knob(Param::PartialMachineReductionFeedback) = {};
        Knob(Param::PartialMachineUnison) = {};
        Knob(Param::PartialMachineAttack) = {};
        Knob(Param::PartialMachineDecay) = {};
        Knob(Param::PartialMachineDensity) = QuadFloat::Splat(1.0f);
        Knob(Param::PartialMachinePitchShift) = QuadFloat::Splat(0.5f);
        Knob(Param::PartialMachinePitchShiftDepth) = {};
    }

    QuadFloat Process(QuadFloat sample)
    {
        return m_machine.Process(sample, 0.0, m_encoders);
    }

    void AdvanceHop()
    {
        for (size_t tick = 0; tick < PartialMachine::x_H * PartialMachine::x_oversample; ++tick)
        {
            Process({});
        }
    }
};
