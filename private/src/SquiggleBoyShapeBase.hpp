#pragma once

#include "MachinePadConfig.hpp"

#include "SampleTimer.hpp"

// Rate constants shared by the filter machines.
//
struct SquiggleBoyShapeBase : MachinePadConfig
{
    static constexpr float x_lpTrackingPivot = SampleTimer::HzToCycPerSamp(261.6256f);

    // High-pass and SVF low-pass cutoffs stay below host Nyquist. The ladder
    // supplies its own upper limit to the shared low-pass pitch-tracking law.
    //
    static constexpr float x_maxCutoff = 0.5f / SampleTimer::x_oversample;
};
