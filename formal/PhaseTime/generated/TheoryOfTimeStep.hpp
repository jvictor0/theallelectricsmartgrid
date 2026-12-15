#pragma once

// Generated from PhaseTime.TheoryOfTimeRuntime.step. Do not edit.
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
#include "TheoryOfTimeCoreStep.hpp"
#include "TheoryOfTimeHistory.hpp"
struct TheoryOfTimeStep
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            struct
            {
                double m_engineRate;
                double m_maxWaveCycles;
                double m_controlAlpha;
                float m_holdAlpha;
            } m_configuration;

            struct
            {
                struct
                {
                    double m_unmodulatedPhase;
                    double m_modulatedPhase;
                    double m_modulatedPhaseIncrement;
                    struct
                    {
                        bool m_present;
                        double m_value;
                    } m_turnaroundPhase{};

                    std::int64_t m_unmodulatedGlobalTickPosition;
                    std::int64_t m_modulatedGlobalTickPosition;
                    std::int64_t m_previousModulatedGlobalTickPosition;
                    std::array<std::tuple<std::tuple<size_t, size_t>, std::tuple<std::int64_t, std::int64_t, std::array<bool, 16>>, size_t, size_t, bool, bool, bool>, 6> m_loops;
                    bool m_running;
                    bool m_anyChange;
                    bool m_started;
                    bool m_rebased;
                } m_sample;

                struct
                {
                    double m_phase;
                    double m_musicalPhase;
                    double m_offset;
                    double m_transportOrigin;
                    double m_increment;
                    bool m_running;
                } m_phaseClock;

                struct
                {
                    double m_phase;
                    double m_musicalPhase;
                    double m_offset;
                    double m_transportOrigin;
                    double m_increment;
                    bool m_running;
                } m_unmodulatedPhaseClock;

                double m_globalPeriodSamples;
                struct
                {
                    std::array<std::tuple<size_t, size_t>, 5> m_edges;
                    std::array<std::tuple<std::int64_t, std::int64_t, std::array<bool, 16>>, 6> m_rhythms;
                } m_requested;

            } m_base;

            struct
            {
                struct
                {
                    struct
                    {
                        double m_skew;
                        double m_mult;
                        double m_shape;
                        double m_center;
                        double m_slope;
                        double m_depth;
                    } m_smooth;

                    struct
                    {
                        float m_previous;
                        float m_mapped;
                    } m_mult;

                    struct
                    {
                        float m_previous;
                        float m_mapped;
                    } m_depth;

                } m_memory;

                struct
                {
                    size_t m_size;
                    float m_slope;
                    float m_center;
                    float m_totalWeight;
                    std::array<float, 6> m_weights;
                    std::array<float, 6> m_values;
                    float m_holdAlpha;
                    float m_heldValue;
                    float m_heldOutput;
                    float m_rawOutput;
                    float m_output;
                } m_lfo;

            } m_modulator;

            struct
            {
                double m_divisions;
                double m_lastPhase;
            } m_midi;

        } m_core;

        struct
        {
            TimeWarpInverter<1048576, 262144> m_modulated;
            TimeWarpInverter<524288, 262144> m_unmodulated;
        } m_histories;

    };

    struct Input
    {
        struct
        {
            bool m_useTargets;
            struct
            {
                double m_skew;
                double m_mult;
                double m_shape;
                double m_center;
                double m_slope;
                double m_depth;
            } m_targets;

            struct
            {
                float m_skew;
                float m_mult;
                float m_shape;
                float m_center;
                float m_slope;
                float m_depth;
            } m_mapped;

        } m_controls;

        double m_frequency;
        bool m_running;
        bool m_restart;
        struct
        {
            bool m_present;
            double m_value;
        } m_seedPhase{};

        double m_engineSample;
    };

    struct Output
    {
        bool m_start;
        bool m_stop;
        bool m_clock;
    };

    template<typename State>
    static Output Process(State& state, [[maybe_unused]] const Input& input)
    {
        TheoryOfTimeCoreStep::Input v0;
        v0.m_controls.m_useTargets = input.m_controls.m_useTargets;
        v0.m_controls.m_targets.m_skew = input.m_controls.m_targets.m_skew;
        v0.m_controls.m_targets.m_mult = input.m_controls.m_targets.m_mult;
        v0.m_controls.m_targets.m_shape = input.m_controls.m_targets.m_shape;
        v0.m_controls.m_targets.m_center = input.m_controls.m_targets.m_center;
        v0.m_controls.m_targets.m_slope = input.m_controls.m_targets.m_slope;
        v0.m_controls.m_targets.m_depth = input.m_controls.m_targets.m_depth;
        v0.m_controls.m_mapped.m_skew = input.m_controls.m_mapped.m_skew;
        v0.m_controls.m_mapped.m_mult = input.m_controls.m_mapped.m_mult;
        v0.m_controls.m_mapped.m_shape = input.m_controls.m_mapped.m_shape;
        v0.m_controls.m_mapped.m_center = input.m_controls.m_mapped.m_center;
        v0.m_controls.m_mapped.m_slope = input.m_controls.m_mapped.m_slope;
        v0.m_controls.m_mapped.m_depth = input.m_controls.m_mapped.m_depth;
        v0.m_frequency = input.m_frequency;
        v0.m_running = input.m_running;
        v0.m_restart = input.m_restart;
        v0.m_seedPhase.m_present = input.m_seedPhase.m_present;
        v0.m_seedPhase.m_value = input.m_seedPhase.m_value;
        v0.m_engineSample = input.m_engineSample;
        [[maybe_unused]] const auto v1 = TheoryOfTimeCoreStep::Process(state.m_core, v0);
        const double v19 = state.m_core.m_base.m_phaseClock.m_phase;
        const double v25 = state.m_core.m_base.m_unmodulatedPhaseClock.m_phase;
        TheoryOfTimeHistory::Input v57;
        v57.m_modulatedPhase = v19;
        v57.m_unmodulatedPhase = v25;
        v57.m_engineSample = input.m_engineSample;
        TheoryOfTimeHistory::Process(state.m_histories, v57);
        Output output;
        output.m_start = v1.m_start;
        output.m_stop = v1.m_stop;
        output.m_clock = v1.m_clock;
        return output;
    }

};
