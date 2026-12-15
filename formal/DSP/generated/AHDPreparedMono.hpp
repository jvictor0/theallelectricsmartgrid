#pragma once

// Generated from SmartGridOne.Envelope.preparedMono. Do not edit.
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

#include "AHDHistoryPlayback.hpp"
#include "AHDProcess.hpp"
struct AHDPreparedMono
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Borrowed0, typename Borrowed1>
    struct Input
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
        } m_voice;

        float m_voiceGain;
    };

    template<typename State, typename Borrowed0, typename Borrowed1>
    static Output Process(State& state, [[maybe_unused]] const Input<Borrowed0, Borrowed1>& input)
    {
        const double v0 = state.m_processor.m_core.m_mutingLevel;
        const bool v1 = (input.m_muting.m_enabled == true);
        float v25;
        if (v1)
        {
            const bool v2 = (input.m_muting.m_phaseDelta < 0.0);
            double v4;
            if (v2)
            {
                const double v3 = (-input.m_muting.m_phaseDelta);
                v4 = v3;
            }
            else
            {
                v4 = input.m_muting.m_phaseDelta;
            }

            const bool v5 = (input.m_muting.m_gate == true);
            double v22;
            if (v5)
            {
                const double v6 = static_cast<double>(input.m_mutingAttack);
                const double v7 = (v4 * v6);
                const double v8 = (v0 + v7);
                const bool v9 = (v8 < 1.0);
                double v13;
                if (v9)
                {
                    const double v10 = static_cast<double>(input.m_mutingAttack);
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
                const double v14 = static_cast<double>(input.m_mutingDecay);
                const double v15 = (v4 * v14);
                const double v16 = (v0 - v15);
                const bool v17 = (0.0 < v16);
                double v21;
                if (v17)
                {
                    const double v18 = static_cast<double>(input.m_mutingDecay);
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

            state.m_processor.m_core.m_mutingLevel = v22;
            const float v23 = static_cast<float>(v22);
            v25 = v23;
        }
        else
        {
            const float v24 = static_cast<float>(v0);
            v25 = v24;
        }

        const bool v26 = (input.m_muting.m_enabled == true);
        float v30;
        if (v26)
        {
            const float v27 = (1.0f - input.m_amplitude);
            const float v28 = (v27 * v25);
            const float v29 = (1.0f - v28);
            v30 = v29;
        }
        else
        {
            v30 = input.m_amplitude;
        }

        const bool v31 = (input.m_useHistory == true);
        double v85;
        bool v86;
        bool v87;
        if (v31)
        {
            unsigned short v32{};
            for (std::size_t v33 = 0; v33 < 9; ++v33)
            {
                bool v34;
                if (input.m_history.m_packet.m_value.m_change.m_present)
                {
                    v34 = ((((input.m_history.m_packet.m_value.m_change.m_value.m_noteStarted) >> v33) & 1u) != 0);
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
            if (input.m_history.m_packet.m_value.m_change.m_present)
            {
                v35 = input.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_present;
                v36 = input.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_phase;
                v37 = input.m_history.m_packet.m_value.m_change.m_value.m_crossings[0].m_value.m_direction;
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
            if (input.m_history.m_packet.m_value.m_change.m_present)
            {
                v40 = input.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_present;
                v41 = input.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_phase;
                v42 = input.m_history.m_packet.m_value.m_change.m_value.m_crossings[1].m_value.m_direction;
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
            if (input.m_history.m_packet.m_value.m_change.m_present)
            {
                v45 = input.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_present;
                v46 = input.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_phase;
                v47 = input.m_history.m_packet.m_value.m_change.m_value.m_crossings[2].m_value.m_direction;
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
            if (input.m_history.m_packet.m_value.m_change.m_present)
            {
                v50 = input.m_history.m_packet.m_value.m_change.m_value.m_started;
            }
            else
            {
                v50 = false;
            }

            const size_t v51 = (static_cast<size_t>(input.m_history.m_voice) / static_cast<size_t>(3));
            const size_t v52 = (static_cast<size_t>(input.m_history.m_voice) % static_cast<size_t>(3));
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
            if (input.m_history.m_packet.m_value.m_change.m_present)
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
                v61 = ((((v32) >> input.m_history.m_voice) & 1u) != 0);
            }
            else
            {
                v61 = false;
            }

            bool v62;
            if (input.m_history.m_packet.m_value.m_change.m_present)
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
                v64.m_settings.m_attackIncrement = input.m_history.m_settings.m_attackIncrement;
                v64.m_settings.m_holdLoops = input.m_history.m_settings.m_holdLoops;
                v64.m_settings.m_decayIncrement = input.m_history.m_settings.m_decayIncrement;
                v64.m_settings.m_releaseFactor = input.m_history.m_settings.m_releaseFactor;
                v64.m_deltas.m_deltaPhase = input.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_deltas.m_deltaPhase;
                v64.m_deltas.m_releaseDelta = input.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_deltas.m_releaseDelta;
                v64.m_holdFactor = input.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_events.m_holdFactor;
                v64.m_forwardCrossing = v57;
                v64.m_backwardCrossing = v60;
                v64.m_trigger = ((((input.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_events.m_trigger) >> v52) & 1u) != 0);
                v64.m_reverseTrigger = v61;
                v64.m_releaseRequested = ((((input.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_events.m_release) >> v52) & 1u) != 0);
                v64.m_subsampleTrigger = input.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_events.m_subsampleTrigger;
                v64.m_edgePhase = std::get<0>(std::get<1>(v53[v51]));
                v64.m_phase = input.m_history.m_packet.m_value.m_controls.m_phase;
                v64.m_transportRunning = input.m_history.m_packet.m_value.m_controls.m_transportRunning;
                v64.m_started = v62;
                v64.m_turnaroundPhase.m_present = input.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_turnaroundPhase.m_present;
                v64.m_turnaroundPhase.m_value = input.m_history.m_packet.m_value.m_controls.m_ahd[v51].m_turnaroundPhase.m_value;
                v63 = AHDHistoryPlayback::Process(state.m_processor.m_core.m_playback, v64);
            }
            const double v65 = v63.m_level;
            state.m_processor.m_core.m_standalone.m_rawOutput = v65;
            v85 = v63.m_level;
            v86 = v63.m_idle;
            v87 = v63.m_releasing;
        }
        else
        {
            const bool v66 = (state.m_processor.m_core.m_observation.m_stage == 0);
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
            const double v72 = state.m_processor.m_core.m_standalone.m_rawOutput;
            const bool v75 = state.m_processor.m_core.m_standalone.m_armed;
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
                v77 = input.m_standalone.m_value.m_trigger;
            }

            const bool v78 = (v77 == true);
            double v82;
            bool v83;
            bool v84;
            if (v78)
            {
                AHDProcess::Input v79;
                v79.m_deltaPhase = input.m_standalone.m_value.m_deltaPhase;
                v79.m_releaseDelta = input.m_standalone.m_value.m_releaseDelta;
                v79.m_holdFactor = input.m_standalone.m_value.m_holdFactor;
                v79.m_attackIncrement = input.m_standalone.m_value.m_attackIncrement;
                v79.m_holdLoops = input.m_standalone.m_value.m_holdLoops;
                v79.m_decayIncrement = input.m_standalone.m_value.m_decayIncrement;
                v79.m_releaseFactor = input.m_standalone.m_value.m_releaseFactor;
                v79.m_trigger = input.m_standalone.m_value.m_trigger;
                v79.m_releaseRequested = input.m_standalone.m_value.m_releaseRequested;
                [[maybe_unused]] const auto v80 = AHDProcess::Process(state.m_processor.m_core.m_standalone, v79);
                const double v81 = state.m_processor.m_core.m_standalone.m_rawOutput;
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
        const bool v90 = (input.m_positivePolarity == true);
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
        const size_t v96 = state.m_processor.m_core.m_observation.m_stage;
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
        const bool v104 = (input.m_useHistory == true);
        bool v107;
        [[maybe_unused]] bool v108;
        if (v104)
        {
            const size_t v105 = (static_cast<size_t>(input.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v106 = (static_cast<size_t>(input.m_history.m_voice) / static_cast<size_t>(3));
            v107 = ((((input.m_history.m_packet.m_value.m_controls.m_ahd[v106].m_events.m_trigger) >> v105) & 1u) != 0);
            v108 = input.m_history.m_packet.m_value.m_controls.m_ahd[v106].m_events.m_voiceCellCrossed;
        }
        else
        {
            v107 = input.m_standalone.m_value.m_trigger;
            v108 = input.m_standaloneCrossed;
        }

        const bool v109 = (input.m_useHistory == true);
        [[maybe_unused]] bool v112;
        bool v113;
        if (v109)
        {
            const size_t v110 = (static_cast<size_t>(input.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v111 = (static_cast<size_t>(input.m_history.m_voice) / static_cast<size_t>(3));
            v112 = ((((input.m_history.m_packet.m_value.m_controls.m_ahd[v111].m_events.m_trigger) >> v110) & 1u) != 0);
            v113 = input.m_history.m_packet.m_value.m_controls.m_ahd[v111].m_events.m_voiceCellCrossed;
        }
        else
        {
            v112 = input.m_standalone.m_value.m_trigger;
            v113 = input.m_standaloneCrossed;
        }

        bool v119;
        if (input.m_muting.m_enabled)
        {
            const bool v114 = (input.m_useHistory == true);
            bool v117;
            [[maybe_unused]] bool v118;
            if (v114)
            {
                const size_t v115 = (static_cast<size_t>(input.m_history.m_voice) % static_cast<size_t>(3));
                const size_t v116 = (static_cast<size_t>(input.m_history.m_voice) / static_cast<size_t>(3));
                v117 = ((((input.m_history.m_packet.m_value.m_controls.m_ahd[v116].m_events.m_trigger) >> v115) & 1u) != 0);
                v118 = input.m_history.m_packet.m_value.m_controls.m_ahd[v116].m_events.m_voiceCellCrossed;
            }
            else
            {
                v117 = input.m_standalone.m_value.m_trigger;
                v118 = input.m_standaloneCrossed;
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

        const bool v124 = (input.m_useHistory == true);
        [[maybe_unused]] bool v127;
        bool v128;
        if (v124)
        {
            const size_t v125 = (static_cast<size_t>(input.m_history.m_voice) % static_cast<size_t>(3));
            const size_t v126 = (static_cast<size_t>(input.m_history.m_voice) / static_cast<size_t>(3));
            v127 = ((((input.m_history.m_packet.m_value.m_controls.m_ahd[v126].m_events.m_trigger) >> v125) & 1u) != 0);
            v128 = input.m_history.m_packet.m_value.m_controls.m_ahd[v126].m_events.m_voiceCellCrossed;
        }
        else
        {
            v127 = input.m_standalone.m_value.m_trigger;
            v128 = input.m_standaloneCrossed;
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

        state.m_processor.m_core.m_observation.m_stage = v100;
        state.m_processor.m_core.m_observation.m_changed = v103;
        state.m_processor.m_core.m_observation.m_triggered = v107;
        state.m_processor.m_core.m_observation.m_voiceCellCrossed = v113;
        state.m_processor.m_core.m_observation.m_endBeforeTrigger = v123;
        state.m_processor.m_core.m_observation.m_endAfterCrossing = v129;
        state.m_processor.m_core.m_observation.m_amplitude = v30;
        const bool v130 = (input.m_muting.m_enabled == true);
        float v135;
        if (v130)
        {
            const float v131 = (v95 * 0xd49a78p-22f);
            const float v132 = MultiChannelNumber<float, 1>::Splat(v131).Exp2()[0];
            const float v133 = (v132 - 1.0f);
            const float v134 = (v133 / 0x900000p-20f);
            v135 = v134;
        }
        else
        {
            v135 = v95;
        }

        Output output;
        output.m_voice.m_level = v85;
        output.m_voice.m_idle = v86;
        output.m_voice.m_releasing = v87;
        output.m_voice.m_sample = v95;
        output.m_voice.m_amplitude = v30;
        output.m_voice.m_muting = v25;
        output.m_voiceGain = v135;
        return output;
    }

};
