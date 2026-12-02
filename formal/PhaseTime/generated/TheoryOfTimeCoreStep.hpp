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
            double m_maxSlewCycles;
            size_t m_slewDoublings;
            double m_slewStepScale;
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

                float m_multBase;
                float m_mappedMult;
                float m_depthBase;
                float m_mappedDepth;
            } m_memory;

            struct
            {
                size_t m_size;
                float m_slope;
                float m_center;
                float m_totalWeight;
                std::array<float, 6> m_weights;
                std::array<float, 6> m_values;
                double m_mixOutput;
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
        const double v1 = state.m_configuration.m_maxSlewCycles;
        const size_t v2 = state.m_configuration.m_slewDoublings;
        const double v3 = state.m_configuration.m_slewStepScale;
        const double v4 = state.m_configuration.m_controlAlpha;
        const float v5 = state.m_configuration.m_holdAlpha;
        const double v6 = state.m_base.m_sample.m_unmodulatedPhase;
        const bool v15 = state.m_base.m_sample.m_running;
        const double v25 = state.m_base.m_unmodulatedPhaseClock.m_phase;
        const double v26 = state.m_base.m_unmodulatedPhaseClock.m_musicalPhase;
        const double v28 = state.m_base.m_unmodulatedPhaseClock.m_transportOrigin;
        const bool v30 = state.m_base.m_unmodulatedPhaseClock.m_running;
        const double v34 = state.m_modulator.m_memory.m_smooth.m_skew;
        const double v35 = state.m_modulator.m_memory.m_smooth.m_mult;
        const double v36 = state.m_modulator.m_memory.m_smooth.m_shape;
        const double v37 = state.m_modulator.m_memory.m_smooth.m_center;
        const double v38 = state.m_modulator.m_memory.m_smooth.m_slope;
        const double v39 = state.m_modulator.m_memory.m_smooth.m_depth;
        const float v40 = state.m_modulator.m_memory.m_multBase;
        const float v41 = state.m_modulator.m_memory.m_mappedMult;
        const float v42 = state.m_modulator.m_memory.m_depthBase;
        const float v43 = state.m_modulator.m_memory.m_mappedDepth;
        double v58;
        if (input.m_seedPhase.m_present)
        {
            v58 = input.m_seedPhase.m_value;
        }
        else
        {
            v58 = v6;
        }

        const bool v59 = (input.m_restart == true);
        double v60;
        if (v59)
        {
            v60 = 0.0;
        }
        else
        {
            v60 = v58;
        }

        const bool v61 = (input.m_running == true);
        double v63;
        if (v61)
        {
            const double v62 = (v60 + input.m_frequency);
            v63 = v62;
        }
        else
        {
            v63 = 0.0;
        }

        const double v64 = (1.0 / input.m_frequency);
        const bool v65 = (input.m_controls.m_useTargets == true);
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
        if (v65)
        {
            const double v66 = (1.0 - v4);
            const double v67 = (v66 * v34);
            const double v68 = std::fma(v4, input.m_controls.m_targets.m_skew, v67);
            const double v69 = (1.0 - v4);
            const double v70 = (v69 * v35);
            const double v71 = std::fma(v4, input.m_controls.m_targets.m_mult, v70);
            const double v72 = (1.0 - v4);
            const double v73 = (v72 * v36);
            const double v74 = std::fma(v4, input.m_controls.m_targets.m_shape, v73);
            const double v75 = (1.0 - v4);
            const double v76 = (v75 * v37);
            const double v77 = std::fma(v4, input.m_controls.m_targets.m_center, v76);
            const double v78 = (1.0 - v4);
            const double v79 = (v78 * v38);
            const double v80 = std::fma(v4, input.m_controls.m_targets.m_slope, v79);
            const double v81 = (1.0 - v4);
            const double v82 = (v81 * v39);
            const double v83 = std::fma(v4, input.m_controls.m_targets.m_depth, v82);
            const float v84 = static_cast<float>(v71);
            const float v85 = static_cast<float>(v83);
            const bool v86 = (v84 == v40);
            const bool v87 = !v86;
            const bool v88 = (v87 == true);
            float v91;
            if (v88)
            {
                const float v89 = (v84 * 0x800000p-21f);
                const float v90 = MultiChannelNumber<float, 1>::Splat(v89).Exp2()[0];
                v91 = v90;
            }
            else
            {
                v91 = v41;
            }

            const bool v92 = (v85 == v42);
            const bool v93 = !v92;
            const bool v94 = (v93 == true);
            float v101;
            if (v94)
            {
                const double v95 = std::log2(0x1c200000000000p-45);
                const float v96 = static_cast<float>(v95);
                const float v97 = (v85 * v96);
                const float v98 = MultiChannelNumber<float, 1>::Splat(v97).Exp2()[0];
                const float v99 = (v98 - 1.0f);
                const float v100 = (v99 / 0xe00000p-16f);
                v101 = v100;
            }
            else
            {
                v101 = v43;
            }

            v102 = v68;
            v103 = v71;
            v104 = v74;
            v105 = v77;
            v106 = v80;
            v107 = v83;
            v108 = v84;
            v109 = v91;
            v110 = v85;
            v111 = v101;
        }
        else
        {
            v102 = v34;
            v103 = v35;
            v104 = v36;
            v105 = v37;
            v106 = v38;
            v107 = v39;
            v108 = v40;
            v109 = v41;
            v110 = v42;
            v111 = v43;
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

        const double v124 = (1.0 / input.m_frequency);
        const double v125 = (v1 * v124);
        std::array<float, 6> v126;
        for (std::size_t v127 = 0; v127 < 6; ++v127)
        {
            const size_t v133 = std::get<2>(state.m_base.m_sample.m_loops[v127]);
            const std::int64_t v138 = static_cast<std::int64_t>(v133);
            const double v139 = static_cast<double>(v138);
            const double v140 = (v125 / v139);
            const float v141 = static_cast<float>(v140);
            const double v142 = static_cast<double>(v141);
            const size_t v148 = std::get<2>(state.m_base.m_sample.m_loops[v127]);
            const std::int64_t v153 = static_cast<std::int64_t>(v148);
            const double v154 = static_cast<double>(v153);
            const double v155 = (v125 / v154);
            const bool v156 = (v155 < v142);
            float v162;
            if (v156)
            {
                const double v157 = (v142 * 0x10000000000000p-76);
                const bool v158 = (v157 < 0x10000000000000p-201);
                double v159;
                if (v158)
                {
                    v159 = 0x10000000000000p-201;
                }
                else
                {
                    v159 = v157;
                }

                const double v160 = (v142 - v159);
                const float v161 = static_cast<float>(v160);
                v162 = v161;
            }
            else
            {
                v162 = v141;
            }

            v126[v127] = v162;
        }

        [[maybe_unused]] float loop_v163;
        loop_v163 = 0xffffffp104f;
        for (std::size_t v164 = 0; v164 < 6; ++v164)
        {
            const bool v165 = (loop_v163 < v126[v164]);
            float v166;
            if (v165)
            {
                v166 = loop_v163;
            }
            else
            {
                v166 = v126[v164];
            }

            loop_v163 = v166;
        }

        std::array<float, 6> v167;
        for (std::size_t v168 = 0; v168 < 6; ++v168)
        {
            const size_t v174 = std::get<2>(state.m_base.m_sample.m_loops[v168]);
            const std::int64_t v179 = static_cast<std::int64_t>(v174);
            const double v180 = static_cast<double>(v179);
            const double v181 = (1.0 / v180);
            const float v182 = static_cast<float>(v181);
            v167[v168] = v182;
        }

        bool v185;
        if (input.m_running)
        {
            bool v184;
            if (input.m_restart)
            {
                v184 = true;
            }
            else
            {
                const bool v183 = !v15;
                v184 = v183;
            }

            v185 = v184;
        }
        else
        {
            v185 = false;
        }

        const bool v186 = (v185 == true);
        double v190;
        if (v186)
        {
            v190 = 0.0;
        }
        else
        {
            const bool v187 = (v30 == true);
            double v189;
            if (v187)
            {
                v189 = v26;
            }
            else
            {
                const double v188 = (v25 - v28);
                v189 = v188;
            }

            v190 = v189;
        }

        const float v191 = (0xcccccdp-24f * v118);
        const float v192 = (0xcccccdp-27f + v191);
        const double v193 = (1.0 / input.m_frequency);
        const double v194 = (1.0 / v193);
        std::array<double, 6> v195;
        for (std::size_t v196 = 0; v196 < 6; ++v196)
        {
            const size_t v202 = std::get<2>(state.m_base.m_sample.m_loops[v196]);
            const std::int64_t v207 = static_cast<std::int64_t>(v202);
            const double v208 = static_cast<double>(v207);
            v195[v196] = v208;
        }

        const float v209 = (-0xc00000p-24f);
        const bool v210 = (input.m_controls.m_useTargets == true);
        if (v210)
        {
            state.m_modulator.m_memory.m_smooth.m_skew = v102;
            state.m_modulator.m_memory.m_smooth.m_mult = v103;
            state.m_modulator.m_memory.m_smooth.m_shape = v104;
            state.m_modulator.m_memory.m_smooth.m_center = v105;
            state.m_modulator.m_memory.m_smooth.m_slope = v106;
            state.m_modulator.m_memory.m_smooth.m_depth = v107;
            state.m_modulator.m_memory.m_multBase = v108;
            state.m_modulator.m_memory.m_mappedMult = v109;
            state.m_modulator.m_memory.m_depthBase = v110;
            state.m_modulator.m_memory.m_mappedDepth = v111;
            const bool v211 = (input.m_restart == true);
            if (v211)
            {
                const size_t v212 = 0;
                const float v213 = 0.0f;
                const float v214 = 0.0f;
                const float v215 = 0.0f;
                std::array<float, 6> v216;
                for (std::size_t v217 = 0; v217 < 6; ++v217)
                {
                    v216[v217] = 0.0f;
                }

                const double v218 = 0.0;
                const float v219 = 0.0f;
                const float v220 = 0.0f;
                const float v221 = 0.0f;
                const float v222 = 0.0f;
                for (std::size_t v223 = 0; v223 < 6; ++v223)
                {
                    state.m_modulator.m_lfo.m_weights[v223] = 0.0f;
                }

                state.m_modulator.m_lfo.m_size = v212;
                state.m_modulator.m_lfo.m_slope = v213;
                state.m_modulator.m_lfo.m_center = v214;
                state.m_modulator.m_lfo.m_totalWeight = v215;
                state.m_modulator.m_lfo.m_values = v216;
                state.m_modulator.m_lfo.m_mixOutput = v218;
                state.m_modulator.m_lfo.m_holdAlpha = v5;
                state.m_modulator.m_lfo.m_heldValue = v219;
                state.m_modulator.m_lfo.m_heldOutput = v220;
                state.m_modulator.m_lfo.m_rawOutput = v221;
                state.m_modulator.m_lfo.m_output = v222;
            }
            else
            {
            }

        }
        else
        {
            const bool v224 = (input.m_restart == true);
            if (v224)
            {
                const size_t v225 = 0;
                const float v226 = 0.0f;
                const float v227 = 0.0f;
                const float v228 = 0.0f;
                std::array<float, 6> v229;
                for (std::size_t v230 = 0; v230 < 6; ++v230)
                {
                    v229[v230] = 0.0f;
                }

                const double v231 = 0.0;
                const float v232 = 0.0f;
                const float v233 = 0.0f;
                const float v234 = 0.0f;
                const float v235 = 0.0f;
                for (std::size_t v236 = 0; v236 < 6; ++v236)
                {
                    state.m_modulator.m_lfo.m_weights[v236] = 0.0f;
                }

                state.m_modulator.m_lfo.m_size = v225;
                state.m_modulator.m_lfo.m_slope = v226;
                state.m_modulator.m_lfo.m_center = v227;
                state.m_modulator.m_lfo.m_totalWeight = v228;
                state.m_modulator.m_lfo.m_values = v229;
                state.m_modulator.m_lfo.m_mixOutput = v231;
                state.m_modulator.m_lfo.m_holdAlpha = v5;
                state.m_modulator.m_lfo.m_heldValue = v232;
                state.m_modulator.m_lfo.m_heldOutput = v233;
                state.m_modulator.m_lfo.m_rawOutput = v234;
                state.m_modulator.m_lfo.m_output = v235;
            }
            else
            {
            }

        }

        TheoryOfTimeMonoLFO::Input v237;
        v237.m_size = 6;
        v237.m_masterPhase = v190;
        v237.m_phaseTravel = v194;
        v237.m_maxSlewCycles = v1;
        v237.m_slewDoublings = v2;
        v237.m_slewStepScale = v3;
        v237.m_cycleRatio = v195;
        v237.m_phaseShift = v209;
        v237.m_mult = v119;
        v237.m_minWaveMultLimit = loop_v163;
        v237.m_waveMultLimits = v126;
        v237.m_attackFrac = v192;
        v237.m_shape = v120;
        v237.m_slope = v122;
        v237.m_center = v121;
        v237.m_externalWeights = v167;
        v237.m_trig = 0.0f;
        v237.m_shFade = 0.0f;
        v237.m_amplitude = 1.0f;
        TheoryOfTimeMonoLFO::Process(state.m_modulator.m_lfo, v237);
        const float v258 = state.m_modulator.m_lfo.m_rawOutput;
        const bool v260 = (input.m_restart == true);
        double v265;
        if (v260)
        {
            v265 = 0.0;
        }
        else
        {
            const float v261 = (-0x800000p-22f);
            const float v262 = (v261 * v123);
            const float v263 = (v262 * v258);
            const double v264 = static_cast<double>(v263);
            v265 = v264;
        }

        TheoryOfTimeBaseStep::Input v266;
        v266.m_phase = v63;
        v266.m_offset = v265;
        v266.m_periodSamples = v64;
        v266.m_running = input.m_running;
        v266.m_restart = input.m_restart;
        TheoryOfTimeBaseStep::Process(state.m_base, v266);
        const double v273 = state.m_base.m_sample.m_unmodulatedPhase;
        const bool v284 = state.m_base.m_sample.m_started;
        Phasor2TickStep::Input v325;
        v325.m_engineRate = v0;
        v325.m_frequency = input.m_frequency;
        v325.m_phase = v273;
        v325.m_wasRunning = v15;
        v325.m_running = input.m_running;
        v325.m_started = v284;
        [[maybe_unused]] const auto v326 = Phasor2TickStep::Process(state.m_midi, v325);
        Output output;
        output.m_start = v326.m_start;
        output.m_stop = v326.m_stop;
        output.m_clock = v326.m_clock;
        return output;
    }

};
