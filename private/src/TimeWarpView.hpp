#pragma once

#include "../../formal/PhaseTime/generated/TimeWarpWriterState.hpp"

#include <cmath>
#include <cstddef>
#include <limits>
#include <cassert>

// The observation fields belong to the audio thread. UI readers use a captured
// view and the atomic inverse lookup, never these live observation fields.
//
struct TimeWarpSource
{
    const size_t m_capacity;
    const double m_resolution;
    TimeWarpWriterState<double> m_writer{};

    explicit TimeWarpSource(size_t capacity)
        : TimeWarpSource(capacity, 1.0)
    {
    }

    TimeWarpSource(size_t capacity, double resolution)
        : m_capacity(capacity)
        , m_resolution(resolution)
    {
        assert(resolution > 0.0 && std::isfinite(resolution));
    }

    virtual ~TimeWarpSource() = default;
    virtual double ReadInverse(double warpedTime, double latestRealTime) const = 0;

    double OldestWarpedTime() const
    {
        return m_writer.m_window.m_present ? m_writer.m_window.m_value.m_oldest
                                           : -std::numeric_limits<double>::infinity();
    }
};

struct TimeWarpView
{
    const TimeWarpSource* m_source = nullptr;
    double m_realTime = 0.0;
    double m_warpedTime = 0.0;
    double m_oldestWarpedTime = 0.0;

    double GetRealTime(double warpedTime) const
    {
        if (!m_source || !std::isfinite(warpedTime)
            || std::floor(warpedTime * m_source->m_resolution) / m_source->m_resolution < m_oldestWarpedTime
            || warpedTime > m_warpedTime
            || std::floor(warpedTime * m_source->m_resolution) / m_source->m_resolution
                > m_oldestWarpedTime + static_cast<double>(m_source->m_capacity - 1) / m_source->m_resolution)
        {
            return std::numeric_limits<double>::quiet_NaN();
        }

        return m_source->ReadInverse(warpedTime, m_realTime);
    }
};
