#pragma once

// Generated from SmartGridOne.Envelope.preparedTrio. Do not edit.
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

#include "AHDHistoryPlayback.hpp"
#include "AHDProcess.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct AHDPreparedTrio
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Borrowed0, typename Borrowed1, typename Borrowed2, typename Borrowed3, typename Borrowed4, typename Borrowed5>
    struct Input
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
    };

    struct Output
    {
        struct
        {
            double m_level;
            bool m_idle;
            bool m_releasing;
            float m_sample;
            float m_amplitude;
            float m_muting;
        } m_first;

        struct
        {
            double m_level;
            bool m_idle;
            bool m_releasing;
            float m_sample;
            float m_amplitude;
            float m_muting;
        } m_second;

        struct
        {
            double m_level;
            bool m_idle;
            bool m_releasing;
            float m_sample;
            float m_amplitude;
            float m_muting;
        } m_third;

        Vector m_voiceGain;
    };

    template<typename State, typename Borrowed0, typename Borrowed1, typename Borrowed2, typename Borrowed3, typename Borrowed4, typename Borrowed5>
    static Output Process(State& state, [[maybe_unused]] const Input<Borrowed0, Borrowed1, Borrowed2, Borrowed3, Borrowed4, Borrowed5>& input)
    {
        const double v0 = state.m_processor.m_core.m_localVoices[0].m_mutingLevel;
        const bool v1 = (input.m_first.m_muting.m_enabled == true);
        float v25;
        if (v1)
        {
            const bool v2 = (input.m_first.m_muting.m_phaseDelta < 0.0);
            double v4;
            if (v2)
            {
                const double v3 = (-input.m_first.m_muting.m_phaseDelta);
                v4 = v3;
            }
            else
            {
                v4 = input.m_first.m_muting.m_phaseDelta;
            }

            const bool v5 = (input.m_first.m_muting.m_gate == true);
            double v22;
            if (v5)
            {
                const double v6 = static_cast<double>(input.m_first.m_mutingAttack);
                const double v7 = (v4 * v6);
                const double v8 = (v0 + v7);
                const bool v9 = (v8 < 1.0);
                double v13;
                if (v9)
                {
                    const double v10 = static_cast<double>(input.m_first.m_mutingAttack);
                    const double v11 = (v4 * v10);
                    const double v12 = (v0 + v11);
                    v13 = v12;
                }
                else
                {
                    v13 = 1.0;
                }

                v22 = v13;
            }
            else
            {
                const double v14 = static_cast<double>(input.m_first.m_mutingDecay);
                const double v15 = (v4 * v14);
                const double v16 = (v0 - v15);
                const bool v17 = (0.0 < v16);
                double v21;
                if (v17)
                {
                    const double v18 = static_cast<double>(input.m_first.m_mutingDecay);
                    const double v19 = (v4 * v18);
                    const double v20 = (v0 - v19);
                    v21 = v20;
                }
                else
                {
                    v21 = 0.0;
                }

                v22 = v21;
            }

            state.m_processor.m_core.m_localVoices[0].m_mutingLevel = v22;
            const float v23 = static_cast<float>(v22);
            v25 = v23;
        }
        else
        {
            const float v24 = static_cast<float>(v0);
            v25 = v24;
        }

        const bool v26 = (input.m_first.m_muting.m_enabled == true);
        float v30;
        if (v26)
        {
            const float v27 = (1.0f - input.m_first.m_amplitude);
            const float v28 = (v27 * v25);
            const float v29 = (1.0f - v28);
            v30 = v29;
        }
        else
        {
            v30 = input.m_first.m_amplitude;
        }

        const bool v31 = (input.m_first.m_useHistory == true);
        double v85;
        bool v86;
        bool v87;
        if (v31)
        {
            unsigned short v32{};
            for (std::size_t v33 = 0; v33 < 9; ++v33)
            {
                bool v34;
                if (input.m_first.m_history.m_packet.m_value.m_change.m_present)
                {
                    v34 = ((((input.m_first.m_history.m_packet.m_value.m_change.m_value.m_noteStarted) >> v33) & 1u) != 0);
                }
                else
                {
                    v34 = false;
                }

                v32 |= static_cast<unsigned short>(static_cast<unsigned long long>(v34) << v33);
            }

            bool v35;
            double v36;
            unsigned v37;
            if (input.m_first.m_history.m_packet.m_value.m_change.m_present)
            {
                v35 = input.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_present;
                v36 = input.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_phase;
                v37 = input.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_direction;
            }
            else
            {
                v35 = false;
                v36 = double{};
                v37 = unsigned{};
            }

            double v38;
            unsigned v39;
            if (v35)
            {
                v38 = v36;
                v39 = v37;
            }
            else
            {
                v38 = 0.0;
                v39 = 0u;
            }

            bool v40;
            double v41;
            unsigned v42;
            if (input.m_first.m_history.m_packet.m_value.m_change.m_present)
            {
                v40 = input.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_present;
                v41 = input.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_phase;
                v42 = input.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_direction;
            }
            else
            {
                v40 = false;
                v41 = double{};
                v42 = unsigned{};
            }

            double v43;
            unsigned v44;
            if (v40)
            {
                v43 = v41;
                v44 = v42;
            }
            else
            {
                v43 = 0.0;
                v44 = 0u;
            }

            bool v45;
            double v46;
            unsigned v47;
            if (input.m_first.m_history.m_packet.m_value.m_change.m_present)
            {
                v45 = input.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_present;
                v46 = input.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_phase;
                v47 = input.m_first.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_direction;
            }
            else
            {
                v45 = false;
                v46 = double{};
                v47 = unsigned{};
            }

            double v48;
            unsigned v49;
            if (v45)
            {
                v48 = v46;
                v49 = v47;
            }
            else
            {
                v48 = 0.0;
                v49 = 0u;
            }

            bool v50;
            if (input.m_first.m_history.m_packet.m_value.m_change.m_present)
            {
                v50 = input.m_first.m_history.m_packet.m_value.m_change.m_value.m_started;
            }
            else
            {
                v50 = false;
            }

            const size_t v51 = (static_cast<size_t>(input.m_first.m_history.m_voice) / static_cast<size_t>(3));
            const size_t v52 = (static_cast<size_t>(input.m_first.m_history.m_voice) % static_cast<size_t>(3));
            std::array<std::tuple<bool, std::tuple<double, unsigned>>, 3> v53;
            std::get<0>(v53[0]) = v35;
            std::get<0>(std::get<1>(v53[0])) = v38;
            std::get<1>(std::get<1>(v53[0])) = v39;
            std::get<0>(v53[1]) = v40;
            std::get<0>(std::get<1>(v53[1])) = v43;
            std::get<1>(std::get<1>(v53[1])) = v44;
            std::get<0>(v53[2]) = v45;
            std::get<0>(std::get<1>(v53[2])) = v48;
            std::get<1>(std::get<1>(v53[2])) = v49;
            bool v54;
            if (input.m_first.m_history.m_packet.m_value.m_change.m_present)
            {
                v54 = std::get<0>(v53[v51]);
            }
            else
            {
                v54 = false;
            }

            bool v57;
            if (v54)
            {
                const bool v55 = (std::get<1>(std::get<1>(v53[v51])) == 0u);
                bool v56;
                if (v55)
                {
                    v56 = true;
                }
                else
                {
                    v56 = false;
                }

                v57 = v56;
            }
            else
            {
                v57 = false;
            }

            bool v60;
            if (v54)
            {
                const bool v58 = (std::get<1>(std::get<1>(v53[v51])) == 1u);
                bool v59;
                if (v58)
                {
                    v59 = true;
                }
                else
                {
                    v59 = false;
                }

                v60 = v59;
            }
            else
            {
                v60 = false;
            }

            bool v61;
            if (v60)
            {
                v61 = ((((v32) >> input.m_first.m_history.m_voice) & 1u) != 0);
            }
            else
            {
                v61 = false;
            }

            bool v62;
            if (input.m_first.m_history.m_packet.m_value.m_change.m_present)
            {
                v62 = v50;
            }
            else
            {
                v62 = false;
            }

            AHDHistoryPlayback::Output v63;
            {
                AHDHistoryPlayback::Input v64;
                v64.m_settings.m_attackIncrement = input.m_first.m_history.m_settings.m_attackIncrement;
                v64.m_settings.m_holdLoops = input.m_first.m_history.m_settings.m_holdLoops;
                v64.m_settings.m_decayIncrement = input.m_first.m_history.m_settings.m_decayIncrement;
                v64.m_settings.m_releaseFactor = input.m_first.m_history.m_settings.m_releaseFactor;
                v64.m_deltas.m_deltaPhase = input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_deltas.m_deltaPhase;
                v64.m_deltas.m_releaseDelta = input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_deltas.m_releaseDelta;
                v64.m_holdFactor = input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_events.m_holdFactor;
                v64.m_forwardCrossing = v57;
                v64.m_backwardCrossing = v60;
                v64.m_trigger = ((((input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_events.m_trigger) >> v52) & 1u) != 0);
                v64.m_reverseTrigger = v61;
                v64.m_releaseRequested = ((((input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_events.m_release) >> v52) & 1u) != 0);
                v64.m_subsampleTrigger = input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_events.m_subsampleTrigger;
                v64.m_edgePhase = std::get<0>(std::get<1>(v53[v51]));
                v64.m_phase = input.m_first.m_history.m_packet.m_value.m_controls.m_phase;
                v64.m_transportRunning = input.m_first.m_history.m_packet.m_value.m_controls.m_transportRunning;
                v64.m_started = v62;
                v64.m_turnaroundPhase.m_present = input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_turnaroundPhase.m_present;
                v64.m_turnaroundPhase.m_value = input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_turnaroundPhase.m_value;
                v63 = AHDHistoryPlayback::Process(state.m_processor.m_core.m_historyVoices[0], v64);
            }
            const double v65 = v63.m_level;
            state.m_processor.m_core.m_localVoices[0].m_standalone.m_rawOutput = v65;
            v85 = v63.m_level;
            v86 = v63.m_idle;
            v87 = v63.m_releasing;
        }
        else
        {
            const bool v66 = (state.m_processor.m_core.m_localVoices[0].m_observation.m_stage == 0);
            bool v67;
            if (v66)
            {
                v67 = true;
            }
            else
            {
                v67 = false;
            }

            const bool v68 = !v67;
            const double v72 = state.m_processor.m_core.m_localVoices[0].m_standalone.m_rawOutput;
            const bool v75 = state.m_processor.m_core.m_localVoices[0].m_standalone.m_armed;
            bool v76;
            if (v68)
            {
                v76 = true;
            }
            else
            {
                v76 = v75;
            }

            bool v77;
            if (v76)
            {
                v77 = true;
            }
            else
            {
                v77 = input.m_first.m_standalone.m_value.m_trigger;
            }

            const bool v78 = (v77 == true);
            double v82;
            bool v83;
            bool v84;
            if (v78)
            {
                AHDProcess::Input v79;
                v79.m_deltaPhase = input.m_first.m_standalone.m_value.m_deltaPhase;
                v79.m_releaseDelta = input.m_first.m_standalone.m_value.m_releaseDelta;
                v79.m_holdFactor = input.m_first.m_standalone.m_value.m_holdFactor;
                v79.m_attackIncrement = input.m_first.m_standalone.m_value.m_attackIncrement;
                v79.m_holdLoops = input.m_first.m_standalone.m_value.m_holdLoops;
                v79.m_decayIncrement = input.m_first.m_standalone.m_value.m_decayIncrement;
                v79.m_releaseFactor = input.m_first.m_standalone.m_value.m_releaseFactor;
                v79.m_trigger = input.m_first.m_standalone.m_value.m_trigger;
                v79.m_releaseRequested = input.m_first.m_standalone.m_value.m_releaseRequested;
                [[maybe_unused]] const auto v80 = AHDProcess::Process(state.m_processor.m_core.m_localVoices[0].m_standalone, v79);
                const double v81 = state.m_processor.m_core.m_localVoices[0].m_standalone.m_rawOutput;
                v82 = v81;
                v83 = v80.m_idle;
                v84 = v80.m_releasing;
            }
            else
            {
                v82 = v72;
                v83 = true;
                v84 = false;
            }

            v85 = v82;
            v86 = v83;
            v87 = v84;
        }

        const double v88 = static_cast<double>(v30);
        const double v89 = (v85 * v88);
        const bool v90 = (input.m_first.m_positivePolarity == true);
        double v94;
        if (v90)
        {
            v94 = v89;
        }
        else
        {
            const double v91 = static_cast<double>(v30);
            const double v92 = (1.0 - v91);
            const double v93 = (v92 + v89);
            v94 = v93;
        }

        const float v95 = static_cast<float>(v94);
        const size_t v96 = state.m_processor.m_core.m_localVoices[0].m_observation.m_stage;
        const bool v97 = (v86 == true);
        size_t v100;
        if (v97)
        {
            v100 = 0;
        }
        else
        {
            const bool v98 = (v87 == true);
            size_t v99;
            if (v98)
            {
                v99 = 2;
            }
            else
            {
                v99 = 1;
            }

            v100 = v99;
        }

        const bool v101 = (v96 == v100);
        bool v102;
        if (v101)
        {
            v102 = true;
        }
        else
        {
            v102 = false;
        }

        const bool v103 = !v102;
        const bool v104 = (input.m_first.m_useHistory == true);
        bool v107;
        [[maybe_unused]] bool v108;
        if (v104)
        {
            const size_t v105 = (static_cast<size_t>(input.m_first.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v106 = (static_cast<size_t>(input.m_first.m_history.m_voice) / static_cast<size_t>(3));
            v107 = ((((input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v106].m_events.m_trigger) >> v105) & 1u) != 0);
            v108 = input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v106].m_events.m_voiceCellCrossed;
        }
        else
        {
            v107 = input.m_first.m_standalone.m_value.m_trigger;
            v108 = input.m_first.m_standaloneCrossed;
        }

        const bool v109 = (input.m_first.m_useHistory == true);
        [[maybe_unused]] bool v112;
        bool v113;
        if (v109)
        {
            const size_t v110 = (static_cast<size_t>(input.m_first.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v111 = (static_cast<size_t>(input.m_first.m_history.m_voice) / static_cast<size_t>(3));
            v112 = ((((input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v111].m_events.m_trigger) >> v110) & 1u) != 0);
            v113 = input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v111].m_events.m_voiceCellCrossed;
        }
        else
        {
            v112 = input.m_first.m_standalone.m_value.m_trigger;
            v113 = input.m_first.m_standaloneCrossed;
        }

        bool v119;
        if (input.m_first.m_muting.m_enabled)
        {
            const bool v114 = (input.m_first.m_useHistory == true);
            bool v117;
            [[maybe_unused]] bool v118;
            if (v114)
            {
                const size_t v115 = (static_cast<size_t>(input.m_first.m_history.m_voice) % static_cast<size_t>(3));
                const size_t v116 = (static_cast<size_t>(input.m_first.m_history.m_voice) / static_cast<size_t>(3));
                v117 = ((((input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v116].m_events.m_trigger) >> v115) & 1u) != 0);
                v118 = input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v116].m_events.m_voiceCellCrossed;
            }
            else
            {
                v117 = input.m_first.m_standalone.m_value.m_trigger;
                v118 = input.m_first.m_standaloneCrossed;
            }

            v119 = v117;
        }
        else
        {
            v119 = false;
        }

        bool v123;
        if (v119)
        {
            const bool v120 = (v96 == 0);
            bool v121;
            if (v120)
            {
                v121 = true;
            }
            else
            {
                v121 = false;
            }

            const bool v122 = !v121;
            v123 = v122;
        }
        else
        {
            v123 = false;
        }

        const bool v124 = (input.m_first.m_useHistory == true);
        [[maybe_unused]] bool v127;
        bool v128;
        if (v124)
        {
            const size_t v125 = (static_cast<size_t>(input.m_first.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v126 = (static_cast<size_t>(input.m_first.m_history.m_voice) / static_cast<size_t>(3));
            v127 = ((((input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v126].m_events.m_trigger) >> v125) & 1u) != 0);
            v128 = input.m_first.m_history.m_packet.m_value.m_controls.m_ahd[v126].m_events.m_voiceCellCrossed;
        }
        else
        {
            v127 = input.m_first.m_standalone.m_value.m_trigger;
            v128 = input.m_first.m_standaloneCrossed;
        }

        bool v129;
        if (v128)
        {
            v129 = v86;
        }
        else
        {
            v129 = false;
        }

        state.m_processor.m_core.m_localVoices[0].m_observation.m_stage = v100;
        state.m_processor.m_core.m_localVoices[0].m_observation.m_changed = v103;
        state.m_processor.m_core.m_localVoices[0].m_observation.m_triggered = v107;
        state.m_processor.m_core.m_localVoices[0].m_observation.m_voiceCellCrossed = v113;
        state.m_processor.m_core.m_localVoices[0].m_observation.m_endBeforeTrigger = v123;
        state.m_processor.m_core.m_localVoices[0].m_observation.m_endAfterCrossing = v129;
        state.m_processor.m_core.m_localVoices[0].m_observation.m_amplitude = v30;
        const double v130 = state.m_processor.m_core.m_localVoices[1].m_mutingLevel;
        const bool v131 = (input.m_second.m_muting.m_enabled == true);
        float v155;
        if (v131)
        {
            const bool v132 = (input.m_second.m_muting.m_phaseDelta < 0.0);
            double v134;
            if (v132)
            {
                const double v133 = (-input.m_second.m_muting.m_phaseDelta);
                v134 = v133;
            }
            else
            {
                v134 = input.m_second.m_muting.m_phaseDelta;
            }

            const bool v135 = (input.m_second.m_muting.m_gate == true);
            double v152;
            if (v135)
            {
                const double v136 = static_cast<double>(input.m_second.m_mutingAttack);
                const double v137 = (v134 * v136);
                const double v138 = (v130 + v137);
                const bool v139 = (v138 < 1.0);
                double v143;
                if (v139)
                {
                    const double v140 = static_cast<double>(input.m_second.m_mutingAttack);
                    const double v141 = (v134 * v140);
                    const double v142 = (v130 + v141);
                    v143 = v142;
                }
                else
                {
                    v143 = 1.0;
                }

                v152 = v143;
            }
            else
            {
                const double v144 = static_cast<double>(input.m_second.m_mutingDecay);
                const double v145 = (v134 * v144);
                const double v146 = (v130 - v145);
                const bool v147 = (0.0 < v146);
                double v151;
                if (v147)
                {
                    const double v148 = static_cast<double>(input.m_second.m_mutingDecay);
                    const double v149 = (v134 * v148);
                    const double v150 = (v130 - v149);
                    v151 = v150;
                }
                else
                {
                    v151 = 0.0;
                }

                v152 = v151;
            }

            state.m_processor.m_core.m_localVoices[1].m_mutingLevel = v152;
            const float v153 = static_cast<float>(v152);
            v155 = v153;
        }
        else
        {
            const float v154 = static_cast<float>(v130);
            v155 = v154;
        }

        const bool v156 = (input.m_second.m_muting.m_enabled == true);
        float v160;
        if (v156)
        {
            const float v157 = (1.0f - input.m_second.m_amplitude);
            const float v158 = (v157 * v155);
            const float v159 = (1.0f - v158);
            v160 = v159;
        }
        else
        {
            v160 = input.m_second.m_amplitude;
        }

        const bool v161 = (input.m_second.m_useHistory == true);
        double v215;
        bool v216;
        bool v217;
        if (v161)
        {
            unsigned short v162{};
            for (std::size_t v163 = 0; v163 < 9; ++v163)
            {
                bool v164;
                if (input.m_second.m_history.m_packet.m_value.m_change.m_present)
                {
                    v164 = ((((input.m_second.m_history.m_packet.m_value.m_change.m_value.m_noteStarted) >> v163) & 1u) != 0);
                }
                else
                {
                    v164 = false;
                }

                v162 |= static_cast<unsigned short>(static_cast<unsigned long long>(v164) << v163);
            }

            bool v165;
            double v166;
            unsigned v167;
            if (input.m_second.m_history.m_packet.m_value.m_change.m_present)
            {
                v165 = input.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_present;
                v166 = input.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_phase;
                v167 = input.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_direction;
            }
            else
            {
                v165 = false;
                v166 = double{};
                v167 = unsigned{};
            }

            double v168;
            unsigned v169;
            if (v165)
            {
                v168 = v166;
                v169 = v167;
            }
            else
            {
                v168 = 0.0;
                v169 = 0u;
            }

            bool v170;
            double v171;
            unsigned v172;
            if (input.m_second.m_history.m_packet.m_value.m_change.m_present)
            {
                v170 = input.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_present;
                v171 = input.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_phase;
                v172 = input.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_direction;
            }
            else
            {
                v170 = false;
                v171 = double{};
                v172 = unsigned{};
            }

            double v173;
            unsigned v174;
            if (v170)
            {
                v173 = v171;
                v174 = v172;
            }
            else
            {
                v173 = 0.0;
                v174 = 0u;
            }

            bool v175;
            double v176;
            unsigned v177;
            if (input.m_second.m_history.m_packet.m_value.m_change.m_present)
            {
                v175 = input.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_present;
                v176 = input.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_phase;
                v177 = input.m_second.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_direction;
            }
            else
            {
                v175 = false;
                v176 = double{};
                v177 = unsigned{};
            }

            double v178;
            unsigned v179;
            if (v175)
            {
                v178 = v176;
                v179 = v177;
            }
            else
            {
                v178 = 0.0;
                v179 = 0u;
            }

            bool v180;
            if (input.m_second.m_history.m_packet.m_value.m_change.m_present)
            {
                v180 = input.m_second.m_history.m_packet.m_value.m_change.m_value.m_started;
            }
            else
            {
                v180 = false;
            }

            const size_t v181 = (static_cast<size_t>(input.m_second.m_history.m_voice) / static_cast<size_t>(3));
            const size_t v182 = (static_cast<size_t>(input.m_second.m_history.m_voice) % static_cast<size_t>(3));
            std::array<std::tuple<bool, std::tuple<double, unsigned>>, 3> v183;
            std::get<0>(v183[0]) = v165;
            std::get<0>(std::get<1>(v183[0])) = v168;
            std::get<1>(std::get<1>(v183[0])) = v169;
            std::get<0>(v183[1]) = v170;
            std::get<0>(std::get<1>(v183[1])) = v173;
            std::get<1>(std::get<1>(v183[1])) = v174;
            std::get<0>(v183[2]) = v175;
            std::get<0>(std::get<1>(v183[2])) = v178;
            std::get<1>(std::get<1>(v183[2])) = v179;
            bool v184;
            if (input.m_second.m_history.m_packet.m_value.m_change.m_present)
            {
                v184 = std::get<0>(v183[v181]);
            }
            else
            {
                v184 = false;
            }

            bool v187;
            if (v184)
            {
                const bool v185 = (std::get<1>(std::get<1>(v183[v181])) == 0u);
                bool v186;
                if (v185)
                {
                    v186 = true;
                }
                else
                {
                    v186 = false;
                }

                v187 = v186;
            }
            else
            {
                v187 = false;
            }

            bool v190;
            if (v184)
            {
                const bool v188 = (std::get<1>(std::get<1>(v183[v181])) == 1u);
                bool v189;
                if (v188)
                {
                    v189 = true;
                }
                else
                {
                    v189 = false;
                }

                v190 = v189;
            }
            else
            {
                v190 = false;
            }

            bool v191;
            if (v190)
            {
                v191 = ((((v162) >> input.m_second.m_history.m_voice) & 1u) != 0);
            }
            else
            {
                v191 = false;
            }

            bool v192;
            if (input.m_second.m_history.m_packet.m_value.m_change.m_present)
            {
                v192 = v180;
            }
            else
            {
                v192 = false;
            }

            AHDHistoryPlayback::Output v193;
            {
                AHDHistoryPlayback::Input v194;
                v194.m_settings.m_attackIncrement = input.m_second.m_history.m_settings.m_attackIncrement;
                v194.m_settings.m_holdLoops = input.m_second.m_history.m_settings.m_holdLoops;
                v194.m_settings.m_decayIncrement = input.m_second.m_history.m_settings.m_decayIncrement;
                v194.m_settings.m_releaseFactor = input.m_second.m_history.m_settings.m_releaseFactor;
                v194.m_deltas.m_deltaPhase = input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v181].m_deltas.m_deltaPhase;
                v194.m_deltas.m_releaseDelta = input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v181].m_deltas.m_releaseDelta;
                v194.m_holdFactor = input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v181].m_events.m_holdFactor;
                v194.m_forwardCrossing = v187;
                v194.m_backwardCrossing = v190;
                v194.m_trigger = ((((input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v181].m_events.m_trigger) >> v182) & 1u) != 0);
                v194.m_reverseTrigger = v191;
                v194.m_releaseRequested = ((((input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v181].m_events.m_release) >> v182) & 1u) != 0);
                v194.m_subsampleTrigger = input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v181].m_events.m_subsampleTrigger;
                v194.m_edgePhase = std::get<0>(std::get<1>(v183[v181]));
                v194.m_phase = input.m_second.m_history.m_packet.m_value.m_controls.m_phase;
                v194.m_transportRunning = input.m_second.m_history.m_packet.m_value.m_controls.m_transportRunning;
                v194.m_started = v192;
                v194.m_turnaroundPhase.m_present = input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v181].m_turnaroundPhase.m_present;
                v194.m_turnaroundPhase.m_value = input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v181].m_turnaroundPhase.m_value;
                v193 = AHDHistoryPlayback::Process(state.m_processor.m_core.m_historyVoices[1], v194);
            }
            const double v195 = v193.m_level;
            state.m_processor.m_core.m_localVoices[1].m_standalone.m_rawOutput = v195;
            v215 = v193.m_level;
            v216 = v193.m_idle;
            v217 = v193.m_releasing;
        }
        else
        {
            const bool v196 = (state.m_processor.m_core.m_localVoices[1].m_observation.m_stage == 0);
            bool v197;
            if (v196)
            {
                v197 = true;
            }
            else
            {
                v197 = false;
            }

            const bool v198 = !v197;
            const double v202 = state.m_processor.m_core.m_localVoices[1].m_standalone.m_rawOutput;
            const bool v205 = state.m_processor.m_core.m_localVoices[1].m_standalone.m_armed;
            bool v206;
            if (v198)
            {
                v206 = true;
            }
            else
            {
                v206 = v205;
            }

            bool v207;
            if (v206)
            {
                v207 = true;
            }
            else
            {
                v207 = input.m_second.m_standalone.m_value.m_trigger;
            }

            const bool v208 = (v207 == true);
            double v212;
            bool v213;
            bool v214;
            if (v208)
            {
                AHDProcess::Input v209;
                v209.m_deltaPhase = input.m_second.m_standalone.m_value.m_deltaPhase;
                v209.m_releaseDelta = input.m_second.m_standalone.m_value.m_releaseDelta;
                v209.m_holdFactor = input.m_second.m_standalone.m_value.m_holdFactor;
                v209.m_attackIncrement = input.m_second.m_standalone.m_value.m_attackIncrement;
                v209.m_holdLoops = input.m_second.m_standalone.m_value.m_holdLoops;
                v209.m_decayIncrement = input.m_second.m_standalone.m_value.m_decayIncrement;
                v209.m_releaseFactor = input.m_second.m_standalone.m_value.m_releaseFactor;
                v209.m_trigger = input.m_second.m_standalone.m_value.m_trigger;
                v209.m_releaseRequested = input.m_second.m_standalone.m_value.m_releaseRequested;
                [[maybe_unused]] const auto v210 = AHDProcess::Process(state.m_processor.m_core.m_localVoices[1].m_standalone, v209);
                const double v211 = state.m_processor.m_core.m_localVoices[1].m_standalone.m_rawOutput;
                v212 = v211;
                v213 = v210.m_idle;
                v214 = v210.m_releasing;
            }
            else
            {
                v212 = v202;
                v213 = true;
                v214 = false;
            }

            v215 = v212;
            v216 = v213;
            v217 = v214;
        }

        const double v218 = static_cast<double>(v160);
        const double v219 = (v215 * v218);
        const bool v220 = (input.m_second.m_positivePolarity == true);
        double v224;
        if (v220)
        {
            v224 = v219;
        }
        else
        {
            const double v221 = static_cast<double>(v160);
            const double v222 = (1.0 - v221);
            const double v223 = (v222 + v219);
            v224 = v223;
        }

        const float v225 = static_cast<float>(v224);
        const size_t v226 = state.m_processor.m_core.m_localVoices[1].m_observation.m_stage;
        const bool v227 = (v216 == true);
        size_t v230;
        if (v227)
        {
            v230 = 0;
        }
        else
        {
            const bool v228 = (v217 == true);
            size_t v229;
            if (v228)
            {
                v229 = 2;
            }
            else
            {
                v229 = 1;
            }

            v230 = v229;
        }

        const bool v231 = (v226 == v230);
        bool v232;
        if (v231)
        {
            v232 = true;
        }
        else
        {
            v232 = false;
        }

        const bool v233 = !v232;
        const bool v234 = (input.m_second.m_useHistory == true);
        bool v237;
        [[maybe_unused]] bool v238;
        if (v234)
        {
            const size_t v235 = (static_cast<size_t>(input.m_second.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v236 = (static_cast<size_t>(input.m_second.m_history.m_voice) / static_cast<size_t>(3));
            v237 = ((((input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v236].m_events.m_trigger) >> v235) & 1u) != 0);
            v238 = input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v236].m_events.m_voiceCellCrossed;
        }
        else
        {
            v237 = input.m_second.m_standalone.m_value.m_trigger;
            v238 = input.m_second.m_standaloneCrossed;
        }

        const bool v239 = (input.m_second.m_useHistory == true);
        [[maybe_unused]] bool v242;
        bool v243;
        if (v239)
        {
            const size_t v240 = (static_cast<size_t>(input.m_second.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v241 = (static_cast<size_t>(input.m_second.m_history.m_voice) / static_cast<size_t>(3));
            v242 = ((((input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v241].m_events.m_trigger) >> v240) & 1u) != 0);
            v243 = input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v241].m_events.m_voiceCellCrossed;
        }
        else
        {
            v242 = input.m_second.m_standalone.m_value.m_trigger;
            v243 = input.m_second.m_standaloneCrossed;
        }

        bool v249;
        if (input.m_second.m_muting.m_enabled)
        {
            const bool v244 = (input.m_second.m_useHistory == true);
            bool v247;
            [[maybe_unused]] bool v248;
            if (v244)
            {
                const size_t v245 = (static_cast<size_t>(input.m_second.m_history.m_voice) % static_cast<size_t>(3));
                const size_t v246 = (static_cast<size_t>(input.m_second.m_history.m_voice) / static_cast<size_t>(3));
                v247 = ((((input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v246].m_events.m_trigger) >> v245) & 1u) != 0);
                v248 = input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v246].m_events.m_voiceCellCrossed;
            }
            else
            {
                v247 = input.m_second.m_standalone.m_value.m_trigger;
                v248 = input.m_second.m_standaloneCrossed;
            }

            v249 = v247;
        }
        else
        {
            v249 = false;
        }

        bool v253;
        if (v249)
        {
            const bool v250 = (v226 == 0);
            bool v251;
            if (v250)
            {
                v251 = true;
            }
            else
            {
                v251 = false;
            }

            const bool v252 = !v251;
            v253 = v252;
        }
        else
        {
            v253 = false;
        }

        const bool v254 = (input.m_second.m_useHistory == true);
        [[maybe_unused]] bool v257;
        bool v258;
        if (v254)
        {
            const size_t v255 = (static_cast<size_t>(input.m_second.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v256 = (static_cast<size_t>(input.m_second.m_history.m_voice) / static_cast<size_t>(3));
            v257 = ((((input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v256].m_events.m_trigger) >> v255) & 1u) != 0);
            v258 = input.m_second.m_history.m_packet.m_value.m_controls.m_ahd[v256].m_events.m_voiceCellCrossed;
        }
        else
        {
            v257 = input.m_second.m_standalone.m_value.m_trigger;
            v258 = input.m_second.m_standaloneCrossed;
        }

        bool v259;
        if (v258)
        {
            v259 = v216;
        }
        else
        {
            v259 = false;
        }

        state.m_processor.m_core.m_localVoices[1].m_observation.m_stage = v230;
        state.m_processor.m_core.m_localVoices[1].m_observation.m_changed = v233;
        state.m_processor.m_core.m_localVoices[1].m_observation.m_triggered = v237;
        state.m_processor.m_core.m_localVoices[1].m_observation.m_voiceCellCrossed = v243;
        state.m_processor.m_core.m_localVoices[1].m_observation.m_endBeforeTrigger = v253;
        state.m_processor.m_core.m_localVoices[1].m_observation.m_endAfterCrossing = v259;
        state.m_processor.m_core.m_localVoices[1].m_observation.m_amplitude = v160;
        const double v260 = state.m_processor.m_core.m_localVoices[2].m_mutingLevel;
        const bool v261 = (input.m_third.m_muting.m_enabled == true);
        float v285;
        if (v261)
        {
            const bool v262 = (input.m_third.m_muting.m_phaseDelta < 0.0);
            double v264;
            if (v262)
            {
                const double v263 = (-input.m_third.m_muting.m_phaseDelta);
                v264 = v263;
            }
            else
            {
                v264 = input.m_third.m_muting.m_phaseDelta;
            }

            const bool v265 = (input.m_third.m_muting.m_gate == true);
            double v282;
            if (v265)
            {
                const double v266 = static_cast<double>(input.m_third.m_mutingAttack);
                const double v267 = (v264 * v266);
                const double v268 = (v260 + v267);
                const bool v269 = (v268 < 1.0);
                double v273;
                if (v269)
                {
                    const double v270 = static_cast<double>(input.m_third.m_mutingAttack);
                    const double v271 = (v264 * v270);
                    const double v272 = (v260 + v271);
                    v273 = v272;
                }
                else
                {
                    v273 = 1.0;
                }

                v282 = v273;
            }
            else
            {
                const double v274 = static_cast<double>(input.m_third.m_mutingDecay);
                const double v275 = (v264 * v274);
                const double v276 = (v260 - v275);
                const bool v277 = (0.0 < v276);
                double v281;
                if (v277)
                {
                    const double v278 = static_cast<double>(input.m_third.m_mutingDecay);
                    const double v279 = (v264 * v278);
                    const double v280 = (v260 - v279);
                    v281 = v280;
                }
                else
                {
                    v281 = 0.0;
                }

                v282 = v281;
            }

            state.m_processor.m_core.m_localVoices[2].m_mutingLevel = v282;
            const float v283 = static_cast<float>(v282);
            v285 = v283;
        }
        else
        {
            const float v284 = static_cast<float>(v260);
            v285 = v284;
        }

        const bool v286 = (input.m_third.m_muting.m_enabled == true);
        float v290;
        if (v286)
        {
            const float v287 = (1.0f - input.m_third.m_amplitude);
            const float v288 = (v287 * v285);
            const float v289 = (1.0f - v288);
            v290 = v289;
        }
        else
        {
            v290 = input.m_third.m_amplitude;
        }

        const bool v291 = (input.m_third.m_useHistory == true);
        double v345;
        bool v346;
        bool v347;
        if (v291)
        {
            unsigned short v292{};
            for (std::size_t v293 = 0; v293 < 9; ++v293)
            {
                bool v294;
                if (input.m_third.m_history.m_packet.m_value.m_change.m_present)
                {
                    v294 = ((((input.m_third.m_history.m_packet.m_value.m_change.m_value.m_noteStarted) >> v293) & 1u) != 0);
                }
                else
                {
                    v294 = false;
                }

                v292 |= static_cast<unsigned short>(static_cast<unsigned long long>(v294) << v293);
            }

            bool v295;
            double v296;
            unsigned v297;
            if (input.m_third.m_history.m_packet.m_value.m_change.m_present)
            {
                v295 = input.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_present;
                v296 = input.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_phase;
                v297 = input.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_direction;
            }
            else
            {
                v295 = false;
                v296 = double{};
                v297 = unsigned{};
            }

            double v298;
            unsigned v299;
            if (v295)
            {
                v298 = v296;
                v299 = v297;
            }
            else
            {
                v298 = 0.0;
                v299 = 0u;
            }

            bool v300;
            double v301;
            unsigned v302;
            if (input.m_third.m_history.m_packet.m_value.m_change.m_present)
            {
                v300 = input.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_present;
                v301 = input.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_phase;
                v302 = input.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_direction;
            }
            else
            {
                v300 = false;
                v301 = double{};
                v302 = unsigned{};
            }

            double v303;
            unsigned v304;
            if (v300)
            {
                v303 = v301;
                v304 = v302;
            }
            else
            {
                v303 = 0.0;
                v304 = 0u;
            }

            bool v305;
            double v306;
            unsigned v307;
            if (input.m_third.m_history.m_packet.m_value.m_change.m_present)
            {
                v305 = input.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_present;
                v306 = input.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_phase;
                v307 = input.m_third.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_direction;
            }
            else
            {
                v305 = false;
                v306 = double{};
                v307 = unsigned{};
            }

            double v308;
            unsigned v309;
            if (v305)
            {
                v308 = v306;
                v309 = v307;
            }
            else
            {
                v308 = 0.0;
                v309 = 0u;
            }

            bool v310;
            if (input.m_third.m_history.m_packet.m_value.m_change.m_present)
            {
                v310 = input.m_third.m_history.m_packet.m_value.m_change.m_value.m_started;
            }
            else
            {
                v310 = false;
            }

            const size_t v311 = (static_cast<size_t>(input.m_third.m_history.m_voice) / static_cast<size_t>(3));
            const size_t v312 = (static_cast<size_t>(input.m_third.m_history.m_voice) % static_cast<size_t>(3));
            std::array<std::tuple<bool, std::tuple<double, unsigned>>, 3> v313;
            std::get<0>(v313[0]) = v295;
            std::get<0>(std::get<1>(v313[0])) = v298;
            std::get<1>(std::get<1>(v313[0])) = v299;
            std::get<0>(v313[1]) = v300;
            std::get<0>(std::get<1>(v313[1])) = v303;
            std::get<1>(std::get<1>(v313[1])) = v304;
            std::get<0>(v313[2]) = v305;
            std::get<0>(std::get<1>(v313[2])) = v308;
            std::get<1>(std::get<1>(v313[2])) = v309;
            bool v314;
            if (input.m_third.m_history.m_packet.m_value.m_change.m_present)
            {
                v314 = std::get<0>(v313[v311]);
            }
            else
            {
                v314 = false;
            }

            bool v317;
            if (v314)
            {
                const bool v315 = (std::get<1>(std::get<1>(v313[v311])) == 0u);
                bool v316;
                if (v315)
                {
                    v316 = true;
                }
                else
                {
                    v316 = false;
                }

                v317 = v316;
            }
            else
            {
                v317 = false;
            }

            bool v320;
            if (v314)
            {
                const bool v318 = (std::get<1>(std::get<1>(v313[v311])) == 1u);
                bool v319;
                if (v318)
                {
                    v319 = true;
                }
                else
                {
                    v319 = false;
                }

                v320 = v319;
            }
            else
            {
                v320 = false;
            }

            bool v321;
            if (v320)
            {
                v321 = ((((v292) >> input.m_third.m_history.m_voice) & 1u) != 0);
            }
            else
            {
                v321 = false;
            }

            bool v322;
            if (input.m_third.m_history.m_packet.m_value.m_change.m_present)
            {
                v322 = v310;
            }
            else
            {
                v322 = false;
            }

            AHDHistoryPlayback::Output v323;
            {
                AHDHistoryPlayback::Input v324;
                v324.m_settings.m_attackIncrement = input.m_third.m_history.m_settings.m_attackIncrement;
                v324.m_settings.m_holdLoops = input.m_third.m_history.m_settings.m_holdLoops;
                v324.m_settings.m_decayIncrement = input.m_third.m_history.m_settings.m_decayIncrement;
                v324.m_settings.m_releaseFactor = input.m_third.m_history.m_settings.m_releaseFactor;
                v324.m_deltas.m_deltaPhase = input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v311].m_deltas.m_deltaPhase;
                v324.m_deltas.m_releaseDelta = input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v311].m_deltas.m_releaseDelta;
                v324.m_holdFactor = input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v311].m_events.m_holdFactor;
                v324.m_forwardCrossing = v317;
                v324.m_backwardCrossing = v320;
                v324.m_trigger = ((((input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v311].m_events.m_trigger) >> v312) & 1u) != 0);
                v324.m_reverseTrigger = v321;
                v324.m_releaseRequested = ((((input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v311].m_events.m_release) >> v312) & 1u) != 0);
                v324.m_subsampleTrigger = input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v311].m_events.m_subsampleTrigger;
                v324.m_edgePhase = std::get<0>(std::get<1>(v313[v311]));
                v324.m_phase = input.m_third.m_history.m_packet.m_value.m_controls.m_phase;
                v324.m_transportRunning = input.m_third.m_history.m_packet.m_value.m_controls.m_transportRunning;
                v324.m_started = v322;
                v324.m_turnaroundPhase.m_present = input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v311].m_turnaroundPhase.m_present;
                v324.m_turnaroundPhase.m_value = input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v311].m_turnaroundPhase.m_value;
                v323 = AHDHistoryPlayback::Process(state.m_processor.m_core.m_historyVoices[2], v324);
            }
            const double v325 = v323.m_level;
            state.m_processor.m_core.m_localVoices[2].m_standalone.m_rawOutput = v325;
            v345 = v323.m_level;
            v346 = v323.m_idle;
            v347 = v323.m_releasing;
        }
        else
        {
            const bool v326 = (state.m_processor.m_core.m_localVoices[2].m_observation.m_stage == 0);
            bool v327;
            if (v326)
            {
                v327 = true;
            }
            else
            {
                v327 = false;
            }

            const bool v328 = !v327;
            const double v332 = state.m_processor.m_core.m_localVoices[2].m_standalone.m_rawOutput;
            const bool v335 = state.m_processor.m_core.m_localVoices[2].m_standalone.m_armed;
            bool v336;
            if (v328)
            {
                v336 = true;
            }
            else
            {
                v336 = v335;
            }

            bool v337;
            if (v336)
            {
                v337 = true;
            }
            else
            {
                v337 = input.m_third.m_standalone.m_value.m_trigger;
            }

            const bool v338 = (v337 == true);
            double v342;
            bool v343;
            bool v344;
            if (v338)
            {
                AHDProcess::Input v339;
                v339.m_deltaPhase = input.m_third.m_standalone.m_value.m_deltaPhase;
                v339.m_releaseDelta = input.m_third.m_standalone.m_value.m_releaseDelta;
                v339.m_holdFactor = input.m_third.m_standalone.m_value.m_holdFactor;
                v339.m_attackIncrement = input.m_third.m_standalone.m_value.m_attackIncrement;
                v339.m_holdLoops = input.m_third.m_standalone.m_value.m_holdLoops;
                v339.m_decayIncrement = input.m_third.m_standalone.m_value.m_decayIncrement;
                v339.m_releaseFactor = input.m_third.m_standalone.m_value.m_releaseFactor;
                v339.m_trigger = input.m_third.m_standalone.m_value.m_trigger;
                v339.m_releaseRequested = input.m_third.m_standalone.m_value.m_releaseRequested;
                [[maybe_unused]] const auto v340 = AHDProcess::Process(state.m_processor.m_core.m_localVoices[2].m_standalone, v339);
                const double v341 = state.m_processor.m_core.m_localVoices[2].m_standalone.m_rawOutput;
                v342 = v341;
                v343 = v340.m_idle;
                v344 = v340.m_releasing;
            }
            else
            {
                v342 = v332;
                v343 = true;
                v344 = false;
            }

            v345 = v342;
            v346 = v343;
            v347 = v344;
        }

        const double v348 = static_cast<double>(v290);
        const double v349 = (v345 * v348);
        const bool v350 = (input.m_third.m_positivePolarity == true);
        double v354;
        if (v350)
        {
            v354 = v349;
        }
        else
        {
            const double v351 = static_cast<double>(v290);
            const double v352 = (1.0 - v351);
            const double v353 = (v352 + v349);
            v354 = v353;
        }

        const float v355 = static_cast<float>(v354);
        const size_t v356 = state.m_processor.m_core.m_localVoices[2].m_observation.m_stage;
        const bool v357 = (v346 == true);
        size_t v360;
        if (v357)
        {
            v360 = 0;
        }
        else
        {
            const bool v358 = (v347 == true);
            size_t v359;
            if (v358)
            {
                v359 = 2;
            }
            else
            {
                v359 = 1;
            }

            v360 = v359;
        }

        const bool v361 = (v356 == v360);
        bool v362;
        if (v361)
        {
            v362 = true;
        }
        else
        {
            v362 = false;
        }

        const bool v363 = !v362;
        const bool v364 = (input.m_third.m_useHistory == true);
        bool v367;
        [[maybe_unused]] bool v368;
        if (v364)
        {
            const size_t v365 = (static_cast<size_t>(input.m_third.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v366 = (static_cast<size_t>(input.m_third.m_history.m_voice) / static_cast<size_t>(3));
            v367 = ((((input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v366].m_events.m_trigger) >> v365) & 1u) != 0);
            v368 = input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v366].m_events.m_voiceCellCrossed;
        }
        else
        {
            v367 = input.m_third.m_standalone.m_value.m_trigger;
            v368 = input.m_third.m_standaloneCrossed;
        }

        const bool v369 = (input.m_third.m_useHistory == true);
        [[maybe_unused]] bool v372;
        bool v373;
        if (v369)
        {
            const size_t v370 = (static_cast<size_t>(input.m_third.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v371 = (static_cast<size_t>(input.m_third.m_history.m_voice) / static_cast<size_t>(3));
            v372 = ((((input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v371].m_events.m_trigger) >> v370) & 1u) != 0);
            v373 = input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v371].m_events.m_voiceCellCrossed;
        }
        else
        {
            v372 = input.m_third.m_standalone.m_value.m_trigger;
            v373 = input.m_third.m_standaloneCrossed;
        }

        bool v379;
        if (input.m_third.m_muting.m_enabled)
        {
            const bool v374 = (input.m_third.m_useHistory == true);
            bool v377;
            [[maybe_unused]] bool v378;
            if (v374)
            {
                const size_t v375 = (static_cast<size_t>(input.m_third.m_history.m_voice) % static_cast<size_t>(3));
                const size_t v376 = (static_cast<size_t>(input.m_third.m_history.m_voice) / static_cast<size_t>(3));
                v377 = ((((input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v376].m_events.m_trigger) >> v375) & 1u) != 0);
                v378 = input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v376].m_events.m_voiceCellCrossed;
            }
            else
            {
                v377 = input.m_third.m_standalone.m_value.m_trigger;
                v378 = input.m_third.m_standaloneCrossed;
            }

            v379 = v377;
        }
        else
        {
            v379 = false;
        }

        bool v383;
        if (v379)
        {
            const bool v380 = (v356 == 0);
            bool v381;
            if (v380)
            {
                v381 = true;
            }
            else
            {
                v381 = false;
            }

            const bool v382 = !v381;
            v383 = v382;
        }
        else
        {
            v383 = false;
        }

        const bool v384 = (input.m_third.m_useHistory == true);
        [[maybe_unused]] bool v387;
        bool v388;
        if (v384)
        {
            const size_t v385 = (static_cast<size_t>(input.m_third.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v386 = (static_cast<size_t>(input.m_third.m_history.m_voice) / static_cast<size_t>(3));
            v387 = ((((input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v386].m_events.m_trigger) >> v385) & 1u) != 0);
            v388 = input.m_third.m_history.m_packet.m_value.m_controls.m_ahd[v386].m_events.m_voiceCellCrossed;
        }
        else
        {
            v387 = input.m_third.m_standalone.m_value.m_trigger;
            v388 = input.m_third.m_standaloneCrossed;
        }

        bool v389;
        if (v388)
        {
            v389 = v346;
        }
        else
        {
            v389 = false;
        }

        state.m_processor.m_core.m_localVoices[2].m_observation.m_stage = v360;
        state.m_processor.m_core.m_localVoices[2].m_observation.m_changed = v363;
        state.m_processor.m_core.m_localVoices[2].m_observation.m_triggered = v367;
        state.m_processor.m_core.m_localVoices[2].m_observation.m_voiceCellCrossed = v373;
        state.m_processor.m_core.m_localVoices[2].m_observation.m_endBeforeTrigger = v383;
        state.m_processor.m_core.m_localVoices[2].m_observation.m_endAfterCrossing = v389;
        state.m_processor.m_core.m_localVoices[2].m_observation.m_amplitude = v290;
        static_assert(Size == 3);
        Vector v390{};
        for (std::size_t v391 = 0; v391 < 3; ++v391)
        {
            const bool v392 = (v391 == 0);
            bool v393;
            if (v392)
            {
                v393 = true;
            }
            else
            {
                v393 = false;
            }

            const bool v394 = (v393 == true);
            float v399;
            if (v394)
            {
                v399 = v95;
            }
            else
            {
                const bool v395 = (v391 == 1);
                bool v396;
                if (v395)
                {
                    v396 = true;
                }
                else
                {
                    v396 = false;
                }

                const bool v397 = (v396 == true);
                float v398;
                if (v397)
                {
                    v398 = v225;
                }
                else
                {
                    v398 = v355;
                }

                v399 = v398;
            }

            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v390[v391] = v399;
        }

        const bool v400 = (input.m_useVoiceGain == true);
        Vector v405;
        if (v400)
        {
            const Vector v401 = (v390 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd49a78p-22f : 0x1a934f0979a371p-51)));
            const Vector v402 = v401.Exp2();
            const Vector v403 = (v402 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v404 = (v403 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x900000p-20f : 0x12000000000000p-49)));
            v405 = v404;
        }
        else
        {
            v405 = v390;
        }

        Output output;
        output.m_first.m_level = v85;
        output.m_first.m_idle = v86;
        output.m_first.m_releasing = v87;
        output.m_first.m_sample = v95;
        output.m_first.m_amplitude = v30;
        output.m_first.m_muting = v25;
        output.m_second.m_level = v215;
        output.m_second.m_idle = v216;
        output.m_second.m_releasing = v217;
        output.m_second.m_sample = v225;
        output.m_second.m_amplitude = v160;
        output.m_second.m_muting = v155;
        output.m_third.m_level = v345;
        output.m_third.m_idle = v346;
        output.m_third.m_releasing = v347;
        output.m_third.m_sample = v355;
        output.m_third.m_amplitude = v290;
        output.m_third.m_muting = v285;
        output.m_voiceGain = v405;
        return output;
    }

};
