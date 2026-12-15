#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <tuple>

#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"
#include "TheoryOfTimeRhythm.hpp"
#include "PhaseClock.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeBaseStep.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeInitBase.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeSetSettings.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeStep.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeResetCount.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeRhythmPosition.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeTickPosition.hpp"

enum class PhaseDomain
{
    Unmodulated,
    Modulated
};

struct TheoryOfTimeBaseUIState;

struct TimeLoop
{
    struct Input
    {
        int m_parentIndex = 0;
        int m_parentMult = 2;
    };

    Input m_input;
    TheoryOfTimeRhythm m_rhythm;
    int64_t m_cycleRatio = 1;
    int64_t m_periodTicks = 1;

    bool m_gate = false;
    bool m_unmodulatedCycleCrossed = false;
    bool m_modulatedCycleCrossed = false;
};

struct TheoryOfTimeBase
{
    static constexpr size_t x_numLoops = 6;
    static constexpr size_t x_globalLoop = x_numLoops - 1;
    static constexpr size_t x_maxTopologyMultiplier = 5;
    static constexpr size_t x_maxNominalCycleRatio = []
    {
        size_t ratio = 1;
        for (size_t i = 0; i < x_globalLoop; ++i)
        {
            ratio *= x_maxTopologyMultiplier;
        }

        return ratio;
    }();

    using Memory = decltype(TheoryOfTimeStep::State::m_core.m_base);
    using Sample = decltype(Memory::m_sample);

    struct RequestedSettings
    {
        std::array<TimeLoop::Input, x_numLoops> m_input;
        std::array<TheoryOfTimeRhythm, x_numLoops> m_rhythm;

        RequestedSettings()
        {
            for (size_t i = 0; i < x_numLoops; ++i)
            {
                m_input[i].m_parentIndex = static_cast<int>(i + 1);
            }
        }
    };

    struct Input : RequestedSettings
    {
        double m_unmodulatedPhase = 0.0;
        double m_phaseOffset = 0.0;
        bool m_running = false;
        bool m_restart = false;
    };

    std::unique_ptr<Memory> m_ownedBase;
    Memory& m_base;
    Sample& m_sample = m_base.m_sample;
    decltype(Memory::m_phaseClock)& m_phaseClock = m_base.m_phaseClock;
    decltype(Memory::m_unmodulatedPhaseClock)& m_unmodulatedPhaseClock = m_base.m_unmodulatedPhaseClock;
    double& m_globalPeriodSamples = m_base.m_globalPeriodSamples;

    TheoryOfTimeBase()
        : m_ownedBase(new Memory)
        , m_base(*m_ownedBase)
    {
        TheoryOfTimeInitBase::Process(m_base, {1.0});
    }

    explicit TheoryOfTimeBase(Memory& base)
        : m_base(base)
    {
        TheoryOfTimeInitBase::Process(m_base, {1.0});
    }

    const Sample& CurrentSample() const
    {
        return m_sample;
    }

    static TheoryOfTimeSetSettings::Input PackRequestedSettings(const RequestedSettings& input)
    {
        TheoryOfTimeSetSettings::Input requested;
        for (size_t i = 0; i < x_globalLoop; ++i)
        {
            const auto& edge = input.m_input[i];
            assert(edge.m_parentIndex > static_cast<int>(i));
            assert(edge.m_parentIndex < static_cast<int>(x_numLoops));
            assert(edge.m_parentMult > 0);
            requested.m_edges[i] = {static_cast<size_t>(edge.m_parentIndex), static_cast<size_t>(edge.m_parentMult)};
        }

        for (size_t i = 0; i < x_numLoops; ++i)
        {
            const auto& rhythm = input.m_rhythm[i];
            assert(rhythm.m_resetLoopIndex >= -1 && rhythm.m_resetLoopIndex < static_cast<int>(x_numLoops));
            assert(rhythm.m_size > 0 && rhythm.m_size <= static_cast<int>(TheoryOfTimeRhythm::x_maxSize));
            auto& [reset, size, gates] = requested.m_rhythms[i];
            reset = rhythm.m_resetLoopIndex;
            size = rhythm.m_size;
            gates = rhythm.m_gate;
        }

        return requested;
    }

