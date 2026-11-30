#pragma once

#include <cstdint>

namespace juce { class String; }

struct AudioPlatformState
{
    int m_thermalState = -1;
    bool m_lowPower = false;
};

AudioPlatformState ReadAudioPlatformState();
void LogAudioSessionDiagnostics();

uint64_t FindAudioInputTrimTarget(const juce::String& inputDeviceName, int inputChannels);
bool SetAudioInputTrim(uint64_t target, uint8_t value);
