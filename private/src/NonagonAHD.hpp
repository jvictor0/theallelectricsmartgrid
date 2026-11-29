#pragma once

#include "AHD.hpp"
#include "AHDHistoryPlayback.hpp"
#include "NonagonProcess.hpp"
#include "NonagonSettings.hpp"

#include <array>
#include <memory>

struct NonagonEnvelopeContext
{
    using Control = decltype(NonagonProcess::Output{}.m_controls.m_ahd)::value_type;
    static constexpr size_t x_voicesPerTrio = LogicMatrixSettings::x_channelsPerLane;

    const decltype(NonagonProcess::Output{}.m_change)& m_change;
    const decltype(NonagonProcess::Output{}.m_controls)& m_controls;

    const Control& ControlForVoice(size_t voice) const
    {
        return m_controls.m_ahd[voice / x_voicesPerTrio];
    }

    bool Triggered(size_t voice) const
    {
        return (ControlForVoice(voice).m_events.m_trigger & (1u << (voice % x_voicesPerTrio))) != 0;
    }

    AHDHistoryPlayback::Input ForVoice(size_t voice, const AHD::Input& envelope) const
    {
        enum class Direction : unsigned
        {
            Forward, Backward
        };

        const size_t trio = voice / x_voicesPerTrio;
        const auto& control = ControlForVoice(voice);
        const auto& edge = m_change.m_value.m_crossings[trio];
        const bool crossed = m_change.m_present && edge.m_present;
        const auto direction = static_cast<Direction>(edge.m_value.m_direction);
        const bool backward = crossed && direction == Direction::Backward;
        const auto mask = 1u << (voice % x_voicesPerTrio);
        AHDHistoryPlayback::Input sample{};
        sample.m_settings = {envelope.m_attackIncrement, envelope.m_holdLoops,
            envelope.m_decayIncrement, envelope.m_releaseFactor};
        sample.m_deltas = {control.m_deltas.m_deltaPhase, control.m_deltas.m_releaseDelta};
        sample.m_holdFactor = control.m_events.m_holdFactor;
        sample.m_forwardCrossing = crossed && direction == Direction::Forward;
        sample.m_backwardCrossing = backward;
        sample.m_trigger = (control.m_events.m_trigger & mask) != 0;
        sample.m_reverseTrigger = backward && (m_change.m_value.m_noteStarted & (1u << voice)) != 0;
        sample.m_releaseRequested = (control.m_events.m_release & mask) != 0;
        sample.m_subsampleTrigger = control.m_events.m_subsampleTrigger;
        sample.m_edgePhase = edge.m_value.m_phase;
        sample.m_phase = m_controls.m_phase;
        sample.m_transportRunning = m_controls.m_transportRunning;
        sample.m_started = m_change.m_present && m_change.m_value.m_started;
        sample.m_turnaroundPhase = {control.m_turnaroundPhase.m_present, control.m_turnaroundPhase.m_value};
        return sample;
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

    using PlaybackVoices = std::array<AHDHistoryPlayback::State, Size>;
    std::unique_ptr<PlaybackVoices> m_playback;

    NonagonAHDGeneric()
        : m_playback(std::make_unique<PlaybackVoices>())
    {
        for (auto& voice : *m_playback)
        {
            voice.m_voice.m_core.m_holdFactor = 1.0;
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
            const auto status = AHDHistoryPlayback::Process(
                (*m_playback)[lane], input.m_nonagon->ForVoice(voice, envelope));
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
