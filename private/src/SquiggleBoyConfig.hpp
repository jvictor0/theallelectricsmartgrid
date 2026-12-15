#pragma once

#include <atomic>

#include "SquiggleBoy.hpp"
#include "TheNonagon.hpp"
#include "VoiceMachineEnums.hpp"
#include "IOTaskThread.hpp"
#include "JuceSon.hpp"
#include "AudioBuffer.hpp"

struct SquiggleBoyConfigGrid : public SmartGrid::Grid
{
    using SourceMachine = VoiceMachine::SourceMachine;
    using FilterMachine = VoiceMachine::FilterMachine;
    using MonitorPosition = SourceMixer::MonitorPosition;

    enum class Row
    {
        SourceMachine,
        FilterMachine,
        InputConfig,
        DeepVocoderConfig,
        Count,
    };

    enum class Direction
    {
        Up,
        Down,
        Left,
        Right,
    };

    struct ContextCell : SmartGrid::Cell
    {
        SquiggleBoyConfigGrid* m_owner;
        int m_x;
        int m_y;

        ContextCell(SquiggleBoyConfigGrid* owner, int x, int y)
            : m_owner(owner)
            , m_x(x)
            , m_y(y)
        {
        }

        SmartGrid::Color GetColor() override
        {
            return m_owner->GetContextColor(m_x, m_y);
        }

        void OnPress(uint8_t) override
        {
            m_owner->HandlePress(m_x, m_y);
        }
    };

    struct DirectionCell : SmartGrid::Cell
    {
        SquiggleBoyConfigGrid* m_owner;
        Direction m_direction;

        DirectionCell(SquiggleBoyConfigGrid* owner, Direction direction)
            : m_owner(owner)
            , m_direction(direction)
        {
        }

        SmartGrid::Color GetColor() override
        {
            return IsPressed() ? SmartGrid::Color::Cyan : SmartGrid::Color::Cyan.Dim();
        }

        void OnPress(uint8_t) override
        {
            m_owner->Navigate(m_direction);
        }
    };

    struct RecordingToggleCell : SmartGrid::Cell
    {
        SquiggleBoyConfigGrid* m_owner;

        RecordingToggleCell(SquiggleBoyConfigGrid* owner)
            : m_owner(owner)
        {
        }

        virtual SmartGrid::Color GetColor() override
        {
            bool anyRecording = false;

            anyRecording = m_owner->m_squiggleBoy->m_recordingManager.AnyRecording();

            SmartGrid::Color color = anyRecording ? SmartGrid::Color::Red : SmartGrid::Color::White;
            return IsPressed() ? color : color.Dim();
        }

        virtual void OnPress(uint8_t) override
        {
            RecordingManager& recordingManager = m_owner->m_squiggleBoy->m_recordingManager;

            if (recordingManager.AnyRecording())
            {
                recordingManager.StopRecording();
            }
            else
            {
                recordingManager.StartRecording(static_cast<TheNonagonInternal::Trio>(m_owner->ActiveTrio()));
            }
        }
    };

    Row GetRow() const
    {
        return m_row.load(std::memory_order_relaxed);
    }

    TheNonagonSmartGrid::Trio ActiveTrio() const
    {
        return m_activeTrio ? *m_activeTrio : TheNonagonSmartGrid::Trio::Fire;
    }

    template<typename Enum>
    void CycleMachine(State* const* states, int direction, Enum count)
    {
        const size_t firstVoice = static_cast<size_t>(ActiveTrio()) * TheNonagonInternal::x_voicesPerTrio;
        const int size = static_cast<int>(count);
        const int current = static_cast<int>(states[firstVoice]->Get<Enum>());
        const auto next = static_cast<Enum>((current + direction + size) % size);
        for (size_t voice = 0; voice < TheNonagonInternal::x_voicesPerTrio; ++voice)
        {
            states[firstVoice + voice]->Set(next);
        }

        m_squiggleBoy->UpdateEncodersForMachine();
    }

