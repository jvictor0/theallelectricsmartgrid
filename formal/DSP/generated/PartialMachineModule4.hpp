#pragma once

// Generated from SmartGridOne.PartialMachine.run4. Do not edit.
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

#include "FourierStorage.hpp"
#include "PartialMachineOwnedHop4.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct PartialMachineModule4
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
                struct
                {
                    struct
                    {
                        struct
                        {
                            size_t m_hostIndex;
                            size_t m_subSample;
                        } m_clock;

                        std::array<float, 4096> m_history;
                    } m_capture;

                    struct
                    {
                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    FourierOwnedSamples<float, 1, 4096> m_input;
                                    FourierOwnedSpectrum<float, 1, 4096> m_analysis;
                                    FourierOwnedWorkspace<float, 1, 4096> m_workspace;
                                } m_transform;

                                struct
                                {
                                    std::array<std::tuple<float, float, float>, 1023> m_entries;
                                } m_peaks;

                                size_t m_count;
                            } m_extraction;

                            struct
                            {
                                std::array<std::tuple<float, float, float>, 256> m_atoms;
                                std::array<std::tuple<float, float>, 256> m_peaks;
                                std::array<std::tuple<double, double>, 257> m_forward;
                                std::array<std::tuple<double, double>, 257> m_backward;
                                std::array<size_t, 256> m_assignment;
                                std::array<std::tuple<std::tuple<size_t, size_t>, std::tuple<size_t, size_t>>, 9> m_pending;
                            } m_matcher;

                            struct
                            {
                                std::array<std::tuple<float, float, float, float, std::tuple<float, size_t>, float, float, double>, 512> m_entries;
                            } m_atoms;

                            size_t m_count;
                            std::array<float, 2048> m_residual;
                            std::array<bool, 256> m_claimed;
                        } m_model;

                        struct
                        {
                            FourierOwnedSpectrum<Number, Size, 4096> m_synthesis;
                            FourierOwnedSamples<Number, Size, 16384> m_output;
                            FourierInverseWorkspace<Number, Size, 16384> m_workspace;
                        } m_transform;

                        std::uint64_t m_residualSeed;
                    } m_machine;

                    struct
                    {
                        std::array<Vector, 16384> m_buffer;
                        size_t m_index;
                    } m_ola;

                } m_stream;

                struct
                {
                    struct
                    {
                        struct
                        {
                            struct
                            {
                                float m_gain;
                                float m_feedback1;
                                float m_feedback2;
                            } m_coefficients;

                            float m_delay1;
                            float m_delay2;
                        } m_first;

                        struct
                        {
                            struct
                            {
                                float m_gain;
                                float m_feedback1;
                                float m_feedback2;
                            } m_coefficients;

                            float m_delay1;
                            float m_delay2;
                        } m_second;

                    } m_first;

                    struct
                    {
                        struct
                        {
                            struct
                            {
                                float m_gain;
                                float m_feedback1;
                                float m_feedback2;
                            } m_coefficients;

                            float m_delay1;
                            float m_delay2;
                        } m_first;

                        struct
                        {
                            struct
                            {
                                float m_gain;
                                float m_feedback1;
                                float m_feedback2;
                            } m_coefficients;

                            float m_delay1;
                            float m_delay2;
                        } m_second;

                    } m_second;

                } m_decimator;

            } m_core;

            struct
            {
                struct
                {
                    struct
                    {
                        float m_threshold;
                    } m_extraction;

                    struct
                    {
                        size_t m_budget;
                        std::array<float, 4> m_linearFrequency;
                        std::array<float, 4> m_attack;
                        std::array<float, 4> m_decay;
                        std::array<float, 4> m_portamento;
                        std::array<float, 4> m_density;
                    } m_tracking;

                } m_model;

                struct
                {
                    struct
                    {
                        std::array<float, 4> m_base;
                        std::array<float, 4> m_width;
                        std::array<float, 4> m_volume;
                        std::array<float, 4> m_bassCutoff;
                        std::array<float, 4> m_azimuthFactor;
                        std::array<float, 4> m_feedback;
                        std::array<float, 4> m_unison;
                        std::array<float, 4> m_pitchDepth;
                        std::array<float, 4> m_pitch;
                        double m_azimuthOffset;
                    } m_controls;

                    std::array<float, 4> m_linearFrequency;
                } m_synthesis;

            } m_spec;

            struct
            {
                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_frequency;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_attack;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_decay;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_portamento;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_density;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_bwBase;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_bwWidth;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_bassCutoff;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_azimuth;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_pitchDepth;

            } m_mapping;

        } m_processor;

        struct
        {
            Vector m_parameterLinearFrequency;
            Vector m_attack;
            Vector m_decay;
            Vector m_portamento;
            Vector m_density;
            Vector m_bwBaseFrequency;
            Vector m_bwWidth;
            Vector m_bassCutoff;
            Vector m_azimuthFactor;
            Vector m_reductionFeedback;
            Vector m_unison;
            Vector m_pitchShiftDepth;
            Vector m_pitchShift;
        } m_knobs;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2, typename Borrowed3>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            struct
            {
                Vector m_sample;
                struct
                {
                    const Borrowed1& m_value;
                } m_window;

                struct
                {
                    const Borrowed2& m_value;
                } m_kernel;

                struct
                {
                    const Borrowed3& m_value;
                } m_binLogs;

            } m_signal;

            struct
            {
                Vector m_alphaScale;
                float m_gainThreshold;
                double m_azimuthOffset;
            } m_settings;

        } m_live;

    };

    struct Output
    {
        Vector m_sample;
        float m_mono;
    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2, typename Borrowed3>
    static Output Process(State& state, [[maybe_unused]] const Input<EncoderReader, Borrowed1, Borrowed2, Borrowed3>& input)
    {
        const Vector v0 = input.m_encoders.m_getValue[312];
        const Vector v1 = input.m_encoders.m_getValue[276];
        const Vector v2 = input.m_encoders.m_getValue[279];
        const Vector v3 = input.m_encoders.m_getValue[285];
        const Vector v4 = input.m_encoders.m_getValue[282];
        const Vector v5 = input.m_encoders.m_getValue[288];
        const Vector v6 = input.m_encoders.m_getValue[291];
        const Vector v7 = input.m_encoders.m_getValue[300];
        const Vector v8 = input.m_encoders.m_getValue[303];
        const Vector v9 = input.m_encoders.m_getValue[294];
        const Vector v10 = input.m_encoders.m_getValue[306];
        const Vector v11 = input.m_encoders.m_getValue[315];
        const Vector v12 = input.m_encoders.m_getValue[318];
        state.m_knobs.m_parameterLinearFrequency = v0;
        state.m_knobs.m_attack = v1;
        state.m_knobs.m_decay = v2;
        state.m_knobs.m_portamento = v3;
        state.m_knobs.m_density = v4;
        state.m_knobs.m_bwBaseFrequency = v5;
        state.m_knobs.m_bwWidth = v6;
        state.m_knobs.m_bassCutoff = v7;
        state.m_knobs.m_azimuthFactor = v8;
        state.m_knobs.m_reductionFeedback = v9;
        state.m_knobs.m_unison = v10;
        state.m_knobs.m_pitchShiftDepth = v11;
        state.m_knobs.m_pitchShift = v12;
        const size_t v13 = state.m_processor.m_core.m_stream.m_capture.m_clock.m_hostIndex;
        const size_t v14 = state.m_processor.m_core.m_stream.m_capture.m_clock.m_subSample;
        const bool v15 = (v14 == 3);
        bool v16;
        if (v15)
        {
            v16 = true;
        }
        else
        {
            v16 = false;
        }

        bool v23;
        if (v16)
        {
            const bool v17 = (v13 < 4095);
            size_t v19;
            if (v17)
            {
                const size_t v18 = (static_cast<size_t>(v13) + static_cast<size_t>(1));
                v19 = v18;
            }
            else
            {
                v19 = 0;
            }

            const size_t v20 = (static_cast<size_t>(v19) % static_cast<size_t>(1024));
            const bool v21 = (v20 == 0);
            bool v22;
            if (v21)
            {
                v22 = true;
            }
            else
            {
                v22 = false;
            }

            v23 = v22;
        }
        else
        {
            v23 = false;
        }

        const bool v24 = (v23 == true);
        if (v24)
        {
            const bool v25 = (state.m_processor.m_mapping.m_frequency.m_previous != input.m_encoders.m_getValue[312]);
            const bool v26 = (v25 == true);
            [[maybe_unused]] Vector v32;
            if (v26)
            {
                const Vector v27 = (input.m_encoders.m_getValue[312] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f73dap-20f : 0x13ee7b471b3a95p-49)));
                const Vector v28 = v27.Exp2();
                const Vector v29 = (v28 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-27f : 0x1999999999999ap-56)));
                const Vector v30 = input.m_encoders.m_getValue[312];
                state.m_processor.m_mapping.m_frequency.m_previous = v30;
                state.m_processor.m_mapping.m_frequency.m_mapped = v29;
                v32 = v29;
            }
            else
            {
                const Vector v31 = state.m_processor.m_mapping.m_frequency.m_mapped;
                v32 = v31;
            }

            const bool v33 = (state.m_processor.m_mapping.m_attack.m_previous != input.m_encoders.m_getValue[276]);
            const bool v34 = (v33 == true);
            [[maybe_unused]] Vector v40;
            if (v34)
            {
                const Vector v35 = (input.m_encoders.m_getValue[276] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf49a78p-21f : 0x1e934f0979a372p-50)));
                const Vector v36 = v35.Exp2();
                const Vector v37 = (v36 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa3d70ap-30f : 0x147ae147ae147bp-59)));
                const Vector v38 = input.m_encoders.m_getValue[276];
                state.m_processor.m_mapping.m_attack.m_previous = v38;
                state.m_processor.m_mapping.m_attack.m_mapped = v37;
                v40 = v37;
            }
            else
            {
                const Vector v39 = state.m_processor.m_mapping.m_attack.m_mapped;
                v40 = v39;
            }

            const bool v41 = (state.m_processor.m_mapping.m_decay.m_previous != input.m_encoders.m_getValue[279]);
            const bool v42 = (v41 == true);
            [[maybe_unused]] Vector v48;
            if (v42)
            {
                const Vector v43 = (input.m_encoders.m_getValue[279] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f73dap-20f : 0x13ee7b471b3a95p-49)));
                const Vector v44 = v43.Exp2();
                const Vector v45 = (v44 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa3d70ap-30f : 0x147ae147ae147bp-59)));
                const Vector v46 = input.m_encoders.m_getValue[279];
                state.m_processor.m_mapping.m_decay.m_previous = v46;
                state.m_processor.m_mapping.m_decay.m_mapped = v45;
                v48 = v45;
            }
            else
            {
                const Vector v47 = state.m_processor.m_mapping.m_decay.m_mapped;
                v48 = v47;
            }

            const bool v49 = (state.m_processor.m_mapping.m_portamento.m_previous != input.m_encoders.m_getValue[285]);
            const bool v50 = (v49 == true);
            [[maybe_unused]] Vector v56;
            if (v50)
            {
                const Vector v51 = (input.m_encoders.m_getValue[285] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf49a78p-21f : 0x1e934f0979a372p-50)));
                const Vector v52 = v51.Exp2();
                const Vector v53 = (v52 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa3d70ap-30f : 0x147ae147ae147bp-59)));
                const Vector v54 = input.m_encoders.m_getValue[285];
                state.m_processor.m_mapping.m_portamento.m_previous = v54;
                state.m_processor.m_mapping.m_portamento.m_mapped = v53;
                v56 = v53;
            }
            else
            {
                const Vector v55 = state.m_processor.m_mapping.m_portamento.m_mapped;
                v56 = v55;
            }

            const Vector v57 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[282]);
            const bool v58 = (state.m_processor.m_mapping.m_density.m_previous != v57);
            const bool v59 = (v58 == true);
            [[maybe_unused]] Vector v67;
            if (v59)
            {
                const Vector v60 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[282]);
                const Vector v61 = (v60 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa3a93ep-20f : 0x147527b930c966p-49)));
                const Vector v62 = v61.Exp2();
                const Vector v64 = (v62 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xda740ep-34f : 0x1b4e81b4e81b4fp-63)));
                const Vector v65 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[282]);
                state.m_processor.m_mapping.m_density.m_previous = v65;
                state.m_processor.m_mapping.m_density.m_mapped = v64;
                v67 = v64;
            }
            else
            {
                const Vector v66 = state.m_processor.m_mapping.m_density.m_mapped;
                v67 = v66;
            }

            const bool v68 = (state.m_processor.m_mapping.m_bwBase.m_previous != input.m_encoders.m_getValue[288]);
            const bool v69 = (v68 == true);
            [[maybe_unused]] Vector v75;
            if (v69)
            {
                const Vector v70 = (input.m_encoders.m_getValue[288] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-20f : 0x14000000000000p-49)));
                const Vector v71 = v70.Exp2();
                const Vector v72 = (v71 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-34f : 0x10000000000000p-63)));
                const Vector v73 = input.m_encoders.m_getValue[288];
                state.m_processor.m_mapping.m_bwBase.m_previous = v73;
                state.m_processor.m_mapping.m_bwBase.m_mapped = v72;
                v75 = v72;
            }
            else
            {
                const Vector v74 = state.m_processor.m_mapping.m_bwBase.m_mapped;
                v75 = v74;
            }

            const bool v76 = (state.m_processor.m_mapping.m_bwWidth.m_previous != input.m_encoders.m_getValue[291]);
            const bool v77 = (v76 == true);
            [[maybe_unused]] Vector v83;
            if (v77)
            {
                const Vector v78 = (input.m_encoders.m_getValue[291] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb00000p-20f : 0x16000000000000p-49)));
                const Vector v79 = v78.Exp2();
                const Vector v80 = (v79 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v81 = input.m_encoders.m_getValue[291];
                state.m_processor.m_mapping.m_bwWidth.m_previous = v81;
                state.m_processor.m_mapping.m_bwWidth.m_mapped = v80;
                v83 = v80;
            }
            else
            {
                const Vector v82 = state.m_processor.m_mapping.m_bwWidth.m_mapped;
                v83 = v82;
            }

            const bool v84 = (state.m_processor.m_mapping.m_bassCutoff.m_previous != input.m_encoders.m_getValue[300]);
            const bool v85 = (v84 == true);
            [[maybe_unused]] Vector v91;
            if (v85)
            {
                const Vector v86 = (input.m_encoders.m_getValue[300] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-20f : 0x14000000000000p-49)));
                const Vector v87 = v86.Exp2();
                const Vector v88 = (v87 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-34f : 0x10000000000000p-63)));
                const Vector v89 = input.m_encoders.m_getValue[300];
                state.m_processor.m_mapping.m_bassCutoff.m_previous = v89;
                state.m_processor.m_mapping.m_bassCutoff.m_mapped = v88;
                v91 = v88;
            }
            else
            {
                const Vector v90 = state.m_processor.m_mapping.m_bassCutoff.m_mapped;
                v91 = v90;
            }

            const bool v92 = (state.m_processor.m_mapping.m_azimuth.m_previous != input.m_encoders.m_getValue[303]);
            const bool v93 = (v92 == true);
            [[maybe_unused]] Vector v99;
            if (v93)
            {
                const Vector v94 = (input.m_encoders.m_getValue[303] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)));
                const Vector v95 = v94.Exp2();
                const Vector v96 = (v95 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                const Vector v97 = input.m_encoders.m_getValue[303];
                state.m_processor.m_mapping.m_azimuth.m_previous = v97;
                state.m_processor.m_mapping.m_azimuth.m_mapped = v96;
                v99 = v96;
            }
            else
            {
                const Vector v98 = state.m_processor.m_mapping.m_azimuth.m_mapped;
                v99 = v98;
            }

            const bool v100 = (state.m_processor.m_mapping.m_pitchDepth.m_previous != input.m_encoders.m_getValue[315]);
            const bool v101 = (v100 == true);
            [[maybe_unused]] Vector v107;
            if (v101)
            {
                const Vector v102 = (input.m_encoders.m_getValue[315] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v103 = v102.Exp2();
                const Vector v104 = (v103 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v105 = input.m_encoders.m_getValue[315];
                state.m_processor.m_mapping.m_pitchDepth.m_previous = v105;
                state.m_processor.m_mapping.m_pitchDepth.m_mapped = v104;
                v107 = v104;
            }
            else
            {
                const Vector v106 = state.m_processor.m_mapping.m_pitchDepth.m_mapped;
                v107 = v106;
            }

        }
        else
        {
        }

        const Vector v108 = state.m_processor.m_mapping.m_frequency.m_mapped;
        const Vector v109 = state.m_processor.m_mapping.m_attack.m_mapped;
        const Vector v110 = state.m_processor.m_mapping.m_decay.m_mapped;
        const Vector v111 = state.m_processor.m_mapping.m_portamento.m_mapped;
        const Vector v112 = state.m_processor.m_mapping.m_density.m_mapped;
        const Vector v113 = state.m_processor.m_mapping.m_bwBase.m_mapped;
        const Vector v114 = state.m_processor.m_mapping.m_bwWidth.m_mapped;
        const Vector v115 = state.m_processor.m_mapping.m_bassCutoff.m_mapped;
        const Vector v116 = state.m_processor.m_mapping.m_azimuth.m_mapped;
        const Vector v117 = state.m_processor.m_mapping.m_pitchDepth.m_mapped;
        const Vector v118 = input.m_encoders.m_getValue[294];
        const Vector v119 = input.m_encoders.m_getValue[306];
        const Vector v120 = input.m_encoders.m_getValue[318];
        static_assert(Size == 4);
        const float v121 = static_cast<float>(input.m_live.m_signal.m_sample[0]);
        static_assert(Size == 4);
        const float v122 = static_cast<float>(input.m_live.m_signal.m_sample[1]);
        const float v123 = (v121 + v122);
        static_assert(Size == 4);
        const float v124 = static_cast<float>(input.m_live.m_signal.m_sample[2]);
        const float v125 = (v123 + v124);
        static_assert(Size == 4);
        const float v126 = static_cast<float>(input.m_live.m_signal.m_sample[3]);
        const float v127 = (v125 + v126);
        const bool v128 = (v23 == true);
        if (v128)
        {
            const Vector v129 = (input.m_live.m_settings.m_alphaScale / v109);
            const Vector v130 = (input.m_live.m_settings.m_alphaScale / v109);
            const Vector v131 = Vector::IfLess(v129, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v130, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
            const Vector v132 = (v131 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
            const Vector v133 = Vector::IfLess(v132, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-28f : 0x1999999999999ap-57)), v132, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-28f : 0x1999999999999ap-57)));
            const bool v134 = (v132 != v133);
            const bool v135 = (v134 == true);
            Vector v171;
            if (v135)
            {
                const Vector v136 = (v132 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-26f : 0x10000000000000p-55)));
                const Vector v138 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xb60b61p-33f : -0x16c16c16c16c17p-62)) * v136);
                const Vector v139 = (v138 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x888889p-30f : 0x11111111111111p-59)));
                const Vector v140 = (v139 * v136);
                const Vector v141 = (v140 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-28f : 0x15555555555555p-57)));
                const Vector v142 = (v141 * v136);
                const Vector v143 = (v142 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
                const Vector v144 = (v143 * v136);
                const Vector v145 = (v144 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v146 = (v145 * v136);
                const Vector v147 = (v146 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v148 = (v136 * v147);
                const Vector v149 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v148);
                const Vector v150 = (v148 * v149);
                const Vector v151 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v148);
                const Vector v152 = (v148 * v151);
                const Vector v153 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v152);
                const Vector v154 = (v150 * v153);
                const Vector v155 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v148);
                const Vector v156 = (v148 * v155);
                const Vector v157 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v148);
                const Vector v158 = (v148 * v157);
                const Vector v159 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v158);
                const Vector v160 = (v156 * v159);
                const Vector v161 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v160);
                const Vector v162 = (v154 * v161);
                v171 = v162;
            }
            else
            {
                const Vector v164 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xaaaaabp-28f : -0x15555555555555p-57)) * v132);
                const Vector v165 = (v164 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
                const Vector v166 = (v165 * v132);
                const Vector v167 = (v166 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v168 = (v167 * v132);
                const Vector v169 = (v168 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v170 = (v132 * v169);
                v171 = v170;
            }

            const Vector v172 = (input.m_live.m_settings.m_alphaScale / v110);
            const Vector v173 = (input.m_live.m_settings.m_alphaScale / v110);
            const Vector v174 = Vector::IfLess(v172, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v173, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
            const Vector v175 = (v174 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
            const Vector v176 = Vector::IfLess(v175, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-28f : 0x1999999999999ap-57)), v175, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-28f : 0x1999999999999ap-57)));
            const bool v177 = (v175 != v176);
            const bool v178 = (v177 == true);
            Vector v214;
            if (v178)
            {
                const Vector v179 = (v175 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-26f : 0x10000000000000p-55)));
                const Vector v181 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xb60b61p-33f : -0x16c16c16c16c17p-62)) * v179);
                const Vector v182 = (v181 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x888889p-30f : 0x11111111111111p-59)));
                const Vector v183 = (v182 * v179);
                const Vector v184 = (v183 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-28f : 0x15555555555555p-57)));
                const Vector v185 = (v184 * v179);
                const Vector v186 = (v185 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
                const Vector v187 = (v186 * v179);
                const Vector v188 = (v187 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v189 = (v188 * v179);
                const Vector v190 = (v189 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v191 = (v179 * v190);
                const Vector v192 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v191);
                const Vector v193 = (v191 * v192);
                const Vector v194 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v191);
                const Vector v195 = (v191 * v194);
                const Vector v196 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v195);
                const Vector v197 = (v193 * v196);
                const Vector v198 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v191);
                const Vector v199 = (v191 * v198);
                const Vector v200 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v191);
                const Vector v201 = (v191 * v200);
                const Vector v202 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v201);
                const Vector v203 = (v199 * v202);
                const Vector v204 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v203);
                const Vector v205 = (v197 * v204);
                v214 = v205;
            }
            else
            {
                const Vector v207 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xaaaaabp-28f : -0x15555555555555p-57)) * v175);
                const Vector v208 = (v207 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
                const Vector v209 = (v208 * v175);
                const Vector v210 = (v209 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v211 = (v210 * v175);
                const Vector v212 = (v211 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v213 = (v175 * v212);
                v214 = v213;
            }

            const Vector v215 = (input.m_live.m_settings.m_alphaScale / v111);
            const Vector v216 = (input.m_live.m_settings.m_alphaScale / v111);
            const Vector v217 = Vector::IfLess(v215, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v216, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
            const Vector v218 = (v217 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
            const Vector v219 = Vector::IfLess(v218, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-28f : 0x1999999999999ap-57)), v218, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-28f : 0x1999999999999ap-57)));
            const bool v220 = (v218 != v219);
            const bool v221 = (v220 == true);
            Vector v257;
            if (v221)
            {
                const Vector v222 = (v218 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-26f : 0x10000000000000p-55)));
                const Vector v224 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xb60b61p-33f : -0x16c16c16c16c17p-62)) * v222);
                const Vector v225 = (v224 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x888889p-30f : 0x11111111111111p-59)));
                const Vector v226 = (v225 * v222);
                const Vector v227 = (v226 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-28f : 0x15555555555555p-57)));
                const Vector v228 = (v227 * v222);
                const Vector v229 = (v228 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
                const Vector v230 = (v229 * v222);
                const Vector v231 = (v230 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v232 = (v231 * v222);
                const Vector v233 = (v232 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v234 = (v222 * v233);
                const Vector v235 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v234);
                const Vector v236 = (v234 * v235);
                const Vector v237 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v234);
                const Vector v238 = (v234 * v237);
                const Vector v239 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v238);
                const Vector v240 = (v236 * v239);
                const Vector v241 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v234);
                const Vector v242 = (v234 * v241);
                const Vector v243 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v234);
                const Vector v244 = (v234 * v243);
                const Vector v245 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v244);
                const Vector v246 = (v242 * v245);
                const Vector v247 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v246);
                const Vector v248 = (v240 * v247);
                v257 = v248;
            }
            else
            {
                const Vector v250 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xaaaaabp-28f : -0x15555555555555p-57)) * v218);
                const Vector v251 = (v250 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
                const Vector v252 = (v251 * v218);
                const Vector v253 = (v252 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                const Vector v254 = (v253 * v218);
                const Vector v255 = (v254 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v256 = (v218 * v255);
                v257 = v256;
            }

            const Vector v258 = (v120 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v259 = (v258 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            std::array<float, 4> v260;
            for (std::size_t v261 = 0; v261 < 4; ++v261)
            {
                static_assert(Size == 4);
                const float v262 = static_cast<float>(v108[v261]);
                v260[v261] = v262;
            }

            std::array<float, 4> v263;
            for (std::size_t v264 = 0; v264 < 4; ++v264)
            {
                static_assert(Size == 4);
                const float v265 = static_cast<float>(v171[v264]);
                v263[v264] = v265;
            }

            std::array<float, 4> v266;
            for (std::size_t v267 = 0; v267 < 4; ++v267)
            {
                static_assert(Size == 4);
                const float v268 = static_cast<float>(v214[v267]);
                v266[v267] = v268;
            }

            std::array<float, 4> v269;
            for (std::size_t v270 = 0; v270 < 4; ++v270)
            {
                static_assert(Size == 4);
                const float v271 = static_cast<float>(v257[v270]);
                v269[v270] = v271;
            }

            std::array<float, 4> v272;
            for (std::size_t v273 = 0; v273 < 4; ++v273)
            {
                static_assert(Size == 4);
                const float v274 = static_cast<float>(v112[v273]);
                v272[v273] = v274;
            }

            std::array<float, 4> v275;
            for (std::size_t v276 = 0; v276 < 4; ++v276)
            {
                static_assert(Size == 4);
                const float v277 = static_cast<float>(v113[v276]);
                v275[v276] = v277;
            }

            std::array<float, 4> v278;
            for (std::size_t v279 = 0; v279 < 4; ++v279)
            {
                static_assert(Size == 4);
                const float v280 = static_cast<float>(v114[v279]);
                v278[v279] = v280;
            }

            std::array<float, 4> v281;
            for (std::size_t v282 = 0; v282 < 4; ++v282)
            {
                static_assert(Size == 4);
                const float v283 = static_cast<float>(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0))[v282]);
                v281[v282] = v283;
            }

            std::array<float, 4> v284;
            for (std::size_t v285 = 0; v285 < 4; ++v285)
            {
                static_assert(Size == 4);
                const float v286 = static_cast<float>(v115[v285]);
                v284[v285] = v286;
            }

            std::array<float, 4> v287;
            for (std::size_t v288 = 0; v288 < 4; ++v288)
            {
                static_assert(Size == 4);
                const float v289 = static_cast<float>(v116[v288]);
                v287[v288] = v289;
            }

            std::array<float, 4> v290;
            for (std::size_t v291 = 0; v291 < 4; ++v291)
            {
                static_assert(Size == 4);
                const float v292 = static_cast<float>(v118[v291]);
                v290[v291] = v292;
            }

            std::array<float, 4> v293;
            for (std::size_t v294 = 0; v294 < 4; ++v294)
            {
                static_assert(Size == 4);
                const float v295 = static_cast<float>(v119[v294]);
                v293[v294] = v295;
            }

            std::array<float, 4> v296;
            for (std::size_t v297 = 0; v297 < 4; ++v297)
            {
                static_assert(Size == 4);
                const float v298 = static_cast<float>(v117[v297]);
                v296[v297] = v298;
            }

            std::array<float, 4> v299;
            for (std::size_t v300 = 0; v300 < 4; ++v300)
            {
                static_assert(Size == 4);
                const float v301 = static_cast<float>(v259[v300]);
                v299[v300] = v301;
            }

            const float v302 = input.m_live.m_settings.m_gainThreshold;
            const size_t v303 = 256;
            const double v304 = input.m_live.m_settings.m_azimuthOffset;
            state.m_processor.m_spec.m_model.m_extraction.m_threshold = v302;
            state.m_processor.m_spec.m_model.m_tracking.m_budget = v303;
            state.m_processor.m_spec.m_model.m_tracking.m_linearFrequency = v260;
            state.m_processor.m_spec.m_model.m_tracking.m_attack = v263;
            state.m_processor.m_spec.m_model.m_tracking.m_decay = v266;
            state.m_processor.m_spec.m_model.m_tracking.m_portamento = v269;
            state.m_processor.m_spec.m_model.m_tracking.m_density = v272;
            state.m_processor.m_spec.m_synthesis.m_controls.m_base = v275;
            state.m_processor.m_spec.m_synthesis.m_controls.m_width = v278;
            state.m_processor.m_spec.m_synthesis.m_controls.m_volume = v281;
            state.m_processor.m_spec.m_synthesis.m_controls.m_bassCutoff = v284;
            state.m_processor.m_spec.m_synthesis.m_controls.m_azimuthFactor = v287;
            state.m_processor.m_spec.m_synthesis.m_controls.m_feedback = v290;
            state.m_processor.m_spec.m_synthesis.m_controls.m_unison = v293;
            state.m_processor.m_spec.m_synthesis.m_controls.m_pitchDepth = v296;
            state.m_processor.m_spec.m_synthesis.m_controls.m_pitch = v299;
            state.m_processor.m_spec.m_synthesis.m_controls.m_azimuthOffset = v304;
            state.m_processor.m_spec.m_synthesis.m_linearFrequency = v260;
        }
        else
        {
        }

        const float v305 = (state.m_processor.m_core.m_decimator.m_first.m_first.m_coefficients.m_gain * v127);
        const float v306 = (v305 + state.m_processor.m_core.m_decimator.m_first.m_first.m_delay1);
        const float v307 = (v305 + v305);
        const float v308 = (v307 + state.m_processor.m_core.m_decimator.m_first.m_first.m_delay2);
        const float v309 = std::fma(state.m_processor.m_core.m_decimator.m_first.m_first.m_coefficients.m_feedback1, v306, v308);
        const float v310 = std::fma(state.m_processor.m_core.m_decimator.m_first.m_first.m_coefficients.m_feedback2, v306, v305);
        const float v311 = (state.m_processor.m_core.m_decimator.m_first.m_second.m_coefficients.m_gain * v306);
        const float v312 = (v311 + state.m_processor.m_core.m_decimator.m_first.m_second.m_delay1);
        const float v313 = (v311 + v311);
        const float v314 = (v313 + state.m_processor.m_core.m_decimator.m_first.m_second.m_delay2);
        const float v315 = std::fma(state.m_processor.m_core.m_decimator.m_first.m_second.m_coefficients.m_feedback1, v312, v314);
        const float v316 = std::fma(state.m_processor.m_core.m_decimator.m_first.m_second.m_coefficients.m_feedback2, v312, v311);
        const float v317 = (state.m_processor.m_core.m_decimator.m_second.m_first.m_coefficients.m_gain * v312);
        const float v318 = (v317 + state.m_processor.m_core.m_decimator.m_second.m_first.m_delay1);
        const float v319 = (v317 + v317);
        const float v320 = (v319 + state.m_processor.m_core.m_decimator.m_second.m_first.m_delay2);
        const float v321 = std::fma(state.m_processor.m_core.m_decimator.m_second.m_first.m_coefficients.m_feedback1, v318, v320);
        const float v322 = std::fma(state.m_processor.m_core.m_decimator.m_second.m_first.m_coefficients.m_feedback2, v318, v317);
        const float v323 = (state.m_processor.m_core.m_decimator.m_second.m_second.m_coefficients.m_gain * v318);
        const float v324 = (v323 + state.m_processor.m_core.m_decimator.m_second.m_second.m_delay1);
        const float v325 = (v323 + v323);
        const float v326 = (v325 + state.m_processor.m_core.m_decimator.m_second.m_second.m_delay2);
        const float v327 = std::fma(state.m_processor.m_core.m_decimator.m_second.m_second.m_coefficients.m_feedback1, v324, v326);
        const float v328 = std::fma(state.m_processor.m_core.m_decimator.m_second.m_second.m_coefficients.m_feedback2, v324, v323);
        state.m_processor.m_core.m_decimator.m_first.m_first.m_delay1 = v309;
        state.m_processor.m_core.m_decimator.m_first.m_first.m_delay2 = v310;
        state.m_processor.m_core.m_decimator.m_first.m_second.m_delay1 = v315;
        state.m_processor.m_core.m_decimator.m_first.m_second.m_delay2 = v316;
        state.m_processor.m_core.m_decimator.m_second.m_first.m_delay1 = v321;
        state.m_processor.m_core.m_decimator.m_second.m_first.m_delay2 = v322;
        state.m_processor.m_core.m_decimator.m_second.m_second.m_delay1 = v327;
        state.m_processor.m_core.m_decimator.m_second.m_second.m_delay2 = v328;
        const size_t v329 = state.m_processor.m_core.m_stream.m_capture.m_clock.m_hostIndex;
        const size_t v330 = state.m_processor.m_core.m_stream.m_capture.m_clock.m_subSample;
        const bool v332 = (v330 < 3);
        bool v341;
        if (v332)
        {
            const size_t v333 = (static_cast<size_t>(v330) + static_cast<size_t>(1));
            state.m_processor.m_core.m_stream.m_capture.m_clock.m_subSample = v333;
            v341 = false;
        }
        else
        {
            const bool v334 = (v329 < 4095);
            size_t v336;
            if (v334)
            {
                const size_t v335 = (static_cast<size_t>(v329) + static_cast<size_t>(1));
                v336 = v335;
            }
            else
            {
                v336 = 0;
            }

            const size_t v337 = 0;
            state.m_processor.m_core.m_stream.m_capture.m_history[v329] = v324;
            state.m_processor.m_core.m_stream.m_capture.m_clock.m_hostIndex = v336;
            state.m_processor.m_core.m_stream.m_capture.m_clock.m_subSample = v337;
            const size_t v338 = (static_cast<size_t>(v336) % static_cast<size_t>(1024));
            const bool v339 = (v338 == 0);
            bool v340;
            if (v339)
            {
                v340 = true;
            }
            else
            {
                v340 = false;
            }

            v341 = v340;
        }

        const bool v342 = (v341 == true);
        Vector v359;
        if (v342)
        {
            PartialMachineOwnedHop4<Number, Size>::Process(state.m_processor, input.m_live.m_signal);
            const size_t v344 = state.m_processor.m_core.m_stream.m_ola.m_index;
            const Vector v345 = state.m_processor.m_core.m_stream.m_ola.m_buffer[v344];
            const bool v346 = (v344 < 16383);
            size_t v348;
            if (v346)
            {
                const size_t v347 = (static_cast<size_t>(v344) + static_cast<size_t>(1));
                v348 = v347;
            }
            else
            {
                v348 = 0;
            }

            const size_t v349 = state.m_processor.m_core.m_stream.m_ola.m_index;
            const Vector v350 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_processor.m_core.m_stream.m_ola.m_buffer[v349] = v350;
            state.m_processor.m_core.m_stream.m_ola.m_index = v348;
            v359 = v345;
        }
        else
        {
            const size_t v352 = state.m_processor.m_core.m_stream.m_ola.m_index;
            const Vector v353 = state.m_processor.m_core.m_stream.m_ola.m_buffer[v352];
            const bool v354 = (v352 < 16383);
            size_t v356;
            if (v354)
            {
                const size_t v355 = (static_cast<size_t>(v352) + static_cast<size_t>(1));
                v356 = v355;
            }
            else
            {
                v356 = 0;
            }

            const size_t v357 = state.m_processor.m_core.m_stream.m_ola.m_index;
            const Vector v358 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_processor.m_core.m_stream.m_ola.m_buffer[v357] = v358;
            state.m_processor.m_core.m_stream.m_ola.m_index = v356;
            v359 = v353;
        }

        Output output;
        output.m_sample = v359;
        output.m_mono = v127;
        return output;
    }

};
