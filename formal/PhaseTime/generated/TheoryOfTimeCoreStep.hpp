#pragma once

// Generated from PhaseTime.TheoryOfTimeRuntime.stepCore. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "Math.hpp"
#include "MultiChannelNumber.hpp"

#include "TheoryOfTimeMonoLFO.hpp"
#include "TheoryOfTimeBaseStep.hpp"
#include "Phasor2TickStep.hpp"
struct TheoryOfTimeCoreStep
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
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
        const double v0 = state.m_configuration.m_engineRate;
        const double v1 = state.m_configuration.m_maxWaveCycles;
        const double v2 = state.m_configuration.m_controlAlpha;
        const float v3 = state.m_configuration.m_holdAlpha;
        const double v4 = state.m_base.m_sample.m_unmodulatedPhase;
        const bool v13 = state.m_base.m_sample.m_running;
        const double v23 = state.m_base.m_unmodulatedPhaseClock.m_phase;
        const double v24 = state.m_base.m_unmodulatedPhaseClock.m_musicalPhase;
        const double v26 = state.m_base.m_unmodulatedPhaseClock.m_transportOrigin;
        const bool v28 = state.m_base.m_unmodulatedPhaseClock.m_running;
        const double v32 = state.m_modulator.m_memory.m_smooth.m_skew;
        const double v33 = state.m_modulator.m_memory.m_smooth.m_mult;
        const double v34 = state.m_modulator.m_memory.m_smooth.m_shape;
        const double v35 = state.m_modulator.m_memory.m_smooth.m_center;
        const double v36 = state.m_modulator.m_memory.m_smooth.m_slope;
        const double v37 = state.m_modulator.m_memory.m_smooth.m_depth;
        const float v38 = state.m_modulator.m_memory.m_mult.m_previous;
        const float v39 = state.m_modulator.m_memory.m_mult.m_mapped;
        const float v40 = state.m_modulator.m_memory.m_depth.m_previous;
        const float v41 = state.m_modulator.m_memory.m_depth.m_mapped;
        double v55;
        if (input.m_seedPhase.m_present)
        {
            v55 = input.m_seedPhase.m_value;
        }
        else
        {
            v55 = v4;
        }

        const bool v56 = (input.m_restart == true);
        double v57;
        if (v56)
        {
            v57 = 0.0;
        }
        else
        {
            v57 = v55;
        }

        const bool v58 = (input.m_running == true);
        double v60;
        if (v58)
        {
            const double v59 = (v57 + input.m_frequency);
            v60 = v59;
        }
        else
        {
            v60 = 0.0;
        }

        const double v61 = (1.0 / input.m_frequency);
        const bool v62 = (input.m_controls.m_useTargets == true);
        double v102;
        double v103;
        double v104;
        double v105;
        double v106;
        double v107;
        float v108;
        float v109;
        float v110;
        float v111;
        if (v62)
        {
            const double v63 = (1.0 - v2);
            const double v64 = (v63 * v32);
            const double v65 = std::fma(v2, input.m_controls.m_targets.m_skew, v64);
            const double v66 = (1.0 - v2);
            const double v67 = (v66 * v33);
            const double v68 = std::fma(v2, input.m_controls.m_targets.m_mult, v67);
            const double v69 = (1.0 - v2);
            const double v70 = (v69 * v34);
            const double v71 = std::fma(v2, input.m_controls.m_targets.m_shape, v70);
            const double v72 = (1.0 - v2);
            const double v73 = (v72 * v35);
            const double v74 = std::fma(v2, input.m_controls.m_targets.m_center, v73);
            const double v75 = (1.0 - v2);
            const double v76 = (v75 * v36);
            const double v77 = std::fma(v2, input.m_controls.m_targets.m_slope, v76);
            const double v78 = (1.0 - v2);
            const double v79 = (v78 * v37);
            const double v80 = std::fma(v2, input.m_controls.m_targets.m_depth, v79);
            const float v81 = static_cast<float>(v68);
            const bool v82 = (v38 == v81);
            const bool v83 = !v82;
            const bool v84 = (v83 == true);
            float v87;
            float v88;
            if (v84)
            {
                const float v85 = (v81 * 0x800000p-21f);
                const float v86 = MultiChannelNumber<float, 1>::Splat(v85).Exp2()[0];
                v87 = v81;
                v88 = v86;
            }
            else
            {
                v87 = v38;
                v88 = v39;
            }

            const float v89 = static_cast<float>(v80);
            const bool v90 = (v40 == v89);
            const bool v91 = !v90;
            const bool v92 = (v91 == true);
            float v100;
            float v101;
            if (v92)
            {
                const float v93 = static_cast<float>(v80);
                const float v94 = static_cast<float>(v80);
                const float v95 = static_cast<float>(0x1f414fdb498226p-50);
                const float v96 = (v94 * v95);
                const float v97 = MultiChannelNumber<float, 1>::Splat(v96).Exp2()[0];
                const float v98 = (v97 - 1.0f);
                const float v99 = (v98 / 0xe00000p-16f);
                v100 = v93;
                v101 = v99;
            }
            else
            {
                v100 = v40;
                v101 = v41;
            }

            v102 = v65;
            v103 = v68;
            v104 = v71;
            v105 = v74;
            v106 = v77;
            v107 = v80;
            v108 = v87;
            v109 = v88;
            v110 = v100;
            v111 = v101;
        }
        else
        {
            v102 = v32;
            v103 = v33;
            v104 = v34;
            v105 = v35;
            v106 = v36;
            v107 = v37;
            v108 = v38;
            v109 = v39;
            v110 = v40;
            v111 = v41;
        }

        const bool v112 = (input.m_controls.m_useTargets == true);
        float v118;
        float v119;
        float v120;
        float v121;
        float v122;
        float v123;
        if (v112)
        {
            const float v113 = static_cast<float>(v102);
            const float v114 = static_cast<float>(v104);
            const double v115 = (1.0 - v105);
            const float v116 = static_cast<float>(v115);
            const float v117 = static_cast<float>(v106);
            v118 = v113;
            v119 = v109;
            v120 = v114;
            v121 = v116;
            v122 = v117;
            v123 = v111;
        }
        else
        {
            v118 = input.m_controls.m_mapped.m_skew;
            v119 = input.m_controls.m_mapped.m_mult;
            v120 = input.m_controls.m_mapped.m_shape;
            v121 = input.m_controls.m_mapped.m_center;
            v122 = input.m_controls.m_mapped.m_slope;
            v123 = input.m_controls.m_mapped.m_depth;
        }

        std::array<float, 6> v124;
        for (std::size_t v125 = 0; v125 < 6; ++v125)
        {
            const size_t v131 = std::get<2>(state.m_base.m_sample.m_loops[v125]);
            const std::int64_t v136 = static_cast<std::int64_t>(v131);
            const double v137 = static_cast<double>(v136);
            const double v138 = (1.0 / v137);
            const float v139 = static_cast<float>(v138);
            v124[v125] = v139;
        }

        bool v142;
        if (input.m_running)
        {
            bool v141;
            if (input.m_restart)
            {
                v141 = true;
            }
            else
            {
                const bool v140 = !v13;
                v141 = v140;
            }

            v142 = v141;
        }
        else
        {
            v142 = false;
        }

        const bool v143 = (v142 == true);
        double v147;
        if (v143)
        {
            v147 = 0.0;
        }
        else
        {
            const bool v144 = (v28 == true);
            double v146;
            if (v144)
            {
                v146 = v24;
            }
            else
            {
                const double v145 = (v23 - v26);
                v146 = v145;
            }

            v147 = v146;
        }

        const float v148 = (0xcccccdp-24f * v118);
        const float v149 = (0xcccccdp-27f + v148);
        std::array<double, 6> v150;
        for (std::size_t v151 = 0; v151 < 6; ++v151)
        {
            const size_t v157 = std::get<2>(state.m_base.m_sample.m_loops[v151]);
            const std::int64_t v162 = static_cast<std::int64_t>(v157);
            const double v163 = static_cast<double>(v162);
            v150[v151] = v163;
        }

        const double v164 = (1.0 / input.m_frequency);
        const double v165 = (v1 * v164);
        std::array<float, 6> v166;
        for (std::size_t v167 = 0; v167 < 6; ++v167)
        {
            const double v168 = (v165 / v150[v167]);
            const float v169 = static_cast<float>(v168);
            v166[v167] = v169;
        }

        [[maybe_unused]] float loop_v170;
        loop_v170 = v166[0];
        for (std::size_t v171 = 0; v171 < 6; ++v171)
        {
            const bool v172 = (loop_v170 < v166[v171]);
            float v173;
            if (v172)
            {
                v173 = loop_v170;
            }
            else
            {
                v173 = v166[v171];
            }

            loop_v170 = v173;
        }

        const float v174 = (-0xc00000p-24f);
        const bool v175 = (input.m_controls.m_useTargets == true);
        if (v175)
        {
            state.m_modulator.m_memory.m_smooth.m_skew = v102;
            state.m_modulator.m_memory.m_smooth.m_mult = v103;
            state.m_modulator.m_memory.m_smooth.m_shape = v104;
            state.m_modulator.m_memory.m_smooth.m_center = v105;
            state.m_modulator.m_memory.m_smooth.m_slope = v106;
            state.m_modulator.m_memory.m_smooth.m_depth = v107;
            state.m_modulator.m_memory.m_mult.m_previous = v108;
            state.m_modulator.m_memory.m_mult.m_mapped = v109;
            state.m_modulator.m_memory.m_depth.m_previous = v110;
            state.m_modulator.m_memory.m_depth.m_mapped = v111;
            const bool v176 = (input.m_restart == true);
            if (v176)
            {
                const size_t v177 = 0;
                const float v178 = 0.0f;
                const float v179 = 0.0f;
                const float v180 = 0.0f;
                std::array<float, 6> v181;
                for (std::size_t v182 = 0; v182 < 6; ++v182)
                {
                    v181[v182] = 0.0f;
                }

                const float v183 = 0.0f;
                const float v184 = 0.0f;
                const float v185 = 0.0f;
                const float v186 = 0.0f;
                for (std::size_t v187 = 0; v187 < 6; ++v187)
                {
                    state.m_modulator.m_lfo.m_weights[v187] = 0.0f;
                }

                state.m_modulator.m_lfo.m_size = v177;
                state.m_modulator.m_lfo.m_slope = v178;
                state.m_modulator.m_lfo.m_center = v179;
                state.m_modulator.m_lfo.m_totalWeight = v180;
                state.m_modulator.m_lfo.m_values = v181;
                state.m_modulator.m_lfo.m_holdAlpha = v3;
                state.m_modulator.m_lfo.m_heldValue = v183;
                state.m_modulator.m_lfo.m_heldOutput = v184;
                state.m_modulator.m_lfo.m_rawOutput = v185;
                state.m_modulator.m_lfo.m_output = v186;
            }
            else
            {
            }

        }
        else
        {
            const bool v188 = (input.m_restart == true);
            if (v188)
            {
                const size_t v189 = 0;
                const float v190 = 0.0f;
                const float v191 = 0.0f;
                const float v192 = 0.0f;
                std::array<float, 6> v193;
                for (std::size_t v194 = 0; v194 < 6; ++v194)
                {
                    v193[v194] = 0.0f;
                }

                const float v195 = 0.0f;
                const float v196 = 0.0f;
                const float v197 = 0.0f;
                const float v198 = 0.0f;
                for (std::size_t v199 = 0; v199 < 6; ++v199)
                {
                    state.m_modulator.m_lfo.m_weights[v199] = 0.0f;
                }

                state.m_modulator.m_lfo.m_size = v189;
                state.m_modulator.m_lfo.m_slope = v190;
                state.m_modulator.m_lfo.m_center = v191;
                state.m_modulator.m_lfo.m_totalWeight = v192;
                state.m_modulator.m_lfo.m_values = v193;
                state.m_modulator.m_lfo.m_holdAlpha = v3;
                state.m_modulator.m_lfo.m_heldValue = v195;
                state.m_modulator.m_lfo.m_heldOutput = v196;
                state.m_modulator.m_lfo.m_rawOutput = v197;
                state.m_modulator.m_lfo.m_output = v198;
            }
            else
            {
            }

        }

        TheoryOfTimeMonoLFO::Input v200;
        v200.m_size = 6;
        v200.m_masterPhase = v147;
        v200.m_cycleRatio = v150;
        v200.m_phaseShift = v174;
        v200.m_mult = v119;
        v200.m_minWaveMultLimit = loop_v170;
        v200.m_waveMultLimits = v166;
        v200.m_attackFrac = v149;
        v200.m_shape = v120;
        v200.m_slope = v122;
        v200.m_center = v121;
        v200.m_externalWeights = v124;
        v200.m_trig = 0.0f;
        v200.m_shFade = 0.0f;
        v200.m_amplitude = 1.0f;
        TheoryOfTimeMonoLFO::Process(state.m_modulator.m_lfo, v200);
        const float v220 = state.m_modulator.m_lfo.m_rawOutput;
        const bool v222 = (input.m_restart == true);
        double v227;
        if (v222)
        {
            v227 = 0.0;
        }
        else
        {
            const float v223 = (-0x800000p-22f);
            const float v224 = (v223 * v123);
            const float v225 = (v224 * v220);
            const double v226 = static_cast<double>(v225);
            v227 = v226;
        }

        TheoryOfTimeBaseStep::Input v228;
        v228.m_phase = v60;
        v228.m_offset = v227;
        v228.m_periodSamples = v61;
        v228.m_running = input.m_running;
        v228.m_restart = input.m_restart;
        TheoryOfTimeBaseStep::Process(state.m_base, v228);
        const double v233 = state.m_base.m_sample.m_unmodulatedPhase;
        const bool v244 = state.m_base.m_sample.m_started;
        Phasor2TickStep::Input v284;
        v284.m_engineRate = v0;
        v284.m_frequency = input.m_frequency;
        v284.m_phase = v233;
        v284.m_wasRunning = v13;
        v284.m_running = input.m_running;
        v284.m_started = v244;
        [[maybe_unused]] const auto v285 = Phasor2TickStep::Process(state.m_midi, v284);
        Output output;
        output.m_start = v285.m_start;
        output.m_stop = v285.m_stop;
        output.m_clock = v285.m_clock;
        return output;
    }

};