    void SetRequestedSettings(const RequestedSettings& input)
    {
        TheoryOfTimeSetSettings::Process(m_base, PackRequestedSettings(input));
    }

    static int64_t ComputeGlobalTickPosition(double phase, int64_t globalPeriodTicks)
    {
        [[maybe_unused]] const double globalTickPosition = std::floor(phase * static_cast<double>(globalPeriodTicks));
        [[maybe_unused]] constexpr double x_minPosition = static_cast<double>(std::numeric_limits<int64_t>::min());
        assert(
            std::isfinite(globalTickPosition)
            && globalTickPosition >= x_minPosition
            && globalTickPosition < -x_minPosition);
        TheoryOfTimeTickPosition::State position;
        TheoryOfTimeTickPosition::Process(position, {phase, globalPeriodTicks});
        return position.m_position;
    }

    static TimeLoop GetLoop(const Sample& sample, size_t loopIndex)
    {
        assert(loopIndex < x_numLoops);
        const auto& [edge, rhythm, ratio, period, gate, unmodulated, modulated] = sample.m_loops[loopIndex];
        TimeLoop loop;
        loop.m_input = {static_cast<int>(std::get<0>(edge)), static_cast<int>(std::get<1>(edge))};
        const auto& [reset, size, gates] = rhythm;
        loop.m_rhythm.m_resetLoopIndex = static_cast<int>(reset);
        loop.m_rhythm.m_size = static_cast<int>(size);
        loop.m_rhythm.m_gate = gates;
        loop.m_cycleRatio = static_cast<int64_t>(ratio);
        loop.m_periodTicks = static_cast<int64_t>(period);
        loop.m_gate = gate;
        loop.m_unmodulatedCycleCrossed = unmodulated;
        loop.m_modulatedCycleCrossed = modulated;
        return loop;
    }

    TimeLoop GetLoop(size_t loopIndex) const
    {
        return GetLoop(m_sample, loopIndex);
    }

    double GetPhase(size_t loopIndex, PhaseDomain domain) const
    {
        double globalPhase = domain == PhaseDomain::Unmodulated ? m_sample.m_unmodulatedPhase : m_sample.m_modulatedPhase;
        return globalPhase * static_cast<double>(GetCycleRatio(loopIndex));
    }

    template<class Clock>
    static PhaseClock ObserveClock(const Clock& clock)
    {
        return {clock.m_phase, clock.m_musicalPhase, clock.m_offset, clock.m_transportOrigin,
            clock.m_increment, clock.m_running};
    }

    PhaseClock GetPhaseClock(PhaseDomain domain) const
    {
        return domain == PhaseDomain::Unmodulated ? ObserveClock(m_unmodulatedPhaseClock) : ObserveClock(m_phaseClock);
    }

    // Basic global cycles per engine sample, including while transport is stopped.
    //
    double GetUnmodulatedGlobalPhaseIncrement() const
    {
        assert(m_globalPeriodSamples > 0.0);
        return 1.0 / m_globalPeriodSamples;
    }

    double GetGlobalPeriodSamples() const
    {
        return m_globalPeriodSamples;
    }

    double GetModulatedGlobalPhaseIncrement() const
    {
        return m_sample.m_modulatedPhaseIncrement;
    }

    int64_t GetGlobalTickPosition(PhaseDomain domain) const
    {
        return domain == PhaseDomain::Unmodulated
            ? m_sample.m_unmodulatedGlobalTickPosition
            : m_sample.m_modulatedGlobalTickPosition;
    }

    static int64_t GetPeriodTicks(const Sample& sample, size_t loopIndex)
    {
        assert(loopIndex < x_numLoops);
        return static_cast<int64_t>(std::get<3>(sample.m_loops[loopIndex]));
    }

    int64_t GetPeriodTicks(size_t loopIndex) const
    {
        return GetPeriodTicks(m_sample, loopIndex);
    }

