#pragma once

// Generated from PhaseTime.InverseRuntime.WriterState. Do not edit.
//

#include <array>
#include <cstdint>
#include <stddef.h>

template<typename Number>
struct TimeWarpWriterState
{
    struct
    {
        bool m_present;
        struct
        {
            std::int64_t m_highest;
            Number m_oldest;
        } m_value;

    } m_window{};

    struct
    {
        bool m_present;
        struct
        {
            struct
            {
                Number m_phase;
                Number m_time;
            } m_current;

            struct
            {
                Number m_phase;
                Number m_time;
            } m_preceding;

        } m_value;

    } m_observations{};

    bool m_hasForward;
    bool m_descending;
    std::uint64_t m_islandReassignments;
};