    void Navigate(Direction direction)
    {
        const auto row = GetRow();
        if (direction == Direction::Up || direction == Direction::Down)
        {
            const int next = static_cast<int>(row) + (direction == Direction::Up ? -1 : 1);
            const int count = static_cast<int>(Row::Count);
            m_row.store(static_cast<Row>((next + count) % count), std::memory_order_relaxed);
            return;
        }

        const int delta = direction == Direction::Left ? -1 : 1;
        if (row == Row::SourceMachine)
        {
            CycleMachine(m_voiceSourceMachineStates, delta, SourceMachine::NumSourceMachines);
        }
        else if (row == Row::FilterMachine)
        {
            CycleMachine(m_voiceFilterMachineStates, delta, FilterMachine::NumFilterMachines);
        }
    }

    void HandlePress(int x, int y)
    {
        const size_t trio = static_cast<size_t>(ActiveTrio());
        const size_t firstVoice = trio * TheNonagonInternal::x_voicesPerTrio;
        auto& track = m_squiggleBoy->m_tracks[trio];
        const auto& voice = m_squiggleBoy->m_voiceConfig[firstVoice];
        switch (GetRow())
        {
            case Row::SourceMachine:
                track.m_source.HandlePress(voice.m_sourceMachine, x, y);
                break;
            case Row::FilterMachine:
                track.m_shape.HandlePress(voice.m_filterMachine, x, y);
                break;
            case Row::InputConfig:
            {
                if (y < static_cast<int>(MonitorPosition::Muted))
                {
                    auto* state = m_monitorPositionStates[x];
                    const auto position = static_cast<MonitorPosition>(y);
                    state->Set(state->Get<MonitorPosition>() == position ? MonitorPosition::Muted : position);
                }

                break;
            }
            case Row::DeepVocoderConfig:
            {
                if (y == 0)
                {
                    auto* state = m_deepVocoderSendStates[x];
                    state->Set(!state->Get<bool>());
                }

                break;
            }
            default:
                break;
        }
    }

    SmartGrid::Color GetContextColor(int x, int y) const
    {
        const size_t trio = static_cast<size_t>(ActiveTrio());
        const size_t firstVoice = trio * TheNonagonInternal::x_voicesPerTrio;
        const auto& track = m_squiggleBoy->m_tracks[trio];
        const auto& voice = m_squiggleBoy->m_voiceConfig[firstVoice];
        const auto color = SourceMixer::GetColor(static_cast<size_t>(x));
        switch (GetRow())
        {
            case Row::SourceMachine:
                return track.m_source.GetColor(voice.m_sourceMachine, x, y);
            case Row::FilterMachine:
                return track.m_shape.GetColor(voice.m_filterMachine, x, y);
            case Row::InputConfig:
            {
                if (y < static_cast<int>(MonitorPosition::Muted))
                {
                    return m_monitorPositionStates[x]->Get<MonitorPosition>() == static_cast<MonitorPosition>(y)
                        ? color : color.Dim();
                }

                break;
            }
            case Row::DeepVocoderConfig:
            {
                if (y == 0)
                {
                    return m_deepVocoderSendStates[x]->Get<bool>() ? color : color.Dim();
                }

                break;
            }
            default:
                break;
        }

        return SmartGrid::Color::Off;
    }

