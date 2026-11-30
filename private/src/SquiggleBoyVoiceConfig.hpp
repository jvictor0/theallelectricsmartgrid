#pragma once

#include <cstddef>

#include "VoiceMachineEnums.hpp"
#include "RecordingConfig.hpp"

struct AudioBufferBank;

struct SquiggleBoyVoiceConfig
{
    using SourceMachine = VoiceMachine::SourceMachine;
    using FilterMachine = VoiceMachine::FilterMachine;

    SourceMachine m_sourceMachine;
    FilterMachine m_filterMachine;

    AudioBufferBank* m_audioBufferBank;

    RecordingConfig m_recordingConfig;

    SquiggleBoyVoiceConfig()
        : m_sourceMachine(SourceMachine::DualWaveShapingVCO)
        , m_filterMachine(FilterMachine::NaiveReuppingLadder)
        , m_audioBufferBank(nullptr)
    {
    }
};
