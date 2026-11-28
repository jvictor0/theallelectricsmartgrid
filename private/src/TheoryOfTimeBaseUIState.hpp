#pragma once

#include "TheoryOfTimeBase.hpp"
#include "HarmonicSheaf.hpp"
#include <atomic>

struct TheoryOfTimeBaseUIState
{
    struct TimePoint
    {
        int64_t m_globalTickPosition;
        HarmonicSheaf::BitVector m_timeSlice;
        int64_t m_loopCyclePosition;
        int64_t m_resetCycleCount;

        TimePoint()
        {
            m_globalTickPosition = 0;
            m_timeSlice = HarmonicSheaf::BitVector(0);
            m_loopCyclePosition = 0;
            m_resetCycleCount = 0;
        }

        TimePoint(
            int64_t globalTickPosition,
            const HarmonicSheaf::BitVector& timeSlice,
            int64_t loopCyclePosition,
            int64_t resetCycleCount)
        {
            m_globalTickPosition = globalTickPosition;
            m_timeSlice = timeSlice;
            m_loopCyclePosition = loopCyclePosition;
            m_resetCycleCount = resetCycleCount;
        }
    };

    // Live absolute modulated position in global cycles and lattice ticks.
    // Advancing these indicators does not invalidate snapshots.
    //
    std::atomic<double> m_globalPhase;
    std::atomic<int64_t> m_globalTickPosition;
    std::atomic<int64_t> m_periodTicks[TheoryOfTimeBase::x_numLoops];
    TheoryOfTimeRhythm::UIState m_rhythm[TheoryOfTimeBase::x_numLoops];

    int64_t m_snapshotPeriodTicks[TheoryOfTimeBase::x_numLoops];

    TheoryOfTimeBaseUIState()
        : m_globalPhase(0.0)
        , m_globalTickPosition(0)
        , m_periodTicks{}
        , m_rhythm{}
        , m_snapshotPeriodTicks{}
    {
        for (size_t i = 0; i < TheoryOfTimeBase::x_numLoops; ++i)
        {
            m_periodTicks[i].store(0);
            m_snapshotPeriodTicks[i] = -1;
        }
    }

    bool Changed() const
    {
        for (int64_t i = 0; i < TheoryOfTimeBase::x_numLoops; ++i)
        {
            if (m_periodTicks[i].load() != m_snapshotPeriodTicks[i] || m_rhythm[i].Changed())
            {
                return true;
            }
        }

        return false;
    }

    void Snapshot()
    {
        for (int64_t i = 0; i < TheoryOfTimeBase::x_numLoops; ++i)
        {
            m_snapshotPeriodTicks[i] = m_periodTicks[i].load();
            m_rhythm[i].Snapshot();
        }
    }

    int64_t GetGlobalPeriodTicks() const
    {
        return m_snapshotPeriodTicks[TheoryOfTimeBase::x_globalLoop];
    }
};

inline void TheoryOfTimeBase::PopulateUIState(TheoryOfTimeBaseUIState& uiState, const TheoryOfTimeBase::Input& input) const
{
    for (int64_t i = 0; i < TheoryOfTimeBase::x_numLoops; ++i)
    {
        uiState.m_periodTicks[i].store(GetPeriodTicks(i));
        input.m_rhythm[i].PopulateUIState(uiState.m_rhythm[i]);
    }

    uiState.m_globalPhase.store(GetPhase(x_globalLoop, PhaseDomain::Modulated));
    uiState.m_globalTickPosition.store(GetGlobalTickPosition(PhaseDomain::Modulated));
}
