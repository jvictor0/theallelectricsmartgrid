#pragma once

#include "AHD.hpp"
#include "NonagonInit.hpp"
#include "NonagonPlayback.hpp"
#include "NonagonProcess.hpp"
#include "NonagonSettings.hpp"

#include <array>

struct NonagonEvaluationView
{
    const decltype(NonagonProcess::Input{}.m_change.m_time)& m_time;
    const decltype(NonagonProcess::Input{}.m_settings.m_arp)& m_arp;
    const decltype(NonagonInit::Output{}.m_logic.m_snd)& m_harmonic;
};

struct NonagonEnvelopeContext
{
    using Control = decltype(NonagonProcess::Output{}.m_controls.m_ahd)::value_type;
    static constexpr size_t x_voicesPerTrio = LogicMatrixSettings::x_channelsPerLane;

    NonagonEvaluationView m_config;
    const decltype(NonagonProcess::Input{}.m_settings.m_routing)& m_routing;
    const decltype(NonagonProcess::Output{}.m_change)& m_change;
    const decltype(NonagonProcess::Output{}.m_controls)& m_controls;

    struct VoiceInput
    {
        const NonagonEvaluationView& m_config;
        const decltype(NonagonProcess::Input{}.m_settings.m_routing)& m_routing;
        const decltype(NonagonProcess::Output{}.m_change)& m_change;
        const decltype(NonagonProcess::Output{}.m_controls)& m_controls;
        size_t m_voice;
        decltype(NonagonPlayback::Input{}.m_settings) m_settings;
    };

    const Control& ControlForVoice(size_t voice) const
    {
        return m_controls.m_ahd[voice / x_voicesPerTrio];
    }

    bool Triggered(size_t voice) const
    {
        return (ControlForVoice(voice).m_events.m_trigger & (1u << (voice % x_voicesPerTrio))) != 0;
    }

    VoiceInput ForVoice(size_t voice, const AHD::Input& envelope) const
    {
        return {m_config, m_routing, m_change, m_controls, voice,
                {envelope.m_attackIncrement, envelope.m_holdLoops,
                 envelope.m_decayIncrement, envelope.m_releaseFactor}};
    }
};

template <size_t Size>
struct NonagonAHDGeneric : AHDGeneric<Size>
{
    using Base = AHDGeneric<Size>;
    using Vector = typename Base::Vector;

    struct Input : Base::Input
    {
        const NonagonEnvelopeContext* m_nonagon = nullptr;
        size_t m_firstVoice = 0;

        bool Triggered(size_t lane) const
        {
            return m_nonagon != nullptr ? m_nonagon->Triggered(m_firstVoice + lane) : this->m_channels[lane].m_trig;
        }
    };

    std::array<NonagonPlayback::State, Size> m_playback{};

    NonagonAHDGeneric()
    {
        for (auto& voice : m_playback)
        {
            voice.m_holdFactor = 1.0;
        }
    }

    Vector Process(Input& input)
    {
        if (input.m_nonagon == nullptr)
        {
            return Base::Process(input);
        }

        for (size_t lane = 0; lane < Size; ++lane)
        {
            auto& channel = this->m_channels[lane];
            auto& envelope = input.m_channels[lane];
            const auto before = channel.m_state;
            const size_t voice = input.m_firstVoice + lane;
            const auto& control = input.m_nonagon->ControlForVoice(voice);
            const auto status = NonagonPlayback::Process(
                m_playback[lane], input.m_nonagon->ForVoice(voice, envelope));
            channel.m_state = status.m_idle ? AHD::State::Idle
                : (status.m_releasing ? AHD::State::Release : AHD::State::Running);
            channel.m_rawOutput = status.m_level;
            this->m_output[lane] = channel.PublishSample(envelope, before, input.Triggered(lane),
                control.m_events.m_voiceCellCrossed);
            this->m_rawOutput[lane] = static_cast<float>(channel.m_rawOutput);
        }

        return this->m_output;
    }
};
