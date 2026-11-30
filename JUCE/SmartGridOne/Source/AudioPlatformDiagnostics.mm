#include <JuceHeader.h>
#include "AudioPlatformDiagnostics.hpp"
#include "AsyncLogger.hpp"

#import <Foundation/Foundation.h>
#if JUCE_IOS
#import <AVFoundation/AVFoundation.h>
#elif JUCE_MAC
#import <CoreAudio/CoreAudio.h>
#endif

AudioPlatformState ReadAudioPlatformState()
{
    AudioPlatformState state;
    @autoreleasepool
    {
        NSProcessInfo* process = [NSProcessInfo processInfo];
        state.m_thermalState = static_cast<int>(process.thermalState);
        if (@available(macOS 12.0, iOS 9.0, *))
        {
            state.m_lowPower = process.lowPowerModeEnabled;
        }
    }

    return state;
}

void LogAudioSessionDiagnostics()
{
#if JUCE_IOS
    @autoreleasepool
    {
        AVAudioSession* session = [AVAudioSession sharedInstance];
        INFO("Audio session rate=%.0f preferred_rate=%.0f io_us=%.0f preferred_io_us=%.0f inputs=%ld outputs=%ld",
            session.sampleRate, session.preferredSampleRate,
            session.IOBufferDuration * 1000000.0, session.preferredIOBufferDuration * 1000000.0,
            static_cast<long>(session.inputNumberOfChannels),
            static_cast<long>(session.outputNumberOfChannels));

        const bool inputGainSettable = session.inputGainSettable;
        const juce::String inputGain = inputGainSettable ? juce::String(session.inputGain, 6) : juce::String("unavailable");
        INFO("Audio session category=%s mode=%s input_gain_settable=%d input_gain_scalar=%s output_volume_scalar=%.6f",
            session.category.UTF8String, session.mode.UTF8String, inputGainSettable,
            inputGain.toRawUTF8(), session.outputVolume);

        AVAudioSessionRouteDescription* route = session.currentRoute;
        for (AVAudioSessionPortDescription* port in route.inputs)
        {
            INFO("Audio session input name=%s type=%s", port.portName.UTF8String, port.portType.UTF8String);
        }

        for (AVAudioSessionPortDescription* port in route.outputs)
        {
            INFO("Audio session output name=%s type=%s", port.portName.UTF8String, port.portType.UTF8String);
        }
    }
#endif
}

namespace
{
#if JUCE_IOS
uint64_t AudioSessionInputTrimTarget(AVAudioSession* session)
{
    AVAudioSessionPortDescription* input = session.currentRoute.inputs.firstObject;
    if (![input.portType isEqualToString:AVAudioSessionPortUSBAudio]
        || !session.inputGainSettable || input.UID.length == 0)
    {
        return 0;
    }

    return (static_cast<uint64_t>(input.UID.hash) & 0x00ffffffffffffffULL) | 1;
}
#elif JUCE_MAC
bool IsUsbAudioDevice(AudioDeviceID device)
{
    AudioObjectPropertyAddress address{kAudioDevicePropertyTransportType,
        kAudioObjectPropertyScopeGlobal, kAudioObjectPropertyElementMain};
    UInt32 transport = 0;
    UInt32 size = sizeof(transport);
    return AudioObjectGetPropertyData(device, &address, 0, nullptr, &size, &transport) == noErr
        && transport == kAudioDeviceTransportTypeUSB;
}

bool HasInputChannels(AudioDeviceID device)
{
    AudioObjectPropertyAddress address{kAudioDevicePropertyStreamConfiguration,
        kAudioDevicePropertyScopeInput, kAudioObjectPropertyElementMain};
    UInt32 size = 0;
    if (AudioObjectGetPropertyDataSize(device, &address, 0, nullptr, &size) != noErr || size == 0)
    {
        return false;
    }

    juce::HeapBlock<AudioBufferList> buffers;
    buffers.malloc(size, 1);
    if (AudioObjectGetPropertyData(device, &address, 0, nullptr, &size, buffers.get()) != noErr)
    {
        return false;
    }

    for (UInt32 i = 0; i < buffers->mNumberBuffers; ++i)
    {
        if (buffers->mBuffers[i].mNumberChannels != 0)
        {
            return true;
        }
    }

    return false;
}

bool IsInputVolumeSettable(AudioDeviceID device, AudioObjectPropertyElement element)
{
    AudioObjectPropertyAddress address{kAudioDevicePropertyVolumeScalar,
        kAudioDevicePropertyScopeInput, element};
    Boolean settable = false;
    return AudioObjectIsPropertySettable(device, &address, &settable) == noErr && settable;
}

bool SetInputVolume(AudioDeviceID device, AudioObjectPropertyElement element, float value)
{
    AudioObjectPropertyAddress address{kAudioDevicePropertyVolumeScalar,
        kAudioDevicePropertyScopeInput, element};
    return AudioObjectSetPropertyData(device, &address, 0, nullptr, sizeof(value), &value) == noErr;
}
#endif
}

