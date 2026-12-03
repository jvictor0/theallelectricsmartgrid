#pragma once

#include "AtomicStorage.hpp"
#include "MultiChannelNumber.hpp"
#include "PhaseUtils.hpp"
#include "TimeWarpView.hpp"
#include "../../formal/PhaseTime/generated/TimeWarpInverseClear.hpp"
#include "../../formal/PhaseTime/generated/TimeWarpInverseInitialize.hpp"
#include "../../formal/PhaseTime/generated/TimeWarpInverseRead.hpp"
#include "../../formal/PhaseTime/generated/TimeWarpInverseWrite.hpp"
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>

// Each cell owns a fallback traversal and at most one replacement. Starting a
// new replacement reassigns older islands to the fallback. Keeping both fallback
// endpoints prevents a later write in the next cell from changing this traversal.
// See formal/PhaseTime/FixedCell.lean for selection and confinement proofs.
//
template <size_t MaxSamples, size_t FixedResolution = 0>
struct TimeWarpInverter : TimeWarpSource
{
    static constexpr int64_t x_gridLimit = int64_t{1} << 52;
    static_assert(MaxSamples > 0 && MaxSamples <= x_gridLimit);
    static_assert(FixedResolution == 0 || (FixedResolution & (FixedResolution - 1)) == 0);
    static constexpr size_t x_maxSamples = MaxSamples;
    static constexpr size_t x_capacity = MaxSamples;
    static constexpr size_t x_fixedResolution = FixedResolution;
    static constexpr size_t x_maxCellPieces = 2;
    static constexpr double x_observationTimeLimit = 0x1p64;
    static constexpr double x_storedTimeLimit = 0x1p66;
    static constexpr float x_deltaLimit = 0x1p67f;
    static constexpr double x_missing = std::numeric_limits<double>::quiet_NaN();
    static constexpr size_t x_payloadBytes = MaxSamples
        * (3 * sizeof(AtomicCell<double>) + 2 * sizeof(AtomicCell<float>));

    struct Payload
    {
        AtomicBuffer<double, MaxSamples> m_base;
        AtomicBuffer<double, MaxSamples> m_fallback;
        AtomicBuffer<double, MaxSamples> m_cut;
        AtomicBuffer<float, MaxSamples> m_startDelta;
        AtomicBuffer<float, MaxSamples> m_endDelta;

        // Keep the publication fields within one 64- or 128-byte cache line
        // independently of the writer record and ring sizes.
        //
        alignas(64) AtomicCell<double> m_seedPhase{x_missing};
        AtomicCell<int64_t> m_seedIndex{0};
        AtomicCell<double> m_frontierPhase{x_missing};
        AtomicCell<double> m_frontierTime{x_missing};
        AtomicCell<uint64_t> m_revision{0};
        uint64_t m_writerRevision = 0;
    };

    Payload m_payload;

    TimeWarpInverter()
        : TimeWarpSource(MaxSamples, FixedResolution == 0 ? 1.0 : static_cast<double>(FixedResolution))
    {
        InitializeCells();
    }

    explicit TimeWarpInverter(double resolution) : TimeWarpSource(MaxSamples, resolution)
    {
        static_assert(FixedResolution == 0, "A fixed-resolution inverter takes no runtime resolution");
        // Scaling by a nonnegative power of two preserves distinct phases in
        // the supported grid range. Scatter divides by the resulting width.
        //
        [[maybe_unused]] int exponent = 0;
        assert(resolution >= 1.0 && std::frexp(resolution, &exponent) == 0.5);
        InitializeCells();
    }

    void InitializeCells()
    {
        TimeWarpInverseInitialize::Process(*this, x_missing);
    }

    void ClearCell(size_t slot)
    {
        assert(slot < MaxSamples);
        TimeWarpInverseClear::Process(*this, slot, x_missing);
    }

    static size_t WrapIndex(int64_t index)
    {
        return static_cast<size_t>(PhaseUtils::FloorMod(index, static_cast<int64_t>(MaxSamples)));
    }

    constexpr double GridResolution() const
    {
        if constexpr (FixedResolution != 0)
        {
            return static_cast<double>(FixedResolution);
        }
        else
        {
            return m_resolution;
        }
    }

    void Write(double warpedTime, double realTime)
    {
        // The generated writer uses these bounds for its native index arithmetic.
        //
        const double resolution = GridResolution();
        [[maybe_unused]] const double previousPhase = m_writer.m_observations.m_value.m_current.m_phase;
        [[maybe_unused]] const int64_t highest = m_writer.m_window.m_value.m_highest;
        assert(GridPhaseInRange(warpedTime * resolution));
        assert(std::abs(realTime) <= x_observationTimeLimit);
        assert(GridPhaseInRange(previousPhase * resolution));
        assert(!(previousPhase < warpedTime)
            || warpedTime * resolution - previousPhase * resolution > 0.0);
        assert(highest >= -x_gridLimit && highest <= x_gridLimit);
        TimeWarpInverseWrite::Process(*this, warpedTime, realTime, resolution,
            static_cast<int64_t>(MaxSamples - 1), x_missing);
    }

    static bool GridPhaseInRange(double phase)
    {
        return -static_cast<double>(x_gridLimit) <= phase && phase <= static_cast<double>(x_gridLimit);
    }

    double ReadInverse(double warpedTime, double latestRealTime) const override
    {
        const double gridPhase = warpedTime * GridResolution();
        assert(GridPhaseInRange(gridPhase));
        for (;;)
        {
            const auto attempt = TimeWarpInverseRead::Process(*this, gridPhase, latestRealTime, x_missing);
            if (attempt.m_present)
            {
                return attempt.m_value;
            }
        }
    }

    double GetRealTime(double warpedTime) const
    {
        return ReadInverse(warpedTime, std::numeric_limits<double>::infinity());
    }

    template <size_t Size>
    MultiChannelNumber<double, Size> GetRealTime(const MultiChannelNumber<double, Size>& warpedTime)
    {
        MultiChannelNumber<double, Size> result;
        for (size_t i = 0; i < Size; ++i)
        {
            result[i] = GetRealTime(warpedTime[i]);
        }

        return result;
    }
};
