#pragma once

#include "../../formal/PhaseTime/generated/PhaseClockStep.hpp"
#include <cassert>
#include <cmath>

// Continuous master-cycle coordinate. Transport rebases its musical origin;
// tempo changes only subsequent travel. See formal/PhaseTime/Clock.lean.
//
struct PhaseClock
{
    double m_phase = 0.0;
    double m_musicalPhase = 0.0;
    double m_offset = 0.0;
    double m_increment = 0.0;
    bool m_running = false;

    void Resume(double musicalPhase)
    {
        PhaseClockStep::Process(*this, {musicalPhase, 0.0, true, true});
    }

    void Update(double musicalPhase, bool running, double nominalIncrement)
    {
        assert(std::isfinite(musicalPhase) && std::isfinite(nominalIncrement));
        assert(running || nominalIncrement > 0.0);
        PhaseClockStep::Process(*this, {musicalPhase, nominalIncrement, running, false});
    }
};
