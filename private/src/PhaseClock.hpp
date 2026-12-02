#pragma once

#include "../../formal/PhaseTime/generated/PhaseClockTransportPhase.hpp"

// Read-only observation of the continuous master-cycle coordinate.
//
struct PhaseClock
{
    double m_phase = 0.0;
    double m_musicalPhase = 0.0;
    double m_offset = 0.0;
    double m_transportOrigin = 0.0;
    double m_increment = 0.0;
    bool m_running = false;

    // Extend the last transport run at nominal tempo while stopped.
    //
    double GetTransportPhase() const
    {
        return PhaseClockTransportPhase::Evaluate(*this);
    }
};
