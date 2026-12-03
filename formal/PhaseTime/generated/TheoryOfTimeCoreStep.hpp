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
        const float v38 = state.m_modulator.m_memory.m_multBase;
        const float v39 = state.m_modulator.m_memory.m_mappedMult;
        const float v40 = state.m_modulator.m_memory.m_depthBase;
        const float v41 = state.m_modulator.m_memory.m_mappedDepth;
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
        double v99;
        double v100;
        double v101;
        double v102;
        double v103;
        double v104;
        float v105;
        float v106;
        float v107;
        float v108;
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
            const float v82 = static_cast<float>(v80);
            const bool v83 = (v81 == v38);
            const bool v84 = !v83;
            const bool v85 = (v84 == true);
            float v88;
            if (v85)
            {
                const float v86 = (v81 * 0x800000p-21f);
                const float v87 = MultiChannelNumber<float, 1>::Splat(v86).Exp2()[0];
                v88 = v87;
            }
            else
            {
                v88 = v39;
            }

            const bool v89 = (v82 == v40);
            const bool v90 = !v89;
            const bool v91 = (v90 == true);
            float v98;
            if (v91)
            {
                const double v92 = std::log2(0x1c200000000000p-45);
                const float v93 = static_cast<float>(v92);
                const float v94 = (v82 * v93);
                const float v95 = MultiChannelNumber<float, 1>::Splat(v94).Exp2()[0];
                const float v96 = (v95 - 1.0f);
                const float v97 = (v96 / 0xe00000p-16f);
                v98 = v97;
            }
            else
            {
                v98 = v41;
            }

            v99 = v65;
            v100 = v68;
            v101 = v71;
            v102 = v74;
            v103 = v77;
            v104 = v80;
            v105 = v81;
            v106 = v88;
            v107 = v82;
            v108 = v98;
        }
        else
        {
            v99 = v32;
            v100 = v33;
            v101 = v34;
            v102 = v35;
            v103 = v36;
            v104 = v37;
            v105 = v38;
            v106 = v39;
            v107 = v40;
            v108 = v41;
        }

        const bool v109 = (input.m_controls.m_useTargets == true);
        float v115;
        float v116;
        float v117;
        float v118;
        float v119;
        float v120;
        if (v109)
        {
            const float v110 = static_cast<float>(v99);
            const float v111 = static_cast<float>(v101);
            const double v112 = (1.0 - v102);
            const float v113 = static_cast<float>(v112);
            const float v114 = static_cast<float>(v103);
            v115 = v110;
            v116 = v106;
            v117 = v111;
            v118 = v113;
            v119 = v114;
            v120 = v108;
        }
        else
        {
            v115 = input.m_controls.m_mapped.m_skew;
            v116 = input.m_controls.m_mapped.m_mult;
            v117 = input.m_controls.m_mapped.m_shape;
            v118 = input.m_controls.m_mapped.m_center;
            v119 = input.m_controls.m_mapped.m_slope;
            v120 = input.m_controls.m_mapped.m_depth;
        }

        const double v121 = (1.0 / input.m_frequency);
        const double v122 = (v1 * v121);
        std::array<float, 6> v123;
        for (std::size_t v124 = 0; v124 < 6; ++v124)
        {
            const size_t v130 = std::get<2>(state.m_base.m_sample.m_loops[v124]);
            const std::int64_t v135 = static_cast<std::int64_t>(v130);
            const double v136 = static_cast<double>(v135);
            const double v137 = (v122 / v136);
            const float v138 = static_cast<float>(v137);
            const double v139 = static_cast<double>(v138);
            const size_t v145 = std::get<2>(state.m_base.m_sample.m_loops[v124]);
            const std::int64_t v150 = static_cast<std::int64_t>(v145);
            const double v151 = static_cast<double>(v150);
            const double v152 = (v122 / v151);
            const bool v153 = (v152 < v139);
            float v159;
            if (v153)
            {
                const double v154 = (v139 * 0x10000000000000p-76);
                const bool v155 = (v154 < 0x10000000000000p-201);
                double v156;
                if (v155)
                {
                    v156 = 0x10000000000000p-201;
                }
                else
                {
                    v156 = v154;
                }

                const double v157 = (v139 - v156);
                const float v158 = static_cast<float>(v157);
                v159 = v158;
            }
            else
            {
                v159 = v138;
            }

            v123[v124] = v159;
        }

        [[maybe_unused]] float loop_v160;
        loop_v160 = 0xffffffp104f;
        for (std::size_t v161 = 0; v161 < 6; ++v161)
        {
            const bool v162 = (loop_v160 < v123[v161]);
            float v163;
            if (v162)
            {
                v163 = loop_v160;
            }
            else
            {
                v163 = v123[v161];
            }

            loop_v160 = v163;
        }

        std::array<float, 6> v164;
        for (std::size_t v165 = 0; v165 < 6; ++v165)
        {
            const size_t v171 = std::get<2>(state.m_base.m_sample.m_loops[v165]);
            const std::int64_t v176 = static_cast<std::int64_t>(v171);
            const double v177 = static_cast<double>(v176);
            const double v178 = (1.0 / v177);
            const float v179 = static_cast<float>(v178);
            v164[v165] = v179;
        }

        bool v182;
        if (input.m_running)
        {
            bool v181;
            if (input.m_restart)
            {
                v181 = true;
            }
            else
            {
                const bool v180 = !v13;
                v181 = v180;
            }

            v182 = v181;
        }
        else
        {
            v182 = false;
        }

        const bool v183 = (v182 == true);
        double v187;
        if (v183)
        {
            v187 = 0.0;
        }
        else
        {
            const bool v184 = (v28 == true);
            double v186;
            if (v184)
            {
                v186 = v24;
            }
            else
            {
                const double v185 = (v23 - v26);
                v186 = v185;
            }

            v187 = v186;
        }

        const float v188 = (0xcccccdp-24f * v115);
        const float v189 = (0xcccccdp-27f + v188);
        std::array<double, 6> v190;
        for (std::size_t v191 = 0; v191 < 6; ++v191)
        {
            const size_t v197 = std::get<2>(state.m_base.m_sample.m_loops[v191]);
            const std::int64_t v202 = static_cast<std::int64_t>(v197);
            const double v203 = static_cast<double>(v202);
            v190[v191] = v203;
        }

        const float v204 = (-0xc00000p-24f);
        const bool v205 = (input.m_controls.m_useTargets == true);
        if (v205)
        {
            state.m_modulator.m_memory.m_smooth.m_skew = v99;
            state.m_modulator.m_memory.m_smooth.m_mult = v100;
            state.m_modulator.m_memory.m_smooth.m_shape = v101;
            state.m_modulator.m_memory.m_smooth.m_center = v102;
            state.m_modulator.m_memory.m_smooth.m_slope = v103;
            state.m_modulator.m_memory.m_smooth.m_depth = v104;
            state.m_modulator.m_memory.m_multBase = v105;
            state.m_modulator.m_memory.m_mappedMult = v106;
            state.m_modulator.m_memory.m_depthBase = v107;
            state.m_modulator.m_memory.m_mappedDepth = v108;
            const bool v206 = (input.m_restart == true);
            if (v206)
            {
                const size_t v207 = 0;
                const float v208 = 0.0f;
                const float v209 = 0.0f;
                const float v210 = 0.0f;
                std::array<float, 6> v211;
                for (std::size_t v212 = 0; v212 < 6; ++v212)
                {
                    v211[v212] = 0.0f;
                }

                const float v213 = 0.0f;
                const float v214 = 0.0f;
                const float v215 = 0.0f;
                const float v216 = 0.0f;
                for (std::size_t v217 = 0; v217 < 6; ++v217)
                {
                    state.m_modulator.m_lfo.m_weights[v217] = 0.0f;
                }

                state.m_modulator.m_lfo.m_size = v207;
                state.m_modulator.m_lfo.m_slope = v208;
                state.m_modulator.m_lfo.m_center = v209;
                state.m_modulator.m_lfo.m_totalWeight = v210;
                state.m_modulator.m_lfo.m_values = v211;
                state.m_modulator.m_lfo.m_holdAlpha = v3;
                state.m_modulator.m_lfo.m_heldValue = v213;
                state.m_modulator.m_lfo.m_heldOutput = v214;
                state.m_modulator.m_lfo.m_rawOutput = v215;
                state.m_modulator.m_lfo.m_output = v216;
            }
            else
            {
            }

        }
        else
        {
            const bool v218 = (input.m_restart == true);
            if (v218)
            {
                const size_t v219 = 0;
                const float v220 = 0.0f;
                const float v221 = 0.0f;
                const float v222 = 0.0f;
                std::array<float, 6> v223;
                for (std::size_t v224 = 0; v224 < 6; ++v224)
                {
                    v223[v224] = 0.0f;
                }

                const float v225 = 0.0f;
                const float v226 = 0.0f;
                const float v227 = 0.0f;
                const float v228 = 0.0f;
                for (std::size_t v229 = 0; v229 < 6; ++v229)
                {
                    state.m_modulator.m_lfo.m_weights[v229] = 0.0f;
                }

                state.m_modulator.m_lfo.m_size = v219;
                state.m_modulator.m_lfo.m_slope = v220;
                state.m_modulator.m_lfo.m_center = v221;
                state.m_modulator.m_lfo.m_totalWeight = v222;
                state.m_modulator.m_lfo.m_values = v223;
                state.m_modulator.m_lfo.m_holdAlpha = v3;
                state.m_modulator.m_lfo.m_heldValue = v225;
                state.m_modulator.m_lfo.m_heldOutput = v226;
                state.m_modulator.m_lfo.m_rawOutput = v227;
                state.m_modulator.m_lfo.m_output = v228;
            }
            else
            {
            }

        }

        TheoryOfTimeMonoLFO::Input v230;
        v230.m_size = 6;
        v230.m_masterPhase = v187;
        v230.m_cycleRatio = v190;
        v230.m_phaseShift = v204;
        v230.m_mult = v116;
        v230.m_minWaveMultLimit = loop_v160;
        v230.m_waveMultLimits = v123;
        v230.m_attackFrac = v189;
        v230.m_shape = v117;
        v230.m_slope = v119;
        v230.m_center = v118;
        v230.m_externalWeights = v164;
        v230.m_trig = 0.0f;
        v230.m_shFade = 0.0f;
        v230.m_amplitude = 1.0f;
        TheoryOfTimeMonoLFO::Process(state.m_modulator.m_lfo, v230);
        const float v250 = state.m_modulator.m_lfo.m_rawOutput;
        const bool v252 = (input.m_restart == true);
        double v257;
        if (v252)
        {
            v257 = 0.0;
        }
        else
        {
            const float v253 = (-0x800000p-22f);
            const float v254 = (v253 * v120);
            const float v255 = (v254 * v250);
            const double v256 = static_cast<double>(v255);
            v257 = v256;
        }

        TheoryOfTimeBaseStep::Input v258;
        v258.m_phase = v60;
        v258.m_offset = v257;
        v258.m_periodSamples = v61;
        v258.m_running = input.m_running;
        v258.m_restart = input.m_restart;
        TheoryOfTimeBaseStep::Process(state.m_base, v258);
        const double v263 = state.m_base.m_sample.m_unmodulatedPhase;
        const bool v274 = state.m_base.m_sample.m_started;
        Phasor2TickStep::Input v314;
        v314.m_engineRate = v0;
        v314.m_frequency = input.m_frequency;
        v314.m_phase = v263;
        v314.m_wasRunning = v13;
        v314.m_running = input.m_running;
        v314.m_started = v274;
        [[maybe_unused]] const auto v315 = Phasor2TickStep::Process(state.m_midi, v314);
        Output output;
        output.m_start = v315.m_start;
        output.m_stop = v315.m_stop;
        output.m_clock = v315.m_clock;
        return output;
    }

};
