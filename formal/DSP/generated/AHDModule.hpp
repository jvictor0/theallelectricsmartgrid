#pragma once

// Generated from SmartGridOne.Envelope.process. Do not edit.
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

#include "AHDVoiceInit.hpp"
#include "AHDHistoryPlayback.hpp"
#include "AHDProcess.hpp"
struct AHDModule
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            struct
            {
                float m_attackIncrement;
                float m_holdLoops;
                float m_decayIncrement;
                float m_amplitude;
                bool m_positivePolarity;
            } m_spec;

            struct
            {
                struct
                {
                    float m_attackMin;
                    float m_attackLogRatio;
                    float m_decayMin;
                    float m_decayLogRatio;
                    float m_holdLogBase;
                    float m_holdDenominator;
                } m_ranges;

                struct
                {
                    float m_previous;
                    float m_mapped;
                } m_attack;

                struct
                {
                    float m_previous;
                    float m_mapped;
                } m_hold;

                struct
                {
                    float m_previous;
                    float m_mapped;
                } m_decay;

            } m_mapping;

            AHDVoiceInit::State m_core;
        } m_processor;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            size_t m_trio;
            unsigned m_role;
            struct
            {
                bool m_useHistory;
                struct
                {
                    struct
                    {
                        struct
                        {
                            const Borrowed1& m_value;
                        } m_packet;

                        size_t m_voice;
                        double m_releaseFactor;
                    } m_history;

                    struct
                    {
                        const Borrowed2& m_value;
                    } m_standalone;

                    bool m_standaloneCrossed;
                    struct
                    {
                        bool m_enabled;
                        bool m_gate;
                        double m_phaseDelta;
                    } m_muting;

                } m_lane;

            } m_signal;

        } m_live;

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

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    static Output Process(State& state, [[maybe_unused]] const Input<EncoderReader, Borrowed1, Borrowed2>& input)
    {
        size_t v4;
        if (input.m_live.m_role == 0u)
        {
            const size_t v0 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
            v4 = v0;
        }
        else
        {
            size_t v3;
            if (input.m_live.m_role == 1u)
            {
                const size_t v1 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                v3 = v1;
            }
            else
            {
                const size_t v2 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                v3 = v2;
            }

            v4 = v3;
        }

        [[maybe_unused]] size_t v9;
        if (input.m_live.m_role == 0u)
        {
            const size_t v5 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
            v9 = v5;
        }
        else
        {
            [[maybe_unused]] size_t v8;
            if (input.m_live.m_role == 1u)
            {
                const size_t v6 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                v8 = v6;
            }
            else
            {
                const size_t v7 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                v8 = v7;
            }

            v9 = v8;
        }

        [[maybe_unused]] size_t v14;
        if (input.m_live.m_role == 0u)
        {
            const size_t v10 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
            v14 = v10;
        }
        else
        {
            [[maybe_unused]] size_t v13;
            if (input.m_live.m_role == 1u)
            {
                const size_t v11 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                v13 = v11;
            }
            else
            {
                const size_t v12 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                v13 = v12;
            }

            v14 = v13;
        }

        [[maybe_unused]] size_t v19;
        if (input.m_live.m_role == 0u)
        {
            const size_t v15 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
            v19 = v15;
        }
        else
        {
            [[maybe_unused]] size_t v18;
            if (input.m_live.m_role == 1u)
            {
                const size_t v16 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                v18 = v16;
            }
            else
            {
                const size_t v17 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                v18 = v17;
            }

            v19 = v18;
        }

        [[maybe_unused]] bool v21;
        if (input.m_live.m_role == 0u)
        {
            v21 = false;
        }
        else
        {
            [[maybe_unused]] bool v20;
            if (input.m_live.m_role == 1u)
            {
                v20 = true;
            }
            else
            {
                v20 = false;
            }

            v21 = v20;
        }

        const float v22 = (1.0f - input.m_encoders.m_getValue[v4]);
        const bool v23 = (state.m_processor.m_mapping.m_attack.m_previous == v22);
        const bool v24 = !v23;
        const bool v25 = (v24 == true);
        [[maybe_unused]] float v32;
        if (v25)
        {
            const float v26 = (1.0f - input.m_encoders.m_getValue[v4]);
            const float v27 = (v26 * state.m_processor.m_mapping.m_ranges.m_attackLogRatio);
            const float v28 = MultiChannelNumber<float, 1>::Splat(v27).Exp2()[0];
            const float v29 = (v28 * state.m_processor.m_mapping.m_ranges.m_attackMin);
            const float v30 = (1.0f - input.m_encoders.m_getValue[v4]);
            state.m_processor.m_mapping.m_attack.m_previous = v30;
            state.m_processor.m_mapping.m_attack.m_mapped = v29;
            v32 = v29;
        }
        else
        {
            const float v31 = state.m_processor.m_mapping.m_attack.m_mapped;
            v32 = v31;
        }

        [[maybe_unused]] size_t v37;
        if (input.m_live.m_role == 0u)
        {
            const size_t v33 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
            v37 = v33;
        }
        else
        {
            [[maybe_unused]] size_t v36;
            if (input.m_live.m_role == 1u)
            {
                const size_t v34 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                v36 = v34;
            }
            else
            {
                const size_t v35 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                v36 = v35;
            }

            v37 = v36;
        }

        [[maybe_unused]] size_t v42;
        if (input.m_live.m_role == 0u)
        {
            const size_t v38 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
            v42 = v38;
        }
        else
        {
            [[maybe_unused]] size_t v41;
            if (input.m_live.m_role == 1u)
            {
                const size_t v39 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                v41 = v39;
            }
            else
            {
                const size_t v40 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                v41 = v40;
            }

            v42 = v41;
        }

        size_t v47;
        if (input.m_live.m_role == 0u)
        {
            const size_t v43 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
            v47 = v43;
        }
        else
        {
            size_t v46;
            if (input.m_live.m_role == 1u)
            {
                const size_t v44 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                v46 = v44;
            }
            else
            {
                const size_t v45 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                v46 = v45;
            }

            v47 = v46;
        }

        [[maybe_unused]] size_t v52;
        if (input.m_live.m_role == 0u)
        {
            const size_t v48 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
            v52 = v48;
        }
        else
        {
            [[maybe_unused]] size_t v51;
            if (input.m_live.m_role == 1u)
            {
                const size_t v49 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                v51 = v49;
            }
            else
            {
                const size_t v50 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                v51 = v50;
            }

            v52 = v51;
        }

        [[maybe_unused]] bool v54;
        if (input.m_live.m_role == 0u)
        {
            v54 = false;
        }
        else
        {
            [[maybe_unused]] bool v53;
            if (input.m_live.m_role == 1u)
            {
                v53 = true;
            }
            else
            {
                v53 = false;
            }

            v54 = v53;
        }

        const float v55 = (1.0f - input.m_encoders.m_getValue[v47]);
        const bool v56 = (state.m_processor.m_mapping.m_decay.m_previous == v55);
        const bool v57 = !v56;
        const bool v58 = (v57 == true);
        [[maybe_unused]] float v65;
        if (v58)
        {
            const float v59 = (1.0f - input.m_encoders.m_getValue[v47]);
            const float v60 = (v59 * state.m_processor.m_mapping.m_ranges.m_decayLogRatio);
            const float v61 = MultiChannelNumber<float, 1>::Splat(v60).Exp2()[0];
            const float v62 = (v61 * state.m_processor.m_mapping.m_ranges.m_decayMin);
            const float v63 = (1.0f - input.m_encoders.m_getValue[v47]);
            state.m_processor.m_mapping.m_decay.m_previous = v63;
            state.m_processor.m_mapping.m_decay.m_mapped = v62;
            v65 = v62;
        }
        else
        {
            const float v64 = state.m_processor.m_mapping.m_decay.m_mapped;
            v65 = v64;
        }

        [[maybe_unused]] size_t v70;
        if (input.m_live.m_role == 0u)
        {
            const size_t v66 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
            v70 = v66;
        }
        else
        {
            [[maybe_unused]] size_t v69;
            if (input.m_live.m_role == 1u)
            {
                const size_t v67 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                v69 = v67;
            }
            else
            {
                const size_t v68 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                v69 = v68;
            }

            v70 = v69;
        }

        size_t v75;
        if (input.m_live.m_role == 0u)
        {
            const size_t v71 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
            v75 = v71;
        }
        else
        {
            size_t v74;
            if (input.m_live.m_role == 1u)
            {
                const size_t v72 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                v74 = v72;
            }
            else
            {
                const size_t v73 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                v74 = v73;
            }

            v75 = v74;
        }

        [[maybe_unused]] size_t v80;
        if (input.m_live.m_role == 0u)
        {
            const size_t v76 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
            v80 = v76;
        }
        else
        {
            [[maybe_unused]] size_t v79;
            if (input.m_live.m_role == 1u)
            {
                const size_t v77 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                v79 = v77;
            }
            else
            {
                const size_t v78 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                v79 = v78;
            }

            v80 = v79;
        }

        [[maybe_unused]] size_t v85;
        if (input.m_live.m_role == 0u)
        {
            const size_t v81 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
            v85 = v81;
        }
        else
        {
            [[maybe_unused]] size_t v84;
            if (input.m_live.m_role == 1u)
            {
                const size_t v82 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                v84 = v82;
            }
            else
            {
                const size_t v83 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                v84 = v83;
            }

            v85 = v84;
        }

        [[maybe_unused]] bool v87;
        if (input.m_live.m_role == 0u)
        {
            v87 = false;
        }
        else
        {
            [[maybe_unused]] bool v86;
            if (input.m_live.m_role == 1u)
            {
                v86 = true;
            }
            else
            {
                v86 = false;
            }

            v87 = v86;
        }

        const bool v88 = (state.m_processor.m_mapping.m_hold.m_previous == input.m_encoders.m_getValue[v75]);
        const bool v89 = !v88;
        const bool v90 = (v89 == true);
        [[maybe_unused]] float v142;
        if (v90)
        {
            [[maybe_unused]] size_t v95;
            if (input.m_live.m_role == 0u)
            {
                const size_t v91 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
                v95 = v91;
            }
            else
            {
                [[maybe_unused]] size_t v94;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v92 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                    v94 = v92;
                }
                else
                {
                    const size_t v93 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                    v94 = v93;
                }

                v95 = v94;
            }

            size_t v100;
            if (input.m_live.m_role == 0u)
            {
                const size_t v96 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
                v100 = v96;
            }
            else
            {
                size_t v99;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v97 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                    v99 = v97;
                }
                else
                {
                    const size_t v98 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                    v99 = v98;
                }

                v100 = v99;
            }

            [[maybe_unused]] size_t v105;
            if (input.m_live.m_role == 0u)
            {
                const size_t v101 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
                v105 = v101;
            }
            else
            {
                [[maybe_unused]] size_t v104;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v102 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                    v104 = v102;
                }
                else
                {
                    const size_t v103 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                    v104 = v103;
                }

                v105 = v104;
            }

            [[maybe_unused]] size_t v110;
            if (input.m_live.m_role == 0u)
            {
                const size_t v106 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
                v110 = v106;
            }
            else
            {
                [[maybe_unused]] size_t v109;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v107 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                    v109 = v107;
                }
                else
                {
                    const size_t v108 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                    v109 = v108;
                }

                v110 = v109;
            }

            [[maybe_unused]] bool v112;
            if (input.m_live.m_role == 0u)
            {
                v112 = false;
            }
            else
            {
                [[maybe_unused]] bool v111;
                if (input.m_live.m_role == 1u)
                {
                    v111 = true;
                }
                else
                {
                    v111 = false;
                }

                v112 = v111;
            }

            const float v113 = (input.m_encoders.m_getValue[v100] * state.m_processor.m_mapping.m_ranges.m_holdLogBase);
            const float v114 = MultiChannelNumber<float, 1>::Splat(v113).Exp2()[0];
            const float v115 = (v114 - 1.0f);
            const float v116 = (v115 / state.m_processor.m_mapping.m_ranges.m_holdDenominator);
            const float v117 = (v116 * 0x800000p-19f);
            [[maybe_unused]] size_t v122;
            if (input.m_live.m_role == 0u)
            {
                const size_t v118 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
                v122 = v118;
            }
            else
            {
                [[maybe_unused]] size_t v121;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v119 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                    v121 = v119;
                }
                else
                {
                    const size_t v120 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                    v121 = v120;
                }

                v122 = v121;
            }

            size_t v127;
            if (input.m_live.m_role == 0u)
            {
                const size_t v123 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
                v127 = v123;
            }
            else
            {
                size_t v126;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v124 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                    v126 = v124;
                }
                else
                {
                    const size_t v125 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                    v126 = v125;
                }

                v127 = v126;
            }

            [[maybe_unused]] size_t v132;
            if (input.m_live.m_role == 0u)
            {
                const size_t v128 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
                v132 = v128;
            }
            else
            {
                [[maybe_unused]] size_t v131;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v129 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                    v131 = v129;
                }
                else
                {
                    const size_t v130 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                    v131 = v130;
                }

                v132 = v131;
            }

            [[maybe_unused]] size_t v137;
            if (input.m_live.m_role == 0u)
            {
                const size_t v133 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
                v137 = v133;
            }
            else
            {
                [[maybe_unused]] size_t v136;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v134 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                    v136 = v134;
                }
                else
                {
                    const size_t v135 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                    v136 = v135;
                }

                v137 = v136;
            }

            [[maybe_unused]] bool v139;
            if (input.m_live.m_role == 0u)
            {
                v139 = false;
            }
            else
            {
                [[maybe_unused]] bool v138;
                if (input.m_live.m_role == 1u)
                {
                    v138 = true;
                }
                else
                {
                    v138 = false;
                }

                v139 = v138;
            }

            const float v140 = input.m_encoders.m_getValue[v127];
            state.m_processor.m_mapping.m_hold.m_previous = v140;
            state.m_processor.m_mapping.m_hold.m_mapped = v117;
            v142 = v117;
        }
        else
        {
            const float v141 = state.m_processor.m_mapping.m_hold.m_mapped;
            v142 = v141;
        }

        [[maybe_unused]] size_t v147;
        if (input.m_live.m_role == 0u)
        {
            const size_t v143 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
            v147 = v143;
        }
        else
        {
            [[maybe_unused]] size_t v146;
            if (input.m_live.m_role == 1u)
            {
                const size_t v144 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                v146 = v144;
            }
            else
            {
                const size_t v145 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                v146 = v145;
            }

            v147 = v146;
        }

        [[maybe_unused]] size_t v152;
        if (input.m_live.m_role == 0u)
        {
            const size_t v148 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
            v152 = v148;
        }
        else
        {
            [[maybe_unused]] size_t v151;
            if (input.m_live.m_role == 1u)
            {
                const size_t v149 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                v151 = v149;
            }
            else
            {
                const size_t v150 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                v151 = v150;
            }

            v152 = v151;
        }

        [[maybe_unused]] size_t v157;
        if (input.m_live.m_role == 0u)
        {
            const size_t v153 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
            v157 = v153;
        }
        else
        {
            [[maybe_unused]] size_t v156;
            if (input.m_live.m_role == 1u)
            {
                const size_t v154 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                v156 = v154;
            }
            else
            {
                const size_t v155 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                v156 = v155;
            }

            v157 = v156;
        }

        size_t v162;
        if (input.m_live.m_role == 0u)
        {
            const size_t v158 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
            v162 = v158;
        }
        else
        {
            size_t v161;
            if (input.m_live.m_role == 1u)
            {
                const size_t v159 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                v161 = v159;
            }
            else
            {
                const size_t v160 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                v161 = v160;
            }

            v162 = v161;
        }

        [[maybe_unused]] bool v164;
        if (input.m_live.m_role == 0u)
        {
            v164 = false;
        }
        else
        {
            [[maybe_unused]] bool v163;
            if (input.m_live.m_role == 1u)
            {
                v163 = true;
            }
            else
            {
                v163 = false;
            }

            v164 = v163;
        }

        [[maybe_unused]] size_t v169;
        if (input.m_live.m_role == 0u)
        {
            const size_t v165 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
            v169 = v165;
        }
        else
        {
            [[maybe_unused]] size_t v168;
            if (input.m_live.m_role == 1u)
            {
                const size_t v166 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                v168 = v166;
            }
            else
            {
                const size_t v167 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                v168 = v167;
            }

            v169 = v168;
        }

        [[maybe_unused]] size_t v174;
        if (input.m_live.m_role == 0u)
        {
            const size_t v170 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
            v174 = v170;
        }
        else
        {
            [[maybe_unused]] size_t v173;
            if (input.m_live.m_role == 1u)
            {
                const size_t v171 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                v173 = v171;
            }
            else
            {
                const size_t v172 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                v173 = v172;
            }

            v174 = v173;
        }

        [[maybe_unused]] size_t v179;
        if (input.m_live.m_role == 0u)
        {
            const size_t v175 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
            v179 = v175;
        }
        else
        {
            [[maybe_unused]] size_t v178;
            if (input.m_live.m_role == 1u)
            {
                const size_t v176 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                v178 = v176;
            }
            else
            {
                const size_t v177 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                v178 = v177;
            }

            v179 = v178;
        }

        [[maybe_unused]] size_t v184;
        if (input.m_live.m_role == 0u)
        {
            const size_t v180 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
            v184 = v180;
        }
        else
        {
            [[maybe_unused]] size_t v183;
            if (input.m_live.m_role == 1u)
            {
                const size_t v181 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                v183 = v181;
            }
            else
            {
                const size_t v182 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                v183 = v182;
            }

            v184 = v183;
        }

        bool v186;
        if (input.m_live.m_role == 0u)
        {
            v186 = false;
        }
        else
        {
            bool v185;
            if (input.m_live.m_role == 1u)
            {
                v185 = true;
            }
            else
            {
                v185 = false;
            }

            v186 = v185;
        }

        const float v193 = state.m_processor.m_mapping.m_attack.m_mapped;
        const float v194 = state.m_processor.m_mapping.m_hold.m_mapped;
        const float v195 = state.m_processor.m_mapping.m_decay.m_mapped;
        const float v196 = input.m_encoders.m_getValue[v162];
        state.m_processor.m_spec.m_attackIncrement = v193;
        state.m_processor.m_spec.m_holdLoops = v194;
        state.m_processor.m_spec.m_decayIncrement = v195;
        state.m_processor.m_spec.m_amplitude = v196;
        state.m_processor.m_spec.m_positivePolarity = v186;
        const float v197 = state.m_processor.m_spec.m_attackIncrement;
        const float v198 = state.m_processor.m_spec.m_holdLoops;
        const float v199 = state.m_processor.m_spec.m_decayIncrement;
        const float v200 = state.m_processor.m_spec.m_amplitude;
        const bool v201 = state.m_processor.m_spec.m_positivePolarity;
        const bool v202 = (input.m_live.m_signal.m_useHistory == true);
        double v358;
        bool v359;
        bool v360;
        float v361;
        float v362;
        float v363;
        if (v202)
        {
            const double v203 = state.m_processor.m_core.m_mutingLevel;
            const bool v204 = (input.m_live.m_signal.m_lane.m_muting.m_enabled == true);
            float v228;
            if (v204)
            {
                const bool v205 = (input.m_live.m_signal.m_lane.m_muting.m_phaseDelta < 0.0);
                double v207;
                if (v205)
                {
                    const double v206 = (-input.m_live.m_signal.m_lane.m_muting.m_phaseDelta);
                    v207 = v206;
                }
                else
                {
                    v207 = input.m_live.m_signal.m_lane.m_muting.m_phaseDelta;
                }

                const bool v208 = (input.m_live.m_signal.m_lane.m_muting.m_gate == true);
                double v225;
                if (v208)
                {
                    const double v209 = static_cast<double>(v197);
                    const double v210 = (v207 * v209);
                    const double v211 = (v203 + v210);
                    const bool v212 = (v211 < 1.0);
                    double v216;
                    if (v212)
                    {
                        const double v213 = static_cast<double>(v197);
                        const double v214 = (v207 * v213);
                        const double v215 = (v203 + v214);
                        v216 = v215;
                    }
                    else
                    {
                        v216 = 1.0;
                    }

                    v225 = v216;
                }
                else
                {
                    const double v217 = static_cast<double>(v199);
                    const double v218 = (v207 * v217);
                    const double v219 = (v203 - v218);
                    const bool v220 = (0.0 < v219);
                    double v224;
                    if (v220)
                    {
                        const double v221 = static_cast<double>(v199);
                        const double v222 = (v207 * v221);
                        const double v223 = (v203 - v222);
                        v224 = v223;
                    }
                    else
                    {
                        v224 = 0.0;
                    }

                    v225 = v224;
                }

                state.m_processor.m_core.m_mutingLevel = v225;
                const float v226 = static_cast<float>(v225);
                v228 = v226;
            }
            else
            {
                const float v227 = static_cast<float>(v203);
                v228 = v227;
            }

            const bool v229 = (input.m_live.m_signal.m_lane.m_muting.m_enabled == true);
            float v233;
            if (v229)
            {
                const float v230 = (1.0f - v200);
                const float v231 = (v230 * v228);
                const float v232 = (1.0f - v231);
                v233 = v232;
            }
            else
            {
                v233 = v200;
            }

            const double v234 = static_cast<double>(v197);
            const double v235 = static_cast<double>(v198);
            const double v236 = static_cast<double>(v199);
            const size_t v237 = (static_cast<size_t>(input.m_live.m_signal.m_lane.m_history.m_voice) / static_cast<size_t>(3));
            const size_t v238 = (static_cast<size_t>(input.m_live.m_signal.m_lane.m_history.m_voice) % static_cast<size_t>(3));
            bool v239;
            if (input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_present)
            {
                v239 = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_value.m_crossings[v237].m_present;
            }
            else
            {
                v239 = false;
            }

            bool v242;
            if (v239)
            {
                const bool v240 = (input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_value.m_crossings[v237].m_value.m_direction == 0u);
                bool v241;
                if (v240)
                {
                    v241 = true;
                }
                else
                {
                    v241 = false;
                }

                v242 = v241;
            }
            else
            {
                v242 = false;
            }

            bool v245;
            if (v239)
            {
                const bool v243 = (input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_value.m_crossings[v237].m_value.m_direction == 1u);
                bool v244;
                if (v243)
                {
                    v244 = true;
                }
                else
                {
                    v244 = false;
                }

                v245 = v244;
            }
            else
            {
                v245 = false;
            }

            bool v246;
            if (v245)
            {
                v246 = ((((input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_value.m_noteStarted) >> input.m_live.m_signal.m_lane.m_history.m_voice) & 1u) != 0);
            }
            else
            {
                v246 = false;
            }

            bool v247;
            if (input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_present)
            {
                v247 = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_value.m_started;
            }
            else
            {
                v247 = false;
            }

            AHDHistoryPlayback::Output v248;
            {
                AHDHistoryPlayback::Input v249;
                v249.m_settings.m_attackIncrement = v234;
                v249.m_settings.m_holdLoops = v235;
                v249.m_settings.m_decayIncrement = v236;
                v249.m_settings.m_releaseFactor = input.m_live.m_signal.m_lane.m_history.m_releaseFactor;
                v249.m_deltas.m_deltaPhase = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v237].m_deltas.m_deltaPhase;
                v249.m_deltas.m_releaseDelta = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v237].m_deltas.m_releaseDelta;
                v249.m_holdFactor = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v237].m_events.m_holdFactor;
                v249.m_forwardCrossing = v242;
                v249.m_backwardCrossing = v245;
                v249.m_trigger = ((((input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v237].m_events.m_trigger) >> v238) & 1u) != 0);
                v249.m_reverseTrigger = v246;
                v249.m_releaseRequested = ((((input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v237].m_events.m_release) >> v238) & 1u) != 0);
                v249.m_subsampleTrigger = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v237].m_events.m_subsampleTrigger;
                v249.m_edgePhase = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_change.m_value.m_crossings[v237].m_value.m_phase;
                v249.m_phase = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_phase;
                v249.m_transportRunning = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_transportRunning;
                v249.m_started = v247;
                v249.m_turnaroundPhase.m_present = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v237].m_turnaroundPhase.m_present;
                v249.m_turnaroundPhase.m_value = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v237].m_turnaroundPhase.m_value;
                v248 = AHDHistoryPlayback::Process(state.m_processor.m_core.m_playback, v249);
            }
            const double v250 = v248.m_level;
            state.m_processor.m_core.m_standalone.m_rawOutput = v250;
            const double v251 = static_cast<double>(v233);
            const double v252 = (v248.m_level * v251);
            const bool v253 = (v201 == true);
            double v257;
            if (v253)
            {
                v257 = v252;
            }
            else
            {
                const double v254 = static_cast<double>(v233);
                const double v255 = (1.0 - v254);
                const double v256 = (v255 + v252);
                v257 = v256;
            }

            const float v258 = static_cast<float>(v257);
            const bool v259 = (input.m_live.m_signal.m_useHistory == true);
            bool v262;
            bool v263;
            if (v259)
            {
                const size_t v260 = (static_cast<size_t>(input.m_live.m_signal.m_lane.m_history.m_voice) % static_cast<size_t>(3));
                const size_t v261 = (static_cast<size_t>(input.m_live.m_signal.m_lane.m_history.m_voice) / static_cast<size_t>(3));
                v262 = ((((input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v261].m_events.m_trigger) >> v260) & 1u) != 0);
                v263 = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v261].m_events.m_voiceCellCrossed;
            }
            else
            {
                v262 = input.m_live.m_signal.m_lane.m_standalone.m_value.m_trigger;
                v263 = input.m_live.m_signal.m_lane.m_standaloneCrossed;
            }

            const size_t v264 = state.m_processor.m_core.m_observation.m_stage;
            const bool v265 = (v248.m_idle == true);
            size_t v268;
            if (v265)
            {
                v268 = 0;
            }
            else
            {
                const bool v266 = (v248.m_releasing == true);
                size_t v267;
                if (v266)
                {
                    v267 = 2;
                }
                else
                {
                    v267 = 1;
                }

                v268 = v267;
            }

            const bool v269 = (v264 == v268);
            bool v270;
            if (v269)
            {
                v270 = true;
            }
            else
            {
                v270 = false;
            }

            const bool v271 = !v270;
            bool v272;
            if (input.m_live.m_signal.m_lane.m_muting.m_enabled)
            {
                v272 = v262;
            }
            else
            {
                v272 = false;
            }

            bool v276;
            if (v272)
            {
                const bool v273 = (v264 == 0);
                bool v274;
                if (v273)
                {
                    v274 = true;
                }
                else
                {
                    v274 = false;
                }

                const bool v275 = !v274;
                v276 = v275;
            }
            else
            {
                v276 = false;
            }

            bool v277;
            if (v263)
            {
                v277 = v248.m_idle;
            }
            else
            {
                v277 = false;
            }

            state.m_processor.m_core.m_observation.m_stage = v268;
            state.m_processor.m_core.m_observation.m_changed = v271;
            state.m_processor.m_core.m_observation.m_triggered = v262;
            state.m_processor.m_core.m_observation.m_voiceCellCrossed = v263;
            state.m_processor.m_core.m_observation.m_endBeforeTrigger = v276;
            state.m_processor.m_core.m_observation.m_endAfterCrossing = v277;
            state.m_processor.m_core.m_observation.m_amplitude = v233;
            v358 = v248.m_level;
            v359 = v248.m_idle;
            v360 = v248.m_releasing;
            v361 = v258;
            v362 = v233;
            v363 = v228;
        }
        else
        {
            const double v278 = state.m_processor.m_core.m_mutingLevel;
            const bool v279 = (input.m_live.m_signal.m_lane.m_muting.m_enabled == true);
            float v303;
            if (v279)
            {
                const bool v280 = (input.m_live.m_signal.m_lane.m_muting.m_phaseDelta < 0.0);
                double v282;
                if (v280)
                {
                    const double v281 = (-input.m_live.m_signal.m_lane.m_muting.m_phaseDelta);
                    v282 = v281;
                }
                else
                {
                    v282 = input.m_live.m_signal.m_lane.m_muting.m_phaseDelta;
                }

                const bool v283 = (input.m_live.m_signal.m_lane.m_muting.m_gate == true);
                double v300;
                if (v283)
                {
                    const double v284 = static_cast<double>(v197);
                    const double v285 = (v282 * v284);
                    const double v286 = (v278 + v285);
                    const bool v287 = (v286 < 1.0);
                    double v291;
                    if (v287)
                    {
                        const double v288 = static_cast<double>(v197);
                        const double v289 = (v282 * v288);
                        const double v290 = (v278 + v289);
                        v291 = v290;
                    }
                    else
                    {
                        v291 = 1.0;
                    }

                    v300 = v291;
                }
                else
                {
                    const double v292 = static_cast<double>(v199);
                    const double v293 = (v282 * v292);
                    const double v294 = (v278 - v293);
                    const bool v295 = (0.0 < v294);
                    double v299;
                    if (v295)
                    {
                        const double v296 = static_cast<double>(v199);
                        const double v297 = (v282 * v296);
                        const double v298 = (v278 - v297);
                        v299 = v298;
                    }
                    else
                    {
                        v299 = 0.0;
                    }

                    v300 = v299;
                }

                state.m_processor.m_core.m_mutingLevel = v300;
                const float v301 = static_cast<float>(v300);
                v303 = v301;
            }
            else
            {
                const float v302 = static_cast<float>(v278);
                v303 = v302;
            }

            const bool v304 = (input.m_live.m_signal.m_lane.m_muting.m_enabled == true);
            float v308;
            if (v304)
            {
                const float v305 = (1.0f - v200);
                const float v306 = (v305 * v303);
                const float v307 = (1.0f - v306);
                v308 = v307;
            }
            else
            {
                v308 = v200;
            }

            const bool v309 = (state.m_processor.m_core.m_observation.m_stage == 0);
            bool v310;
            if (v309)
            {
                v310 = true;
            }
            else
            {
                v310 = false;
            }

            const bool v311 = !v310;
            const double v315 = state.m_processor.m_core.m_standalone.m_rawOutput;
            const bool v318 = state.m_processor.m_core.m_standalone.m_armed;
            bool v319;
            if (v311)
            {
                v319 = true;
            }
            else
            {
                v319 = v318;
            }

            bool v320;
            if (v319)
            {
                v320 = true;
            }
            else
            {
                v320 = input.m_live.m_signal.m_lane.m_standalone.m_value.m_trigger;
            }

            const bool v321 = (v320 == true);
            double v328;
            bool v329;
            bool v330;
            if (v321)
            {
                const double v322 = static_cast<double>(v197);
                const double v323 = static_cast<double>(v198);
                const double v324 = static_cast<double>(v199);
                AHDProcess::Input v325;
                v325.m_deltaPhase = input.m_live.m_signal.m_lane.m_standalone.m_value.m_deltaPhase;
                v325.m_releaseDelta = input.m_live.m_signal.m_lane.m_standalone.m_value.m_releaseDelta;
                v325.m_holdFactor = input.m_live.m_signal.m_lane.m_standalone.m_value.m_holdFactor;
                v325.m_attackIncrement = v322;
                v325.m_holdLoops = v323;
                v325.m_decayIncrement = v324;
                v325.m_releaseFactor = input.m_live.m_signal.m_lane.m_standalone.m_value.m_releaseFactor;
                v325.m_trigger = input.m_live.m_signal.m_lane.m_standalone.m_value.m_trigger;
                v325.m_releaseRequested = input.m_live.m_signal.m_lane.m_standalone.m_value.m_releaseRequested;
                [[maybe_unused]] const auto v326 = AHDProcess::Process(state.m_processor.m_core.m_standalone, v325);
                const double v327 = state.m_processor.m_core.m_standalone.m_rawOutput;
                v328 = v327;
                v329 = v326.m_idle;
                v330 = v326.m_releasing;
            }
            else
            {
                v328 = v315;
                v329 = true;
                v330 = false;
            }

            const double v331 = static_cast<double>(v308);
            const double v332 = (v328 * v331);
            const bool v333 = (v201 == true);
            double v337;
            if (v333)
            {
                v337 = v332;
            }
            else
            {
                const double v334 = static_cast<double>(v308);
                const double v335 = (1.0 - v334);
                const double v336 = (v335 + v332);
                v337 = v336;
            }

            const float v338 = static_cast<float>(v337);
            const bool v339 = (input.m_live.m_signal.m_useHistory == true);
            bool v342;
            bool v343;
            if (v339)
            {
                const size_t v340 = (static_cast<size_t>(input.m_live.m_signal.m_lane.m_history.m_voice) % static_cast<size_t>(3));
                const size_t v341 = (static_cast<size_t>(input.m_live.m_signal.m_lane.m_history.m_voice) / static_cast<size_t>(3));
                v342 = ((((input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v341].m_events.m_trigger) >> v340) & 1u) != 0);
                v343 = input.m_live.m_signal.m_lane.m_history.m_packet.m_value.m_controls.m_ahd[v341].m_events.m_voiceCellCrossed;
            }
            else
            {
                v342 = input.m_live.m_signal.m_lane.m_standalone.m_value.m_trigger;
                v343 = input.m_live.m_signal.m_lane.m_standaloneCrossed;
            }

            const size_t v344 = state.m_processor.m_core.m_observation.m_stage;
            const bool v345 = (v329 == true);
            size_t v348;
            if (v345)
            {
                v348 = 0;
            }
            else
            {
                const bool v346 = (v330 == true);
                size_t v347;
                if (v346)
                {
                    v347 = 2;
                }
                else
                {
                    v347 = 1;
                }

                v348 = v347;
            }

            const bool v349 = (v344 == v348);
            bool v350;
            if (v349)
            {
                v350 = true;
            }
            else
            {
                v350 = false;
            }

            const bool v351 = !v350;
            bool v352;
            if (input.m_live.m_signal.m_lane.m_muting.m_enabled)
            {
                v352 = v342;
            }
            else
            {
                v352 = false;
            }

            bool v356;
            if (v352)
            {
                const bool v353 = (v344 == 0);
                bool v354;
                if (v353)
                {
                    v354 = true;
                }
                else
                {
                    v354 = false;
                }

                const bool v355 = !v354;
                v356 = v355;
            }
            else
            {
                v356 = false;
            }

            bool v357;
            if (v343)
            {
                v357 = v329;
            }
            else
            {
                v357 = false;
            }

            state.m_processor.m_core.m_observation.m_stage = v348;
            state.m_processor.m_core.m_observation.m_changed = v351;
            state.m_processor.m_core.m_observation.m_triggered = v342;
            state.m_processor.m_core.m_observation.m_voiceCellCrossed = v343;
            state.m_processor.m_core.m_observation.m_endBeforeTrigger = v356;
            state.m_processor.m_core.m_observation.m_endAfterCrossing = v357;
            state.m_processor.m_core.m_observation.m_amplitude = v308;
            v358 = v328;
            v359 = v329;
            v360 = v330;
            v361 = v338;
            v362 = v308;
            v363 = v303;
        }

        const bool v364 = (input.m_live.m_signal.m_lane.m_muting.m_enabled == true);
        float v369;
        if (v364)
        {
            const float v365 = (v361 * 0xd49a78p-22f);
            const float v366 = MultiChannelNumber<float, 1>::Splat(v365).Exp2()[0];
            const float v367 = (v366 - 1.0f);
            const float v368 = (v367 / 0x900000p-20f);
            v369 = v368;
        }
        else
        {
            v369 = v361;
        }

        Output output;
        output.m_voice.m_level = v358;
        output.m_voice.m_idle = v359;
        output.m_voice.m_releasing = v360;
        output.m_voice.m_sample = v361;
        output.m_voice.m_amplitude = v362;
        output.m_voice.m_muting = v363;
        output.m_voiceGain = v369;
        return output;
    }

};