    int64_t GetCycleRatio(size_t loopIndex) const
    {
        assert(loopIndex < x_numLoops);
        return static_cast<int64_t>(std::get<2>(m_sample.m_loops[loopIndex]));
    }

    bool CrossedCycleBoundary(size_t loopIndex, PhaseDomain domain) const
    {
        assert(loopIndex < x_numLoops);
        const auto& loop = m_sample.m_loops[loopIndex];
        return domain == PhaseDomain::Unmodulated ? std::get<5>(loop) : std::get<6>(loop);
    }

    struct ResetPeriod
    {
        explicit ResetPeriod(int64_t period)
            : m_present(period > 0)
            , m_value(period > 0 ? static_cast<size_t>(period) : 1)
        {
        }

        bool m_present;
        size_t m_value;
    };

    static int64_t GetLoopCyclePosition(const Sample& sample, size_t loopIndex, int resetLoopIndex)
    {
        assert(loopIndex < x_numLoops);
        assert(resetLoopIndex >= -1 && resetLoopIndex < static_cast<int>(x_numLoops));
        int64_t loopPeriodTicks = GetPeriodTicks(sample, loopIndex);
        int64_t resetPeriodTicks = resetLoopIndex == -1 ? -1 : GetPeriodTicks(sample, static_cast<size_t>(resetLoopIndex));
        int64_t globalTickPosition = sample.m_modulatedGlobalTickPosition;
        return GetLoopCyclePositionFromTicks(loopPeriodTicks, resetPeriodTicks, globalTickPosition);
    }

    static int64_t GetLoopCyclePositionFromTicks(
        int64_t loopPeriodTicks,
        int64_t resetPeriodTicks,
        int64_t globalTickPosition)
    {
        struct RhythmPositionInput
        {
            int64_t m_tick;
            size_t m_period;
            ResetPeriod m_reset;
        };

        assert(loopPeriodTicks > 0);
        return TheoryOfTimeRhythmPosition::Evaluate(
            RhythmPositionInput{globalTickPosition, static_cast<size_t>(loopPeriodTicks), ResetPeriod(resetPeriodTicks)});
    }

    int64_t GetLoopCyclePosition(size_t loopIndex, int resetLoopIndex) const
    {
        return GetLoopCyclePosition(m_sample, loopIndex, resetLoopIndex);
    }

    int64_t GetLoopCyclePosition(size_t loopIndex) const
    {
        return GetLoopCyclePosition(loopIndex, -1);
    }

    static int64_t GetResetCycleCount(int64_t loopPeriodTicks, int64_t resetPeriodTicks)
    {
        struct ResetCountInput
        {
            size_t m_period;
            ResetPeriod m_reset;
        };

        assert(loopPeriodTicks > 0);
        return static_cast<int64_t>(TheoryOfTimeResetCount::Evaluate(
            ResetCountInput{static_cast<size_t>(loopPeriodTicks), ResetPeriod(resetPeriodTicks)}));
    }

    int64_t GetResetCycleCount(size_t loopIndex, int resetLoopIndex) const
    {
        assert(resetLoopIndex >= -1 && resetLoopIndex < static_cast<int>(x_numLoops));
        return GetResetCycleCount(
            GetPeriodTicks(loopIndex),
            resetLoopIndex == -1 ? -1 : GetPeriodTicks(resetLoopIndex));
    }

    bool AnyChange() const
    {
        return m_sample.m_anyChange;
    }

    bool AnyTick(size_t loopIndex) const
    {
        return CrossedCycleBoundary(loopIndex, PhaseDomain::Modulated);
    }

    bool Gate(size_t loopIndex) const
    {
        assert(loopIndex < x_numLoops);
        return std::get<4>(m_sample.m_loops[loopIndex]);
    }

    void Process(const Input& input)
    {
        SetRequestedSettings(input);
        TheoryOfTimeBaseStep::Process(m_base, {input.m_unmodulatedPhase, input.m_phaseOffset,
            m_globalPeriodSamples, input.m_running, input.m_restart});
    }

    void PopulateUIState(TheoryOfTimeBaseUIState& uiState) const;
};
