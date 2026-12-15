#pragma once

// Generated from SmartGridOne.Sub.process. Do not edit.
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
#include <type_traits>

template<typename Number, size_t Size>
struct SubModuleControls
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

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
                    Vector m_phase;
                } m_oscillator;

                struct
                {
                    struct
                    {
                        struct
                        {
                            Vector m_alpha;
                            Vector m_output;
                            Vector m_prevInput;
                        } m_dcBlocker;

                    } m_wavefolder;

                    WideVector m_envelope;
                } m_voice;

                struct
                {
                    Vector m_target;
                    Vector m_running;
                    Vector m_gain;
                    Vector m_alpha;
                } m_amp;

            } m_core;

            struct
            {
                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_volume;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_drive;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_rise;

                struct
                {
                    Vector m_previous;
                    Vector m_mapped;
                } m_fall;

            } m_mapping;

            Vector m_shape;
        } m_processor;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2, typename Borrowed3, typename Borrowed4>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            size_t m_trio;
            struct
            {
                Vector m_baseFreq;
                Vector m_ampEnvelope;
                Vector m_samplePeriod;
                Vector m_voiceGain;
                struct
                {
                    unsigned char m_triggered;
                    struct
                    {
                        const Borrowed1& m_value;
                    } m_subTrigger;

                    struct
                    {
                        const Borrowed2& m_value;
                    } m_targetFrequency;

                    unsigned m_source;
                    double m_engineRate;
                    struct
                    {
                        const Borrowed3& m_value;
                    } m_filtered;

                } m_amp;

            } m_signal;

            struct
            {
                const Borrowed4& m_value;
            } m_table;

        } m_live;

    };

    struct Output
    {
        struct
        {
            struct
            {
                Vector m_modulation;
                Vector m_audio;
            } m_sub;

            Vector m_voiceTap;
            Vector m_audio;
        } m_amp;

        struct
        {
            Vector m_sample;
            Vector m_crossed;
            WideVector m_offset;
        } m_oscillator;

    };

    template<typename EncoderReader, typename Borrowed1, typename Borrowed2, typename Borrowed3, typename Borrowed4>
    [[gnu::always_inline]] static Output Process(State& state, [[maybe_unused]] const Input<EncoderReader, Borrowed1, Borrowed2, Borrowed3, Borrowed4>& input)
    {
        const size_t v0 = (static_cast<size_t>(72) + static_cast<size_t>(input.m_live.m_trio));
        const bool v1 = (state.m_processor.m_mapping.m_volume.m_previous != input.m_encoders.m_getValue[v0]);
        const bool v2 = (v1 == true);
        [[maybe_unused]] Vector v12;
        if (v2)
        {
            const size_t v3 = (static_cast<size_t>(72) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v4 = (input.m_encoders.m_getValue[v3] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8a4d3cp-21f : 0x1149a784bcd1b9p-50)));
            const Vector v5 = v4.Exp2();
            const Vector v6 = (v5 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v8 = (v6 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x980000p-19f : 0x13000000000000p-48)));
            const size_t v9 = (static_cast<size_t>(72) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v10 = input.m_encoders.m_getValue[v9];
            state.m_processor.m_mapping.m_volume.m_previous = v10;
            state.m_processor.m_mapping.m_volume.m_mapped = v8;
            v12 = v8;
        }
        else
        {
            const Vector v11 = state.m_processor.m_mapping.m_volume.m_mapped;
            v12 = v11;
        }

        const size_t v13 = (static_cast<size_t>(501) + static_cast<size_t>(input.m_live.m_trio));
        const bool v14 = (state.m_processor.m_mapping.m_drive.m_previous != input.m_encoders.m_getValue[v13]);
        const bool v15 = (v14 == true);
        [[maybe_unused]] Vector v23;
        if (v15)
        {
            const size_t v16 = (static_cast<size_t>(501) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v17 = (input.m_encoders.m_getValue[v16] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-21f : 0x18000000000000p-50)));
            const Vector v18 = v17.Exp2();
            const Vector v19 = (v18 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-26f : 0x10000000000000p-55)));
            const size_t v20 = (static_cast<size_t>(501) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v21 = input.m_encoders.m_getValue[v20];
            state.m_processor.m_mapping.m_drive.m_previous = v21;
            state.m_processor.m_mapping.m_drive.m_mapped = v19;
            v23 = v19;
        }
        else
        {
            const Vector v22 = state.m_processor.m_mapping.m_drive.m_mapped;
            v23 = v22;
        }

        const size_t v24 = (static_cast<size_t>(504) + static_cast<size_t>(input.m_live.m_trio));
        const bool v25 = (state.m_processor.m_mapping.m_rise.m_previous != input.m_encoders.m_getValue[v24]);
        const bool v26 = (v25 == true);
        [[maybe_unused]] Vector v34;
        if (v26)
        {
            const size_t v27 = (static_cast<size_t>(504) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v28 = (input.m_encoders.m_getValue[v27] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x9f73dap-20f : 0x13ee7b471b3a95p-49)));
            const Vector v29 = v28.Exp2();
            const Vector v30 = (v29 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)));
            const size_t v31 = (static_cast<size_t>(504) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v32 = input.m_encoders.m_getValue[v31];
            state.m_processor.m_mapping.m_rise.m_previous = v32;
            state.m_processor.m_mapping.m_rise.m_mapped = v30;
            v34 = v30;
        }
        else
        {
            const Vector v33 = state.m_processor.m_mapping.m_rise.m_mapped;
            v34 = v33;
        }

        const size_t v35 = (static_cast<size_t>(507) + static_cast<size_t>(input.m_live.m_trio));
        const bool v36 = (state.m_processor.m_mapping.m_fall.m_previous != input.m_encoders.m_getValue[v35]);
        const bool v37 = (v36 == true);
        [[maybe_unused]] Vector v45;
        if (v37)
        {
            const size_t v38 = (static_cast<size_t>(507) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v39 = (input.m_encoders.m_getValue[v38] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc49a78p-20f : 0x18934f0979a371p-49)));
            const Vector v40 = v39.Exp2();
            const Vector v41 = (v40 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62)));
            const size_t v42 = (static_cast<size_t>(507) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v43 = input.m_encoders.m_getValue[v42];
            state.m_processor.m_mapping.m_fall.m_previous = v43;
            state.m_processor.m_mapping.m_fall.m_mapped = v41;
            v45 = v41;
        }
        else
        {
            const Vector v44 = state.m_processor.m_mapping.m_fall.m_mapped;
            v45 = v44;
        }

        const size_t v46 = (static_cast<size_t>(513) + static_cast<size_t>(input.m_live.m_trio));
        const Vector v47 = state.m_processor.m_mapping.m_volume.m_mapped;
        const Vector v48 = state.m_processor.m_mapping.m_drive.m_mapped;
        const Vector v49 = state.m_processor.m_mapping.m_drive.m_previous;
        const Vector v50 = input.m_encoders.m_getValue[v46];
        const Vector v51 = state.m_processor.m_mapping.m_rise.m_mapped;
        const Vector v52 = state.m_processor.m_mapping.m_fall.m_mapped;
        state.m_processor.m_shape = v50;
        state.m_processor.m_mapping.m_volume.m_mapped = v47;
        state.m_processor.m_mapping.m_drive.m_previous = v49;
        state.m_processor.m_mapping.m_drive.m_mapped = v48;
        state.m_processor.m_mapping.m_rise.m_mapped = v51;
        state.m_processor.m_mapping.m_fall.m_mapped = v52;
        const Vector v53 = state.m_processor.m_mapping.m_volume.m_mapped;
        const Vector v54 = state.m_processor.m_mapping.m_drive.m_mapped;
        const Vector v55 = state.m_processor.m_mapping.m_drive.m_previous;
        const Vector v56 = state.m_processor.m_shape;
        const Vector v57 = state.m_processor.m_mapping.m_rise.m_mapped;
        const Vector v58 = state.m_processor.m_mapping.m_fall.m_mapped;
        const Vector v59 = state.m_processor.m_core.m_oscillator.m_phase;
        const Vector v60 = (input.m_live.m_signal.m_baseFreq * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v61 = (v59 + v60);
        const Vector v62 = v61.Floor();
        const Vector v63 = (v61 - v62);
        const Vector v64 = Vector::IfLess(v61, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v65 = Vector::IfLess(v61, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v61, v63);
        state.m_processor.m_core.m_oscillator.m_phase = v65;
        const bool v66 = (v64 != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v67 = (v66 == true);
        WideVector v76;
        if (v67)
        {
            const WideVector v68 = v64.template Convert<double>();
            const WideVector v69 = v63.template Convert<double>();
            const WideVector v70 = (-v69);
            const Vector v71 = (input.m_live.m_signal.m_baseFreq * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const WideVector v72 = v71.template Convert<double>();
            const WideVector v73 = WideVector::IfLess(WideVector::Splat(0.0), v68, v70, WideVector::Splat(0.0));
            const WideVector v74 = WideVector::IfLess(WideVector::Splat(0.0), v68, v72, WideVector::Splat(1.0));
            const WideVector v75 = (v73 / v74);
            v76 = v75;
        }
        else
        {
            v76 = WideVector::Splat(0.0);
        }

        const Vector v77 = state.m_processor.m_core.m_oscillator.m_phase;
        const Vector v78 = Math4096::Sin2pi(v77);
        const size_t v79 = Size;
        struct loop_v80_Type
        {
        };

        [[maybe_unused]] loop_v80_Type loop_v80;
        for (std::size_t v81 = 0; v81 < v79; ++v81)
        {
            const bool v82 = (((static_cast<unsigned long long>(input.m_live.m_signal.m_amp.m_triggered) >> v81) & 1u) != 0);
            const bool v83 = (v82 == true);
            if (v83)
            {
                const Number v84 = input.m_live.m_signal.m_amp.m_targetFrequency.m_value[v81];
                const double v85 = static_cast<double>(v84);
                const double v86 = (v85 * input.m_live.m_signal.m_amp.m_engineRate);
                const Number v87 = static_cast<Number>(v86);
                const bool v88 = (v87 < static_cast<Number>(std::is_same_v<Number, float> ? 0xc80000p-17f : 0x19000000000000p-46));
                Number v101;
                if (v88)
                {
                    v101 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
                }
                else
                {
                    const bool v89 = (input.m_live.m_signal.m_amp.m_source == 0u);
                    bool v90;
                    if (v89)
                    {
                        v90 = true;
                    }
                    else
                    {
                        v90 = false;
                    }

                    const bool v91 = !v90;
                    bool v95;
                    if (v91)
                    {
                        const bool v92 = (input.m_live.m_signal.m_amp.m_source == 2u);
                        bool v93;
                        if (v92)
                        {
                            v93 = true;
                        }
                        else
                        {
                            v93 = false;
                        }

                        const bool v94 = !v93;
                        v95 = v94;
                    }
                    else
                    {
                        v95 = false;
                    }

                    const bool v96 = (v95 == true);
                    Number v100;
                    if (v96)
                    {
                        v100 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
                    }
                    else
                    {
                        const Number v97 = (v87 / static_cast<Number>(std::is_same_v<Number, float> ? 0xc80000p-17f : 0x19000000000000p-46));
                        const Number v98 = std::sqrt(v97);
                        const Number v99 = (static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0) / v98);
                        v100 = v99;
                    }

                    v101 = v100;
                }

                state.m_processor.m_core.m_amp.m_target[v81] = v101;
                const bool v102 = (input.m_live.m_signal.m_amp.m_subTrigger.m_value[v81] == true);
                Number v103;
                if (v102)
                {
                    v103 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
                }
                else
                {
                    v103 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                }

                state.m_processor.m_core.m_amp.m_running[v81] = v103;
            }
            else
            {
            }

        }

        const Vector v104 = state.m_processor.m_core.m_amp.m_target;
        const Vector v105 = state.m_processor.m_core.m_amp.m_running;
        const Vector v106 = state.m_processor.m_core.m_amp.m_gain;
        const Vector v107 = state.m_processor.m_core.m_amp.m_alpha;
        const Vector v108 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v107);
        const Vector v109 = (v108 * v106);
        const Vector v110 = Vector::FusedMultiplyAdd(v107, v104, v109);
        state.m_processor.m_core.m_amp.m_gain = v110;
        const Vector v111 = (v55 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-15f : 0x10000000000000p-44)));
        const Vector v112 = v111.Floor();
        const Vector v113 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff0000p-16f : 0x1fe00000000000p-45)), v112, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff0000p-16f : 0x1fe00000000000p-45)), v112);
        const Vector v114 = (v55 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-15f : 0x10000000000000p-44)));
        const Vector v115 = (v114 - v113);
        const Vector v116 = (v56 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-21f : 0x18000000000000p-50)));
        const Vector v117 = v116.Floor();
        const Vector v118 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v117, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v117);
        const Vector v119 = (v56 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-21f : 0x18000000000000p-50)));
        const Vector v120 = (v119 - v118);
        const MultiChannelNumber<std::uint32_t, Size> v121 = v113.template Convert<std::uint32_t>();
        const MultiChannelNumber<std::uint32_t, Size> v122 = v118.template Convert<std::uint32_t>();
        Vector v123{};
        Vector v124{};
        Vector v125{};
        Vector v126{};
        for (std::size_t v127 = 0; v127 < Size; ++v127)
        {
            const size_t v128 = (static_cast<size_t>(v122[v127]) + static_cast<size_t>(1));
            const size_t v129 = (static_cast<size_t>(v121[v127]) * static_cast<size_t>(7));
            const size_t v130 = (static_cast<size_t>(v129) + static_cast<size_t>(v122[v127]));
            const size_t v131 = (static_cast<size_t>(v121[v127]) * static_cast<size_t>(7));
            const size_t v132 = (static_cast<size_t>(v131) + static_cast<size_t>(v128));
            v123[v127] = std::get<0>(input.m_live.m_table.m_value.m_segments[v130]);
            v124[v127] = std::get<1>(input.m_live.m_table.m_value.m_segments[v130]);
            v125[v127] = std::get<0>(input.m_live.m_table.m_value.m_segments[v132]);
            v126[v127] = std::get<1>(input.m_live.m_table.m_value.m_segments[v132]);
        }

        const Vector v133 = Vector::FusedMultiplyAdd(v115, v124, v123);
        const Vector v134 = Vector::FusedMultiplyAdd(v115, v126, v125);
        const Vector v135 = (v134 - v133);
        const Vector v136 = (v120 * v135);
        const Vector v137 = (v133 + v136);
        const Vector v138 = (v78 * v54);
        const Vector v139 = (v138 * v138);
        const Vector v140 = (v138 * (v139 + Vector::Splat(27)));
        const Vector v141 = Vector::FusedMultiplyAdd(v138 * Vector::Splat(9), v138, Vector::Splat(27));
        const Vector v142 = (v140 / v141);
        const Vector v143 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v142));
        const Vector v144 = (v138 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa2f983p-26f : 0x145f306dc9c883p-55)));
        const Vector v145 = Math4096::Sin2pi(v144);
        const Vector v149 = (v143 * v143);
        const Vector v152 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v149);
        const Vector v153 = (v143 * v152);
        const Vector v154 = Vector::IfLess(v118, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v143, v153);
        const Vector v155 = (v143 * v143);
        const Vector v158 = (v155 * v145);
        const Vector v159 = (v143 - v158);
        const Vector v160 = Vector::IfLess(v118, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v154, v159);
        const Vector v162 = (v145 * v145);
        const Vector v163 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v162);
        const Vector v164 = (v143 * v163);
        const Vector v166 = (v145 * v145);
        const Vector v168 = (v166 * v145);
        const Vector v169 = (v143 - v168);
        const Vector v170 = Vector::IfLess(v118, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)), v164, v169);
        const Vector v172 = (v145 * v145);
        const Vector v173 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v172);
        const Vector v174 = (v145 * v173);
        const Vector v175 = Vector::IfLess(v118, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v170, v174);
        const Vector v176 = Vector::IfLess(v118, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v160, v175);
        const Vector v177 = (v143 * v143);
        const Vector v180 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v177);
        const Vector v181 = (v143 * v180);
        const Vector v182 = (v143 * v143);
        const Vector v185 = (v182 * v145);
        const Vector v186 = (v143 - v185);
        const Vector v187 = Vector::IfLess(v118, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v181, v186);
        const Vector v189 = (v145 * v145);
        const Vector v190 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v189);
        const Vector v191 = (v143 * v190);
        const Vector v192 = Vector::IfLess(v118, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v187, v191);
        const Vector v194 = (v145 * v145);
        const Vector v196 = (v194 * v145);
        const Vector v197 = (v143 - v196);
        const Vector v199 = (v145 * v145);
        const Vector v200 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v199);
        const Vector v201 = (v145 * v200);
        const Vector v202 = Vector::IfLess(v118, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)), v197, v201);
        const Vector v206 = Vector::IfLess(v118, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v202, v145);
        const Vector v207 = Vector::IfLess(v118, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v192, v206);
        const Vector v208 = (v207 - v176);
        const Vector v209 = (v120 * v208);
        const Vector v210 = (v176 + v209);
        const Vector v211 = (v137 * v78);
        const Vector v212 = (v210 - v211);
        const Vector v213 = (v78 + v212);
        const Vector v214 = state.m_processor.m_core.m_voice.m_wavefolder.m_dcBlocker.m_alpha;
        const Vector v215 = state.m_processor.m_core.m_voice.m_wavefolder.m_dcBlocker.m_output;
        const Vector v216 = state.m_processor.m_core.m_voice.m_wavefolder.m_dcBlocker.m_prevInput;
        const Vector v217 = (v215 + v213);
        const Vector v218 = (v217 - v216);
        const Vector v219 = (v214 * v218);
        state.m_processor.m_core.m_voice.m_wavefolder.m_dcBlocker.m_output = v219;
        state.m_processor.m_core.m_voice.m_wavefolder.m_dcBlocker.m_prevInput = v213;
        const Vector v220 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v105, input.m_live.m_signal.m_ampEnvelope, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const WideVector v221 = v220.template Convert<double>();
        const WideVector v225 = state.m_processor.m_core.m_voice.m_envelope;
        const Vector v226 = (input.m_live.m_signal.m_samplePeriod / v57);
        const Vector v227 = (input.m_live.m_signal.m_samplePeriod / v58);
        const Vector v229 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xaaaaabp-28f : -0x15555555555555p-57)) * v226);
        const Vector v230 = (v229 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
        const Vector v231 = (v230 * v226);
        const Vector v232 = (v231 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v233 = (v232 * v226);
        const Vector v234 = (v233 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v235 = (v226 * v234);
        const WideVector v236 = v235.template Convert<double>();
        const Vector v238 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xaaaaabp-28f : -0x15555555555555p-57)) * v227);
        const Vector v239 = (v238 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
        const Vector v240 = (v239 * v227);
        const Vector v241 = (v240 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v242 = (v241 * v227);
        const Vector v243 = (v242 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v244 = (v227 * v243);
        const WideVector v245 = v244.template Convert<double>();
        const WideVector v246 = WideVector::IfLess(v225, v221, v236, v245);
        const WideVector v247 = (v221 - v225);
        const WideVector v248 = (v246 * v247);
        const WideVector v249 = (v225 + v248);
        state.m_processor.m_core.m_voice.m_envelope = v249;
        const Vector v250 = v249.template Convert<Number>();
        const Vector v251 = (v219 * v250);
        const Vector v252 = (v110 * v251);
        const Vector v253 = (v252 * v53);
        const Vector v254 = (v253 * input.m_live.m_signal.m_voiceGain);
        const Vector v255 = (v110 * input.m_live.m_signal.m_ampEnvelope);
        const Vector v256 = (v255 * input.m_live.m_signal.m_amp.m_filtered.m_value);
        const Vector v257 = (v256 * input.m_live.m_signal.m_voiceGain);
        Output output;
        output.m_amp.m_sub.m_modulation = v251;
        output.m_amp.m_sub.m_audio = v254;
        output.m_amp.m_voiceTap = v256;
        output.m_amp.m_audio = v257;
        output.m_oscillator.m_sample = v78;
        output.m_oscillator.m_crossed = v64;
        output.m_oscillator.m_offset = v76;
        return output;
    }

};