uint64_t FindAudioInputTrimTarget(const juce::String& inputDeviceName, int inputChannels)
{
    if (inputChannels <= 0)
    {
        return 0;
    }

#if JUCE_IOS
    std::ignore = inputDeviceName;
    @autoreleasepool
    {
        return AudioSessionInputTrimTarget(AVAudioSession.sharedInstance);
    }
#elif JUCE_MAC
    if (inputDeviceName.isEmpty())
    {
        return 0;
    }

    AudioObjectPropertyAddress devicesAddress{kAudioHardwarePropertyDevices,
        kAudioObjectPropertyScopeWildcard, kAudioObjectPropertyElementMain};
    UInt32 size = 0;
    if (AudioObjectGetPropertyDataSize(kAudioObjectSystemObject, &devicesAddress, 0, nullptr, &size) != noErr)
    {
        return 0;
    }

    std::vector<AudioDeviceID> devices(size / sizeof(AudioDeviceID));
    if (AudioObjectGetPropertyData(kAudioObjectSystemObject, &devicesAddress, 0, nullptr, &size, devices.data()) != noErr)
    {
        return 0;
    }

    juce::StringArray inputNames;
    std::vector<AudioDeviceID> inputDevices;
    for (size_t i = 0; i < size / sizeof(AudioDeviceID); ++i)
    {
        const auto device = devices[i];
        if (!HasInputChannels(device))
        {
            continue;
        }

        AudioObjectPropertyAddress nameAddress{kAudioDevicePropertyDeviceNameCFString,
            kAudioObjectPropertyScopeWildcard, kAudioObjectPropertyElementMain};
        CFStringRef name = nullptr;
        UInt32 nameSize = sizeof(name);
        if (AudioObjectGetPropertyData(device, &nameAddress, 0, nullptr, &nameSize, &name) != noErr || name == nullptr)
        {
            continue;
        }

        inputNames.add(juce::String::fromCFString(name));
        inputDevices.push_back(device);
        CFRelease(name);
    }

    // Match the names CoreAudioIODeviceType presents in the device picker.
    //
    inputNames.appendNumbersToDuplicates(false, true);
    const int index = inputNames.indexOf(inputDeviceName);
    const auto selected = index < 0 ? kAudioObjectUnknown : inputDevices[static_cast<size_t>(index)];
    return selected != kAudioObjectUnknown && IsUsbAudioDevice(selected)
        ? (static_cast<uint64_t>(inputChannels) << 32) | selected : 0;
#else
    std::ignore = inputDeviceName;
    return 0;
#endif
}

bool SetAudioInputTrim(uint64_t target, uint8_t value)
{
    const float gain = static_cast<float>(value) / 255.0f;
#if JUCE_IOS
    @autoreleasepool
    {
        AVAudioSession* session = AVAudioSession.sharedInstance;
        return target != 0 && target == AudioSessionInputTrimTarget(session)
            && [session setInputGain:gain error:nullptr];
    }
#elif JUCE_MAC
    const auto device = static_cast<AudioDeviceID>(target);
    if (device == kAudioObjectUnknown || !IsUsbAudioDevice(device))
    {
        return false;
    }

    const auto inputChannels = static_cast<UInt32>(target >> 32);
    bool hasChannelTrim = false;
    bool success = true;
    for (UInt32 channel = 1; channel <= inputChannels; ++channel)
    {
        if (IsInputVolumeSettable(device, channel))
        {
            hasChannelTrim = true;
            success = SetInputVolume(device, channel, gain) && success;
        }
    }

    const auto main = kAudioObjectPropertyElementMain;
    return hasChannelTrim ? success : (!IsInputVolumeSettable(device, main) || SetInputVolume(device, main, gain));
#else
    std::ignore = target;
    std::ignore = gain;
    return true;
#endif
}
