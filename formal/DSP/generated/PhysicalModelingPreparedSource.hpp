#pragma once

// Generated from SmartGridOne.PhysicalModeling.preparedSource. Do not edit.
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
struct PhysicalModelingPreparedSource
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Borrowed0, typename Borrowed1, typename Borrowed2, typename Borrowed3, typename Borrowed4, typename Borrowed5>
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
            } m_first;

            struct
            {
                bool m_useHistory;
                struct
                {
                    struct
                    {
                        const Borrowed2& m_value;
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
                    const Borrowed3& m_value;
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
            } m_second;

            struct
            {
                bool m_useHistory;
                struct
                {
                    struct
                    {
                        const Borrowed4& m_value;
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
                    const Borrowed5& m_value;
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
            } m_third;

            bool m_useVoiceGain;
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

    template<typename State, typename Borrowed0, typename Borrowed1, typename Borrowed2, typename Borrowed3, typename Borrowed4, typename Borrowed5>
    static Output Process(State& state, [[maybe_unused]] const Input<Borrowed0, Borrowed1, Borrowed2, Borrowed3, Borrowed4, Borrowed5>& input)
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
        const double v45 = state.m_processor.m_excitation.m_core.m_localVoices[0].m_mutingLevel;
        const bool v46 = (input.m_signal.m_first.m_muting.m_enabled == true);
        float v70;
        if (v46)
        {
            const bool v47 = (input.m_signal.m_first.m_muting.m_phaseDelta < 0.0);
            double v49;
            if (v47)
            {
                const double v48 = (-input.m_signal.m_first.m_muting.m_phaseDelta);
                v49 = v48;
            }
            else
            {
                v49 = input.m_signal.m_first.m_muting.m_phaseDelta;
            }

            const bool v50 = (input.m_signal.m_first.m_muting.m_gate == true);
            double v67;
            if (v50)
            {
                const double v51 = static_cast<double>(input.m_signal.m_first.m_mutingAttack);
                const double v52 = (v49 * v51);
                const double v53 = (v45 + v52);
                const bool v54 = (v53 < 1.0);
                double v58;
                if (v54)
                {
                    const double v55 = static_cast<double>(input.m_signal.m_first.m_mutingAttack);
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
                const double v59 = static_cast<double>(input.m_signal.m_first.m_mutingDecay);
                const double v60 = (v49 * v59);
                const double v61 = (v45 - v60);
                const bool v62 = (0.0 < v61);
                double v66;
                if (v62)
                {
                    const double v63 = static_cast<double>(input.m_signal.m_first.m_mutingDecay);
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

            state.m_processor.m_excitation.m_core.m_localVoices[0].m_mutingLevel = v67;
            const float v68 = static_cast<float>(v67);
            v70 = v68;
        }
        else
        {
            const float v69 = static_cast<float>(v45);
            v70 = v69;
        }

        const bool v71 = (input.m_signal.m_first.m_muting.m_enabled == true);
        float v75;
        if (v71)
        {
            const float v72 = (1.0f - input.m_signal.m_first.m_amplitude);
            const float v73 = (v72 * v70);
            const float v74 = (1.0f - v73);
            v75 = v74;
        }
        else
        {
            v75 = input.m_signal.m_first.m_amplitude;
        }

        const bool v76 = (input.m_signal.m_first.m_useHistory == true);
        double v130;
        bool v131;
        bool v132;
        if (v76)
        {
            unsigned short v77{};
            for (std::size_t v78 = 0; v78 < 9; ++v78)
            {
                bool v79;
                if (input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_present)
                {
                    v79 = ((((input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_value.m_noteStarted) >> v78) & 1u) != 0);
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
            if (input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_present)
            {
                v80 = input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_present;
                v81 = input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_phase;
                v82 = input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_direction;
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
            if (input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_present)
            {
                v85 = input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_present;
                v86 = input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_phase;
                v87 = input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_direction;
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
            if (input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_present)
            {
                v90 = input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_present;
                v91 = input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_phase;
                v92 = input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_direction;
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
            if (input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_present)
            {
                v95 = input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_value.m_started;
            }
            else
            {
                v95 = false;
            }

            const size_t v96 = (static_cast<size_t>(input.m_signal.m_first.m_history.m_voice) / static_cast<size_t>(3));
            const size_t v97 = (static_cast<size_t>(input.m_signal.m_first.m_history.m_voice) % static_cast<size_t>(3));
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
            if (input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_present)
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
                v106 = ((((v77) >> input.m_signal.m_first.m_history.m_voice) & 1u) != 0);
            }
            else
            {
                v106 = false;
            }

            bool v107;
            if (input.m_signal.m_first.m_history.m_packet.m_value.m_change.m_present)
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
                v109.m_settings.m_attackIncrement = input.m_signal.m_first.m_history.m_settings.m_attackIncrement;
                v109.m_settings.m_holdLoops = input.m_signal.m_first.m_history.m_settings.m_holdLoops;
                v109.m_settings.m_decayIncrement = input.m_signal.m_first.m_history.m_settings.m_decayIncrement;
                v109.m_settings.m_releaseFactor = input.m_signal.m_first.m_history.m_settings.m_releaseFactor;
                v109.m_deltas.m_deltaPhase = input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_deltas.m_deltaPhase;
                v109.m_deltas.m_releaseDelta = input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_deltas.m_releaseDelta;
                v109.m_holdFactor = input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_events.m_holdFactor;
                v109.m_forwardCrossing = v102;
                v109.m_backwardCrossing = v105;
                v109.m_trigger = ((((input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_events.m_trigger) >> v97) & 1u) != 0);
                v109.m_reverseTrigger = v106;
                v109.m_releaseRequested = ((((input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_events.m_release) >> v97) & 1u) != 0);
                v109.m_subsampleTrigger = input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_events.m_subsampleTrigger;
                v109.m_edgePhase = std::get<0>(std::get<1>(v98[v96]));
                v109.m_phase = input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_phase;
                v109.m_transportRunning = input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_transportRunning;
                v109.m_started = v107;
                v109.m_turnaroundPhase.m_present = input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_turnaroundPhase.m_present;
                v109.m_turnaroundPhase.m_value = input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v96].m_turnaroundPhase.m_value;
                v108 = AHDHistoryPlayback::Process(state.m_processor.m_excitation.m_core.m_historyVoices[0], v109);
            }
            const double v110 = v108.m_level;
            state.m_processor.m_excitation.m_core.m_localVoices[0].m_standalone.m_rawOutput = v110;
            v130 = v108.m_level;
            v131 = v108.m_idle;
            v132 = v108.m_releasing;
        }
        else
        {
            const bool v111 = (state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_stage == 0);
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
            const double v117 = state.m_processor.m_excitation.m_core.m_localVoices[0].m_standalone.m_rawOutput;
            const bool v120 = state.m_processor.m_excitation.m_core.m_localVoices[0].m_standalone.m_armed;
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
                v122 = input.m_signal.m_first.m_standalone.m_value.m_trigger;
            }

            const bool v123 = (v122 == true);
            double v127;
            bool v128;
            bool v129;
            if (v123)
            {
                AHDProcess::Input v124;
                v124.m_deltaPhase = input.m_signal.m_first.m_standalone.m_value.m_deltaPhase;
                v124.m_releaseDelta = input.m_signal.m_first.m_standalone.m_value.m_releaseDelta;
                v124.m_holdFactor = input.m_signal.m_first.m_standalone.m_value.m_holdFactor;
                v124.m_attackIncrement = input.m_signal.m_first.m_standalone.m_value.m_attackIncrement;
                v124.m_holdLoops = input.m_signal.m_first.m_standalone.m_value.m_holdLoops;
                v124.m_decayIncrement = input.m_signal.m_first.m_standalone.m_value.m_decayIncrement;
                v124.m_releaseFactor = input.m_signal.m_first.m_standalone.m_value.m_releaseFactor;
                v124.m_trigger = input.m_signal.m_first.m_standalone.m_value.m_trigger;
                v124.m_releaseRequested = input.m_signal.m_first.m_standalone.m_value.m_releaseRequested;
                [[maybe_unused]] const auto v125 = AHDProcess::Process(state.m_processor.m_excitation.m_core.m_localVoices[0].m_standalone, v124);
                const double v126 = state.m_processor.m_excitation.m_core.m_localVoices[0].m_standalone.m_rawOutput;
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
        const bool v135 = (input.m_signal.m_first.m_positivePolarity == true);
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
        const size_t v141 = state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_stage;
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
        const bool v149 = (input.m_signal.m_first.m_useHistory == true);
        bool v152;
        [[maybe_unused]] bool v153;
        if (v149)
        {
            const size_t v150 = (static_cast<size_t>(input.m_signal.m_first.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v151 = (static_cast<size_t>(input.m_signal.m_first.m_history.m_voice) / static_cast<size_t>(3));
            v152 = ((((input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v151].m_events.m_trigger) >> v150) & 1u) != 0);
            v153 = input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v151].m_events.m_voiceCellCrossed;
        }
        else
        {
            v152 = input.m_signal.m_first.m_standalone.m_value.m_trigger;
            v153 = input.m_signal.m_first.m_standaloneCrossed;
        }

        const bool v154 = (input.m_signal.m_first.m_useHistory == true);
        [[maybe_unused]] bool v157;
        bool v158;
        if (v154)
        {
            const size_t v155 = (static_cast<size_t>(input.m_signal.m_first.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v156 = (static_cast<size_t>(input.m_signal.m_first.m_history.m_voice) / static_cast<size_t>(3));
            v157 = ((((input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v156].m_events.m_trigger) >> v155) & 1u) != 0);
            v158 = input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v156].m_events.m_voiceCellCrossed;
        }
        else
        {
            v157 = input.m_signal.m_first.m_standalone.m_value.m_trigger;
            v158 = input.m_signal.m_first.m_standaloneCrossed;
        }

        bool v164;
        if (input.m_signal.m_first.m_muting.m_enabled)
        {
            const bool v159 = (input.m_signal.m_first.m_useHistory == true);
            bool v162;
            [[maybe_unused]] bool v163;
            if (v159)
            {
                const size_t v160 = (static_cast<size_t>(input.m_signal.m_first.m_history.m_voice) % static_cast<size_t>(3));
                const size_t v161 = (static_cast<size_t>(input.m_signal.m_first.m_history.m_voice) / static_cast<size_t>(3));
                v162 = ((((input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v161].m_events.m_trigger) >> v160) & 1u) != 0);
                v163 = input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v161].m_events.m_voiceCellCrossed;
            }
            else
            {
                v162 = input.m_signal.m_first.m_standalone.m_value.m_trigger;
                v163 = input.m_signal.m_first.m_standaloneCrossed;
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

        const bool v169 = (input.m_signal.m_first.m_useHistory == true);
        [[maybe_unused]] bool v172;
        bool v173;
        if (v169)
        {
            const size_t v170 = (static_cast<size_t>(input.m_signal.m_first.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v171 = (static_cast<size_t>(input.m_signal.m_first.m_history.m_voice) / static_cast<size_t>(3));
            v172 = ((((input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v171].m_events.m_trigger) >> v170) & 1u) != 0);
            v173 = input.m_signal.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v171].m_events.m_voiceCellCrossed;
        }
        else
        {
            v172 = input.m_signal.m_first.m_standalone.m_value.m_trigger;
            v173 = input.m_signal.m_first.m_standaloneCrossed;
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

        state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_stage = v145;
        state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_changed = v148;
        state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_triggered = v152;
        state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_voiceCellCrossed = v158;
        state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_endBeforeTrigger = v168;
        state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_endAfterCrossing = v174;
        state.m_processor.m_excitation.m_core.m_localVoices[0].m_observation.m_amplitude = v75;
        const double v175 = state.m_processor.m_excitation.m_core.m_localVoices[1].m_mutingLevel;
        const bool v176 = (input.m_signal.m_second.m_muting.m_enabled == true);
        float v200;
        if (v176)
        {
            const bool v177 = (input.m_signal.m_second.m_muting.m_phaseDelta < 0.0);
            double v179;
            if (v177)
            {
                const double v178 = (-input.m_signal.m_second.m_muting.m_phaseDelta);
                v179 = v178;
            }
            else
            {
                v179 = input.m_signal.m_second.m_muting.m_phaseDelta;
            }

            const bool v180 = (input.m_signal.m_second.m_muting.m_gate == true);
            double v197;
            if (v180)
            {
                const double v181 = static_cast<double>(input.m_signal.m_second.m_mutingAttack);
                const double v182 = (v179 * v181);
                const double v183 = (v175 + v182);
                const bool v184 = (v183 < 1.0);
                double v188;
                if (v184)
                {
                    const double v185 = static_cast<double>(input.m_signal.m_second.m_mutingAttack);
                    const double v186 = (v179 * v185);
                    const double v187 = (v175 + v186);
                    v188 = v187;
                }
                else
                {
                    v188 = 1.0;
                }

                v197 = v188;
            }
            else
            {
                const double v189 = static_cast<double>(input.m_signal.m_second.m_mutingDecay);
                const double v190 = (v179 * v189);
                const double v191 = (v175 - v190);
                const bool v192 = (0.0 < v191);
                double v196;
                if (v192)
                {
                    const double v193 = static_cast<double>(input.m_signal.m_second.m_mutingDecay);
                    const double v194 = (v179 * v193);
                    const double v195 = (v175 - v194);
                    v196 = v195;
                }
                else
                {
                    v196 = 0.0;
                }

                v197 = v196;
            }

            state.m_processor.m_excitation.m_core.m_localVoices[1].m_mutingLevel = v197;
            const float v198 = static_cast<float>(v197);
            v200 = v198;
        }
        else
        {
            const float v199 = static_cast<float>(v175);
            v200 = v199;
        }

        const bool v201 = (input.m_signal.m_second.m_muting.m_enabled == true);
        float v205;
        if (v201)
        {
            const float v202 = (1.0f - input.m_signal.m_second.m_amplitude);
            const float v203 = (v202 * v200);
            const float v204 = (1.0f - v203);
            v205 = v204;
        }
        else
        {
            v205 = input.m_signal.m_second.m_amplitude;
        }

        const bool v206 = (input.m_signal.m_second.m_useHistory == true);
        double v260;
        bool v261;
        bool v262;
        if (v206)
        {
            unsigned short v207{};
            for (std::size_t v208 = 0; v208 < 9; ++v208)
            {
                bool v209;
                if (input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_present)
                {
                    v209 = ((((input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_value.m_noteStarted) >> v208) & 1u) != 0);
                }
                else
                {
                    v209 = false;
                }

                v207 |= static_cast<unsigned short>(static_cast<unsigned long long>(v209) << v208);
            }

            bool v210;
            double v211;
            unsigned v212;
            if (input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_present)
            {
                v210 = input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_present;
                v211 = input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_phase;
                v212 = input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_direction;
            }
            else
            {
                v210 = false;
                v211 = double{};
                v212 = unsigned{};
            }

            double v213;
            unsigned v214;
            if (v210)
            {
                v213 = v211;
                v214 = v212;
            }
            else
            {
                v213 = 0.0;
                v214 = 0u;
            }

            bool v215;
            double v216;
            unsigned v217;
            if (input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_present)
            {
                v215 = input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_present;
                v216 = input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_phase;
                v217 = input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_direction;
            }
            else
            {
                v215 = false;
                v216 = double{};
                v217 = unsigned{};
            }

            double v218;
            unsigned v219;
            if (v215)
            {
                v218 = v216;
                v219 = v217;
            }
            else
            {
                v218 = 0.0;
                v219 = 0u;
            }

            bool v220;
            double v221;
            unsigned v222;
            if (input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_present)
            {
                v220 = input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_present;
                v221 = input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_phase;
                v222 = input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_direction;
            }
            else
            {
                v220 = false;
                v221 = double{};
                v222 = unsigned{};
            }

            double v223;
            unsigned v224;
            if (v220)
            {
                v223 = v221;
                v224 = v222;
            }
            else
            {
                v223 = 0.0;
                v224 = 0u;
            }

            bool v225;
            if (input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_present)
            {
                v225 = input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_value.m_started;
            }
            else
            {
                v225 = false;
            }

            const size_t v226 = (static_cast<size_t>(input.m_signal.m_second.m_history.m_voice) / static_cast<size_t>(3));
            const size_t v227 = (static_cast<size_t>(input.m_signal.m_second.m_history.m_voice) % static_cast<size_t>(3));
            std::array<std::tuple<bool, std::tuple<double, unsigned>>, 3> v228;
            std::get<0>(v228[0]) = v210;
            std::get<0>(std::get<1>(v228[0])) = v213;
            std::get<1>(std::get<1>(v228[0])) = v214;
            std::get<0>(v228[1]) = v215;
            std::get<0>(std::get<1>(v228[1])) = v218;
            std::get<1>(std::get<1>(v228[1])) = v219;
            std::get<0>(v228[2]) = v220;
            std::get<0>(std::get<1>(v228[2])) = v223;
            std::get<1>(std::get<1>(v228[2])) = v224;
            bool v229;
            if (input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_present)
            {
                v229 = std::get<0>(v228[v226]);
            }
            else
            {
                v229 = false;
            }

            bool v232;
            if (v229)
            {
                const bool v230 = (std::get<1>(std::get<1>(v228[v226])) == 0u);
                bool v231;
                if (v230)
                {
                    v231 = true;
                }
                else
                {
                    v231 = false;
                }

                v232 = v231;
            }
            else
            {
                v232 = false;
            }

            bool v235;
            if (v229)
            {
                const bool v233 = (std::get<1>(std::get<1>(v228[v226])) == 1u);
                bool v234;
                if (v233)
                {
                    v234 = true;
                }
                else
                {
                    v234 = false;
                }

                v235 = v234;
            }
            else
            {
                v235 = false;
            }

            bool v236;
            if (v235)
            {
                v236 = ((((v207) >> input.m_signal.m_second.m_history.m_voice) & 1u) != 0);
            }
            else
            {
                v236 = false;
            }

            bool v237;
            if (input.m_signal.m_second.m_history.m_packet.m_value.m_change.m_present)
            {
                v237 = v225;
            }
            else
            {
                v237 = false;
            }

            AHDHistoryPlayback::Output v238;
            {
                AHDHistoryPlayback::Input v239;
                v239.m_settings.m_attackIncrement = input.m_signal.m_second.m_history.m_settings.m_attackIncrement;
                v239.m_settings.m_holdLoops = input.m_signal.m_second.m_history.m_settings.m_holdLoops;
                v239.m_settings.m_decayIncrement = input.m_signal.m_second.m_history.m_settings.m_decayIncrement;
                v239.m_settings.m_releaseFactor = input.m_signal.m_second.m_history.m_settings.m_releaseFactor;
                v239.m_deltas.m_deltaPhase = input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v226].m_deltas.m_deltaPhase;
                v239.m_deltas.m_releaseDelta = input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v226].m_deltas.m_releaseDelta;
                v239.m_holdFactor = input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v226].m_events.m_holdFactor;
                v239.m_forwardCrossing = v232;
                v239.m_backwardCrossing = v235;
                v239.m_trigger = ((((input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v226].m_events.m_trigger) >> v227) & 1u) != 0);
                v239.m_reverseTrigger = v236;
                v239.m_releaseRequested = ((((input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v226].m_events.m_release) >> v227) & 1u) != 0);
                v239.m_subsampleTrigger = input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v226].m_events.m_subsampleTrigger;
                v239.m_edgePhase = std::get<0>(std::get<1>(v228[v226]));
                v239.m_phase = input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_phase;
                v239.m_transportRunning = input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_transportRunning;
                v239.m_started = v237;
                v239.m_turnaroundPhase.m_present = input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v226].m_turnaroundPhase.m_present;
                v239.m_turnaroundPhase.m_value = input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v226].m_turnaroundPhase.m_value;
                v238 = AHDHistoryPlayback::Process(state.m_processor.m_excitation.m_core.m_historyVoices[1], v239);
            }
            const double v240 = v238.m_level;
            state.m_processor.m_excitation.m_core.m_localVoices[1].m_standalone.m_rawOutput = v240;
            v260 = v238.m_level;
            v261 = v238.m_idle;
            v262 = v238.m_releasing;
        }
        else
        {
            const bool v241 = (state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_stage == 0);
            bool v242;
            if (v241)
            {
                v242 = true;
            }
            else
            {
                v242 = false;
            }

            const bool v243 = !v242;
            const double v247 = state.m_processor.m_excitation.m_core.m_localVoices[1].m_standalone.m_rawOutput;
            const bool v250 = state.m_processor.m_excitation.m_core.m_localVoices[1].m_standalone.m_armed;
            bool v251;
            if (v243)
            {
                v251 = true;
            }
            else
            {
                v251 = v250;
            }

            bool v252;
            if (v251)
            {
                v252 = true;
            }
            else
            {
                v252 = input.m_signal.m_second.m_standalone.m_value.m_trigger;
            }

            const bool v253 = (v252 == true);
            double v257;
            bool v258;
            bool v259;
            if (v253)
            {
                AHDProcess::Input v254;
                v254.m_deltaPhase = input.m_signal.m_second.m_standalone.m_value.m_deltaPhase;
                v254.m_releaseDelta = input.m_signal.m_second.m_standalone.m_value.m_releaseDelta;
                v254.m_holdFactor = input.m_signal.m_second.m_standalone.m_value.m_holdFactor;
                v254.m_attackIncrement = input.m_signal.m_second.m_standalone.m_value.m_attackIncrement;
                v254.m_holdLoops = input.m_signal.m_second.m_standalone.m_value.m_holdLoops;
                v254.m_decayIncrement = input.m_signal.m_second.m_standalone.m_value.m_decayIncrement;
                v254.m_releaseFactor = input.m_signal.m_second.m_standalone.m_value.m_releaseFactor;
                v254.m_trigger = input.m_signal.m_second.m_standalone.m_value.m_trigger;
                v254.m_releaseRequested = input.m_signal.m_second.m_standalone.m_value.m_releaseRequested;
                [[maybe_unused]] const auto v255 = AHDProcess::Process(state.m_processor.m_excitation.m_core.m_localVoices[1].m_standalone, v254);
                const double v256 = state.m_processor.m_excitation.m_core.m_localVoices[1].m_standalone.m_rawOutput;
                v257 = v256;
                v258 = v255.m_idle;
                v259 = v255.m_releasing;
            }
            else
            {
                v257 = v247;
                v258 = true;
                v259 = false;
            }

            v260 = v257;
            v261 = v258;
            v262 = v259;
        }

        const double v263 = static_cast<double>(v205);
        const double v264 = (v260 * v263);
        const bool v265 = (input.m_signal.m_second.m_positivePolarity == true);
        double v269;
        if (v265)
        {
            v269 = v264;
        }
        else
        {
            const double v266 = static_cast<double>(v205);
            const double v267 = (1.0 - v266);
            const double v268 = (v267 + v264);
            v269 = v268;
        }

        const float v270 = static_cast<float>(v269);
        const size_t v271 = state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_stage;
        const bool v272 = (v261 == true);
        size_t v275;
        if (v272)
        {
            v275 = 0;
        }
        else
        {
            const bool v273 = (v262 == true);
            size_t v274;
            if (v273)
            {
                v274 = 2;
            }
            else
            {
                v274 = 1;
            }

            v275 = v274;
        }

        const bool v276 = (v271 == v275);
        bool v277;
        if (v276)
        {
            v277 = true;
        }
        else
        {
            v277 = false;
        }

        const bool v278 = !v277;
        const bool v279 = (input.m_signal.m_second.m_useHistory == true);
        bool v282;
        [[maybe_unused]] bool v283;
        if (v279)
        {
            const size_t v280 = (static_cast<size_t>(input.m_signal.m_second.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v281 = (static_cast<size_t>(input.m_signal.m_second.m_history.m_voice) / static_cast<size_t>(3));
            v282 = ((((input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v281].m_events.m_trigger) >> v280) & 1u) != 0);
            v283 = input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v281].m_events.m_voiceCellCrossed;
        }
        else
        {
            v282 = input.m_signal.m_second.m_standalone.m_value.m_trigger;
            v283 = input.m_signal.m_second.m_standaloneCrossed;
        }

        const bool v284 = (input.m_signal.m_second.m_useHistory == true);
        [[maybe_unused]] bool v287;
        bool v288;
        if (v284)
        {
            const size_t v285 = (static_cast<size_t>(input.m_signal.m_second.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v286 = (static_cast<size_t>(input.m_signal.m_second.m_history.m_voice) / static_cast<size_t>(3));
            v287 = ((((input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v286].m_events.m_trigger) >> v285) & 1u) != 0);
            v288 = input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v286].m_events.m_voiceCellCrossed;
        }
        else
        {
            v287 = input.m_signal.m_second.m_standalone.m_value.m_trigger;
            v288 = input.m_signal.m_second.m_standaloneCrossed;
        }

        bool v294;
        if (input.m_signal.m_second.m_muting.m_enabled)
        {
            const bool v289 = (input.m_signal.m_second.m_useHistory == true);
            bool v292;
            [[maybe_unused]] bool v293;
            if (v289)
            {
                const size_t v290 = (static_cast<size_t>(input.m_signal.m_second.m_history.m_voice) % static_cast<size_t>(3));
                const size_t v291 = (static_cast<size_t>(input.m_signal.m_second.m_history.m_voice) / static_cast<size_t>(3));
                v292 = ((((input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v291].m_events.m_trigger) >> v290) & 1u) != 0);
                v293 = input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v291].m_events.m_voiceCellCrossed;
            }
            else
            {
                v292 = input.m_signal.m_second.m_standalone.m_value.m_trigger;
                v293 = input.m_signal.m_second.m_standaloneCrossed;
            }

            v294 = v292;
        }
        else
        {
            v294 = false;
        }

        bool v298;
        if (v294)
        {
            const bool v295 = (v271 == 0);
            bool v296;
            if (v295)
            {
                v296 = true;
            }
            else
            {
                v296 = false;
            }

            const bool v297 = !v296;
            v298 = v297;
        }
        else
        {
            v298 = false;
        }

        const bool v299 = (input.m_signal.m_second.m_useHistory == true);
        [[maybe_unused]] bool v302;
        bool v303;
        if (v299)
        {
            const size_t v300 = (static_cast<size_t>(input.m_signal.m_second.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v301 = (static_cast<size_t>(input.m_signal.m_second.m_history.m_voice) / static_cast<size_t>(3));
            v302 = ((((input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v301].m_events.m_trigger) >> v300) & 1u) != 0);
            v303 = input.m_signal.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v301].m_events.m_voiceCellCrossed;
        }
        else
        {
            v302 = input.m_signal.m_second.m_standalone.m_value.m_trigger;
            v303 = input.m_signal.m_second.m_standaloneCrossed;
        }

        bool v304;
        if (v303)
        {
            v304 = v261;
        }
        else
        {
            v304 = false;
        }

        state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_stage = v275;
        state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_changed = v278;
        state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_triggered = v282;
        state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_voiceCellCrossed = v288;
        state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_endBeforeTrigger = v298;
        state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_endAfterCrossing = v304;
        state.m_processor.m_excitation.m_core.m_localVoices[1].m_observation.m_amplitude = v205;
        const double v305 = state.m_processor.m_excitation.m_core.m_localVoices[2].m_mutingLevel;
        const bool v306 = (input.m_signal.m_third.m_muting.m_enabled == true);
        float v330;
        if (v306)
        {
            const bool v307 = (input.m_signal.m_third.m_muting.m_phaseDelta < 0.0);
            double v309;
            if (v307)
            {
                const double v308 = (-input.m_signal.m_third.m_muting.m_phaseDelta);
                v309 = v308;
            }
            else
            {
                v309 = input.m_signal.m_third.m_muting.m_phaseDelta;
            }

            const bool v310 = (input.m_signal.m_third.m_muting.m_gate == true);
            double v327;
            if (v310)
            {
                const double v311 = static_cast<double>(input.m_signal.m_third.m_mutingAttack);
                const double v312 = (v309 * v311);
                const double v313 = (v305 + v312);
                const bool v314 = (v313 < 1.0);
                double v318;
                if (v314)
                {
                    const double v315 = static_cast<double>(input.m_signal.m_third.m_mutingAttack);
                    const double v316 = (v309 * v315);
                    const double v317 = (v305 + v316);
                    v318 = v317;
                }
                else
                {
                    v318 = 1.0;
                }

                v327 = v318;
            }
            else
            {
                const double v319 = static_cast<double>(input.m_signal.m_third.m_mutingDecay);
                const double v320 = (v309 * v319);
                const double v321 = (v305 - v320);
                const bool v322 = (0.0 < v321);
                double v326;
                if (v322)
                {
                    const double v323 = static_cast<double>(input.m_signal.m_third.m_mutingDecay);
                    const double v324 = (v309 * v323);
                    const double v325 = (v305 - v324);
                    v326 = v325;
                }
                else
                {
                    v326 = 0.0;
                }

                v327 = v326;
            }

            state.m_processor.m_excitation.m_core.m_localVoices[2].m_mutingLevel = v327;
            const float v328 = static_cast<float>(v327);
            v330 = v328;
        }
        else
        {
            const float v329 = static_cast<float>(v305);
            v330 = v329;
        }

        const bool v331 = (input.m_signal.m_third.m_muting.m_enabled == true);
        float v335;
        if (v331)
        {
            const float v332 = (1.0f - input.m_signal.m_third.m_amplitude);
            const float v333 = (v332 * v330);
            const float v334 = (1.0f - v333);
            v335 = v334;
        }
        else
        {
            v335 = input.m_signal.m_third.m_amplitude;
        }

        const bool v336 = (input.m_signal.m_third.m_useHistory == true);
        double v390;
        bool v391;
        bool v392;
        if (v336)
        {
            unsigned short v337{};
            for (std::size_t v338 = 0; v338 < 9; ++v338)
            {
                bool v339;
                if (input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_present)
                {
                    v339 = ((((input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_value.m_noteStarted) >> v338) & 1u) != 0);
                }
                else
                {
                    v339 = false;
                }

                v337 |= static_cast<unsigned short>(static_cast<unsigned long long>(v339) << v338);
            }

            bool v340;
            double v341;
            unsigned v342;
            if (input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_present)
            {
                v340 = input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_present;
                v341 = input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_phase;
                v342 = input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_direction;
            }
            else
            {
                v340 = false;
                v341 = double{};
                v342 = unsigned{};
            }

            double v343;
            unsigned v344;
            if (v340)
            {
                v343 = v341;
                v344 = v342;
            }
            else
            {
                v343 = 0.0;
                v344 = 0u;
            }

            bool v345;
            double v346;
            unsigned v347;
            if (input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_present)
            {
                v345 = input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_present;
                v346 = input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_phase;
                v347 = input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_direction;
            }
            else
            {
                v345 = false;
                v346 = double{};
                v347 = unsigned{};
            }

            double v348;
            unsigned v349;
            if (v345)
            {
                v348 = v346;
                v349 = v347;
            }
            else
            {
                v348 = 0.0;
                v349 = 0u;
            }

            bool v350;
            double v351;
            unsigned v352;
            if (input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_present)
            {
                v350 = input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_present;
                v351 = input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_phase;
                v352 = input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_direction;
            }
            else
            {
                v350 = false;
                v351 = double{};
                v352 = unsigned{};
            }

            double v353;
            unsigned v354;
            if (v350)
            {
                v353 = v351;
                v354 = v352;
            }
            else
            {
                v353 = 0.0;
                v354 = 0u;
            }

            bool v355;
            if (input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_present)
            {
                v355 = input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_value.m_started;
            }
            else
            {
                v355 = false;
            }

            const size_t v356 = (static_cast<size_t>(input.m_signal.m_third.m_history.m_voice) / static_cast<size_t>(3));
            const size_t v357 = (static_cast<size_t>(input.m_signal.m_third.m_history.m_voice) % static_cast<size_t>(3));
            std::array<std::tuple<bool, std::tuple<double, unsigned>>, 3> v358;
            std::get<0>(v358[0]) = v340;
            std::get<0>(std::get<1>(v358[0])) = v343;
            std::get<1>(std::get<1>(v358[0])) = v344;
            std::get<0>(v358[1]) = v345;
            std::get<0>(std::get<1>(v358[1])) = v348;
            std::get<1>(std::get<1>(v358[1])) = v349;
            std::get<0>(v358[2]) = v350;
            std::get<0>(std::get<1>(v358[2])) = v353;
            std::get<1>(std::get<1>(v358[2])) = v354;
            bool v359;
            if (input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_present)
            {
                v359 = std::get<0>(v358[v356]);
            }
            else
            {
                v359 = false;
            }

            bool v362;
            if (v359)
            {
                const bool v360 = (std::get<1>(std::get<1>(v358[v356])) == 0u);
                bool v361;
                if (v360)
                {
                    v361 = true;
                }
                else
                {
                    v361 = false;
                }

                v362 = v361;
            }
            else
            {
                v362 = false;
            }

            bool v365;
            if (v359)
            {
                const bool v363 = (std::get<1>(std::get<1>(v358[v356])) == 1u);
                bool v364;
                if (v363)
                {
                    v364 = true;
                }
                else
                {
                    v364 = false;
                }

                v365 = v364;
            }
            else
            {
                v365 = false;
            }

            bool v366;
            if (v365)
            {
                v366 = ((((v337) >> input.m_signal.m_third.m_history.m_voice) & 1u) != 0);
            }
            else
            {
                v366 = false;
            }

            bool v367;
            if (input.m_signal.m_third.m_history.m_packet.m_value.m_change.m_present)
            {
                v367 = v355;
            }
            else
            {
                v367 = false;
            }

            AHDHistoryPlayback::Output v368;
            {
                AHDHistoryPlayback::Input v369;
                v369.m_settings.m_attackIncrement = input.m_signal.m_third.m_history.m_settings.m_attackIncrement;
                v369.m_settings.m_holdLoops = input.m_signal.m_third.m_history.m_settings.m_holdLoops;
                v369.m_settings.m_decayIncrement = input.m_signal.m_third.m_history.m_settings.m_decayIncrement;
                v369.m_settings.m_releaseFactor = input.m_signal.m_third.m_history.m_settings.m_releaseFactor;
                v369.m_deltas.m_deltaPhase = input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v356].m_deltas.m_deltaPhase;
                v369.m_deltas.m_releaseDelta = input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v356].m_deltas.m_releaseDelta;
                v369.m_holdFactor = input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v356].m_events.m_holdFactor;
                v369.m_forwardCrossing = v362;
                v369.m_backwardCrossing = v365;
                v369.m_trigger = ((((input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v356].m_events.m_trigger) >> v357) & 1u) != 0);
                v369.m_reverseTrigger = v366;
                v369.m_releaseRequested = ((((input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v356].m_events.m_release) >> v357) & 1u) != 0);
                v369.m_subsampleTrigger = input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v356].m_events.m_subsampleTrigger;
                v369.m_edgePhase = std::get<0>(std::get<1>(v358[v356]));
                v369.m_phase = input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_phase;
                v369.m_transportRunning = input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_transportRunning;
                v369.m_started = v367;
                v369.m_turnaroundPhase.m_present = input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v356].m_turnaroundPhase.m_present;
                v369.m_turnaroundPhase.m_value = input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v356].m_turnaroundPhase.m_value;
                v368 = AHDHistoryPlayback::Process(state.m_processor.m_excitation.m_core.m_historyVoices[2], v369);
            }
            const double v370 = v368.m_level;
            state.m_processor.m_excitation.m_core.m_localVoices[2].m_standalone.m_rawOutput = v370;
            v390 = v368.m_level;
            v391 = v368.m_idle;
            v392 = v368.m_releasing;
        }
        else
        {
            const bool v371 = (state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_stage == 0);
            bool v372;
            if (v371)
            {
                v372 = true;
            }
            else
            {
                v372 = false;
            }

            const bool v373 = !v372;
            const double v377 = state.m_processor.m_excitation.m_core.m_localVoices[2].m_standalone.m_rawOutput;
            const bool v380 = state.m_processor.m_excitation.m_core.m_localVoices[2].m_standalone.m_armed;
            bool v381;
            if (v373)
            {
                v381 = true;
            }
            else
            {
                v381 = v380;
            }

            bool v382;
            if (v381)
            {
                v382 = true;
            }
            else
            {
                v382 = input.m_signal.m_third.m_standalone.m_value.m_trigger;
            }

            const bool v383 = (v382 == true);
            double v387;
            bool v388;
            bool v389;
            if (v383)
            {
                AHDProcess::Input v384;
                v384.m_deltaPhase = input.m_signal.m_third.m_standalone.m_value.m_deltaPhase;
                v384.m_releaseDelta = input.m_signal.m_third.m_standalone.m_value.m_releaseDelta;
                v384.m_holdFactor = input.m_signal.m_third.m_standalone.m_value.m_holdFactor;
                v384.m_attackIncrement = input.m_signal.m_third.m_standalone.m_value.m_attackIncrement;
                v384.m_holdLoops = input.m_signal.m_third.m_standalone.m_value.m_holdLoops;
                v384.m_decayIncrement = input.m_signal.m_third.m_standalone.m_value.m_decayIncrement;
                v384.m_releaseFactor = input.m_signal.m_third.m_standalone.m_value.m_releaseFactor;
                v384.m_trigger = input.m_signal.m_third.m_standalone.m_value.m_trigger;
                v384.m_releaseRequested = input.m_signal.m_third.m_standalone.m_value.m_releaseRequested;
                [[maybe_unused]] const auto v385 = AHDProcess::Process(state.m_processor.m_excitation.m_core.m_localVoices[2].m_standalone, v384);
                const double v386 = state.m_processor.m_excitation.m_core.m_localVoices[2].m_standalone.m_rawOutput;
                v387 = v386;
                v388 = v385.m_idle;
                v389 = v385.m_releasing;
            }
            else
            {
                v387 = v377;
                v388 = true;
                v389 = false;
            }

            v390 = v387;
            v391 = v388;
            v392 = v389;
        }

        const double v393 = static_cast<double>(v335);
        const double v394 = (v390 * v393);
        const bool v395 = (input.m_signal.m_third.m_positivePolarity == true);
        double v399;
        if (v395)
        {
            v399 = v394;
        }
        else
        {
            const double v396 = static_cast<double>(v335);
            const double v397 = (1.0 - v396);
            const double v398 = (v397 + v394);
            v399 = v398;
        }

        const float v400 = static_cast<float>(v399);
        const size_t v401 = state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_stage;
        const bool v402 = (v391 == true);
        size_t v405;
        if (v402)
        {
            v405 = 0;
        }
        else
        {
            const bool v403 = (v392 == true);
            size_t v404;
            if (v403)
            {
                v404 = 2;
            }
            else
            {
                v404 = 1;
            }

            v405 = v404;
        }

        const bool v406 = (v401 == v405);
        bool v407;
        if (v406)
        {
            v407 = true;
        }
        else
        {
            v407 = false;
        }

        const bool v408 = !v407;
        const bool v409 = (input.m_signal.m_third.m_useHistory == true);
        bool v412;
        [[maybe_unused]] bool v413;
        if (v409)
        {
            const size_t v410 = (static_cast<size_t>(input.m_signal.m_third.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v411 = (static_cast<size_t>(input.m_signal.m_third.m_history.m_voice) / static_cast<size_t>(3));
            v412 = ((((input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v411].m_events.m_trigger) >> v410) & 1u) != 0);
            v413 = input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v411].m_events.m_voiceCellCrossed;
        }
        else
        {
            v412 = input.m_signal.m_third.m_standalone.m_value.m_trigger;
            v413 = input.m_signal.m_third.m_standaloneCrossed;
        }

        const bool v414 = (input.m_signal.m_third.m_useHistory == true);
        [[maybe_unused]] bool v417;
        bool v418;
        if (v414)
        {
            const size_t v415 = (static_cast<size_t>(input.m_signal.m_third.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v416 = (static_cast<size_t>(input.m_signal.m_third.m_history.m_voice) / static_cast<size_t>(3));
            v417 = ((((input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v416].m_events.m_trigger) >> v415) & 1u) != 0);
            v418 = input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v416].m_events.m_voiceCellCrossed;
        }
        else
        {
            v417 = input.m_signal.m_third.m_standalone.m_value.m_trigger;
            v418 = input.m_signal.m_third.m_standaloneCrossed;
        }

        bool v424;
        if (input.m_signal.m_third.m_muting.m_enabled)
        {
            const bool v419 = (input.m_signal.m_third.m_useHistory == true);
            bool v422;
            [[maybe_unused]] bool v423;
            if (v419)
            {
                const size_t v420 = (static_cast<size_t>(input.m_signal.m_third.m_history.m_voice) % static_cast<size_t>(3));
                const size_t v421 = (static_cast<size_t>(input.m_signal.m_third.m_history.m_voice) / static_cast<size_t>(3));
                v422 = ((((input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v421].m_events.m_trigger) >> v420) & 1u) != 0);
                v423 = input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v421].m_events.m_voiceCellCrossed;
            }
            else
            {
                v422 = input.m_signal.m_third.m_standalone.m_value.m_trigger;
                v423 = input.m_signal.m_third.m_standaloneCrossed;
            }

            v424 = v422;
        }
        else
        {
            v424 = false;
        }

        bool v428;
        if (v424)
        {
            const bool v425 = (v401 == 0);
            bool v426;
            if (v425)
            {
                v426 = true;
            }
            else
            {
                v426 = false;
            }

            const bool v427 = !v426;
            v428 = v427;
        }
        else
        {
            v428 = false;
        }

        const bool v429 = (input.m_signal.m_third.m_useHistory == true);
        [[maybe_unused]] bool v432;
        bool v433;
        if (v429)
        {
            const size_t v430 = (static_cast<size_t>(input.m_signal.m_third.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v431 = (static_cast<size_t>(input.m_signal.m_third.m_history.m_voice) / static_cast<size_t>(3));
            v432 = ((((input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v431].m_events.m_trigger) >> v430) & 1u) != 0);
            v433 = input.m_signal.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v431].m_events.m_voiceCellCrossed;
        }
        else
        {
            v432 = input.m_signal.m_third.m_standalone.m_value.m_trigger;
            v433 = input.m_signal.m_third.m_standaloneCrossed;
        }

        bool v434;
        if (v433)
        {
            v434 = v391;
        }
        else
        {
            v434 = false;
        }

        state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_stage = v405;
        state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_changed = v408;
        state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_triggered = v412;
        state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_voiceCellCrossed = v418;
        state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_endBeforeTrigger = v428;
        state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_endAfterCrossing = v434;
        state.m_processor.m_excitation.m_core.m_localVoices[2].m_observation.m_amplitude = v335;
        static_assert(Size == 3);
        Vector v435{};
        for (std::size_t v436 = 0; v436 < 3; ++v436)
        {
            const bool v437 = (v436 == 0);
            bool v438;
            if (v437)
            {
                v438 = true;
            }
            else
            {
                v438 = false;
            }

            const bool v439 = (v438 == true);
            float v444;
            if (v439)
            {
                v444 = v140;
            }
            else
            {
                const bool v440 = (v436 == 1);
                bool v441;
                if (v440)
                {
                    v441 = true;
                }
                else
                {
                    v441 = false;
                }

                const bool v442 = (v441 == true);
                float v443;
                if (v442)
                {
                    v443 = v270;
                }
                else
                {
                    v443 = v400;
                }

                v444 = v443;
            }

            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v435[v436] = v444;
        }

        const MultiChannelNumber<std::uint32_t, Size> v445 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v446 = MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits.Load() ^ v445.Load());
        const MultiChannelNumber<std::uint32_t, Size> v447 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v446.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v448 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v446.Load() ^ v447.Load());
        const MultiChannelNumber<std::uint32_t, Size> v449 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v448.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v450 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v448.Load() ^ v449.Load());
        const MultiChannelNumber<std::uint32_t, Size> v451 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v450.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v452 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v450.Load() ^ v451.Load());
        const MultiChannelNumber<std::uint32_t, Size> v453 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v452.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v454 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v452.Load() ^ v453.Load());
        const MultiChannelNumber<std::uint32_t, Size> v455 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v454.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v456 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v454.Load() ^ v455.Load());
        const MultiChannelNumber<std::uint32_t, Size> v457 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v458 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v450.Load() & v457.Load());
        const Vector v459 = v458.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v460 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v450.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v461 = v460.template Convert<Number>();
        const Vector v462 = (v459 + v461);
        const MultiChannelNumber<std::uint32_t, Size> v463 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v464 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v456.Load() & v463.Load());
        const Vector v465 = v464.template Convert<Number>();
        const Vector v466 = (v462 + v465);
        const MultiChannelNumber<std::uint32_t, Size> v467 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v456.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v468 = v467.template Convert<Number>();
        const Vector v469 = (v466 + v468);
        const Vector v473 = (v469 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffff00p-7f : 0x1fffe000000000p-36)));
        const Vector v474 = (v473 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x93cd3ap-40f : 0x1279a74590331cp-69)));
        state.m_processor.m_model.m_core.m_exciter.m_noise.m_bits = v456;
        const Vector v475 = (v474 - state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v476 = (state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a1 * state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v477 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a2, v475, v476);
        const Vector v478 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a2, state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1, state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v479 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_a3, v475, v478);
        const Vector v480 = (-state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_k);
        const Vector v481 = Vector::FusedMultiplyAdd(v480, v477, v474);
        const Vector v482 = (v481 - v479);
        const Vector v483 = (-state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1);
        const Vector v484 = Vector::FusedMultiplyAdd(v477, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v483);
        const Vector v485 = (-state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2);
        const Vector v486 = Vector::FusedMultiplyAdd(v479, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v485);
        const Vector v491 = (v479 * state.m_processor.m_model.m_core.m_exciter.m_svf.m_cosine);
        const Vector v492 = Vector::FusedMultiplyAdd(v477, state.m_processor.m_model.m_core.m_exciter.m_svf.m_sine, v491);
        const Vector v493 = (v477 * state.m_processor.m_model.m_core.m_exciter.m_svf.m_cosine);
        const Vector v494 = Vector::FusedMultiplyAdd(v482, state.m_processor.m_model.m_core.m_exciter.m_svf.m_sine, v493);
        const Vector v495 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), state.m_processor.m_model.m_core.m_exciter.m_svf.m_blend, v494, v492);
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic1 = v484;
        state.m_processor.m_model.m_core.m_exciter.m_svf.m_svf.m_ic2 = v486;
        const Vector v496 = (v435 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd49a78p-22f : 0x1a934f0979a371p-51)));
        const Vector v497 = v496.Exp2();
        const Vector v498 = (v497 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v499 = (v498 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x900000p-20f : 0x12000000000000p-49)));
        const Vector v500 = Vector::IfLess(state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v501 = (state.m_processor.m_model.m_core.m_exciter.m_reducer.m_phase + v500);
        const Vector v502 = (v495 * v499);
        const Vector v503 = Vector::IfLess(v501, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_processor.m_model.m_core.m_exciter.m_reducer.m_output, v502);
        const Vector v504 = v501.Floor();
        const Vector v505 = (v501 - v504);
        const Vector v506 = Vector::IfLess(v501, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v501, v505);
        const Vector v507 = (v495 * v499);
        const Vector v508 = Vector::IfLess(state.m_processor.m_model.m_core.m_exciter.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v503, v507);
        state.m_processor.m_model.m_core.m_exciter.m_reducer.m_phase = v506;
        state.m_processor.m_model.m_core.m_exciter.m_reducer.m_output = v503;
        const Vector v509 = (v495 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v510 = (v509 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v511 = (v508 - state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2);
        const Vector v512 = (state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a1 * state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1);
        const Vector v513 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a2, v511, v512);
        const Vector v514 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a2, state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1, state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2);
        const Vector v515 = Vector::FusedMultiplyAdd(state.m_processor.m_model.m_core.m_outputFilter.m_core.m_a3, v511, v514);
        const Vector v519 = (-state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1);
        const Vector v520 = Vector::FusedMultiplyAdd(v513, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v519);
        const Vector v521 = (-state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2);
        const Vector v522 = Vector::FusedMultiplyAdd(v515, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v521);
        const Vector v527 = (v515 * state.m_processor.m_model.m_core.m_outputFilter.m_gain);
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic1 = v520;
        state.m_processor.m_model.m_core.m_outputFilter.m_core.m_ic2 = v522;
        const bool v571 = state.m_processor.m_model.m_core.m_comb.m_controller.m_pending;
        const bool v572 = state.m_processor.m_model.m_core.m_comb.m_controller.m_active;
        const bool v573 = (v572 == true);
        bool v576;
        if (v573)
        {
            v576 = true;
        }
        else
        {
            const bool v574 = (v571 == true);
            bool v575;
            if (v574)
            {
                TunedDecayCombStartRetune<Number, Size>::Process(state.m_processor.m_model.m_core.m_comb);
                v575 = true;
            }
            else
            {
                v575 = false;
            }

            v576 = v575;
        }

        const MultiChannelNumber<std::uint32_t, Size> v601 = state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_ages;
        [[maybe_unused]] const auto v622 = state.m_processor.m_model.m_core.m_comb.m_ring.ReadAgeOffsets(v601, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
        const WideVector v623 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass);
        const WideVector v624 = v622[0].template Convert<double>();
        const WideVector v625 = (v624 * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v626 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v625);
        const WideVector v627 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v623);
        const WideVector v628 = (v626 + v627);
        const WideVector v629 = v622[0].template Convert<double>();
        const WideVector v630 = (v629 * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v631 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b * v630);
        const WideVector v632 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a * v623);
        const WideVector v633 = (v631 - v632);
        const WideVector v634 = v527.template Convert<double>();
        const WideVector v635 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign * v628);
        const WideVector v636 = (v634 + v635);
        const WideVector v637 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1);
        const WideVector v638 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2);
        const WideVector v639 = (v636 - v638);
        const WideVector v640 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v639);
        const WideVector v641 = (v637 + v640);
        const WideVector v642 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_h * v641);
        const WideVector v643 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g * v642);
        const WideVector v644 = (v638 + v643);
        const WideVector v645 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v646 = (v642 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v647 = (v646 - v637);
        const WideVector v648 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v645, v647, WideVector::Splat(0.0));
        const WideVector v649 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v650 = (v644 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v651 = (v650 - v638);
        const WideVector v652 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v649, v651, WideVector::Splat(0.0));
        const WideVector v653 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v654 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain * v644);
        const WideVector v655 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass, v653, v654, v636);
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v633;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v648;
        state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v652;
        const bool v656 = (v576 == true);
        Vector v811;
        if (v656)
        {
            const MultiChannelNumber<std::uint32_t, Size> v696 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_ages;
            [[maybe_unused]] const auto v702 = state.m_processor.m_model.m_core.m_comb.m_ring.ReadAgeOffsets(v696, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
            const WideVector v703 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass);
            const WideVector v704 = v702[0].template Convert<double>();
            const WideVector v705 = (v704 * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v706 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v705);
            const WideVector v707 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v703);
            const WideVector v708 = (v706 + v707);
            const WideVector v709 = v702[0].template Convert<double>();
            const WideVector v710 = (v709 * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v711 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b * v710);
            const WideVector v712 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a * v703);
            const WideVector v713 = (v711 - v712);
            const WideVector v714 = v527.template Convert<double>();
            const WideVector v715 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign * v708);
            const WideVector v716 = (v714 + v715);
            const WideVector v717 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1);
            const WideVector v718 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r * state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2);
            const WideVector v719 = (v716 - v718);
            const WideVector v720 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v719);
            const WideVector v721 = (v717 + v720);
            const WideVector v722 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_h * v721);
            const WideVector v723 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g * v722);
            const WideVector v724 = (v718 + v723);
            const WideVector v725 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v726 = (v722 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v727 = (v726 - v717);
            const WideVector v728 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v725, v727, WideVector::Splat(0.0));
            const WideVector v729 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v730 = (v724 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v731 = (v730 - v718);
            const WideVector v732 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v729, v731, WideVector::Splat(0.0));
            const WideVector v733 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v734 = (state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain * v724);
            const WideVector v735 = WideVector::IfLess(state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass, v733, v734, v716);
            state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass = v713;
            state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1 = v728;
            state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2 = v732;
            const double v776 = state.m_processor.m_model.m_core.m_comb.m_controller.m_mix;
            const double v777 = state.m_processor.m_model.m_core.m_comb.m_controller.m_increment;
            const WideVector v781 = (v735 - v655);
            const WideVector v782 = WideVector::Splat(v776);
            const WideVector v783 = (v781 * v782);
            const WideVector v784 = (v655 + v783);
            const double v785 = (v776 + v777);
            const WideVector v786 = WideVector::Splat(v785);
            const WideVector v787 = WideVector::Splat(1.0);
            const WideVector v788 = WideVector::IfLess(v786, v787, WideVector::Splat(1.0), WideVector::Splat(0.0));
            const bool v789 = (v788 != WideVector::Splat(0.0));
            const bool v790 = !v789;
            const bool v791 = (v790 == true);
            if (v791)
            {
                const WideVector v792 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delay;
                const WideVector v793 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_a;
                const WideVector v794 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_b;
                const WideVector v795 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_r;
                const WideVector v796 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_delayGain;
                const WideVector v797 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_g;
                const WideVector v798 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_k;
                const WideVector v799 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_h;
                const WideVector v800 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_gain;
                const WideVector v801 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_sign;
                const WideVector v802 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_coefficients.m_bypass;
                const WideVector v803 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_allpass;
                const WideVector v804 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic1;
                const WideVector v805 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_core.m_memory.m_ic2;
                const MultiChannelNumber<std::uint32_t, Size> v806 = state.m_processor.m_model.m_core.m_comb.m_controller.m_second.m_ages;
                const double v807 = 0.0;
                const bool v808 = false;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delay = v792;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_a = v793;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_b = v794;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_r = v795;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_delayGain = v796;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_g = v797;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_k = v798;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_h = v799;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_gain = v800;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_sign = v801;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_coefficients.m_bypass = v802;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_allpass = v803;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic1 = v804;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_core.m_memory.m_ic2 = v805;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_first.m_ages = v806;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_mix = v807;
                state.m_processor.m_model.m_core.m_comb.m_controller.m_active = v808;
            }
            else
            {
                state.m_processor.m_model.m_core.m_comb.m_controller.m_mix = v785;
            }

            const Vector v809 = v784.template Convert<Number>();
            state.m_processor.m_model.m_core.m_comb.m_ring.Push(v809);
            v811 = v809;
        }
        else
        {
            const Vector v810 = v655.template Convert<Number>();
            state.m_processor.m_model.m_core.m_comb.m_ring.Push(v810);
            v811 = v810;
        }

        const WideVector v817 = state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_frequency;
        const WideVector v818 = state.m_processor.m_model.m_core.m_comb.m_controller.m_accepted.m_feedbackSign;
        const WideVector v857 = WideVector::IfLess(WideVector::Splat(0.0), v818, v817, WideVector::Splat(0.0));
        const WideVector v858 = WideVector::IfLess(v818, WideVector::Splat(0.0), v817, v857);
        const WideVector v859 = state.m_processor.m_model.m_resonance.m_phase;
        const WideVector v860 = (v859 + v858);
        const WideVector v861 = v860.Floor();
        const WideVector v862 = (v860 - v861);
        const WideVector v863 = WideVector::IfLess(v860, WideVector::Splat(1.0), WideVector::Splat(0.0), WideVector::Splat(1.0));
        const WideVector v864 = WideVector::IfLess(v860, WideVector::Splat(1.0), v860, v862);
        state.m_processor.m_model.m_resonance.m_phase = v864;
        const bool v865 = (v863 != WideVector::Splat(0.0));
        const bool v866 = (v865 == true);
        WideVector v871;
        if (v866)
        {
            const WideVector v867 = (-v862);
            const WideVector v868 = WideVector::IfLess(WideVector::Splat(0.0), v863, v867, WideVector::Splat(0.0));
            const WideVector v869 = WideVector::IfLess(WideVector::Splat(0.0), v863, v858, WideVector::Splat(1.0));
            const WideVector v870 = (v868 / v869);
            v871 = v870;
        }
        else
        {
            v871 = WideVector::Splat(0.0);
        }

        Output output;
        output.m_audio.m_sample = v811;
        output.m_audio.m_noiseModulation = v510;
        output.m_audio.m_envelopeModulation = v435;
        output.m_top.m_crossed = v863;
        output.m_top.m_offset = v871;
        return output;
    }

};