    void Init(SquiggleBoyWithEncoderBank* squiggleBoy, TheNonagonSmartGrid::Trio* activeTrio)
    {
        m_squiggleBoy = squiggleBoy;
        m_activeTrio = activeTrio;
        auto& saver = *m_squiggleBoy->m_stateSaver;

        for (size_t voice = 0; voice < SquiggleBoy::x_numVoices; ++voice)
        {
            m_voiceSourceMachineStates[voice] = saver.Insert(
                "voiceSourceMachine", voice, &m_squiggleBoy->m_voiceConfig[voice].m_sourceMachine)
                ->RestoreRange(SourceMachine::DualWaveShapingVCO, SourceMachine::PhysicalModeling);
            m_voiceFilterMachineStates[voice] = saver.Insert(
                "voiceFilterMachine", voice, &m_squiggleBoy->m_voiceConfig[voice].m_filterMachine)
                ->RestoreRange(FilterMachine::NaiveReuppingLadder, FilterMachine::SVF2Pole);
        }

        auto& mixer = m_squiggleBoy->m_sourceMixerState;
        for (size_t input = 0; input < SourceMixer::x_numSources; ++input)
        {
            m_monitorPositionStates[input] = saver.Insert(
                "inputMonitorPosition", input, &mixer.m_sources[input].m_monitorPosition)
                ->RestoreRange(MonitorPosition::Center, MonitorPosition::Muted);
            m_deepVocoderSendStates[input] = saver.Insert("deepVocoderSend", input, &mixer.m_deepVocoderSend[input]);
        }

        for (int x = 0; x < 4; ++x)
        {
            for (int y = 0; y < 8; ++y)
            {
                Put(x, y, new ContextCell(this, x, y));
            }
        }

        Put(6, 6, new DirectionCell(this, Direction::Up));
        Put(5, 7, new DirectionCell(this, Direction::Left));
        Put(6, 7, new DirectionCell(this, Direction::Down));
        Put(7, 7, new DirectionCell(this, Direction::Right));
        SetColors(SmartGrid::Color::White, SmartGrid::Color::Grey.Dim());
        m_squiggleBoy->UpdateEncodersForMachine();
    }

    void RevertToDefault()
    {
        if (m_squiggleBoy)
        {
            for (size_t i = 0; i < SquiggleBoy::x_numVoices; ++i)
            {
                AudioBufferBank* bank = m_squiggleBoy->m_voiceConfig[i].m_audioBufferBank;
                if (bank)
                {
                    bank->m_directoryName.clear();
                }
            }
        }


    }

    JSON ToJSON(JsonArena& a)
    {
        JSON rootJ = a.Object();
        if (!m_squiggleBoy)
        {
            return rootJ;
        }

        JSON dirsJ = a.Array();

        for (size_t i = 0; i < SquiggleBoy::x_numVoices; ++i)
        {
            AudioBufferBank* bank = m_squiggleBoy->m_voiceConfig[i].m_audioBufferBank;
            const char* rel = (bank && !bank->m_directoryName.empty()) ? bank->m_directoryName.c_str() : "";
            dirsJ.AppendNew(a.String(rel));
        }

        rootJ.SetNew("sampleDirectoryRelative", dirsJ);

        return rootJ;
    }

    void FromJSON(JSON rootJ)
    {
        JSON dirsJ = rootJ.Get("sampleDirectoryRelative");
        if (dirsJ.IsNull() || !m_ioTaskThread || !m_squiggleBoy)
        {
            return;
        }

        for (size_t i = 0; i < dirsJ.Size() && i < SquiggleBoy::x_numVoices; ++i)
        {
            JSON entryJ = dirsJ.GetAt(i);
            const char* rel = entryJ.StringValue();

            AudioBufferBank*& bankRef = m_squiggleBoy->m_voiceConfig[i].m_audioBufferBank;

            if (!rel || rel[0] == '\0')
            {
                if (bankRef)
                {
                    delete bankRef;
                    bankRef = nullptr;
                }

                continue;
            }

            m_ioTaskThread->PushLoadAudioBufferBankFromDirectory(
                rel,
                &bankRef);
        }
    }

    SquiggleBoyWithEncoderBank* m_squiggleBoy = nullptr;
    TheNonagonSmartGrid::Trio* m_activeTrio = nullptr;
    IoTaskThread* m_ioTaskThread = nullptr;
    std::atomic<Row> m_row{Row::SourceMachine};

    State* m_voiceSourceMachineStates[SquiggleBoy::x_numVoices]{};
    State* m_voiceFilterMachineStates[SquiggleBoy::x_numVoices]{};
    State* m_monitorPositionStates[SourceMixer::x_numSources]{};
    State* m_deepVocoderSendStates[SourceMixer::x_numSources]{};
};
