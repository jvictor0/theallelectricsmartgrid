#pragma once

// Generated from SmartGridOne.Envelope.processTrio. Do not edit.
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
struct AHDTrioModule
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            struct
            {
                Vector m_attackIncrement;
                Vector m_holdLoops;
                Vector m_decayIncrement;
                Vector m_amplitude;
                bool m_positivePolarity;
            } m_spec;

            struct
            {
                struct
                {
                    Vector m_attackMin;
                    Vector m_attackLogRatio;
                    Vector m_decayMin;
                    Vector m_decayLogRatio;
                    Vector m_holdLogBase;
                    Vector m_holdDenominator;
                } m_ranges;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_attack;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_hold;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_decay;

            } m_mapping;

            struct
            {
                struct m_localVoices_Element
                {
                    struct
                    {
                        size_t m_stage;
                        double m_position;
                        double m_startOutput;
                        double m_rawOutput;
                        double m_holdFactor;
                        double m_idlePhase;
                        bool m_armed;
                    } m_standalone;

                    double m_mutingLevel;
                    struct
                    {
                        size_t m_stage;
                        bool m_changed;
                        bool m_triggered;
                        bool m_voiceCellCrossed;
                        bool m_endBeforeTrigger;
                        bool m_endAfterCrossing;
                        float m_amplitude;
                    } m_observation;

                };

                std::array<m_localVoices_Element, 3> m_localVoices;
                std::array<AHDHistoryPlayback::State, 3> m_historyVoices;
            } m_core;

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
                    const Borrowed1& m_value;
                } m_history;

                struct
                {
                    const Borrowed2& m_value;
                } m_envelopes;

                size_t m_firstVoice;
                std::array<bool, 3> m_mutingGates;
                double m_mutingPhaseDelta;
                bool m_useVoiceGain;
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

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2>
    [[gnu::always_inline]] static Output Process(State& state, [[maybe_unused]] const Input<EncoderReader, Borrowed1, Borrowed2>& input)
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

        const Vector v22 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v4]);
        const bool v23 = (state.m_processor.m_mapping.m_attack.m_previous != v22);
        const bool v24 = (v23 == true);
        [[maybe_unused]] Vector v31;
        if (v24)
        {
            const Vector v25 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v4]);
            const Vector v26 = (v25 * state.m_processor.m_mapping.m_ranges.m_attackLogRatio);
            const Vector v27 = v26.Exp2();
            const Vector v28 = (v27 * state.m_processor.m_mapping.m_ranges.m_attackMin);
            const Vector v29 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v4]);
            state.m_processor.m_mapping.m_attack.m_previous = v29;
            state.m_processor.m_mapping.m_attack.m_mapped = v28;
            v31 = v28;
        }
        else
        {
            const Vector v30 = state.m_processor.m_mapping.m_attack.m_mapped;
            v31 = v30;
        }

        [[maybe_unused]] size_t v36;
        if (input.m_live.m_role == 0u)
        {
            const size_t v32 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
            v36 = v32;
        }
        else
        {
            [[maybe_unused]] size_t v35;
            if (input.m_live.m_role == 1u)
            {
                const size_t v33 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                v35 = v33;
            }
            else
            {
                const size_t v34 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                v35 = v34;
            }

            v36 = v35;
        }

        [[maybe_unused]] size_t v41;
        if (input.m_live.m_role == 0u)
        {
            const size_t v37 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
            v41 = v37;
        }
        else
        {
            [[maybe_unused]] size_t v40;
            if (input.m_live.m_role == 1u)
            {
                const size_t v38 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                v40 = v38;
            }
            else
            {
                const size_t v39 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                v40 = v39;
            }

            v41 = v40;
        }

        size_t v46;
        if (input.m_live.m_role == 0u)
        {
            const size_t v42 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
            v46 = v42;
        }
        else
        {
            size_t v45;
            if (input.m_live.m_role == 1u)
            {
                const size_t v43 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                v45 = v43;
            }
            else
            {
                const size_t v44 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                v45 = v44;
            }

            v46 = v45;
        }

        [[maybe_unused]] size_t v51;
        if (input.m_live.m_role == 0u)
        {
            const size_t v47 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
            v51 = v47;
        }
        else
        {
            [[maybe_unused]] size_t v50;
            if (input.m_live.m_role == 1u)
            {
                const size_t v48 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                v50 = v48;
            }
            else
            {
                const size_t v49 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                v50 = v49;
            }

            v51 = v50;
        }

        [[maybe_unused]] bool v53;
        if (input.m_live.m_role == 0u)
        {
            v53 = false;
        }
        else
        {
            [[maybe_unused]] bool v52;
            if (input.m_live.m_role == 1u)
            {
                v52 = true;
            }
            else
            {
                v52 = false;
            }

            v53 = v52;
        }

        const Vector v54 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v46]);
        const bool v55 = (state.m_processor.m_mapping.m_decay.m_previous != v54);
        const bool v56 = (v55 == true);
        [[maybe_unused]] Vector v63;
        if (v56)
        {
            const Vector v57 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v46]);
            const Vector v58 = (v57 * state.m_processor.m_mapping.m_ranges.m_decayLogRatio);
            const Vector v59 = v58.Exp2();
            const Vector v60 = (v59 * state.m_processor.m_mapping.m_ranges.m_decayMin);
            const Vector v61 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v46]);
            state.m_processor.m_mapping.m_decay.m_previous = v61;
            state.m_processor.m_mapping.m_decay.m_mapped = v60;
            v63 = v60;
        }
        else
        {
            const Vector v62 = state.m_processor.m_mapping.m_decay.m_mapped;
            v63 = v62;
        }

        [[maybe_unused]] size_t v68;
        if (input.m_live.m_role == 0u)
        {
            const size_t v64 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
            v68 = v64;
        }
        else
        {
            [[maybe_unused]] size_t v67;
            if (input.m_live.m_role == 1u)
            {
                const size_t v65 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                v67 = v65;
            }
            else
            {
                const size_t v66 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                v67 = v66;
            }

            v68 = v67;
        }

        size_t v73;
        if (input.m_live.m_role == 0u)
        {
            const size_t v69 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
            v73 = v69;
        }
        else
        {
            size_t v72;
            if (input.m_live.m_role == 1u)
            {
                const size_t v70 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                v72 = v70;
            }
            else
            {
                const size_t v71 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                v72 = v71;
            }

            v73 = v72;
        }

        [[maybe_unused]] size_t v78;
        if (input.m_live.m_role == 0u)
        {
            const size_t v74 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
            v78 = v74;
        }
        else
        {
            [[maybe_unused]] size_t v77;
            if (input.m_live.m_role == 1u)
            {
                const size_t v75 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                v77 = v75;
            }
            else
            {
                const size_t v76 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                v77 = v76;
            }

            v78 = v77;
        }

        [[maybe_unused]] size_t v83;
        if (input.m_live.m_role == 0u)
        {
            const size_t v79 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
            v83 = v79;
        }
        else
        {
            [[maybe_unused]] size_t v82;
            if (input.m_live.m_role == 1u)
            {
                const size_t v80 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                v82 = v80;
            }
            else
            {
                const size_t v81 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                v82 = v81;
            }

            v83 = v82;
        }

        [[maybe_unused]] bool v85;
        if (input.m_live.m_role == 0u)
        {
            v85 = false;
        }
        else
        {
            [[maybe_unused]] bool v84;
            if (input.m_live.m_role == 1u)
            {
                v84 = true;
            }
            else
            {
                v84 = false;
            }

            v85 = v84;
        }

        const bool v86 = (state.m_processor.m_mapping.m_hold.m_previous != input.m_encoders.m_getValue[v73]);
        const bool v87 = (v86 == true);
        [[maybe_unused]] Vector v139;
        if (v87)
        {
            [[maybe_unused]] size_t v92;
            if (input.m_live.m_role == 0u)
            {
                const size_t v88 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
                v92 = v88;
            }
            else
            {
                [[maybe_unused]] size_t v91;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v89 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                    v91 = v89;
                }
                else
                {
                    const size_t v90 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                    v91 = v90;
                }

                v92 = v91;
            }

            size_t v97;
            if (input.m_live.m_role == 0u)
            {
                const size_t v93 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
                v97 = v93;
            }
            else
            {
                size_t v96;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v94 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                    v96 = v94;
                }
                else
                {
                    const size_t v95 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                    v96 = v95;
                }

                v97 = v96;
            }

            [[maybe_unused]] size_t v102;
            if (input.m_live.m_role == 0u)
            {
                const size_t v98 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
                v102 = v98;
            }
            else
            {
                [[maybe_unused]] size_t v101;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v99 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                    v101 = v99;
                }
                else
                {
                    const size_t v100 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                    v101 = v100;
                }

                v102 = v101;
            }

            [[maybe_unused]] size_t v107;
            if (input.m_live.m_role == 0u)
            {
                const size_t v103 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
                v107 = v103;
            }
            else
            {
                [[maybe_unused]] size_t v106;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v104 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                    v106 = v104;
                }
                else
                {
                    const size_t v105 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                    v106 = v105;
                }

                v107 = v106;
            }

            [[maybe_unused]] bool v109;
            if (input.m_live.m_role == 0u)
            {
                v109 = false;
            }
            else
            {
                [[maybe_unused]] bool v108;
                if (input.m_live.m_role == 1u)
                {
                    v108 = true;
                }
                else
                {
                    v108 = false;
                }

                v109 = v108;
            }

            const Vector v110 = (input.m_encoders.m_getValue[v97] * state.m_processor.m_mapping.m_ranges.m_holdLogBase);
            const Vector v111 = v110.Exp2();
            const Vector v112 = (v111 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v113 = (v112 / state.m_processor.m_mapping.m_ranges.m_holdDenominator);
            const Vector v114 = (v113 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-19f : 0x10000000000000p-48)));
            [[maybe_unused]] size_t v119;
            if (input.m_live.m_role == 0u)
            {
                const size_t v115 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
                v119 = v115;
            }
            else
            {
                [[maybe_unused]] size_t v118;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v116 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                    v118 = v116;
                }
                else
                {
                    const size_t v117 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                    v118 = v117;
                }

                v119 = v118;
            }

            size_t v124;
            if (input.m_live.m_role == 0u)
            {
                const size_t v120 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
                v124 = v120;
            }
            else
            {
                size_t v123;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v121 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                    v123 = v121;
                }
                else
                {
                    const size_t v122 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                    v123 = v122;
                }

                v124 = v123;
            }

            [[maybe_unused]] size_t v129;
            if (input.m_live.m_role == 0u)
            {
                const size_t v125 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
                v129 = v125;
            }
            else
            {
                [[maybe_unused]] size_t v128;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v126 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                    v128 = v126;
                }
                else
                {
                    const size_t v127 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                    v128 = v127;
                }

                v129 = v128;
            }

            [[maybe_unused]] size_t v134;
            if (input.m_live.m_role == 0u)
            {
                const size_t v130 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
                v134 = v130;
            }
            else
            {
                [[maybe_unused]] size_t v133;
                if (input.m_live.m_role == 1u)
                {
                    const size_t v131 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                    v133 = v131;
                }
                else
                {
                    const size_t v132 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                    v133 = v132;
                }

                v134 = v133;
            }

            [[maybe_unused]] bool v136;
            if (input.m_live.m_role == 0u)
            {
                v136 = false;
            }
            else
            {
                [[maybe_unused]] bool v135;
                if (input.m_live.m_role == 1u)
                {
                    v135 = true;
                }
                else
                {
                    v135 = false;
                }

                v136 = v135;
            }

            const Vector v137 = input.m_encoders.m_getValue[v124];
            state.m_processor.m_mapping.m_hold.m_previous = v137;
            state.m_processor.m_mapping.m_hold.m_mapped = v114;
            v139 = v114;
        }
        else
        {
            const Vector v138 = state.m_processor.m_mapping.m_hold.m_mapped;
            v139 = v138;
        }

        [[maybe_unused]] size_t v144;
        if (input.m_live.m_role == 0u)
        {
            const size_t v140 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
            v144 = v140;
        }
        else
        {
            [[maybe_unused]] size_t v143;
            if (input.m_live.m_role == 1u)
            {
                const size_t v141 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                v143 = v141;
            }
            else
            {
                const size_t v142 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                v143 = v142;
            }

            v144 = v143;
        }

        [[maybe_unused]] size_t v149;
        if (input.m_live.m_role == 0u)
        {
            const size_t v145 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
            v149 = v145;
        }
        else
        {
            [[maybe_unused]] size_t v148;
            if (input.m_live.m_role == 1u)
            {
                const size_t v146 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                v148 = v146;
            }
            else
            {
                const size_t v147 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                v148 = v147;
            }

            v149 = v148;
        }

        [[maybe_unused]] size_t v154;
        if (input.m_live.m_role == 0u)
        {
            const size_t v150 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
            v154 = v150;
        }
        else
        {
            [[maybe_unused]] size_t v153;
            if (input.m_live.m_role == 1u)
            {
                const size_t v151 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                v153 = v151;
            }
            else
            {
                const size_t v152 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                v153 = v152;
            }

            v154 = v153;
        }

        size_t v159;
        if (input.m_live.m_role == 0u)
        {
            const size_t v155 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
            v159 = v155;
        }
        else
        {
            size_t v158;
            if (input.m_live.m_role == 1u)
            {
                const size_t v156 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                v158 = v156;
            }
            else
            {
                const size_t v157 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                v158 = v157;
            }

            v159 = v158;
        }

        [[maybe_unused]] bool v161;
        if (input.m_live.m_role == 0u)
        {
            v161 = false;
        }
        else
        {
            [[maybe_unused]] bool v160;
            if (input.m_live.m_role == 1u)
            {
                v160 = true;
            }
            else
            {
                v160 = false;
            }

            v161 = v160;
        }

        [[maybe_unused]] size_t v166;
        if (input.m_live.m_role == 0u)
        {
            const size_t v162 = (static_cast<size_t>(99) + static_cast<size_t>(input.m_live.m_trio));
            v166 = v162;
        }
        else
        {
            [[maybe_unused]] size_t v165;
            if (input.m_live.m_role == 1u)
            {
                const size_t v163 = (static_cast<size_t>(87) + static_cast<size_t>(input.m_live.m_trio));
                v165 = v163;
            }
            else
            {
                const size_t v164 = (static_cast<size_t>(39) + static_cast<size_t>(input.m_live.m_trio));
                v165 = v164;
            }

            v166 = v165;
        }

        [[maybe_unused]] size_t v171;
        if (input.m_live.m_role == 0u)
        {
            const size_t v167 = (static_cast<size_t>(102) + static_cast<size_t>(input.m_live.m_trio));
            v171 = v167;
        }
        else
        {
            [[maybe_unused]] size_t v170;
            if (input.m_live.m_role == 1u)
            {
                const size_t v168 = (static_cast<size_t>(90) + static_cast<size_t>(input.m_live.m_trio));
                v170 = v168;
            }
            else
            {
                const size_t v169 = (static_cast<size_t>(42) + static_cast<size_t>(input.m_live.m_trio));
                v170 = v169;
            }

            v171 = v170;
        }

        [[maybe_unused]] size_t v176;
        if (input.m_live.m_role == 0u)
        {
            const size_t v172 = (static_cast<size_t>(105) + static_cast<size_t>(input.m_live.m_trio));
            v176 = v172;
        }
        else
        {
            [[maybe_unused]] size_t v175;
            if (input.m_live.m_role == 1u)
            {
                const size_t v173 = (static_cast<size_t>(93) + static_cast<size_t>(input.m_live.m_trio));
                v175 = v173;
            }
            else
            {
                const size_t v174 = (static_cast<size_t>(45) + static_cast<size_t>(input.m_live.m_trio));
                v175 = v174;
            }

            v176 = v175;
        }

        [[maybe_unused]] size_t v181;
        if (input.m_live.m_role == 0u)
        {
            const size_t v177 = (static_cast<size_t>(108) + static_cast<size_t>(input.m_live.m_trio));
            v181 = v177;
        }
        else
        {
            [[maybe_unused]] size_t v180;
            if (input.m_live.m_role == 1u)
            {
                const size_t v178 = (static_cast<size_t>(96) + static_cast<size_t>(input.m_live.m_trio));
                v180 = v178;
            }
            else
            {
                const size_t v179 = (static_cast<size_t>(48) + static_cast<size_t>(input.m_live.m_trio));
                v180 = v179;
            }

            v181 = v180;
        }

        bool v183;
        if (input.m_live.m_role == 0u)
        {
            v183 = false;
        }
        else
        {
            bool v182;
            if (input.m_live.m_role == 1u)
            {
                v182 = true;
            }
            else
            {
                v182 = false;
            }

            v183 = v182;
        }

        const Vector v190 = state.m_processor.m_mapping.m_attack.m_mapped;
        const Vector v191 = state.m_processor.m_mapping.m_hold.m_mapped;
        const Vector v192 = state.m_processor.m_mapping.m_decay.m_mapped;
        const Vector v193 = input.m_encoders.m_getValue[v159];
        state.m_processor.m_spec.m_attackIncrement = v190;
        state.m_processor.m_spec.m_holdLoops = v191;
        state.m_processor.m_spec.m_decayIncrement = v192;
        state.m_processor.m_spec.m_amplitude = v193;
        state.m_processor.m_spec.m_positivePolarity = v183;
        const Vector v194 = state.m_processor.m_spec.m_attackIncrement;
        const Vector v195 = state.m_processor.m_spec.m_holdLoops;
        const Vector v196 = state.m_processor.m_spec.m_decayIncrement;
        const Vector v197 = state.m_processor.m_spec.m_amplitude;
        const bool v198 = state.m_processor.m_spec.m_positivePolarity;
        const bool v199 = (input.m_live.m_signal.m_useHistory == true);
        double v796;
        bool v797;
        bool v798;
        float v799;
        float v800;
        float v801;
        double v802;
        bool v803;
        bool v804;
        float v805;
        float v806;
        float v807;
        double v808;
        bool v809;
        bool v810;
        float v811;
        float v812;
        float v813;
        Vector v814;
        if (v199)
        {
            const double v200 = state.m_processor.m_core.m_localVoices[0].m_mutingLevel;
            const bool v201 = (input.m_live.m_signal.m_useVoiceGain == true);
            float v229;
            if (v201)
            {
                const bool v202 = (input.m_live.m_signal.m_mutingPhaseDelta < 0.0);
                double v204;
                if (v202)
                {
                    const double v203 = (-input.m_live.m_signal.m_mutingPhaseDelta);
                    v204 = v203;
                }
                else
                {
                    v204 = input.m_live.m_signal.m_mutingPhaseDelta;
                }

                const bool v205 = (input.m_live.m_signal.m_mutingGates[0] == true);
                double v226;
                if (v205)
                {
                    static_assert(Size == 3);
                    const float v206 = static_cast<float>(state.m_processor.m_spec.m_attackIncrement[0]);
                    const double v207 = static_cast<double>(v206);
                    const double v208 = (v204 * v207);
                    const double v209 = (v200 + v208);
                    const bool v210 = (v209 < 1.0);
                    double v215;
                    if (v210)
                    {
                        static_assert(Size == 3);
                        const float v211 = static_cast<float>(state.m_processor.m_spec.m_attackIncrement[0]);
                        const double v212 = static_cast<double>(v211);
                        const double v213 = (v204 * v212);
                        const double v214 = (v200 + v213);
                        v215 = v214;
                    }
                    else
                    {
                        v215 = 1.0;
                    }

                    v226 = v215;
                }
                else
                {
                    static_assert(Size == 3);
                    const float v216 = static_cast<float>(state.m_processor.m_spec.m_decayIncrement[0]);
                    const double v217 = static_cast<double>(v216);
                    const double v218 = (v204 * v217);
                    const double v219 = (v200 - v218);
                    const bool v220 = (0.0 < v219);
                    double v225;
                    if (v220)
                    {
                        static_assert(Size == 3);
                        const float v221 = static_cast<float>(state.m_processor.m_spec.m_decayIncrement[0]);
                        const double v222 = static_cast<double>(v221);
                        const double v223 = (v204 * v222);
                        const double v224 = (v200 - v223);
                        v225 = v224;
                    }
                    else
                    {
                        v225 = 0.0;
                    }

                    v226 = v225;
                }

                state.m_processor.m_core.m_localVoices[0].m_mutingLevel = v226;
                const float v227 = static_cast<float>(v226);
                v229 = v227;
            }
            else
            {
                const float v228 = static_cast<float>(v200);
                v229 = v228;
            }

            const double v230 = state.m_processor.m_core.m_localVoices[1].m_mutingLevel;
            const bool v231 = (input.m_live.m_signal.m_useVoiceGain == true);
            float v259;
            if (v231)
            {
                const bool v232 = (input.m_live.m_signal.m_mutingPhaseDelta < 0.0);
                double v234;
                if (v232)
                {
                    const double v233 = (-input.m_live.m_signal.m_mutingPhaseDelta);
                    v234 = v233;
                }
                else
                {
                    v234 = input.m_live.m_signal.m_mutingPhaseDelta;
                }

                const bool v235 = (input.m_live.m_signal.m_mutingGates[1] == true);
                double v256;
                if (v235)
                {
                    static_assert(Size == 3);
                    const float v236 = static_cast<float>(v194[1]);
                    const double v237 = static_cast<double>(v236);
                    const double v238 = (v234 * v237);
                    const double v239 = (v230 + v238);
                    const bool v240 = (v239 < 1.0);
                    double v245;
                    if (v240)
                    {
                        static_assert(Size == 3);
                        const float v241 = static_cast<float>(v194[1]);
                        const double v242 = static_cast<double>(v241);
                        const double v243 = (v234 * v242);
                        const double v244 = (v230 + v243);
                        v245 = v244;
                    }
                    else
                    {
                        v245 = 1.0;
                    }

                    v256 = v245;
                }
                else
                {
                    static_assert(Size == 3);
                    const float v246 = static_cast<float>(v196[1]);
                    const double v247 = static_cast<double>(v246);
                    const double v248 = (v234 * v247);
                    const double v249 = (v230 - v248);
                    const bool v250 = (0.0 < v249);
                    double v255;
                    if (v250)
                    {
                        static_assert(Size == 3);
                        const float v251 = static_cast<float>(v196[1]);
                        const double v252 = static_cast<double>(v251);
                        const double v253 = (v234 * v252);
                        const double v254 = (v230 - v253);
                        v255 = v254;
                    }
                    else
                    {
                        v255 = 0.0;
                    }

                    v256 = v255;
                }

                state.m_processor.m_core.m_localVoices[1].m_mutingLevel = v256;
                const float v257 = static_cast<float>(v256);
                v259 = v257;
            }
            else
            {
                const float v258 = static_cast<float>(v230);
                v259 = v258;
            }

            const double v260 = state.m_processor.m_core.m_localVoices[2].m_mutingLevel;
            const bool v261 = (input.m_live.m_signal.m_useVoiceGain == true);
            float v289;
            if (v261)
            {
                const bool v262 = (input.m_live.m_signal.m_mutingPhaseDelta < 0.0);
                double v264;
                if (v262)
                {
                    const double v263 = (-input.m_live.m_signal.m_mutingPhaseDelta);
                    v264 = v263;
                }
                else
                {
                    v264 = input.m_live.m_signal.m_mutingPhaseDelta;
                }

                const bool v265 = (input.m_live.m_signal.m_mutingGates[2] == true);
                double v286;
                if (v265)
                {
                    static_assert(Size == 3);
                    const float v266 = static_cast<float>(v194[2]);
                    const double v267 = static_cast<double>(v266);
                    const double v268 = (v264 * v267);
                    const double v269 = (v260 + v268);
                    const bool v270 = (v269 < 1.0);
                    double v275;
                    if (v270)
                    {
                        static_assert(Size == 3);
                        const float v271 = static_cast<float>(v194[2]);
                        const double v272 = static_cast<double>(v271);
                        const double v273 = (v264 * v272);
                        const double v274 = (v260 + v273);
                        v275 = v274;
                    }
                    else
                    {
                        v275 = 1.0;
                    }

                    v286 = v275;
                }
                else
                {
                    static_assert(Size == 3);
                    const float v276 = static_cast<float>(v196[2]);
                    const double v277 = static_cast<double>(v276);
                    const double v278 = (v264 * v277);
                    const double v279 = (v260 - v278);
                    const bool v280 = (0.0 < v279);
                    double v285;
                    if (v280)
                    {
                        static_assert(Size == 3);
                        const float v281 = static_cast<float>(v196[2]);
                        const double v282 = static_cast<double>(v281);
                        const double v283 = (v264 * v282);
                        const double v284 = (v260 - v283);
                        v285 = v284;
                    }
                    else
                    {
                        v285 = 0.0;
                    }

                    v286 = v285;
                }

                state.m_processor.m_core.m_localVoices[2].m_mutingLevel = v286;
                const float v287 = static_cast<float>(v286);
                v289 = v287;
            }
            else
            {
                const float v288 = static_cast<float>(v260);
                v289 = v288;
            }

            const bool v290 = (input.m_live.m_signal.m_useVoiceGain == true);
            Vector v304;
            if (v290)
            {
                static_assert(Size == 3);
                Vector v291{};
                for (std::size_t v292 = 0; v292 < 3; ++v292)
                {
                    const bool v293 = (v292 == 0);
                    bool v294;
                    if (v293)
                    {
                        v294 = true;
                    }
                    else
                    {
                        v294 = false;
                    }

                    const bool v295 = (v294 == true);
                    float v300;
                    if (v295)
                    {
                        v300 = v229;
                    }
                    else
                    {
                        const bool v296 = (v292 == 1);
                        bool v297;
                        if (v296)
                        {
                            v297 = true;
                        }
                        else
                        {
                            v297 = false;
                        }

                        const bool v298 = (v297 == true);
                        float v299;
                        if (v298)
                        {
                            v299 = v259;
                        }
                        else
                        {
                            v299 = v289;
                        }

                        v300 = v299;
                    }

                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v291[v292] = v300;
                }

                const Vector v301 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v197);
                const Vector v302 = (v301 * v291);
                const Vector v303 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v302);
                v304 = v303;
            }
            else
            {
                v304 = v197;
            }

            static_assert(Size == 3);
            const float v305 = static_cast<float>(v194[0]);
            static_assert(Size == 3);
            const float v306 = static_cast<float>(v195[0]);
            static_assert(Size == 3);
            const float v307 = static_cast<float>(v196[0]);
            static_assert(Size == 3);
            static_assert(Size == 3);
            const float v309 = static_cast<float>(v304[0]);
            const double v310 = static_cast<double>(v305);
            const double v311 = static_cast<double>(v306);
            const double v312 = static_cast<double>(v307);
            const double v313 = static_cast<double>(input.m_live.m_signal.m_envelopes.m_value[0].m_releaseFactor);
            const size_t v314 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
            const size_t v315 = (static_cast<size_t>(v314) / static_cast<size_t>(3));
            const size_t v316 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
            const size_t v317 = (static_cast<size_t>(v316) % static_cast<size_t>(3));
            bool v318;
            if (input.m_live.m_signal.m_history.m_value.m_change.m_present)
            {
                v318 = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v315].m_present;
            }
            else
            {
                v318 = false;
            }

            bool v321;
            if (v318)
            {
                const bool v319 = (input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v315].m_value.m_direction == 0u);
                bool v320;
                if (v319)
                {
                    v320 = true;
                }
                else
                {
                    v320 = false;
                }

                v321 = v320;
            }
            else
            {
                v321 = false;
            }

            bool v324;
            if (v318)
            {
                const bool v322 = (input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v315].m_value.m_direction == 1u);
                bool v323;
                if (v322)
                {
                    v323 = true;
                }
                else
                {
                    v323 = false;
                }

                v324 = v323;
            }
            else
            {
                v324 = false;
            }

            bool v326;
            if (v324)
            {
                const size_t v325 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
                v326 = ((((input.m_live.m_signal.m_history.m_value.m_change.m_value.m_noteStarted) >> v325) & 1u) != 0);
            }
            else
            {
                v326 = false;
            }

            bool v327;
            if (input.m_live.m_signal.m_history.m_value.m_change.m_present)
            {
                v327 = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_started;
            }
            else
            {
                v327 = false;
            }

            AHDHistoryPlayback::Output v328;
            {
                AHDHistoryPlayback::Input v329;
                v329.m_settings.m_attackIncrement = v310;
                v329.m_settings.m_holdLoops = v311;
                v329.m_settings.m_decayIncrement = v312;
                v329.m_settings.m_releaseFactor = v313;
                v329.m_deltas.m_deltaPhase = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v315].m_deltas.m_deltaPhase;
                v329.m_deltas.m_releaseDelta = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v315].m_deltas.m_releaseDelta;
                v329.m_holdFactor = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v315].m_events.m_holdFactor;
                v329.m_forwardCrossing = v321;
                v329.m_backwardCrossing = v324;
                v329.m_trigger = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v315].m_events.m_trigger) >> v317) & 1u) != 0);
                v329.m_reverseTrigger = v326;
                v329.m_releaseRequested = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v315].m_events.m_release) >> v317) & 1u) != 0);
                v329.m_subsampleTrigger = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v315].m_events.m_subsampleTrigger;
                v329.m_edgePhase = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v315].m_value.m_phase;
                v329.m_phase = input.m_live.m_signal.m_history.m_value.m_controls.m_phase;
                v329.m_transportRunning = input.m_live.m_signal.m_history.m_value.m_controls.m_transportRunning;
                v329.m_started = v327;
                v329.m_turnaroundPhase.m_present = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v315].m_turnaroundPhase.m_present;
                v329.m_turnaroundPhase.m_value = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v315].m_turnaroundPhase.m_value;
                v328 = AHDHistoryPlayback::Process(state.m_processor.m_core.m_historyVoices[0], v329);
            }
            const double v330 = v328.m_level;
            state.m_processor.m_core.m_localVoices[0].m_standalone.m_rawOutput = v330;
            const double v331 = static_cast<double>(v309);
            const double v332 = (v328.m_level * v331);
            const bool v333 = (v198 == true);
            double v337;
            if (v333)
            {
                v337 = v332;
            }
            else
            {
                const double v334 = static_cast<double>(v309);
                const double v335 = (1.0 - v334);
                const double v336 = (v335 + v332);
                v337 = v336;
            }

            const float v338 = static_cast<float>(v337);
            const size_t v339 = state.m_processor.m_core.m_localVoices[0].m_observation.m_stage;
            const bool v340 = (v328.m_idle == true);
            size_t v343;
            if (v340)
            {
                v343 = 0;
            }
            else
            {
                const bool v341 = (v328.m_releasing == true);
                size_t v342;
                if (v341)
                {
                    v342 = 2;
                }
                else
                {
                    v342 = 1;
                }

                v343 = v342;
            }

            const bool v344 = (v339 == v343);
            bool v345;
            if (v344)
            {
                v345 = true;
            }
            else
            {
                v345 = false;
            }

            const bool v346 = !v345;
            const size_t v347 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
            const size_t v348 = (static_cast<size_t>(v347) % static_cast<size_t>(3));
            const size_t v349 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
            const size_t v350 = (static_cast<size_t>(v349) / static_cast<size_t>(3));
            const size_t v353 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
            const size_t v354 = (static_cast<size_t>(v353) / static_cast<size_t>(3));
            bool v359;
            if (input.m_live.m_signal.m_useVoiceGain)
            {
                const size_t v355 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
                const size_t v356 = (static_cast<size_t>(v355) % static_cast<size_t>(3));
                const size_t v357 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
                const size_t v358 = (static_cast<size_t>(v357) / static_cast<size_t>(3));
                v359 = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v358].m_events.m_trigger) >> v356) & 1u) != 0);
            }
            else
            {
                v359 = false;
            }

            bool v363;
            if (v359)
            {
                const bool v360 = (v339 == 0);
                bool v361;
                if (v360)
                {
                    v361 = true;
                }
                else
                {
                    v361 = false;
                }

                const bool v362 = !v361;
                v363 = v362;
            }
            else
            {
                v363 = false;
            }

            const size_t v366 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(0));
            const size_t v367 = (static_cast<size_t>(v366) / static_cast<size_t>(3));
            bool v368;
            if (input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v367].m_events.m_voiceCellCrossed)
            {
                v368 = v328.m_idle;
            }
            else
            {
                v368 = false;
            }

            const bool v369 = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v350].m_events.m_trigger) >> v348) & 1u) != 0);
            const bool v370 = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v354].m_events.m_voiceCellCrossed;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_stage = v343;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_changed = v346;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_triggered = v369;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_voiceCellCrossed = v370;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_endBeforeTrigger = v363;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_endAfterCrossing = v368;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_amplitude = v309;
            static_assert(Size == 3);
            const float v371 = static_cast<float>(v194[1]);
            static_assert(Size == 3);
            const float v372 = static_cast<float>(v195[1]);
            static_assert(Size == 3);
            const float v373 = static_cast<float>(v196[1]);
            static_assert(Size == 3);
            static_assert(Size == 3);
            const float v375 = static_cast<float>(v304[1]);
            const double v376 = static_cast<double>(v371);
            const double v377 = static_cast<double>(v372);
            const double v378 = static_cast<double>(v373);
            const double v379 = static_cast<double>(input.m_live.m_signal.m_envelopes.m_value[1].m_releaseFactor);
            const size_t v380 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
            const size_t v381 = (static_cast<size_t>(v380) / static_cast<size_t>(3));
            const size_t v382 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
            const size_t v383 = (static_cast<size_t>(v382) % static_cast<size_t>(3));
            bool v384;
            if (input.m_live.m_signal.m_history.m_value.m_change.m_present)
            {
                v384 = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v381].m_present;
            }
            else
            {
                v384 = false;
            }

            bool v387;
            if (v384)
            {
                const bool v385 = (input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v381].m_value.m_direction == 0u);
                bool v386;
                if (v385)
                {
                    v386 = true;
                }
                else
                {
                    v386 = false;
                }

                v387 = v386;
            }
            else
            {
                v387 = false;
            }

            bool v390;
            if (v384)
            {
                const bool v388 = (input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v381].m_value.m_direction == 1u);
                bool v389;
                if (v388)
                {
                    v389 = true;
                }
                else
                {
                    v389 = false;
                }

                v390 = v389;
            }
            else
            {
                v390 = false;
            }

            bool v392;
            if (v390)
            {
                const size_t v391 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
                v392 = ((((input.m_live.m_signal.m_history.m_value.m_change.m_value.m_noteStarted) >> v391) & 1u) != 0);
            }
            else
            {
                v392 = false;
            }

            bool v393;
            if (input.m_live.m_signal.m_history.m_value.m_change.m_present)
            {
                v393 = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_started;
            }
            else
            {
                v393 = false;
            }

            AHDHistoryPlayback::Output v394;
            {
                AHDHistoryPlayback::Input v395;
                v395.m_settings.m_attackIncrement = v376;
                v395.m_settings.m_holdLoops = v377;
                v395.m_settings.m_decayIncrement = v378;
                v395.m_settings.m_releaseFactor = v379;
                v395.m_deltas.m_deltaPhase = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v381].m_deltas.m_deltaPhase;
                v395.m_deltas.m_releaseDelta = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v381].m_deltas.m_releaseDelta;
                v395.m_holdFactor = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v381].m_events.m_holdFactor;
                v395.m_forwardCrossing = v387;
                v395.m_backwardCrossing = v390;
                v395.m_trigger = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v381].m_events.m_trigger) >> v383) & 1u) != 0);
                v395.m_reverseTrigger = v392;
                v395.m_releaseRequested = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v381].m_events.m_release) >> v383) & 1u) != 0);
                v395.m_subsampleTrigger = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v381].m_events.m_subsampleTrigger;
                v395.m_edgePhase = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v381].m_value.m_phase;
                v395.m_phase = input.m_live.m_signal.m_history.m_value.m_controls.m_phase;
                v395.m_transportRunning = input.m_live.m_signal.m_history.m_value.m_controls.m_transportRunning;
                v395.m_started = v393;
                v395.m_turnaroundPhase.m_present = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v381].m_turnaroundPhase.m_present;
                v395.m_turnaroundPhase.m_value = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v381].m_turnaroundPhase.m_value;
                v394 = AHDHistoryPlayback::Process(state.m_processor.m_core.m_historyVoices[1], v395);
            }
            const double v396 = v394.m_level;
            state.m_processor.m_core.m_localVoices[1].m_standalone.m_rawOutput = v396;
            const double v397 = static_cast<double>(v375);
            const double v398 = (v394.m_level * v397);
            const bool v399 = (v198 == true);
            double v403;
            if (v399)
            {
                v403 = v398;
            }
            else
            {
                const double v400 = static_cast<double>(v375);
                const double v401 = (1.0 - v400);
                const double v402 = (v401 + v398);
                v403 = v402;
            }

            const float v404 = static_cast<float>(v403);
            const size_t v405 = state.m_processor.m_core.m_localVoices[1].m_observation.m_stage;
            const bool v406 = (v394.m_idle == true);
            size_t v409;
            if (v406)
            {
                v409 = 0;
            }
            else
            {
                const bool v407 = (v394.m_releasing == true);
                size_t v408;
                if (v407)
                {
                    v408 = 2;
                }
                else
                {
                    v408 = 1;
                }

                v409 = v408;
            }

            const bool v410 = (v405 == v409);
            bool v411;
            if (v410)
            {
                v411 = true;
            }
            else
            {
                v411 = false;
            }

            const bool v412 = !v411;
            const size_t v413 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
            const size_t v414 = (static_cast<size_t>(v413) % static_cast<size_t>(3));
            const size_t v415 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
            const size_t v416 = (static_cast<size_t>(v415) / static_cast<size_t>(3));
            const size_t v419 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
            const size_t v420 = (static_cast<size_t>(v419) / static_cast<size_t>(3));
            bool v425;
            if (input.m_live.m_signal.m_useVoiceGain)
            {
                const size_t v421 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
                const size_t v422 = (static_cast<size_t>(v421) % static_cast<size_t>(3));
                const size_t v423 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
                const size_t v424 = (static_cast<size_t>(v423) / static_cast<size_t>(3));
                v425 = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v424].m_events.m_trigger) >> v422) & 1u) != 0);
            }
            else
            {
                v425 = false;
            }

            bool v429;
            if (v425)
            {
                const bool v426 = (v405 == 0);
                bool v427;
                if (v426)
                {
                    v427 = true;
                }
                else
                {
                    v427 = false;
                }

                const bool v428 = !v427;
                v429 = v428;
            }
            else
            {
                v429 = false;
            }

            const size_t v432 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(1));
            const size_t v433 = (static_cast<size_t>(v432) / static_cast<size_t>(3));
            bool v434;
            if (input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v433].m_events.m_voiceCellCrossed)
            {
                v434 = v394.m_idle;
            }
            else
            {
                v434 = false;
            }

            const bool v435 = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v416].m_events.m_trigger) >> v414) & 1u) != 0);
            const bool v436 = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v420].m_events.m_voiceCellCrossed;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_stage = v409;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_changed = v412;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_triggered = v435;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_voiceCellCrossed = v436;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_endBeforeTrigger = v429;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_endAfterCrossing = v434;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_amplitude = v375;
            static_assert(Size == 3);
            const float v437 = static_cast<float>(v194[2]);
            static_assert(Size == 3);
            const float v438 = static_cast<float>(v195[2]);
            static_assert(Size == 3);
            const float v439 = static_cast<float>(v196[2]);
            static_assert(Size == 3);
            static_assert(Size == 3);
            const float v441 = static_cast<float>(v304[2]);
            const double v442 = static_cast<double>(v437);
            const double v443 = static_cast<double>(v438);
            const double v444 = static_cast<double>(v439);
            const double v445 = static_cast<double>(input.m_live.m_signal.m_envelopes.m_value[2].m_releaseFactor);
            const size_t v446 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
            const size_t v447 = (static_cast<size_t>(v446) / static_cast<size_t>(3));
            const size_t v448 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
            const size_t v449 = (static_cast<size_t>(v448) % static_cast<size_t>(3));
            bool v450;
            if (input.m_live.m_signal.m_history.m_value.m_change.m_present)
            {
                v450 = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v447].m_present;
            }
            else
            {
                v450 = false;
            }

            bool v453;
            if (v450)
            {
                const bool v451 = (input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v447].m_value.m_direction == 0u);
                bool v452;
                if (v451)
                {
                    v452 = true;
                }
                else
                {
                    v452 = false;
                }

                v453 = v452;
            }
            else
            {
                v453 = false;
            }

            bool v456;
            if (v450)
            {
                const bool v454 = (input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v447].m_value.m_direction == 1u);
                bool v455;
                if (v454)
                {
                    v455 = true;
                }
                else
                {
                    v455 = false;
                }

                v456 = v455;
            }
            else
            {
                v456 = false;
            }

            bool v458;
            if (v456)
            {
                const size_t v457 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
                v458 = ((((input.m_live.m_signal.m_history.m_value.m_change.m_value.m_noteStarted) >> v457) & 1u) != 0);
            }
            else
            {
                v458 = false;
            }

            bool v459;
            if (input.m_live.m_signal.m_history.m_value.m_change.m_present)
            {
                v459 = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_started;
            }
            else
            {
                v459 = false;
            }

            AHDHistoryPlayback::Output v460;
            {
                AHDHistoryPlayback::Input v461;
                v461.m_settings.m_attackIncrement = v442;
                v461.m_settings.m_holdLoops = v443;
                v461.m_settings.m_decayIncrement = v444;
                v461.m_settings.m_releaseFactor = v445;
                v461.m_deltas.m_deltaPhase = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v447].m_deltas.m_deltaPhase;
                v461.m_deltas.m_releaseDelta = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v447].m_deltas.m_releaseDelta;
                v461.m_holdFactor = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v447].m_events.m_holdFactor;
                v461.m_forwardCrossing = v453;
                v461.m_backwardCrossing = v456;
                v461.m_trigger = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v447].m_events.m_trigger) >> v449) & 1u) != 0);
                v461.m_reverseTrigger = v458;
                v461.m_releaseRequested = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v447].m_events.m_release) >> v449) & 1u) != 0);
                v461.m_subsampleTrigger = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v447].m_events.m_subsampleTrigger;
                v461.m_edgePhase = input.m_live.m_signal.m_history.m_value.m_change.m_value.m_crossings[v447].m_value.m_phase;
                v461.m_phase = input.m_live.m_signal.m_history.m_value.m_controls.m_phase;
                v461.m_transportRunning = input.m_live.m_signal.m_history.m_value.m_controls.m_transportRunning;
                v461.m_started = v459;
                v461.m_turnaroundPhase.m_present = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v447].m_turnaroundPhase.m_present;
                v461.m_turnaroundPhase.m_value = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v447].m_turnaroundPhase.m_value;
                v460 = AHDHistoryPlayback::Process(state.m_processor.m_core.m_historyVoices[2], v461);
            }
            const double v462 = v460.m_level;
            state.m_processor.m_core.m_localVoices[2].m_standalone.m_rawOutput = v462;
            const double v463 = static_cast<double>(v441);
            const double v464 = (v460.m_level * v463);
            const bool v465 = (v198 == true);
            double v469;
            if (v465)
            {
                v469 = v464;
            }
            else
            {
                const double v466 = static_cast<double>(v441);
                const double v467 = (1.0 - v466);
                const double v468 = (v467 + v464);
                v469 = v468;
            }

            const float v470 = static_cast<float>(v469);
            const size_t v471 = state.m_processor.m_core.m_localVoices[2].m_observation.m_stage;
            const bool v472 = (v460.m_idle == true);
            size_t v475;
            if (v472)
            {
                v475 = 0;
            }
            else
            {
                const bool v473 = (v460.m_releasing == true);
                size_t v474;
                if (v473)
                {
                    v474 = 2;
                }
                else
                {
                    v474 = 1;
                }

                v475 = v474;
            }

            const bool v476 = (v471 == v475);
            bool v477;
            if (v476)
            {
                v477 = true;
            }
            else
            {
                v477 = false;
            }

            const bool v478 = !v477;
            const size_t v479 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
            const size_t v480 = (static_cast<size_t>(v479) % static_cast<size_t>(3));
            const size_t v481 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
            const size_t v482 = (static_cast<size_t>(v481) / static_cast<size_t>(3));
            const size_t v485 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
            const size_t v486 = (static_cast<size_t>(v485) / static_cast<size_t>(3));
            bool v491;
            if (input.m_live.m_signal.m_useVoiceGain)
            {
                const size_t v487 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
                const size_t v488 = (static_cast<size_t>(v487) % static_cast<size_t>(3));
                const size_t v489 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
                const size_t v490 = (static_cast<size_t>(v489) / static_cast<size_t>(3));
                v491 = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v490].m_events.m_trigger) >> v488) & 1u) != 0);
            }
            else
            {
                v491 = false;
            }

            bool v495;
            if (v491)
            {
                const bool v492 = (v471 == 0);
                bool v493;
                if (v492)
                {
                    v493 = true;
                }
                else
                {
                    v493 = false;
                }

                const bool v494 = !v493;
                v495 = v494;
            }
            else
            {
                v495 = false;
            }

            const size_t v498 = (static_cast<size_t>(input.m_live.m_signal.m_firstVoice) + static_cast<size_t>(2));
            const size_t v499 = (static_cast<size_t>(v498) / static_cast<size_t>(3));
            bool v500;
            if (input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v499].m_events.m_voiceCellCrossed)
            {
                v500 = v460.m_idle;
            }
            else
            {
                v500 = false;
            }

            const bool v501 = ((((input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v482].m_events.m_trigger) >> v480) & 1u) != 0);
            const bool v502 = input.m_live.m_signal.m_history.m_value.m_controls.m_ahd[v486].m_events.m_voiceCellCrossed;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_stage = v475;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_changed = v478;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_triggered = v501;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_voiceCellCrossed = v502;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_endBeforeTrigger = v495;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_endAfterCrossing = v500;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_amplitude = v441;
            static_assert(Size == 3);
            Vector v503{};
            for (std::size_t v504 = 0; v504 < 3; ++v504)
            {
                const bool v505 = (v504 == 0);
                bool v506;
                if (v505)
                {
                    v506 = true;
                }
                else
                {
                    v506 = false;
                }

                const bool v507 = (v506 == true);
                float v512;
                if (v507)
                {
                    v512 = v338;
                }
                else
                {
                    const bool v508 = (v504 == 1);
                    bool v509;
                    if (v508)
                    {
                        v509 = true;
                    }
                    else
                    {
                        v509 = false;
                    }

                    const bool v510 = (v509 == true);
                    float v511;
                    if (v510)
                    {
                        v511 = v404;
                    }
                    else
                    {
                        v511 = v470;
                    }

                    v512 = v511;
                }

                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                v503[v504] = v512;
            }

            const bool v513 = (input.m_live.m_signal.m_useVoiceGain == true);
            Vector v518;
            if (v513)
            {
                const Vector v514 = (v503 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd49a78p-22f : 0x1a934f0979a371p-51)));
                const Vector v515 = v514.Exp2();
                const Vector v516 = (v515 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v517 = (v516 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x900000p-20f : 0x12000000000000p-49)));
                v518 = v517;
            }
            else
            {
                v518 = v503;
            }

            v796 = v328.m_level;
            v797 = v328.m_idle;
            v798 = v328.m_releasing;
            v799 = v338;
            v800 = v309;
            v801 = v229;
            v802 = v394.m_level;
            v803 = v394.m_idle;
            v804 = v394.m_releasing;
            v805 = v404;
            v806 = v375;
            v807 = v259;
            v808 = v460.m_level;
            v809 = v460.m_idle;
            v810 = v460.m_releasing;
            v811 = v470;
            v812 = v441;
            v813 = v289;
            v814 = v518;
        }
        else
        {
            const double v519 = state.m_processor.m_core.m_localVoices[0].m_mutingLevel;
            const bool v520 = (input.m_live.m_signal.m_useVoiceGain == true);
            float v548;
            if (v520)
            {
                const bool v521 = (input.m_live.m_signal.m_mutingPhaseDelta < 0.0);
                double v523;
                if (v521)
                {
                    const double v522 = (-input.m_live.m_signal.m_mutingPhaseDelta);
                    v523 = v522;
                }
                else
                {
                    v523 = input.m_live.m_signal.m_mutingPhaseDelta;
                }

                const bool v524 = (input.m_live.m_signal.m_mutingGates[0] == true);
                double v545;
                if (v524)
                {
                    static_assert(Size == 3);
                    const float v525 = static_cast<float>(state.m_processor.m_spec.m_attackIncrement[0]);
                    const double v526 = static_cast<double>(v525);
                    const double v527 = (v523 * v526);
                    const double v528 = (v519 + v527);
                    const bool v529 = (v528 < 1.0);
                    double v534;
                    if (v529)
                    {
                        static_assert(Size == 3);
                        const float v530 = static_cast<float>(state.m_processor.m_spec.m_attackIncrement[0]);
                        const double v531 = static_cast<double>(v530);
                        const double v532 = (v523 * v531);
                        const double v533 = (v519 + v532);
                        v534 = v533;
                    }
                    else
                    {
                        v534 = 1.0;
                    }

                    v545 = v534;
                }
                else
                {
                    static_assert(Size == 3);
                    const float v535 = static_cast<float>(state.m_processor.m_spec.m_decayIncrement[0]);
                    const double v536 = static_cast<double>(v535);
                    const double v537 = (v523 * v536);
                    const double v538 = (v519 - v537);
                    const bool v539 = (0.0 < v538);
                    double v544;
                    if (v539)
                    {
                        static_assert(Size == 3);
                        const float v540 = static_cast<float>(state.m_processor.m_spec.m_decayIncrement[0]);
                        const double v541 = static_cast<double>(v540);
                        const double v542 = (v523 * v541);
                        const double v543 = (v519 - v542);
                        v544 = v543;
                    }
                    else
                    {
                        v544 = 0.0;
                    }

                    v545 = v544;
                }

                state.m_processor.m_core.m_localVoices[0].m_mutingLevel = v545;
                const float v546 = static_cast<float>(v545);
                v548 = v546;
            }
            else
            {
                const float v547 = static_cast<float>(v519);
                v548 = v547;
            }

            const double v549 = state.m_processor.m_core.m_localVoices[1].m_mutingLevel;
            const bool v550 = (input.m_live.m_signal.m_useVoiceGain == true);
            float v578;
            if (v550)
            {
                const bool v551 = (input.m_live.m_signal.m_mutingPhaseDelta < 0.0);
                double v553;
                if (v551)
                {
                    const double v552 = (-input.m_live.m_signal.m_mutingPhaseDelta);
                    v553 = v552;
                }
                else
                {
                    v553 = input.m_live.m_signal.m_mutingPhaseDelta;
                }

                const bool v554 = (input.m_live.m_signal.m_mutingGates[1] == true);
                double v575;
                if (v554)
                {
                    static_assert(Size == 3);
                    const float v555 = static_cast<float>(v194[1]);
                    const double v556 = static_cast<double>(v555);
                    const double v557 = (v553 * v556);
                    const double v558 = (v549 + v557);
                    const bool v559 = (v558 < 1.0);
                    double v564;
                    if (v559)
                    {
                        static_assert(Size == 3);
                        const float v560 = static_cast<float>(v194[1]);
                        const double v561 = static_cast<double>(v560);
                        const double v562 = (v553 * v561);
                        const double v563 = (v549 + v562);
                        v564 = v563;
                    }
                    else
                    {
                        v564 = 1.0;
                    }

                    v575 = v564;
                }
                else
                {
                    static_assert(Size == 3);
                    const float v565 = static_cast<float>(v196[1]);
                    const double v566 = static_cast<double>(v565);
                    const double v567 = (v553 * v566);
                    const double v568 = (v549 - v567);
                    const bool v569 = (0.0 < v568);
                    double v574;
                    if (v569)
                    {
                        static_assert(Size == 3);
                        const float v570 = static_cast<float>(v196[1]);
                        const double v571 = static_cast<double>(v570);
                        const double v572 = (v553 * v571);
                        const double v573 = (v549 - v572);
                        v574 = v573;
                    }
                    else
                    {
                        v574 = 0.0;
                    }

                    v575 = v574;
                }

                state.m_processor.m_core.m_localVoices[1].m_mutingLevel = v575;
                const float v576 = static_cast<float>(v575);
                v578 = v576;
            }
            else
            {
                const float v577 = static_cast<float>(v549);
                v578 = v577;
            }

            const double v579 = state.m_processor.m_core.m_localVoices[2].m_mutingLevel;
            const bool v580 = (input.m_live.m_signal.m_useVoiceGain == true);
            float v608;
            if (v580)
            {
                const bool v581 = (input.m_live.m_signal.m_mutingPhaseDelta < 0.0);
                double v583;
                if (v581)
                {
                    const double v582 = (-input.m_live.m_signal.m_mutingPhaseDelta);
                    v583 = v582;
                }
                else
                {
                    v583 = input.m_live.m_signal.m_mutingPhaseDelta;
                }

                const bool v584 = (input.m_live.m_signal.m_mutingGates[2] == true);
                double v605;
                if (v584)
                {
                    static_assert(Size == 3);
                    const float v585 = static_cast<float>(v194[2]);
                    const double v586 = static_cast<double>(v585);
                    const double v587 = (v583 * v586);
                    const double v588 = (v579 + v587);
                    const bool v589 = (v588 < 1.0);
                    double v594;
                    if (v589)
                    {
                        static_assert(Size == 3);
                        const float v590 = static_cast<float>(v194[2]);
                        const double v591 = static_cast<double>(v590);
                        const double v592 = (v583 * v591);
                        const double v593 = (v579 + v592);
                        v594 = v593;
                    }
                    else
                    {
                        v594 = 1.0;
                    }

                    v605 = v594;
                }
                else
                {
                    static_assert(Size == 3);
                    const float v595 = static_cast<float>(v196[2]);
                    const double v596 = static_cast<double>(v595);
                    const double v597 = (v583 * v596);
                    const double v598 = (v579 - v597);
                    const bool v599 = (0.0 < v598);
                    double v604;
                    if (v599)
                    {
                        static_assert(Size == 3);
                        const float v600 = static_cast<float>(v196[2]);
                        const double v601 = static_cast<double>(v600);
                        const double v602 = (v583 * v601);
                        const double v603 = (v579 - v602);
                        v604 = v603;
                    }
                    else
                    {
                        v604 = 0.0;
                    }

                    v605 = v604;
                }

                state.m_processor.m_core.m_localVoices[2].m_mutingLevel = v605;
                const float v606 = static_cast<float>(v605);
                v608 = v606;
            }
            else
            {
                const float v607 = static_cast<float>(v579);
                v608 = v607;
            }

            const bool v609 = (input.m_live.m_signal.m_useVoiceGain == true);
            Vector v623;
            if (v609)
            {
                static_assert(Size == 3);
                Vector v610{};
                for (std::size_t v611 = 0; v611 < 3; ++v611)
                {
                    const bool v612 = (v611 == 0);
                    bool v613;
                    if (v612)
                    {
                        v613 = true;
                    }
                    else
                    {
                        v613 = false;
                    }

                    const bool v614 = (v613 == true);
                    float v619;
                    if (v614)
                    {
                        v619 = v548;
                    }
                    else
                    {
                        const bool v615 = (v611 == 1);
                        bool v616;
                        if (v615)
                        {
                            v616 = true;
                        }
                        else
                        {
                            v616 = false;
                        }

                        const bool v617 = (v616 == true);
                        float v618;
                        if (v617)
                        {
                            v618 = v578;
                        }
                        else
                        {
                            v618 = v608;
                        }

                        v619 = v618;
                    }

                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v610[v611] = v619;
                }

                const Vector v620 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v197);
                const Vector v621 = (v620 * v610);
                const Vector v622 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v621);
                v623 = v622;
            }
            else
            {
                v623 = v197;
            }

            static_assert(Size == 3);
            const float v624 = static_cast<float>(v194[0]);
            static_assert(Size == 3);
            const float v625 = static_cast<float>(v195[0]);
            static_assert(Size == 3);
            const float v626 = static_cast<float>(v196[0]);
            static_assert(Size == 3);
            static_assert(Size == 3);
            const float v628 = static_cast<float>(v623[0]);
            const bool v629 = (state.m_processor.m_core.m_localVoices[0].m_observation.m_stage == 0);
            bool v630;
            if (v629)
            {
                v630 = true;
            }
            else
            {
                v630 = false;
            }

            const bool v631 = !v630;
            const double v635 = state.m_processor.m_core.m_localVoices[0].m_standalone.m_rawOutput;
            const bool v638 = state.m_processor.m_core.m_localVoices[0].m_standalone.m_armed;
            bool v639;
            if (v631)
            {
                v639 = true;
            }
            else
            {
                v639 = v638;
            }

            bool v640;
            if (v639)
            {
                v640 = true;
            }
            else
            {
                v640 = input.m_live.m_signal.m_envelopes.m_value[0].m_trig;
            }

            const bool v641 = (v640 == true);
            double v649;
            bool v650;
            bool v651;
            if (v641)
            {
                const double v642 = static_cast<double>(v624);
                const double v643 = static_cast<double>(v625);
                const double v644 = static_cast<double>(v626);
                const double v645 = static_cast<double>(input.m_live.m_signal.m_envelopes.m_value[0].m_releaseFactor);
                AHDProcess::Input v646;
                v646.m_deltaPhase = input.m_live.m_signal.m_envelopes.m_value[0].m_deltaPhase;
                v646.m_releaseDelta = input.m_live.m_signal.m_envelopes.m_value[0].m_releaseDelta;
                v646.m_holdFactor = input.m_live.m_signal.m_envelopes.m_value[0].m_holdFactor;
                v646.m_attackIncrement = v642;
                v646.m_holdLoops = v643;
                v646.m_decayIncrement = v644;
                v646.m_releaseFactor = v645;
                v646.m_trigger = input.m_live.m_signal.m_envelopes.m_value[0].m_trig;
                v646.m_releaseRequested = input.m_live.m_signal.m_envelopes.m_value[0].m_release;
                [[maybe_unused]] const auto v647 = AHDProcess::Process(state.m_processor.m_core.m_localVoices[0].m_standalone, v646);
                const double v648 = state.m_processor.m_core.m_localVoices[0].m_standalone.m_rawOutput;
                v649 = v648;
                v650 = v647.m_idle;
                v651 = v647.m_releasing;
            }
            else
            {
                v649 = v635;
                v650 = true;
                v651 = false;
            }

            const double v652 = static_cast<double>(v628);
            const double v653 = (v649 * v652);
            const bool v654 = (v198 == true);
            double v658;
            if (v654)
            {
                v658 = v653;
            }
            else
            {
                const double v655 = static_cast<double>(v628);
                const double v656 = (1.0 - v655);
                const double v657 = (v656 + v653);
                v658 = v657;
            }

            const float v659 = static_cast<float>(v658);
            const size_t v660 = state.m_processor.m_core.m_localVoices[0].m_observation.m_stage;
            const bool v661 = (v650 == true);
            size_t v664;
            if (v661)
            {
                v664 = 0;
            }
            else
            {
                const bool v662 = (v651 == true);
                size_t v663;
                if (v662)
                {
                    v663 = 2;
                }
                else
                {
                    v663 = 1;
                }

                v664 = v663;
            }

            const bool v665 = (v660 == v664);
            bool v666;
            if (v665)
            {
                v666 = true;
            }
            else
            {
                v666 = false;
            }

            const bool v667 = !v666;
            bool v668;
            if (input.m_live.m_signal.m_useVoiceGain)
            {
                v668 = input.m_live.m_signal.m_envelopes.m_value[0].m_trig;
            }
            else
            {
                v668 = false;
            }

            bool v672;
            if (v668)
            {
                const bool v669 = (v660 == 0);
                bool v670;
                if (v669)
                {
                    v670 = true;
                }
                else
                {
                    v670 = false;
                }

                const bool v671 = !v670;
                v672 = v671;
            }
            else
            {
                v672 = false;
            }

            bool v673;
            if (input.m_live.m_signal.m_envelopes.m_value[0].m_voiceCellCrossed)
            {
                v673 = v650;
            }
            else
            {
                v673 = false;
            }

            const bool v674 = input.m_live.m_signal.m_envelopes.m_value[0].m_trig;
            const bool v675 = input.m_live.m_signal.m_envelopes.m_value[0].m_voiceCellCrossed;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_stage = v664;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_changed = v667;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_triggered = v674;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_voiceCellCrossed = v675;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_endBeforeTrigger = v672;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_endAfterCrossing = v673;
            state.m_processor.m_core.m_localVoices[0].m_observation.m_amplitude = v628;
            static_assert(Size == 3);
            const float v676 = static_cast<float>(v194[1]);
            static_assert(Size == 3);
            const float v677 = static_cast<float>(v195[1]);
            static_assert(Size == 3);
            const float v678 = static_cast<float>(v196[1]);
            static_assert(Size == 3);
            static_assert(Size == 3);
            const float v680 = static_cast<float>(v623[1]);
            const bool v681 = (state.m_processor.m_core.m_localVoices[1].m_observation.m_stage == 0);
            bool v682;
            if (v681)
            {
                v682 = true;
            }
            else
            {
                v682 = false;
            }

            const bool v683 = !v682;
            const double v687 = state.m_processor.m_core.m_localVoices[1].m_standalone.m_rawOutput;
            const bool v690 = state.m_processor.m_core.m_localVoices[1].m_standalone.m_armed;
            bool v691;
            if (v683)
            {
                v691 = true;
            }
            else
            {
                v691 = v690;
            }

            bool v692;
            if (v691)
            {
                v692 = true;
            }
            else
            {
                v692 = input.m_live.m_signal.m_envelopes.m_value[1].m_trig;
            }

            const bool v693 = (v692 == true);
            double v701;
            bool v702;
            bool v703;
            if (v693)
            {
                const double v694 = static_cast<double>(v676);
                const double v695 = static_cast<double>(v677);
                const double v696 = static_cast<double>(v678);
                const double v697 = static_cast<double>(input.m_live.m_signal.m_envelopes.m_value[1].m_releaseFactor);
                AHDProcess::Input v698;
                v698.m_deltaPhase = input.m_live.m_signal.m_envelopes.m_value[1].m_deltaPhase;
                v698.m_releaseDelta = input.m_live.m_signal.m_envelopes.m_value[1].m_releaseDelta;
                v698.m_holdFactor = input.m_live.m_signal.m_envelopes.m_value[1].m_holdFactor;
                v698.m_attackIncrement = v694;
                v698.m_holdLoops = v695;
                v698.m_decayIncrement = v696;
                v698.m_releaseFactor = v697;
                v698.m_trigger = input.m_live.m_signal.m_envelopes.m_value[1].m_trig;
                v698.m_releaseRequested = input.m_live.m_signal.m_envelopes.m_value[1].m_release;
                [[maybe_unused]] const auto v699 = AHDProcess::Process(state.m_processor.m_core.m_localVoices[1].m_standalone, v698);
                const double v700 = state.m_processor.m_core.m_localVoices[1].m_standalone.m_rawOutput;
                v701 = v700;
                v702 = v699.m_idle;
                v703 = v699.m_releasing;
            }
            else
            {
                v701 = v687;
                v702 = true;
                v703 = false;
            }

            const double v704 = static_cast<double>(v680);
            const double v705 = (v701 * v704);
            const bool v706 = (v198 == true);
            double v710;
            if (v706)
            {
                v710 = v705;
            }
            else
            {
                const double v707 = static_cast<double>(v680);
                const double v708 = (1.0 - v707);
                const double v709 = (v708 + v705);
                v710 = v709;
            }

            const float v711 = static_cast<float>(v710);
            const size_t v712 = state.m_processor.m_core.m_localVoices[1].m_observation.m_stage;
            const bool v713 = (v702 == true);
            size_t v716;
            if (v713)
            {
                v716 = 0;
            }
            else
            {
                const bool v714 = (v703 == true);
                size_t v715;
                if (v714)
                {
                    v715 = 2;
                }
                else
                {
                    v715 = 1;
                }

                v716 = v715;
            }

            const bool v717 = (v712 == v716);
            bool v718;
            if (v717)
            {
                v718 = true;
            }
            else
            {
                v718 = false;
            }

            const bool v719 = !v718;
            bool v720;
            if (input.m_live.m_signal.m_useVoiceGain)
            {
                v720 = input.m_live.m_signal.m_envelopes.m_value[1].m_trig;
            }
            else
            {
                v720 = false;
            }

            bool v724;
            if (v720)
            {
                const bool v721 = (v712 == 0);
                bool v722;
                if (v721)
                {
                    v722 = true;
                }
                else
                {
                    v722 = false;
                }

                const bool v723 = !v722;
                v724 = v723;
            }
            else
            {
                v724 = false;
            }

            bool v725;
            if (input.m_live.m_signal.m_envelopes.m_value[1].m_voiceCellCrossed)
            {
                v725 = v702;
            }
            else
            {
                v725 = false;
            }

            const bool v726 = input.m_live.m_signal.m_envelopes.m_value[1].m_trig;
            const bool v727 = input.m_live.m_signal.m_envelopes.m_value[1].m_voiceCellCrossed;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_stage = v716;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_changed = v719;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_triggered = v726;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_voiceCellCrossed = v727;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_endBeforeTrigger = v724;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_endAfterCrossing = v725;
            state.m_processor.m_core.m_localVoices[1].m_observation.m_amplitude = v680;
            static_assert(Size == 3);
            const float v728 = static_cast<float>(v194[2]);
            static_assert(Size == 3);
            const float v729 = static_cast<float>(v195[2]);
            static_assert(Size == 3);
            const float v730 = static_cast<float>(v196[2]);
            static_assert(Size == 3);
            static_assert(Size == 3);
            const float v732 = static_cast<float>(v623[2]);
            const bool v733 = (state.m_processor.m_core.m_localVoices[2].m_observation.m_stage == 0);
            bool v734;
            if (v733)
            {
                v734 = true;
            }
            else
            {
                v734 = false;
            }

            const bool v735 = !v734;
            const double v739 = state.m_processor.m_core.m_localVoices[2].m_standalone.m_rawOutput;
            const bool v742 = state.m_processor.m_core.m_localVoices[2].m_standalone.m_armed;
            bool v743;
            if (v735)
            {
                v743 = true;
            }
            else
            {
                v743 = v742;
            }

            bool v744;
            if (v743)
            {
                v744 = true;
            }
            else
            {
                v744 = input.m_live.m_signal.m_envelopes.m_value[2].m_trig;
            }

            const bool v745 = (v744 == true);
            double v753;
            bool v754;
            bool v755;
            if (v745)
            {
                const double v746 = static_cast<double>(v728);
                const double v747 = static_cast<double>(v729);
                const double v748 = static_cast<double>(v730);
                const double v749 = static_cast<double>(input.m_live.m_signal.m_envelopes.m_value[2].m_releaseFactor);
                AHDProcess::Input v750;
                v750.m_deltaPhase = input.m_live.m_signal.m_envelopes.m_value[2].m_deltaPhase;
                v750.m_releaseDelta = input.m_live.m_signal.m_envelopes.m_value[2].m_releaseDelta;
                v750.m_holdFactor = input.m_live.m_signal.m_envelopes.m_value[2].m_holdFactor;
                v750.m_attackIncrement = v746;
                v750.m_holdLoops = v747;
                v750.m_decayIncrement = v748;
                v750.m_releaseFactor = v749;
                v750.m_trigger = input.m_live.m_signal.m_envelopes.m_value[2].m_trig;
                v750.m_releaseRequested = input.m_live.m_signal.m_envelopes.m_value[2].m_release;
                [[maybe_unused]] const auto v751 = AHDProcess::Process(state.m_processor.m_core.m_localVoices[2].m_standalone, v750);
                const double v752 = state.m_processor.m_core.m_localVoices[2].m_standalone.m_rawOutput;
                v753 = v752;
                v754 = v751.m_idle;
                v755 = v751.m_releasing;
            }
            else
            {
                v753 = v739;
                v754 = true;
                v755 = false;
            }

            const double v756 = static_cast<double>(v732);
            const double v757 = (v753 * v756);
            const bool v758 = (v198 == true);
            double v762;
            if (v758)
            {
                v762 = v757;
            }
            else
            {
                const double v759 = static_cast<double>(v732);
                const double v760 = (1.0 - v759);
                const double v761 = (v760 + v757);
                v762 = v761;
            }

            const float v763 = static_cast<float>(v762);
            const size_t v764 = state.m_processor.m_core.m_localVoices[2].m_observation.m_stage;
            const bool v765 = (v754 == true);
            size_t v768;
            if (v765)
            {
                v768 = 0;
            }
            else
            {
                const bool v766 = (v755 == true);
                size_t v767;
                if (v766)
                {
                    v767 = 2;
                }
                else
                {
                    v767 = 1;
                }

                v768 = v767;
            }

            const bool v769 = (v764 == v768);
            bool v770;
            if (v769)
            {
                v770 = true;
            }
            else
            {
                v770 = false;
            }

            const bool v771 = !v770;
            bool v772;
            if (input.m_live.m_signal.m_useVoiceGain)
            {
                v772 = input.m_live.m_signal.m_envelopes.m_value[2].m_trig;
            }
            else
            {
                v772 = false;
            }

            bool v776;
            if (v772)
            {
                const bool v773 = (v764 == 0);
                bool v774;
                if (v773)
                {
                    v774 = true;
                }
                else
                {
                    v774 = false;
                }

                const bool v775 = !v774;
                v776 = v775;
            }
            else
            {
                v776 = false;
            }

            bool v777;
            if (input.m_live.m_signal.m_envelopes.m_value[2].m_voiceCellCrossed)
            {
                v777 = v754;
            }
            else
            {
                v777 = false;
            }

            const bool v778 = input.m_live.m_signal.m_envelopes.m_value[2].m_trig;
            const bool v779 = input.m_live.m_signal.m_envelopes.m_value[2].m_voiceCellCrossed;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_stage = v768;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_changed = v771;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_triggered = v778;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_voiceCellCrossed = v779;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_endBeforeTrigger = v776;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_endAfterCrossing = v777;
            state.m_processor.m_core.m_localVoices[2].m_observation.m_amplitude = v732;
            static_assert(Size == 3);
            Vector v780{};
            for (std::size_t v781 = 0; v781 < 3; ++v781)
            {
                const bool v782 = (v781 == 0);
                bool v783;
                if (v782)
                {
                    v783 = true;
                }
                else
                {
                    v783 = false;
                }

                const bool v784 = (v783 == true);
                float v789;
                if (v784)
                {
                    v789 = v659;
                }
                else
                {
                    const bool v785 = (v781 == 1);
                    bool v786;
                    if (v785)
                    {
                        v786 = true;
                    }
                    else
                    {
                        v786 = false;
                    }

                    const bool v787 = (v786 == true);
                    float v788;
                    if (v787)
                    {
                        v788 = v711;
                    }
                    else
                    {
                        v788 = v763;
                    }

                    v789 = v788;
                }

                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                v780[v781] = v789;
            }

            const bool v790 = (input.m_live.m_signal.m_useVoiceGain == true);
            Vector v795;
            if (v790)
            {
                const Vector v791 = (v780 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd49a78p-22f : 0x1a934f0979a371p-51)));
                const Vector v792 = v791.Exp2();
                const Vector v793 = (v792 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v794 = (v793 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x900000p-20f : 0x12000000000000p-49)));
                v795 = v794;
            }
            else
            {
                v795 = v780;
            }

            v796 = v649;
            v797 = v650;
            v798 = v651;
            v799 = v659;
            v800 = v628;
            v801 = v548;
            v802 = v701;
            v803 = v702;
            v804 = v703;
            v805 = v711;
            v806 = v680;
            v807 = v578;
            v808 = v753;
            v809 = v754;
            v810 = v755;
            v811 = v763;
            v812 = v732;
            v813 = v608;
            v814 = v795;
        }

        Output output;
        output.m_first.m_level = v796;
        output.m_first.m_idle = v797;
        output.m_first.m_releasing = v798;
        output.m_first.m_sample = v799;
        output.m_first.m_amplitude = v800;
        output.m_first.m_muting = v801;
        output.m_second.m_level = v802;
        output.m_second.m_idle = v803;
        output.m_second.m_releasing = v804;
        output.m_second.m_sample = v805;
        output.m_second.m_amplitude = v806;
        output.m_second.m_muting = v807;
        output.m_third.m_level = v808;
        output.m_third.m_idle = v809;
        output.m_third.m_releasing = v810;
        output.m_third.m_sample = v811;
        output.m_third.m_amplitude = v812;
        output.m_third.m_muting = v813;
        output.m_voiceGain = v814;
        return output;
    }

};
