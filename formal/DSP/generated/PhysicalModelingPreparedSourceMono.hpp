#pragma once

// Generated from SmartGridOne.PhysicalModeling.preparedSourceMono. Do not edit.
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

#include "CircularBuffer.hpp"
#include "AHDHistoryPlayback.hpp"
#include "AHDProcess.hpp"
#include "TunedDecayCombStartRetune.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct PhysicalModelingPreparedSourceMono
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Borrowed0, typename Borrowed1>
    struct Input
    {
        struct
        {
            Vector m_cutoff;
            Vector m_resonance;
            Vector m_morph;
            Vector m_rate;
        } m_controls;

        struct
        {
            bool m_useHistory;
            struct
            {
                struct
                {
                    const Borrowed0& m_value;
                } m_packet;

                size_t m_voice;
                struct
                {
                    double m_attackIncrement;
                    double m_holdLoops;
                    double m_decayIncrement;
                    double m_releaseFactor;
                } m_settings;

            } m_history;

            struct
            {
                const Borrowed1& m_value;
            } m_standalone;

            bool m_standaloneCrossed;
            float m_amplitude;
            bool m_positivePolarity;
            struct
            {
                bool m_enabled;
                bool m_gate;
                double m_phaseDelta;
            } m_muting;

            float m_mutingAttack;
            float m_mutingDecay;
        } m_signal;

    };

    struct Output
    {
        struct
        {
            Vector m_sample;
            Vector m_noiseModulation;
            Vector m_envelopeModulation;
        } m_audio;

        struct
        {
            WideVector m_crossed;
            WideVector m_offset;
        } m_top;

    };

    template<typename State, typename Borrowed0, typename Borrowed1>
    static Output Process(State& state, [[maybe_unused]] const Input<Borrowed0, Borrowed1>& input)
    {
        const bool v0 = (state.m_processor.m_model.m_core.m_exciter.m_q.m_previous != input.m_controls.m_resonance);
        const bool v1 = (v0 == true);
        Vector v7;
        if (v1)
        {
            const Vector v2 = (input.m_controls.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xdd6754p-22f : 0x1bacea7c065d42p-51)));
            const Vector v3 = v2.Exp2();
            const Vector v4 = (v3 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v5 = input.m_controls.m_resonance;
            state.m_processor.m_model.m_core.m_exciter.m_q.m_previous = v5;
            state.m_processor.m_model.m_core.m_exciter.m_q.m_mapped = v4;
            v7 = v4;
        }
        else
        {
            const Vector v6 = state.m_processor.m_model.m_core.m_exciter.m_q.m_mapped;
            v7 = v6;
        }

        const Vector v8 = Vector::IfLess(input.m_controls.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_controls.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v9 = Math4096::TanPi(v8);
        const Vector v10 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v7);
        const Vector v15 = (v9 + v10);
        const Vector v16 = Vector::FusedMultiplyAdd(v9, v15, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v17 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v16);
        const Vector v19 = (v9 + v10);
        const Vector v20 = Vector::FusedMultiplyAdd(v9, v19, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v20);
        const Vector v22 = (v9 * v21);
        const Vector v23 = (v9 + v10);
        const Vector v24 = Vector::FusedMultiplyAdd(v9, v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v25 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v24);
        const Vector v26 = (v9 * v25);
        const Vector v27 = (v9 * v26);
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_k = v10;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a1 = v17;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a2 = v22;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a3 = v27;
        const Vector v37 = (input.m_controls.m_morph - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v38 = (v37 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v39 = (input.m_controls.m_morph / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v40 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), input.m_controls.m_morph, v38, v39);
        const Vector v41 = Math4096::Cos2pi(v40);
        const Vector v42 = Math4096::Sin2pi(v40);
        const Vector v43 = input.m_controls.m_morph;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_cosine = v41;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_sine = v42;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_blend = v43;
        const Vector v44 = input.m_controls.m_rate;
        state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq = v44;
        const double v45 = state.m_processor.m_excitation.m_core.m_mutingLevel;
        const bool v46 = (input.m_signal.m_muting.m_enabled == true);
        float v70;
        if (v46)
        {
            const bool v47 = (input.m_signal.m_muting.m_phaseDelta < 0.0);
            double v49;
            if (v47)
            {
                const double v48 = (-input.m_signal.m_muting.m_phaseDelta);
                v49 = v48;
            }
            else
            {
                v49 = input.m_signal.m_muting.m_phaseDelta;
            }

            const bool v50 = (input.m_signal.m_muting.m_gate == true);
            double v67;
            if (v50)
            {
                const double v51 = static_cast<double>(input.m_signal.m_mutingAttack);
                const double v52 = (v49 * v51);
                const double v53 = (v45 + v52);
                const bool v54 = (v53 < 1.0);
                double v58;
                if (v54)
                {
                    const double v55 = static_cast<double>(input.m_signal.m_mutingAttack);
                    const double v56 = (v49 * v55);
                    const double v57 = (v45 + v56);
                    v58 = v57;
                }
                else
                {
                    v58 = 1.0;
                }

                v67 = v58;
            }
            else
            {
                const double v59 = static_cast<double>(input.m_signal.m_mutingDecay);
                const double v60 = (v49 * v59);
                const double v61 = (v45 - v60);
                const bool v62 = (0.0 < v61);
                double v66;
                if (v62)
                {
                    const double v63 = static_cast<double>(input.m_signal.m_mutingDecay);
                    const double v64 = (v49 * v63);
                    const double v65 = (v45 - v64);
                    v66 = v65;
                }
                else
                {
                    v66 = 0.0;
                }

                v67 = v66;
            }

            state.m_processor.m_excitation.m_core.m_mutingLevel = v67;
            const float v68 = static_cast<float>(v67);
            v70 = v68;
        }
        else
        {
            const float v69 = static_cast<float>(v45);
            v70 = v69;
        }

        const bool v71 = (input.m_signal.m_muting.m_enabled == true);
        float v75;
        if (v71)
        {
            const float v72 = (1.0f - input.m_signal.m_amplitude);
            const float v73 = (v72 * v70);
            const float v74 = (1.0f - v73);
            v75 = v74;
        }
        else
        {
            v75 = input.m_signal.m_amplitude;
        }

        const bool v76 = (input.m_signal.m_useHistory == true);
        double v130;
        bool v131;
        bool v132;
        if (v76)
        {
            unsigned short v77{};
            for (std::size_t v78 = 0; v78 < 9; ++v78)
            {
                bool v79;
                if (input.m_signal.m_history.m_packet.m_value.m_change.m_present)
                {
                    v79 = ((((input.m_signal.m_history.m_packet.m_value.m_change.m_value.m_noteStarted) >> v78) & 1u) != 0);
                }
                else
                {
                    v79 = false;
                }

                v77 |= static_cast<unsigned short>(static_cast<unsigned long long>(v79) << v78);
            }

            bool v80;
            double v81;
            unsigned v82;
            if (input.m_signal.m_history.m_packet.m_value.m_change.m_present)
            {
                v80 = input.m_signal.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_present;
                v81 = input.m_signal.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_phase;
                v82 = input.m_signal.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_direction;
            }
            else
            {
                v80 = false;
                v81 = double{};
                v82 = unsigned{};
            }

            double v83;
            unsigned v84;
            if (v80)
            {
                v83 = v81;
                v84 = v82;
            }
            else
            {
                v83 = 0.0;
                v84 = 0u;
            }

            bool v85;
            double v86;
            unsigned v87;
            if (input.m_signal.m_history.m_packet.m_value.m_change.m_present)
            {
                v85 = input.m_signal.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_present;
                v86 = input.m_signal.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_phase;
                v87 = input.m_signal.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_direction;
            }
            else
            {
                v85 = false;
                v86 = double{};
                v87 = unsigned{};
            }

            double v88;
            unsigned v89;
            if (v85)
            {
                v88 = v86;
                v89 = v87;
            }
            else
            {
                v88 = 0.0;
                v89 = 0u;
            }

            bool v90;
            double v91;
            unsigned v92;
            if (input.m_signal.m_history.m_packet.m_value.m_change.m_present)
            {
                v90 = input.m_signal.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_present;
                v91 = input.m_signal.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_phase;
                v92 = input.m_signal.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_direction;
            }
            else
            {
                v90 = false;
                v91 = double{};
                v92 = unsigned{};
            }

            double v93;
            unsigned v94;
            if (v90)
            {
                v93 = v91;
                v94 = v92;
            }
            else
            {
                v93 = 0.0;
                v94 = 0u;
            }

            bool v95;
            if (input.m_signal.m_history.m_packet.m_value.m_change.m_present)
            {
                v95 = input.m_signal.m_history.m_packet.m_value.m_change.m_value.m_started;
            }
            else
            {
                v95 = false;
            }

            const size_t v96 = (static_cast<size_t>(input.m_signal.m_history.m_voice) / static_cast<size_t>(3));
            const size_t v97 = (static_cast<size_t>(input.m_signal.m_history.m_voice) % static_cast<size_t>(3));
            std::array<std::tuple<bool, std::tuple<double, unsigned>>, 3> v98;
            std::get<0>(v98[0]) = v80;
            std::get<0>(std::get<1>(v98[0])) = v83;
            std::get<1>(std::get<1>(v98[0])) = v84;
            std::get<0>(v98[1]) = v85;
            std::get<0>(std::get<1>(v98[1])) = v88;
            std::get<1>(std::get<1>(v98[1])) = v89;
            std::get<0>(v98[2]) = v90;
            std::get<0>(std::get<1>(v98[2])) = v93;
            std::get<1>(std::get<1>(v98[2])) = v94;
            bool v99;
            if (input.m_signal.m_history.m_packet.m_value.m_change.m_present)
            {
                v99 = std::get<0>(v98[v96]);
            }
            else
            {
                v99 = false;
            }

            bool v102;
            if (v99)
            {
                const bool v100 = (std::get<1>(std::get<1>(v98[v96])) == 0u);
                bool v101;
                if (v100)
                {
                    v101 = true;
                }
                else
                {
                    v101 = false;
                }

                v102 = v101;
            }
            else
            {
                v102 = false;
            }

            bool v105;
            if (v99)
            {
                const bool v103 = (std::get<1>(std::get<1>(v98[v96])) == 1u);
                bool v104;
                if (v103)
                {
                    v104 = true;
                }
                else
                {
                    v104 = false;
                }

                v105 = v104;
            }
            else
            {
                v105 = false;
            }

            bool v106;
            if (v105)
            {
                v106 = ((((v77) >> input.m_signal.m_history.m_voice) & 1u) != 0);
            }
            else
            {
                v106 = false;
            }

            bool v107;
            if (input.m_signal.m_history.m_packet.m_value.m_change.m_present)
            {
                v107 = v95;
            }
            else
            {
                v107 = false;
            }

            AHDHistoryPlayback::Output v108;
            {
                AHDHistoryPlayback::Input v109;
                v109.m_settings.m_attackIncrement = input.m_signal.m_history.m_settings.m_attackIncrement;
                v109.m_settings.m_holdLoops = input.m_signal.m_history.m_settings.m_holdLoops;
                v109.m_settings.m_decayIncrement = input.m_signal.m_history.m_settings.m_decayIncrement;
                v109.m_settings.m_releaseFactor = input.m_signal.m_history.m_settings.m_releaseFactor;
                v109.m_deltas.m_deltaPhase = input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_deltas.m_deltaPhase;
                v109.m_deltas.m_releaseDelta = input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_deltas.m_releaseDelta;
                v109.m_holdFactor = input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_events.m_holdFactor;
                v109.m_forwardCrossing = v102;
                v109.m_backwardCrossing = v105;
                v109.m_trigger = ((((input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_events.m_trigger) >> v97) & 1u) != 0);
                v109.m_reverseTrigger = v106;
                v109.m_releaseRequested = ((((input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_events.m_release) >> v97) & 1u) != 0);
                v109.m_subsampleTrigger = input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_events.m_subsampleTrigger;
                v109.m_edgePhase = std::get<0>(std::get<1>(v98[v96]));
                v109.m_phase = input.m_signal.m_history.m_packet.m_value.m_controls.m_phase;
                v109.m_transportRunning = input.m_signal.m_history.m_packet.m_value.m_controls.m_transportRunning;
                v109.m_started = v107;
                v109.m_turnaroundPhase.m_present = input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_turnaroundPhase.m_present;
                v109.m_turnaroundPhase.m_value = input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_turnaroundPhase.m_value;
                v108 = AHDHistoryPlayback::Process(state.m_processor.m_excitation.m_core.m_playback, v109);
            }
            const double v110 = v108.m_level;
            state.m_processor.m_excitation.m_core.m_standalone.m_rawOutput = v110;
            v130 = v108.m_level;
            v131 = v108.m_idle;
            v132 = v108.m_releasing;
        }
        else
        {
            const bool v111 = (state.m_processor.m_excitation.m_core.m_observation.m_stage == 0);
            bool v112;
            if (v111)
            {
                v112 = true;
            }
            else
            {
                v112 = false;
            }

            const bool v113 = !v112;
            const double v117 = state.m_processor.m_excitation.m_core.m_standalone.m_rawOutput;
            const bool v120 = state.m_processor.m_excitation.m_core.m_standalone.m_armed;
            bool v121;
            if (v113)
            {
                v121 = true;
            }
            else
            {
                v121 = v120;
            }

            bool v122;
            if (v121)
            {
                v122 = true;
            }
            else
            {
                v122 = input.m_signal.m_standalone.m_value.m_trigger;
            }

            const bool v123 = (v122 == true);
            double v127;
            bool v128;
            bool v129;
            if (v123)
            {
                AHDProcess::Input v124;
                v124.m_deltaPhase = input.m_signal.m_standalone.m_value.m_deltaPhase;
                v124.m_releaseDelta = input.m_signal.m_standalone.m_value.m_releaseDelta;
                v124.m_holdFactor = input.m_signal.m_standalone.m_value.m_holdFactor;
                v124.m_attackIncrement = input.m_signal.m_standalone.m_value.m_attackIncrement;
                v124.m_holdLoops = input.m_signal.m_standalone.m_value.m_holdLoops;
                v124.m_decayIncrement = input.m_signal.m_standalone.m_value.m_decayIncrement;
                v124.m_releaseFactor = input.m_signal.m_standalone.m_value.m_releaseFactor;
                v124.m_trigger = input.m_signal.m_standalone.m_value.m_trigger;
                v124.m_releaseRequested = input.m_signal.m_standalone.m_value.m_releaseRequested;
                [[maybe_unused]] const auto v125 = AHDProcess::Process(state.m_processor.m_excitation.m_core.m_standalone, v124);
                const double v126 = state.m_processor.m_excitation.m_core.m_standalone.m_rawOutput;
                v127 = v126;
                v128 = v125.m_idle;
                v129 = v125.m_releasing;
            }
            else
            {
                v127 = v117;
                v128 = true;
                v129 = false;
            }

            v130 = v127;
            v131 = v128;
            v132 = v129;
        }

        const double v133 = static_cast<double>(v75);
        const double v134 = (v130 * v133);
        const bool v135 = (input.m_signal.m_positivePolarity == true);
        double v139;
        if (v135)
        {
            v139 = v134;
        }
        else
        {
            const double v136 = static_cast<double>(v75);
            const double v137 = (1.0 - v136);
            const double v138 = (v137 + v134);
            v139 = v138;
        }

        const float v140 = static_cast<float>(v139);
        const size_t v141 = state.m_processor.m_excitation.m_core.m_observation.m_stage;
        const bool v142 = (v131 == true);
        size_t v145;
        if (v142)
        {
            v145 = 0;
        }
        else
        {
            const bool v143 = (v132 == true);
            size_t v144;
            if (v143)
            {
                v144 = 2;
            }
            else
            {
                v144 = 1;
            }

            v145 = v144;
        }

        const bool v146 = (v141 == v145);
        bool v147;
        if (v146)
        {
            v147 = true;
        }
        else
        {
            v147 = false;
        }

        const bool v148 = !v147;
        const bool v149 = (input.m_signal.m_useHistory == true);
        bool v152;
        [[maybe_unused]] bool v153;
        if (v149)
        {
            const size_t v150 = (static_cast<size_t>(input.m_signal.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v151 = (static_cast<size_t>(input.m_signal.m_history.m_voice) / static_cast<size_t>(3));
            v152 = ((((input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v151].m_events.m_trigger) >> v150) & 1u) != 0);
            v153 = input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v151].m_events.m_voiceCellCrossed;
        }
        else
        {
            v152 = input.m_signal.m_standalone.m_value.m_trigger;
            v153 = input.m_signal.m_standaloneCrossed;
        }

        const bool v154 = (input.m_signal.m_useHistory == true);
        [[maybe_unused]] bool v157;
        bool v158;
        if (v154)
        {
            const size_t v155 = (static_cast<size_t>(input.m_signal.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v156 = (static_cast<size_t>(input.m_signal.m_history.m_voice) / static_cast<size_t>(3));
            v157 = ((((input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v156].m_events.m_trigger) >> v155) & 1u) != 0);
            v158 = input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v156].m_events.m_voiceCellCrossed;
        }
        else
        {
            v157 = input.m_signal.m_standalone.m_value.m_trigger;
            v158 = input.m_signal.m_standaloneCrossed;
        }

        bool v164;
        if (input.m_signal.m_muting.m_enabled)
        {
            const bool v159 = (input.m_signal.m_useHistory == true);
            bool v162;
            [[maybe_unused]] bool v163;
            if (v159)
            {
                const size_t v160 = (static_cast<size_t>(input.m_signal.m_history.m_voice) % static_cast<size_t>(3));
                const size_t v161 = (static_cast<size_t>(input.m_signal.m_history.m_voice) / static_cast<size_t>(3));
                v162 = ((((input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v161].m_events.m_trigger) >> v160) & 1u) != 0);
                v163 = input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v161].m_events.m_voiceCellCrossed;
            }
            else
            {
                v162 = input.m_signal.m_standalone.m_value.m_trigger;
                v163 = input.m_signal.m_standaloneCrossed;
            }

            v164 = v162;
        }
        else
        {
            v164 = false;
        }

        bool v168;
        if (v164)
        {
            const bool v165 = (v141 == 0);
            bool v166;
            if (v165)
            {
                v166 = true;
            }
            else
            {
                v166 = false;
            }

            const bool v167 = !v166;
            v168 = v167;
        }
        else
        {
            v168 = false;
        }

        const bool v169 = (input.m_signal.m_useHistory == true);
        [[maybe_unused]] bool v172;
        bool v173;
        if (v169)
        {
            const size_t v170 = (static_cast<size_t>(input.m_signal.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v171 = (static_cast<size_t>(input.m_signal.m_history.m_voice) / static_cast<size_t>(3));
            v172 = ((((input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v171].m_events.m_trigger) >> v170) & 1u) != 0);
            v173 = input.m_signal.m_history.m_packet.m_value.m_controls.m_ahd[v171].m_events.m_voiceCellCrossed;
        }
        else
        {
            v172 = input.m_signal.m_standalone.m_value.m_trigger;
            v173 = input.m_signal.m_standaloneCrossed;
        }

        bool v174;
        if (v173)
        {
            v174 = v131;
        }
        else
        {
            v174 = false;
        }

        state.m_processor.m_excitation.m_core.m_observation.m_stage = v145;
        state.m_processor.m_excitation.m_core.m_observation.m_changed = v148;
        state.m_processor.m_excitation.m_core.m_observation.m_triggered = v152;
        state.m_processor.m_excitation.m_core.m_observation.m_voiceCellCrossed = v158;
        state.m_processor.m_excitation.m_core.m_observation.m_endBeforeTrigger = v168;
        state.m_processor.m_excitation.m_core.m_observation.m_endAfterCrossing = v174;
        state.m_processor.m_excitation.m_core.m_observation.m_amplitude = v75;
        static_assert(Size == 1);
        Vector v175{};
        for (std::size_t v176 = 0; v176 < 1; ++v176)
        {
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v175[v176] = v140;
        }

        const MultiChannelNumber<std::uint32_t, Size> v177 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v178 = MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits.Load() ^ v177.Load());
        const MultiChannelNumber<std::uint32_t, Size> v179 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v178.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v180 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v178.Load() ^ v179.Load());
        const MultiChannelNumber<std::uint32_t, Size> v181 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v180.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v182 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v180.Load() ^ v181.Load());
        const MultiChannelNumber<std::uint32_t, Size> v183 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v182.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v184 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v182.Load() ^ v183.Load());
        const MultiChannelNumber<std::uint32_t, Size> v185 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v184.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v186 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v184.Load() ^ v185.Load());
        const MultiChannelNumber<std::uint32_t, Size> v187 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v186.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v188 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v186.Load() ^ v187.Load());
        const MultiChannelNumber<std::uint32_t, Size> v189 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v190 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v182.Load() & v189.Load());
        const Vector v191 = v190.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v192 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v182.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v193 = v192.template Convert<Number>();
        const Vector v194 = (v191 + v193);
        const MultiChannelNumber<std::uint32_t, Size> v195 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v196 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v188.Load() & v195.Load());
        const Vector v197 = v196.template Convert<Number>();
        const Vector v198 = (v194 + v197);
        const MultiChannelNumber<std::uint32_t, Size> v199 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v188.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v200 = v199.template Convert<Number>();
        const Vector v201 = (v198 + v200);
        const Vector v205 = (v201 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffff00p-7f : 0x1fffe000000000p-36)));
        const Vector v206 = (v205 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x93cd3ap-40f : 0x1279a74590331cp-69)));
        state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits = v188;
        const Vector v207 = (v206 - state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v208 = (state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a1 * state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v209 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a2, v207, v208);
        const Vector v210 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a2, state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1, state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v211 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a3, v207, v210);
        const Vector v212 = (-state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_k);
        const Vector v213 = Vector::FusedMultiplyAdd(v212, v209, v206);
        const Vector v214 = (v213 - v211);
        const Vector v215 = (-state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v216 = Vector::FusedMultiplyAdd(v209, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v215);
        const Vector v217 = (-state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v218 = Vector::FusedMultiplyAdd(v211, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v217);
        const Vector v223 = (v211 * state.m_processor.m_model.m_core.m_exciter.m_svf.m_cosine);
        const Vector v224 = Vector::FusedMultiplyAdd(v209, state.m_processor.m_model.m_core.m_exciter.m_svf.m_sine, v223);
        const Vector v225 = (v209 * state.m_processor.m_model.m_core.m_exciter.m_svf.m_cosine);
        const Vector v226 = Vector::FusedMultiplyAdd(v214, state.m_processor.m_model.m_core.m_exciter.m_svf.m_sine, v225);
        const Vector v227 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), state.m_processor.m_model.m_core.m_exciter.m_svf.m_blend, v226, v224);
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1 = v216;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2 = v218;
        const Vector v228 = (v175 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd49a78p-22f : 0x1a934f0979a371p-51)));
        const Vector v229 = v228.Exp2();
        const Vector v230 = (v229 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v231 = (v230 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x900000p-20f : 0x12000000000000p-49)));
        const Vector v232 = Vector::IfLess(state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v233 = (state.m_processor.m_model.m_core.m_exciter.m_reducer.m_phase + v232);
        const Vector v234 = (v227 * v231);
        const Vector v235 = Vector::IfLess(v233, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_model.m_core.m_exciter.m_reducer.m_output, v234);
        const Vector v236 = v233.Floor();
        const Vector v237 = (v233 - v236);
        const Vector v238 = Vector::IfLess(v233, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v233, v237);
        const Vector v239 = (v227 * v231);
        const Vector v240 = Vector::IfLess(state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v235, v239);
        state.m_processor.m_model.m_core.m_exciter.m_reducer.m_phase = v238;
        state.m_processor.m_model.m_core.m_exciter.m_reducer.m_output = v235;
        const Vector v241 = (v227 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v242 = (v241 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v243 = (v240 - state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2);
        const Vector v244 = (state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a1 * state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1);
        const Vector v245 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a2, v243, v244);
        const Vector v246 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a2, state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1, state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2);
        const Vector v247 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a3, v243, v246);
        const Vector v251 = (-state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1);
        const Vector v252 = Vector::FusedMultiplyAdd(v245, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v251);
        const Vector v253 = (-state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2);
        const Vector v254 = Vector::FusedMultiplyAdd(v247, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v253);
        const Vector v259 = (v247 * state.m_processor.m_model.m_core.m_outputFilter.m_gain);
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1 = v252;
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2 = v254;
        const bool v303 = state.m_processor.m_model.m_core.m_comb.m_controller.m_pending;
        const bool v304 = state.m_processor.m_model.m_core.m_comb.m_controller.m_active;
        const bool v305 = (v304 == true);
        bool v308;
        if (v305)
        {
            v308 = true;
        }
        else
        {
            const bool v306 = (v303 == true);
            bool v307;
            if (v306)
            {
                TunedDecayCombStartRetune<Number, Size>::Process(state.m_processor.m_model.m_core.m_comb);
                v307 = true;
            }
            else
            {
                v307 = false;
            }

            v308 = v307;
        }

        const MultiChannelNumber<std::uint32_t, Size> v333 = state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_ages;
        [[maybe_unused]] const auto v354 = state.m_processor.m_model.m_core.m_comb.m_ring.ReadAgeOffsets(v333, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
        const WideVector v355 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass);
        const WideVector v356 = v354[0].template Convert<double>();
        const WideVector v357 = (v356 * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v358 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v357);
        const WideVector v359 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v355);
        const WideVector v360 = (v358 + v359);
        const WideVector v361 = v354[0].template Convert<double>();
        const WideVector v362 = (v361 * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v363 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v362);
        const WideVector v364 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v355);
        const WideVector v365 = (v363 - v364);
        const WideVector v366 = v259.template Convert<double>();
        const WideVector v367 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign * v360);
        const WideVector v368 = (v366 + v367);
        const WideVector v369 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1);
        const WideVector v370 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2);
        const WideVector v371 = (v368 - v370);
        const WideVector v372 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v371);
        const WideVector v373 = (v369 + v372);
        const WideVector v374 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_h * v373);
        const WideVector v375 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v374);
        const WideVector v376 = (v370 + v375);
        const WideVector v377 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v378 = (v374 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v379 = (v378 - v369);
        const WideVector v380 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v377, v379, WideVector::Splat(0.0));
        const WideVector v381 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v382 = (v376 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v383 = (v382 - v370);
        const WideVector v384 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v381, v383, WideVector::Splat(0.0));
        const WideVector v385 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v386 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain * v376);
        const WideVector v387 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v385, v386, v368);
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v365;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v380;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v384;
        const bool v388 = (v308 == true);
        Vector v543;
        if (v388)
        {
            const MultiChannelNumber<std::uint32_t, Size> v428 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_ages;
            [[maybe_unused]] const auto v434 = state.m_processor.m_model.m_core.m_comb.m_ring.ReadAgeOffsets(v428, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
            const WideVector v435 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass);
            const WideVector v436 = v434[0].template Convert<double>();
            const WideVector v437 = (v436 * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v438 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v437);
            const WideVector v439 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v435);
            const WideVector v440 = (v438 + v439);
            const WideVector v441 = v434[0].template Convert<double>();
            const WideVector v442 = (v441 * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v443 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v442);
            const WideVector v444 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v435);
            const WideVector v445 = (v443 - v444);
            const WideVector v446 = v259.template Convert<double>();
            const WideVector v447 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign * v440);
            const WideVector v448 = (v446 + v447);
            const WideVector v449 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1);
            const WideVector v450 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2);
            const WideVector v451 = (v448 - v450);
            const WideVector v452 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v451);
            const WideVector v453 = (v449 + v452);
            const WideVector v454 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_h * v453);
            const WideVector v455 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v454);
            const WideVector v456 = (v450 + v455);
            const WideVector v457 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v458 = (v454 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v459 = (v458 - v449);
            const WideVector v460 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v457, v459, WideVector::Splat(0.0));
            const WideVector v461 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v462 = (v456 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v463 = (v462 - v450);
            const WideVector v464 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v461, v463, WideVector::Splat(0.0));
            const WideVector v465 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v466 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain * v456);
            const WideVector v467 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v465, v466, v448);
            state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass = v445;
            state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1 = v460;
            state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2 = v464;
            const double v508 = state.m_processor.m_model.m_core.m_comb.m_controller.m_mix;
            const double v509 = state.m_processor.m_model.m_core.m_comb.m_controller.m_increment;
            const WideVector v513 = (v467 - v387);
            const WideVector v514 = WideVector::Splat(v508);
            const WideVector v515 = (v513 * v514);
            const WideVector v516 = (v387 + v515);
            const double v517 = (v508 + v509);
            const WideVector v518 = WideVector::Splat(v517);
            const WideVector v519 = WideVector::Splat(1.0);
            const WideVector v520 = WideVector::IfLess(v518, v519, WideVector::Splat(1.0), WideVector::Splat(0.0));
            const bool v521 = (v520 != WideVector::Splat(0.0));
            const bool v522 = !v521;
            const bool v523 = (v522 == true);
            if (v523)
            {
                const WideVector v524 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay;
                const WideVector v525 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a;
                const WideVector v526 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b;
                const WideVector v527 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r;
                const WideVector v528 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain;
                const WideVector v529 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g;
                const WideVector v530 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_k;
                const WideVector v531 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_h;
                const WideVector v532 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain;
                const WideVector v533 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign;
                const WideVector v534 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass;
                const WideVector v535 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass;
                const WideVector v536 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1;
                const WideVector v537 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2;
                const MultiChannelNumber<std::uint32_t, Size> v538 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_ages;
                const double v539 = 0.0;
                const bool v540 = false;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay = v524;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a = v525;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b = v526;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r = v527;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain = v528;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g = v529;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_k = v530;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_h = v531;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain = v532;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign = v533;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass = v534;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v535;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v536;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v537;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_ages = v538;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_mix = v539;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_active = v540;
            }
            else
            {
                state.m_processor.m_model.m_core.m_comb.m_controller.m_mix = v517;
            }

            const Vector v541 = v516.template Convert<Number>();
            state.m_processor.m_model.m_core.m_comb.m_ring.Push(v541);
            v543 = v541;
        }
        else
        {
            const Vector v542 = v387.template Convert<Number>();
            state.m_processor.m_model.m_core.m_comb.m_ring.Push(v542);
            v543 = v542;
        }

        const WideVector v549 = state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_frequency;
        const WideVector v550 = state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_feedbackSign;
        const WideVector v589 = WideVector::IfLess(WideVector::Splat(0.0), v550, v549, WideVector::Splat(0.0));
        const WideVector v590 = WideVector::IfLess(v550, WideVector::Splat(0.0), v549, v589);
        const WideVector v591 = state.m_processor.m_model.m_resonance.m_phase;
        const WideVector v592 = (v591 + v590);
        const WideVector v593 = v592.Floor();
        const WideVector v594 = (v592 - v593);
        const WideVector v595 = WideVector::IfLess(v592, WideVector::Splat(1.0), WideVector::Splat(0.0), WideVector::Splat(1.0));
        const WideVector v596 = WideVector::IfLess(v592, WideVector::Splat(1.0), v592, v594);
        state.m_processor.m_model.m_resonance.m_phase = v596;
        const bool v597 = (v595 != WideVector::Splat(0.0));
        const bool v598 = (v597 == true);
        WideVector v603;
        if (v598)
        {
            const WideVector v599 = (-v594);
            const WideVector v600 = WideVector::IfLess(WideVector::Splat(0.0), v595, v599, WideVector::Splat(0.0));
            const WideVector v601 = WideVector::IfLess(WideVector::Splat(0.0), v595, v590, WideVector::Splat(1.0));
            const WideVector v602 = (v600 / v601);
            v603 = v602;
        }
        else
        {
            v603 = WideVector::Splat(0.0);
        }

        Output output;
        output.m_audio.m_sample = v543;
        output.m_audio.m_noiseModulation = v242;
        output.m_audio.m_envelopeModulation = v175;
        output.m_top.m_crossed = v595;
        output.m_top.m_offset = v603;
        return output;
    }

};
