#pragma once

// Generated from SmartGridOne.Nonagon.stepClock. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "TimeWarpInverter.hpp"
#include "TheoryOfTimeStep.hpp"
struct NonagonClockStep
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        struct
        {
            bool m_running;
            bool m_restart;
            struct
            {
                bool m_present;
                double m_value;
            } m_externalFrequency{};

            struct
            {
                bool m_present;
                double m_value;
            } m_seedPhase{};

            double m_engineSample;
        } m_transport;

        bool m_keepAlive;
        double m_frequency;
        struct
        {
            double m_skew;
            double m_mult;
            double m_shape;
            double m_center;
            double m_slope;
            double m_depth;
        } m_controls;

    };

    struct Output
    {
        double m_nominalIncrement;
        struct
        {
            bool m_start;
            bool m_stop;
            bool m_clock;
        } m_midi;

        struct
        {
            double m_masterPhase;
            std::array<double, 6> m_cycleRatios;
            float m_minWaveMultLimit;
            std::array<float, 6> m_waveMultLimits;
        } m_polyXFader;

    };

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        bool v0;
        if (input.m_transport.m_running)
        {
            v0 = true;
        }
        else
        {
            v0 = input.m_keepAlive;
        }

        TheoryOfTimeStep::Input v1;
        v1.m_controls.m_useTargets = true;
        v1.m_controls.m_targets.m_skew = input.m_controls.m_skew;
        v1.m_controls.m_targets.m_mult = input.m_controls.m_mult;
        v1.m_controls.m_targets.m_shape = input.m_controls.m_shape;
        v1.m_controls.m_targets.m_center = input.m_controls.m_center;
        v1.m_controls.m_targets.m_slope = input.m_controls.m_slope;
        v1.m_controls.m_targets.m_depth = input.m_controls.m_depth;
        v1.m_controls.m_mapped.m_skew = 0.0f;
        v1.m_controls.m_mapped.m_mult = 1.0f;
        v1.m_controls.m_mapped.m_shape = 0.0f;
        v1.m_controls.m_mapped.m_center = 0.0f;
        v1.m_controls.m_mapped.m_slope = 0.0f;
        v1.m_controls.m_mapped.m_depth = 0.0f;
        v1.m_frequency = input.m_frequency;
        v1.m_running = v0;
        v1.m_restart = input.m_transport.m_restart;
        v1.m_seedPhase.m_present = input.m_transport.m_seedPhase.m_present;
        v1.m_seedPhase.m_value = input.m_transport.m_seedPhase.m_value;
        v1.m_engineSample = input.m_transport.m_engineSample;
        [[maybe_unused]] const auto v2 = TheoryOfTimeStep::Process(state, v1);
        const double v3 = state.m_core.m_configuration.m_maxWaveCycles;
        const double v4 = state.m_core.m_base.m_globalPeriodSamples;
        const bool v5 = (state.m_core.m_base.m_phaseClock.m_running == true);
        double v7;
        if (v5)
        {
            v7 = state.m_core.m_base.m_phaseClock.m_musicalPhase;
        }
        else
        {
            const double v6 = (state.m_core.m_base.m_phaseClock.m_phase - state.m_core.m_base.m_phaseClock.m_transportOrigin);
            v7 = v6;
        }

        std::array<double, 6> v8;
        for (std::size_t v9 = 0; v9 < 6; ++v9)
        {
            const std::int64_t v10 = static_cast<std::int64_t>(std::get<2>(state.m_core.m_base.m_sample.m_loops[v9]));
            const double v11 = static_cast<double>(v10);
            v8[v9] = v11;
        }

        const double v12 = (1.0 / v4);
        const double v13 = (v3 * v4);
        std::array<float, 6> v14;
        for (std::size_t v15 = 0; v15 < 6; ++v15)
        {
            const double v16 = (v13 / v8[v15]);
            const float v17 = static_cast<float>(v16);
            v14[v15] = v17;
        }

        [[maybe_unused]] float loop_v18;
        loop_v18 = v14[0];
        for (std::size_t v19 = 0; v19 < 6; ++v19)
        {
            const bool v20 = (loop_v18 < v14[v19]);
            float v21;
            if (v20)
            {
                v21 = loop_v18;
            }
            else
            {
                v21 = v14[v19];
            }

            loop_v18 = v21;
        }

        Output output;
        output.m_nominalIncrement = v12;
        output.m_midi.m_start = v2.m_start;
        output.m_midi.m_stop = v2.m_stop;
        output.m_midi.m_clock = v2.m_clock;
        output.m_polyXFader.m_masterPhase = v7;
        output.m_polyXFader.m_cycleRatios = v8;
        output.m_polyXFader.m_minWaveMultLimit = loop_v18;
        output.m_polyXFader.m_waveMultLimits = v14;
        return output;
    }

};
