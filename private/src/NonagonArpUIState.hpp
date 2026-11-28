#pragma once

#include "NonagonSettings.hpp"
#include <atomic>

struct NonagonArpUIState
{
    static constexpr size_t x_numTrios = NonagonArpSettings::x_numTrios;
    static constexpr size_t x_voicesPerTrio = NonagonArpSettings::x_voicesPerTrio;
    static constexpr size_t x_numVoices = NonagonArpSettings::x_numVoices;
    static constexpr size_t x_rhythmLength = NonagonArpSettings::x_rhythmLength;

    struct Voice
    {
        std::atomic<float> m_offset;
        std::atomic<float> m_interval;
        std::atomic<float> m_min;
        std::atomic<float> m_max;
        std::atomic<bool> m_invert;
        std::atomic<bool> m_retro;
        std::atomic<bool> m_cycle;
        std::atomic<float> m_pageInterval;
        std::atomic<bool> m_rhythm[x_rhythmLength];
        std::atomic<int> m_rhythmLength;

        struct SnapshotValues
        {
            float m_offset = 0;
            float m_interval = 0;
            float m_min = 0;
            float m_max = 0;
            bool m_invert = false;
            bool m_retro = false;
            bool m_cycle = false;
            float m_pageInterval = 0;
            bool m_rhythm[x_rhythmLength]{};
            int m_rhythmLength = 0;
        };

        SnapshotValues m_snapshot{};

        Voice()
            : m_offset(0)
            , m_interval(0)
            , m_min(0)
            , m_max(0)
            , m_invert(false)
            , m_retro(false)
            , m_cycle(false)
            , m_pageInterval(0)
            , m_rhythm{}
            , m_rhythmLength(x_rhythmLength)
        {
            for (size_t i = 0; i < x_rhythmLength; ++i)
            {
                m_rhythm[i] = true;
            }
        }

        void Snapshot()
        {
            m_snapshot.m_offset = m_offset.load();
            m_snapshot.m_interval = m_interval.load();
            m_snapshot.m_min = m_min.load();
            m_snapshot.m_max = m_max.load();
            m_snapshot.m_invert = m_invert.load();
            m_snapshot.m_retro = m_retro.load();
            m_snapshot.m_cycle = m_cycle.load();
            m_snapshot.m_pageInterval = m_pageInterval.load();
            for (size_t i = 0; i < x_rhythmLength; ++i)
            {
                m_snapshot.m_rhythm[i] = m_rhythm[i].load();
            }

            m_snapshot.m_rhythmLength = m_rhythmLength.load();
        }

        bool Changed() const
        {
            if (m_offset.load() != m_snapshot.m_offset
                || m_interval.load() != m_snapshot.m_interval
                || m_min.load() != m_snapshot.m_min
                || m_max.load() != m_snapshot.m_max
                || m_invert.load() != m_snapshot.m_invert
                || m_retro.load() != m_snapshot.m_retro
                || m_cycle.load() != m_snapshot.m_cycle
                || m_pageInterval.load() != m_snapshot.m_pageInterval
                || m_rhythmLength.load() != m_snapshot.m_rhythmLength)
            {
                return true;
            }

            for (size_t i = 0; i < x_rhythmLength; ++i)
            {
                if (m_rhythm[i].load() != m_snapshot.m_rhythm[i])
                {
                    return true;
                }
            }

            return false;
        }
    };

    Voice m_arpUIState[x_numVoices];
    std::atomic<int> m_clockSelect[x_numTrios];
    std::atomic<int> m_resetSelect[x_numTrios];

    int m_snapshotClockSelect[x_numTrios];
    int m_snapshotResetSelect[x_numTrios];

    NonagonArpUIState()
        : m_arpUIState{}
        , m_clockSelect{}
        , m_resetSelect{}
        , m_snapshotClockSelect{}
        , m_snapshotResetSelect{}
    {
        for (size_t i = 0; i < x_numTrios; ++i)
        {
            m_clockSelect[i].store(0);
            m_resetSelect[i].store(-1);
            m_snapshotClockSelect[i] = -2;
            m_snapshotResetSelect[i] = -2;
        }
    }

    bool Changed() const
    {
        for (size_t i = 0; i < x_numTrios; ++i)
        {
            if (m_clockSelect[i].load() != m_snapshotClockSelect[i]
                || m_resetSelect[i].load() != m_snapshotResetSelect[i])
            {
                return true;
            }
        }

        for (size_t i = 0; i < x_numVoices; ++i)
        {
            if (m_arpUIState[i].Changed())
            {
                return true;
            }
        }

        return false;
    }

    void Snapshot()
    {
        for (size_t i = 0; i < x_numTrios; ++i)
        {
            m_snapshotClockSelect[i] = m_clockSelect[i].load();
            m_snapshotResetSelect[i] = m_resetSelect[i].load();
        }

        for (size_t i = 0; i < x_numVoices; ++i)
        {
            m_arpUIState[i].Snapshot();
        }
    }

    int GetClockSelect(size_t voiceIndex) const
    {
        return m_snapshotClockSelect[voiceIndex / x_voicesPerTrio];
    }

    int GetResetSelect(size_t voiceIndex) const
    {
        return m_snapshotResetSelect[voiceIndex / x_voicesPerTrio];
    }
};
