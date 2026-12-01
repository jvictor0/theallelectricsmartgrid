#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <tuple>

#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"
#include "TheoryOfTimeRhythm.hpp"
#include "PhaseClock.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeBoundaries.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeGates.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeLattice.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeResetCount.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeRhythmPosition.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeSamplePhases.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeTickPosition.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeTopologyEdits.hpp"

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

    struct Sample
    {
        double m_unmodulatedPhase = 0.0;
        double m_modulatedPhase = 0.0;
        double m_modulatedPhaseIncrement = 0.0;
        std::optional<double> m_turnaroundPhase;
        int64_t m_unmodulatedGlobalTickPosition = 0;
        int64_t m_modulatedGlobalTickPosition = 0;
        int64_t m_previousModulatedGlobalTickPosition = 0;
        std::array<TimeLoop, x_numLoops> m_loops;
        bool m_running = false;
        bool m_anyChange = false;
        bool m_started = false;
        bool m_rebased = false;

        Sample()
        {
            for (size_t i = 0; i < x_numLoops; ++i)
            {
                m_loops[i].m_input.m_parentIndex = static_cast<int>(i + 1);
                m_loops[i].m_input.m_parentMult = 1;
            }
        }
    };

    struct Input
    {
        double m_unmodulatedPhase = 0.0;
        double m_phaseOffset = 0.0;
        std::array<TimeLoop::Input, x_numLoops> m_input;
        std::array<TheoryOfTimeRhythm, x_numLoops> m_rhythm;
        bool m_running = false;
        bool m_restart = false;

        Input()
        {
            for (size_t i = 0; i < x_numLoops; ++i)
            {
                m_input[i].m_parentIndex = static_cast<int>(i + 1);
            }
        }
    };

    Sample m_sample;
    PhaseClock m_phaseClock;
    PhaseClock m_unmodulatedPhaseClock;
    double m_globalPeriodSamples = 1.0;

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

    const TimeLoop& GetLoop(size_t loopIndex) const
    {
        assert(loopIndex < x_numLoops);
        return m_sample.m_loops[loopIndex];
    }

    double GetPhase(size_t loopIndex, PhaseDomain domain) const
    {
        assert(loopIndex < x_numLoops);
        double globalPhase = domain == PhaseDomain::Unmodulated ? m_sample.m_unmodulatedPhase : m_sample.m_modulatedPhase;
        return globalPhase * static_cast<double>(m_sample.m_loops[loopIndex].m_cycleRatio);
    }

    const PhaseClock& GetPhaseClock(PhaseDomain domain) const
    {
        return domain == PhaseDomain::Unmodulated ? m_unmodulatedPhaseClock : m_phaseClock;
    }

    // Basic global cycles per engine sample, including while transport is stopped.
    //
    double GetUnmodulatedGlobalPhaseIncrement() const
    {
        assert(m_globalPeriodSamples > 0.0);
        return 1.0 / m_globalPeriodSamples;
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

    int64_t GetPeriodTicks(size_t loopIndex) const
    {
        return GetLoop(loopIndex).m_periodTicks;
    }

    int64_t GetCycleRatio(size_t loopIndex) const
    {
        return GetLoop(loopIndex).m_cycleRatio;
    }

    bool CrossedCycleBoundary(size_t loopIndex, PhaseDomain domain) const
    {
        const TimeLoop& loop = GetLoop(loopIndex);
        return domain == PhaseDomain::Unmodulated ? loop.m_unmodulatedCycleCrossed : loop.m_modulatedCycleCrossed;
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
        int64_t loopPeriodTicks = sample.m_loops[loopIndex].m_periodTicks;
        int64_t resetPeriodTicks = resetLoopIndex == -1 ? -1 : sample.m_loops[resetLoopIndex].m_periodTicks;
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
        return GetLoop(loopIndex).m_modulatedCycleCrossed;
    }

    static bool InstallTopology(Sample& sample, const std::array<TimeLoop::Input, x_globalLoop>& edges)
    {
        struct LatticeInput
        {
            std::array<std::tuple<size_t, size_t>, x_globalLoop> m_edges;
        } input;

        for (size_t i = 0; i < x_globalLoop; ++i)
        {
            const auto& edge = edges[i];
            assert(edge.m_parentIndex > static_cast<int>(i));
            assert(edge.m_parentIndex < static_cast<int>(x_numLoops));
            assert(edge.m_parentMult > 0);
            input.m_edges[i] = {static_cast<size_t>(edge.m_parentIndex), static_cast<size_t>(edge.m_parentMult)};
        }

        const auto lattice = TheoryOfTimeLattice::Evaluate(input);
        if (!lattice.m_present)
        {
            return false;
        }

        for (size_t i = 0; i < x_numLoops; ++i)
        {
            assert(lattice.m_value.m_periods[i] > 0);
            sample.m_loops[i].m_cycleRatio = static_cast<int64_t>(lattice.m_value.m_ratios[i]);
            sample.m_loops[i].m_periodTicks = static_cast<int64_t>(lattice.m_value.m_periods[i]);
        }

        for (size_t i = 0; i < x_globalLoop; ++i)
        {
            sample.m_loops[i].m_input = edges[i];
        }

        return true;
    }

    static bool AcceptTopology(Sample& sample, const Input& input, bool requireBoundaries)
    {
        for (size_t i = 0; i < x_globalLoop; ++i)
        {
            [[maybe_unused]] const TimeLoop::Input& current = sample.m_loops[i].m_input;
            [[maybe_unused]] const TimeLoop::Input& requested = input.m_input[i];
            assert(current.m_parentIndex > static_cast<int>(i) && current.m_parentIndex < static_cast<int>(x_numLoops));
            assert(current.m_parentMult > 0);
            assert(requested.m_parentIndex > static_cast<int>(i));
            assert(requested.m_parentIndex < static_cast<int>(x_numLoops));
            assert(requested.m_parentMult > 0);
        }

        struct TopologyInput
        {
            const std::array<TimeLoop, x_numLoops>& m_previous;
            const std::array<TimeLoop::Input, x_numLoops>& m_requested;
            const std::array<TimeLoop, x_numLoops>& m_crossing;
            bool m_requireBoundaries;
        };

        const auto accepted = TheoryOfTimeTopologyEdits::Evaluate(TopologyInput{
            sample.m_loops, input.m_input, sample.m_loops, requireBoundaries});
        if (accepted == 0)
        {
            return false;
        }

        std::array<TimeLoop::Input, x_globalLoop> edges;
        for (size_t i = 0; i < x_globalLoop; ++i)
        {
            edges[i] = (accepted & (1u << i)) != 0 ? input.m_input[i] : sample.m_loops[i].m_input;
        }

        return InstallTopology(sample, edges);
    }

    static void SetPositions(Sample& sample)
    {
        int64_t globalPeriodTicks = sample.m_loops[x_globalLoop].m_periodTicks;
        sample.m_unmodulatedGlobalTickPosition =
            ComputeGlobalTickPosition(sample.m_unmodulatedPhase, globalPeriodTicks);
        sample.m_modulatedGlobalTickPosition =
            ComputeGlobalTickPosition(sample.m_modulatedPhase, globalPeriodTicks);
    }

    // Each loop accepts its rhythm at its modulated crossing. Stopped edits
    // are accepted for preview while all gates stay closed.
    //
    static void SetGates(Sample& sample, const Input& input)
    {
        struct GateInput
        {
            const std::array<TimeLoop, x_numLoops>& m_loops;
            const std::array<TheoryOfTimeRhythm, x_numLoops>& m_rhythm;
            int64_t m_tick;
            bool m_running;
        };

#ifndef NDEBUG
        for (size_t i = 0; i < x_numLoops; ++i)
        {
            if (sample.m_running && sample.m_loops[i].m_modulatedCycleCrossed)
            {
                const auto& rhythm = input.m_rhythm[i];
                assert(rhythm.m_size > 0 && rhythm.m_size <= static_cast<int>(TheoryOfTimeRhythm::x_maxSize));
                assert(rhythm.m_resetLoopIndex >= -1 && rhythm.m_resetLoopIndex < static_cast<int>(x_numLoops));
            }
        }
#endif

        const auto gates = TheoryOfTimeGates::Evaluate(GateInput{
            sample.m_loops, input.m_rhythm, sample.m_modulatedGlobalTickPosition, sample.m_running});
        for (size_t i = 0; i < x_numLoops; ++i)
        {
            if ((gates.m_accepted & (1u << i)) != 0)
            {
                sample.m_loops[i].m_rhythm = input.m_rhythm[i];
                sample.m_loops[i].m_gate = (gates.m_active & (1u << i)) != 0;
            }
        }
    }

    static void SetCrossings(Sample& sample, double previousUnmodulatedPhase, double previousModulatedPhase, bool started)
    {
        int64_t globalPeriodTicks = sample.m_loops[x_globalLoop].m_periodTicks;
        int64_t previousUnmodulatedGlobalTickPosition =
            ComputeGlobalTickPosition(previousUnmodulatedPhase, globalPeriodTicks);
        int64_t previousModulatedGlobalTickPosition =
            ComputeGlobalTickPosition(previousModulatedPhase, globalPeriodTicks);
        struct BoundaryInput
        {
            const std::array<TimeLoop, x_numLoops>& m_loops;
            int64_t m_unmodulated;
            int64_t m_previousUnmodulated;
            int64_t m_modulated;
            int64_t m_previousModulated;
            bool m_started;
        };

        const auto boundaries = TheoryOfTimeBoundaries::Evaluate(BoundaryInput{
            sample.m_loops, sample.m_unmodulatedGlobalTickPosition, previousUnmodulatedGlobalTickPosition,
            sample.m_modulatedGlobalTickPosition, previousModulatedGlobalTickPosition, started});
        sample.m_anyChange = boundaries.m_anyChange;
        for (size_t i = 0; i < x_numLoops; ++i)
        {
            sample.m_loops[i].m_modulatedCycleCrossed = (boundaries.m_modulated & (1u << i)) != 0;
            sample.m_loops[i].m_unmodulatedCycleCrossed = (boundaries.m_unmodulated & (1u << i)) != 0;
        }
    }

    // Advances m_sample by one sample in place. Crossings compare against the
    // previous phases, saved before they are overwritten.
    //
    void Process(const Input& input)
    {
        Sample& sample = m_sample;
        bool wasRunning = sample.m_running;
        double previousUnmodulatedPhase = sample.m_unmodulatedPhase;
        double previousModulatedPhase = sample.m_modulatedPhase;
        struct SampleInput
        {
            double m_phase;
            double m_offset;
            double m_nominalIncrement;
            double m_previousPhase;
            double m_previousIncrement;
            bool m_wasRunning;
            bool m_running;
            bool m_restart;
        };

        const double nominalIncrement = GetUnmodulatedGlobalPhaseIncrement();
        const auto phases = TheoryOfTimeSamplePhases::Evaluate(SampleInput{input.m_unmodulatedPhase, input.m_phaseOffset,
            nominalIncrement, previousModulatedPhase, sample.m_modulatedPhaseIncrement, wasRunning,
            input.m_running, input.m_restart});
        sample.m_running = input.m_running;
        sample.m_started = phases.m_started;
        sample.m_rebased = false;
        sample.m_unmodulatedPhase = phases.m_unmodulated;
        sample.m_modulatedPhase = phases.m_modulated;
        sample.m_modulatedPhaseIncrement = phases.m_increment;
        sample.m_turnaroundPhase = phases.m_turnaround.m_present
            ? std::optional<double>{phases.m_turnaround.m_value} : std::nullopt;

        if (!input.m_running)
        {
            bool changed = AcceptTopology(sample, input, false);
            sample.m_previousModulatedGlobalTickPosition = 0;
            SetPositions(sample);
            SetGates(sample, input);
            for (TimeLoop& loop : sample.m_loops)
            {
                loop.m_modulatedCycleCrossed = false;
                loop.m_unmodulatedCycleCrossed = false;
            }

            sample.m_anyChange = wasRunning || changed;
            m_phaseClock.Update(0.0, false, nominalIncrement);
            m_unmodulatedPhaseClock.Update(0.0, false, nominalIncrement);
            return;
        }

        const bool started = sample.m_started;
        if (started)
        {
            AcceptTopology(sample, input, false);
        }

        SetPositions(sample);
        SetCrossings(sample, previousUnmodulatedPhase, previousModulatedPhase, started);

        sample.m_rebased = !started && AcceptTopology(sample, input, true);
        if (sample.m_rebased)
        {
            // Remap coordinates without turning a topology edit into elapsed travel.
            // Keep the crossing events that made this edit eligible.
            //
            SetPositions(sample);
            sample.m_anyChange = true;
        }

        sample.m_previousModulatedGlobalTickPosition = started ? -1
            : ComputeGlobalTickPosition(previousModulatedPhase, sample.m_loops[x_globalLoop].m_periodTicks);
        SetGates(sample, input);
        if (started)
        {
            m_phaseClock.Resume(sample.m_modulatedPhase);
            m_unmodulatedPhaseClock.Resume(sample.m_unmodulatedPhase);
        }
        else
        {
            m_phaseClock.Update(sample.m_modulatedPhase, true, nominalIncrement);
            m_unmodulatedPhaseClock.Update(sample.m_unmodulatedPhase, true, nominalIncrement);
        }
    }

    void PopulateUIState(TheoryOfTimeBaseUIState& uiState) const;
};
